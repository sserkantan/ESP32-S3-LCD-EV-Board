#pragma once

// ============================================================================
// audio_dsp.h — 11-tap Half-Band FIR Upsampler (8 kHz -> 16 kHz) &
//               PSRAM Circular DMR Voice Replay Buffer (Header-Only)
//
// Compatible with ESP32-S3 Arduino core 3.x (PSRAM allocation) and host
// C++17 unit tests (standard malloc/free).
// ============================================================================

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#if defined(ESP_PLATFORM)
#include <esp_heap_caps.h>
#endif

// ----------------------------------------------------------------------------
// 1. Stateful 11-tap Symmetric Half-Band FIR 2x Interpolator (8 kHz -> 16 kHz)
//
// Polyphase decomposition of an 11-tap linear-phase half-band FIR filter
// (center tap g[5] = 1.0, zero taps at g[1,3,7,9], symmetric odd-offset taps
// at g[4]=g[6]=w0, g[2]=g[8]=w1, g[0]=g[10]=w2 in Q15):
//
//   Equiripple Q15 coefficients: w0 = 19974, w1 = -4850, w2 = 1260
//   Exact unity DC gain: 2 * (w0 + w1 + w2) = 2 * 16384 = 32768 (0 DC error)
//   Passband (0..3.0 kHz): < 0.86 dB ripple
//   Stopband (5.5..8.0 kHz voice image): > 41 dB rejection (vs ~13 dB linear)
//   Group delay: 2.5 input samples (5 output samples = 0.3125 ms)
//   Overflow-safe: max |acc| = 26084 * 65536 < INT32_MAX, output clamped int16
// ----------------------------------------------------------------------------
struct FirUpsample2x {
    static constexpr int32_t W0 = 19974;
    static constexpr int32_t W1 = -4850;
    static constexpr int32_t W2 =  1260;

    int16_t hist[6]; // hist[0] = x[n-5], ..., hist[5] = x[n]

    FirUpsample2x() { reset(); }

    void reset() {
        memset(hist, 0, sizeof(hist));
    }

    static inline int16_t saturateInt16(int32_t v) {
        if (v >  32767) return  32767;
        if (v < -32768) return -32768;
        return (int16_t)v;
    }

    // Processes one 8 kHz sample `in` and produces two 16 kHz samples:
    //   out0: interpolated sample at time (n - 2.5)
    //   out1: exact delayed input sample x[n - 2] at time (n - 2.0)
    inline void processSample(int16_t in, int16_t &out0, int16_t &out1) {
        hist[0] = hist[1];
        hist[1] = hist[2];
        hist[2] = hist[3];
        hist[3] = hist[4];
        hist[4] = hist[5];
        hist[5] = in;

        const int32_t s0 = (int32_t)hist[2] + (int32_t)hist[3]; // ±0.5 from n-2.5
        const int32_t s1 = (int32_t)hist[1] + (int32_t)hist[4]; // ±1.5 from n-2.5
        const int32_t s2 = (int32_t)hist[0] + (int32_t)hist[5]; // ±2.5 from n-2.5

        const int32_t acc = W0 * s0 + W1 * s1 + W2 * s2;
        // Symmetric round-to-nearest division by 32768 (standard C++, zero UB)
        const int32_t rounded = (acc >= 0) ? ((acc + 16384) / 32768)
                                           : ((acc - 16384) / 32768);
        out0 = saturateInt16(rounded);
        out1 = hist[3]; // x[n - 2]
    }

    // Upsamples `inCount` 8 kHz samples into `2 * inCount` 16 kHz samples.
    // Returns number of output samples written (`2 * inCount`).
    inline size_t processBlock(const int16_t *in, size_t inCount, int16_t *out) {
        if (!in || !out || inCount == 0) return 0;
        for (size_t i = 0; i < inCount; ++i) {
            processSample(in[i], out[2 * i], out[2 * i + 1]);
        }
        return inCount * 2;
    }

    // Convenience helper for raw little-endian 16-bit PCM byte buffers (e.g. AMBE output).
    // Returns number of 16 kHz int16 samples written to `out`.
    inline size_t processBytesLE(const uint8_t *inBytes, size_t byteLen, int16_t *out) {
        if (!inBytes || !out || byteLen < 2) return 0;
        const size_t n = byteLen / 2;
        for (size_t i = 0; i < n; ++i) {
            const int16_t s = (int16_t)((uint16_t)inBytes[2 * i] |
                                        ((uint16_t)inBytes[2 * i + 1] << 8));
            processSample(s, out[2 * i], out[2 * i + 1]);
        }
        return n * 2;
    }
};

// ----------------------------------------------------------------------------
// 2. PSRAM Circular DMR Voice Replay Buffer (up to 12 s @ 8 kHz, 16-bit mono)
//    96,000 samples = 192,000 bytes (~187.5 KB in PSRAM).
// ----------------------------------------------------------------------------
struct DmrReplayBuf {
    static constexpr uint32_t SAMPLE_RATE = 8000;
    static constexpr size_t   CAPACITY    = 96000; // 12 seconds @ 8 kHz

    int16_t *buf        = nullptr;
    size_t   writePos   = 0;
    size_t   count      = 0;
    size_t   playOffset = 0;
    bool     playing    = false;
    char     callsign[16] = {0};
    uint32_t tg         = 0;

    DmrReplayBuf() = default;
    ~DmrReplayBuf() { freeBuf(); }

    DmrReplayBuf(const DmrReplayBuf &) = delete;
    DmrReplayBuf &operator=(const DmrReplayBuf &) = delete;

    // Allocates the 192 KB ring buffer in PSRAM (on ESP32) or heap (on host).
    // Safe to call repeatedly; returns true when buffer is ready.
    inline bool alloc() {
        if (buf) return true;
        const size_t bytes = CAPACITY * sizeof(int16_t);
#if defined(ESP_PLATFORM)
        buf = (int16_t *)heap_caps_malloc(bytes, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
#else
        buf = (int16_t *)malloc(bytes);
#endif
        if (!buf) return false;
        writePos = 0;
        count = 0;
        playOffset = 0;
        playing = false;
        return true;
    }

    inline void freeBuf() {
        playing = false;
        if (buf) {
#if defined(ESP_PLATFORM)
            heap_caps_free(buf);
#else
            free(buf);
#endif
            buf = nullptr;
        }
        writePos = 0;
        count = 0;
        playOffset = 0;
        callsign[0] = '\0';
        tg = 0;
    }

    inline void beginCall(const char *cs, uint32_t talkgroup) {
        playing = false;
        writePos = 0;
        count = 0;
        playOffset = 0;
        tg = talkgroup;
        if (cs) {
            const size_t len = strlen(cs);
            const size_t n = (len < sizeof(callsign) - 1) ? len : (sizeof(callsign) - 1);
            memcpy(callsign, cs, n);
            callsign[n] = '\0';
        } else {
            callsign[0] = '\0';
        }
    }

    // Appends 8 kHz PCM samples, overwriting oldest audio once 12 seconds is reached.
    inline void pushSamples(const int16_t *pcm, size_t n) {
        if (!buf || !pcm || n == 0) return;

        // If incoming chunk is >= full capacity, retain the most recent CAPACITY samples
        if (n >= CAPACITY) {
            memcpy(buf, pcm + (n - CAPACITY), CAPACITY * sizeof(int16_t));
            writePos = 0;
            count = CAPACITY;
            return;
        }

        const size_t first = CAPACITY - writePos;
        if (n <= first) {
            memcpy(buf + writePos, pcm, n * sizeof(int16_t));
            writePos += n;
            if (writePos == CAPACITY) writePos = 0;
        } else {
            memcpy(buf + writePos, pcm, first * sizeof(int16_t));
            const size_t second = n - first;
            memcpy(buf, pcm + first, second * sizeof(int16_t));
            writePos = second;
        }

        if (count + n >= CAPACITY) {
            count = CAPACITY;
        } else {
            count += n;
        }
    }

    inline bool hasAudio() const {
        return buf != nullptr && count > 0;
    }

    inline uint32_t durationMs() const {
        return (uint32_t)(((uint64_t)count * 1000ULL) / SAMPLE_RATE);
    }

    inline size_t sampleCount() const {
        return count;
    }

    inline bool startPlayback() {
        if (!hasAudio()) return false;
        playOffset = 0;
        playing = true;
        return true;
    }

    // Reads up to `maxN` samples of recorded 8 kHz audio in chronological order.
    // Automatically stops playback once the end of recorded audio is reached.
    inline size_t readPlaybackChunk(int16_t *out, size_t maxN) {
        if (!playing || !buf || !out || maxN == 0) return 0;
        if (playOffset >= count) {
            playing = false;
            return 0;
        }

        const size_t avail  = count - playOffset;
        const size_t toRead = (maxN < avail) ? maxN : avail;
        const size_t start  = (count < CAPACITY) ? 0 : writePos;
        const size_t idx    = (start + playOffset) % CAPACITY;

        const size_t first = CAPACITY - idx;
        if (toRead <= first) {
            memcpy(out, buf + idx, toRead * sizeof(int16_t));
        } else {
            memcpy(out, buf + idx, first * sizeof(int16_t));
            memcpy(out + first, buf, (toRead - first) * sizeof(int16_t));
        }

        playOffset += toRead;
        if (playOffset >= count) {
            playing = false;
        }
        return toRead;
    }

    inline bool isPlaying() const {
        return playing;
    }

    inline void stopPlayback() {
        playing = false;
        playOffset = 0;
    }

    inline uint32_t playbackProgressMs() const {
        return (uint32_t)(((uint64_t)playOffset * 1000ULL) / SAMPLE_RATE);
    }
};
