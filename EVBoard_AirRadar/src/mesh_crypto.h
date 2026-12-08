#pragma once

// ============================================================================
// mesh_crypto.h — Meshtastic AES-128-CTR / AES-256-CTR PSK Crypto (Header-Only)
//
// Compatible with ESP32-S3 Arduino core 3.x (hardware-accelerated mbedTLS)
// and standard C++17 host compilers (self-contained FIPS-197 AES-CTR fallback).
// ============================================================================

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#if defined(ESP_PLATFORM) && !defined(MESH_CRYPTO_HOST_TEST) && defined(__has_include)
#  if __has_include(<mbedtls/aes.h>)
#    include <mbedtls/aes.h>
#    define MESH_CRYPTO_USE_MBEDTLS 1
#  endif
#endif

// Standard Meshtastic default 16-byte PSK ("AQ==")
static constexpr uint8_t MESH_DEFAULT_PSK[16] = {
    0xd4, 0xf1, 0xbb, 0x3a, 0x20, 0x29, 0x07, 0x59,
    0xf0, 0xbc, 0xff, 0xab, 0xcf, 0x4e, 0x69, 0x01
};

namespace mesh_crypto_detail {

static inline int b64Val(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+' || c == '-') return 62; // standard + URL-safe
    if (c == '/' || c == '_') return 63; // standard + URL-safe
    return -1;
}

static inline void storeLe32(uint8_t *dst, uint32_t v) {
    dst[0] = (uint8_t)(v & 0xFFu);
    dst[1] = (uint8_t)((v >> 8) & 0xFFu);
    dst[2] = (uint8_t)((v >> 16) & 0xFFu);
    dst[3] = (uint8_t)((v >> 24) & 0xFFu);
}

static inline void secureZero(void *ptr, size_t n) {
    volatile uint8_t *p = (volatile uint8_t *)ptr;
    while (n--) *p++ = 0;
}

#if !defined(MESH_CRYPTO_USE_MBEDTLS)

// Compact self-contained FIPS-197 AES-128 / AES-256 block cipher + CTR mode
// for host unit testing without external crypto dependencies.
static constexpr uint8_t AES_SBOX[256] = {
    0x63,0x7c,0x77,0x7b,0xf2,0x6b,0x6f,0xc5,0x30,0x01,0x67,0x2b,0xfe,0xd7,0xab,0x76,
    0xca,0x82,0xc9,0x7d,0xfa,0x59,0x47,0xf0,0xad,0xd4,0xa2,0xaf,0x9c,0xa4,0x72,0xc0,
    0xb7,0xfd,0x93,0x26,0x36,0x3f,0xf7,0xcc,0x34,0xa5,0xe5,0xf1,0x71,0xd8,0x31,0x15,
    0x04,0xc7,0x23,0xc3,0x18,0x96,0x05,0x9a,0x07,0x12,0x80,0xe2,0xeb,0x27,0xb2,0x75,
    0x09,0x83,0x2c,0x1a,0x1b,0x6e,0x5a,0xa0,0x52,0x3b,0xd6,0xb3,0x29,0xe3,0x2f,0x84,
    0x53,0xd1,0x00,0xed,0x20,0xfc,0xb1,0x5b,0x6a,0xcb,0xbe,0x39,0x4a,0x4c,0x58,0xcf,
    0xd0,0xef,0xaa,0xfb,0x43,0x4d,0x33,0x85,0x45,0xf9,0x02,0x7f,0x50,0x3c,0x9f,0xa8,
    0x51,0xa3,0x40,0x8f,0x92,0x9d,0x38,0xf5,0xbc,0xb6,0xda,0x21,0x10,0xff,0xf3,0xd2,
    0xcd,0x0c,0x13,0xec,0x5f,0x97,0x44,0x17,0xc4,0xa7,0x7e,0x3d,0x64,0x5d,0x19,0x73,
    0x60,0x81,0x4f,0xdc,0x22,0x2a,0x90,0x88,0x46,0xee,0xb8,0x14,0xde,0x5e,0x0b,0xdb,
    0xe0,0x32,0x3a,0x0a,0x49,0x06,0x24,0x5c,0xc2,0xd3,0xac,0x62,0x91,0x95,0xe4,0x79,
    0xe7,0xc8,0x37,0x6d,0x8d,0xd5,0x4e,0xa9,0x6c,0x56,0xf4,0xea,0x65,0x7a,0xae,0x08,
    0xba,0x78,0x25,0x2e,0x1c,0xa6,0xb4,0xc6,0xe8,0xdd,0x74,0x1f,0x4b,0xbd,0x8b,0x8a,
    0x70,0x3e,0xb5,0x66,0x48,0x03,0xf6,0x0e,0x61,0x35,0x57,0xb9,0x86,0xc1,0x1d,0x9e,
    0xe1,0xf8,0x98,0x11,0x69,0xd9,0x8e,0x94,0x9b,0x1e,0x87,0xe9,0xce,0x55,0x28,0xdf,
    0x8c,0xa1,0x89,0x0d,0xbf,0xe6,0x42,0x68,0x41,0x99,0x2d,0x0f,0xb0,0x54,0xbb,0x16
};

static inline uint8_t xtime(uint8_t x) {
    return (uint8_t)((x << 1) ^ ((x & 0x80u) ? 0x1bu : 0x00u));
}

static inline void aesKeyExpand(const uint8_t *key, size_t keyLen, uint8_t rk[240], int &nr) {
    const int nk = (keyLen == 32) ? 8 : 4;
    nr = (keyLen == 32) ? 14 : 10;
    const int totalWords = 4 * (nr + 1);
    memcpy(rk, key, keyLen);

    static constexpr uint8_t RCON[11] = {
        0x00, 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1b, 0x36
    };

    for (int i = nk; i < totalWords; ++i) {
        uint8_t t[4];
        memcpy(t, rk + (i - 1) * 4, 4);
        if (i % nk == 0) {
            const uint8_t tmp = t[0];
            t[0] = (uint8_t)(AES_SBOX[t[1]] ^ RCON[i / nk]);
            t[1] = AES_SBOX[t[2]];
            t[2] = AES_SBOX[t[3]];
            t[3] = AES_SBOX[tmp];
        } else if (nk == 8 && (i % nk) == 4) {
            t[0] = AES_SBOX[t[0]];
            t[1] = AES_SBOX[t[1]];
            t[2] = AES_SBOX[t[2]];
            t[3] = AES_SBOX[t[3]];
        }
        for (int j = 0; j < 4; ++j) {
            rk[i * 4 + j] = (uint8_t)(rk[(i - nk) * 4 + j] ^ t[j]);
        }
    }
}

static inline void aesEncryptBlock(const uint8_t rk[240], int nr,
                                   const uint8_t in[16], uint8_t out[16]) {
    uint8_t s[16];
    for (int i = 0; i < 16; ++i) s[i] = (uint8_t)(in[i] ^ rk[i]);

    for (int r = 1; r <= nr; ++r) {
        // SubBytes
        for (int i = 0; i < 16; ++i) s[i] = AES_SBOX[s[i]];

        // ShiftRows (column-major state layout)
        uint8_t t;
        // row 1: shift left by 1
        t = s[1]; s[1] = s[5]; s[5] = s[9]; s[9] = s[13]; s[13] = t;
        // row 2: shift left by 2
        t = s[2]; s[2] = s[10]; s[10] = t;
        t = s[6]; s[6] = s[14]; s[14] = t;
        // row 3: shift left by 3 (right by 1)
        t = s[15]; s[15] = s[11]; s[11] = s[7]; s[7] = s[3]; s[3] = t;

        // MixColumns (all rounds except final)
        if (r < nr) {
            for (int c = 0; c < 4; ++c) {
                uint8_t *col = s + c * 4;
                const uint8_t a0 = col[0], a1 = col[1], a2 = col[2], a3 = col[3];
                const uint8_t xr = (uint8_t)(a0 ^ a1 ^ a2 ^ a3);
                col[0] = (uint8_t)(a0 ^ xr ^ xtime((uint8_t)(a0 ^ a1)));
                col[1] = (uint8_t)(a1 ^ xr ^ xtime((uint8_t)(a1 ^ a2)));
                col[2] = (uint8_t)(a2 ^ xr ^ xtime((uint8_t)(a2 ^ a3)));
                col[3] = (uint8_t)(a3 ^ xr ^ xtime((uint8_t)(a3 ^ a0)));
            }
        }

        // AddRoundKey
        const uint8_t *k = rk + r * 16;
        for (int i = 0; i < 16; ++i) s[i] ^= k[i];
    }
    memcpy(out, s, 16);
}

static inline void aesCtrCryptHost(const uint8_t *key, size_t keyLen,
                                   uint8_t nonce[16],
                                   const uint8_t *in, uint8_t *out, size_t len) {
    uint8_t rk[240];
    int nr = 0;
    aesKeyExpand(key, keyLen, rk, nr);

    uint8_t stream[16];
    size_t pos = 0;
    while (pos < len) {
        aesEncryptBlock(rk, nr, nonce, stream);
        // Big-endian 128-bit counter increment (matches mbedtls_aes_crypt_ctr & NIST SP 800-38A)
        for (int i = 15; i >= 0; --i) {
            if (++nonce[i] != 0) break;
        }
        const size_t chunk = (len - pos < 16) ? (len - pos) : 16;
        for (size_t j = 0; j < chunk; ++j) {
            out[pos + j] = (uint8_t)(in[pos + j] ^ stream[j]);
        }
        pos += chunk;
    }

    secureZero(rk, sizeof(rk));
    secureZero(stream, sizeof(stream));
}

#endif // !defined(ESP_PLATFORM) || defined(MESH_CRYPTO_HOST_TEST)

} // namespace mesh_crypto_detail

// Decode standard or URL-safe Base64 string into `out` (up to `maxOut` bytes).
// Returns decoded byte count (>= 0), or -1 on invalid input or buffer overflow.
static inline int meshBase64Decode(const char *b64, uint8_t *out, size_t maxOut) {
    if (!b64) return -1;

    uint32_t acc = 0;
    int bits = 0;
    size_t outLen = 0;
    int padCount = 0;
    int dataChars = 0;

    for (const char *p = b64; *p != '\0'; ++p) {
        const char c = *p;
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') continue;

        if (c == '=') {
            ++padCount;
            if (padCount > 2) return -1;
            continue;
        }

        // Data characters are illegal after padding has started
        if (padCount > 0) return -1;

        const int v = mesh_crypto_detail::b64Val(c);
        if (v < 0) return -1;

        acc = (acc << 6) | (uint32_t)v;
        bits += 6;
        ++dataChars;

        if (bits >= 8) {
            bits -= 8;
            if (!out || outLen >= maxOut) return -1;
            out[outLen++] = (uint8_t)((acc >> bits) & 0xFFu);
        }
    }

    // 1 dangling base64 sextet cannot encode a valid byte
    if ((dataChars % 4) == 1) return -1;
    // If explicit padding was provided, total non-whitespace length must be a multiple of 4
    if (padCount > 0 && ((dataChars + padCount) % 4) != 0) return -1;

    return (int)outLen;
}

// Expand a Base64-encoded Meshtastic PSK into `keyOut[32]`.
// Returns key length in bytes:
//   0  -> unencrypted (empty, "AA==", or invalid PSK)
//   16 -> AES-128-CTR (1-byte shorthand 1..255 expanded from MESH_DEFAULT_PSK, or 2..16B key)
//   32 -> AES-256-CTR (17..32B key)
static inline size_t meshExpandPsk(const char *b64Psk, uint8_t keyOut[32]) {
    if (keyOut) memset(keyOut, 0, 32);
    if (!b64Psk || !keyOut || b64Psk[0] == '\0') return 0;

    uint8_t raw[33];
    const int n = meshBase64Decode(b64Psk, raw, sizeof(raw));
    if (n <= 0 || n > 32) {
        mesh_crypto_detail::secureZero(raw, sizeof(raw));
        return 0;
    }

    size_t keyLen = 0;
    if (n == 1) {
        if (raw[0] == 0) {
            keyLen = 0;
        } else {
            memcpy(keyOut, MESH_DEFAULT_PSK, 16);
            keyOut[15] = raw[0]; // AQ== (1) keeps 0x01; k >= 2 sets last byte to k
            keyLen = 16;
        }
    } else if (n <= 16) {
        memcpy(keyOut, raw, (size_t)n);
        keyLen = 16;
    } else {
        memcpy(keyOut, raw, (size_t)n);
        keyLen = 32;
    }

    mesh_crypto_detail::secureZero(raw, sizeof(raw));
    return keyLen;
}

// Build standard Meshtastic 16-byte AES-CTR nonce:
//   bytes  0..3  = packetId (little-endian)
//   bytes  4..7  = 0
//   bytes  8..11 = fromNode (little-endian)
//   bytes 12..15 = 0
static inline void meshBuildNonce(uint32_t packetId, uint32_t fromNode, uint8_t nonce[16]) {
    if (!nonce) return;
    memset(nonce, 0, 16);
    mesh_crypto_detail::storeLe32(nonce + 0, packetId);
    mesh_crypto_detail::storeLe32(nonce + 8, fromNode);
}

// Encrypt or decrypt a Meshtastic payload using AES-128-CTR or AES-256-CTR.
// Supports in-place operation (in == out). When keyLen == 0, copies plaintext through.
// Returns true on success, false on invalid arguments or crypto error.
static inline bool meshCryptCtr(const uint8_t *key, size_t keyLen,
                                uint32_t packetId, uint32_t fromNode,
                                const uint8_t *in, uint8_t *out, size_t len) {
    if (len == 0) return true;
    if (!in || !out) return false;

    if (keyLen == 0) {
        if (in != out) memcpy(out, in, len);
        return true;
    }

    if (!key || (keyLen != 16 && keyLen != 32)) return false;

    uint8_t nonce[16];
    meshBuildNonce(packetId, fromNode, nonce);

#if defined(MESH_CRYPTO_USE_MBEDTLS)
    mbedtls_aes_context ctx;
    mbedtls_aes_init(&ctx);
    int rc = mbedtls_aes_setkey_enc(&ctx, key, (unsigned int)(keyLen * 8u));
    if (rc == 0) {
        size_t ncOff = 0;
        uint8_t streamBlock[16];
        memset(streamBlock, 0, sizeof(streamBlock));
        rc = mbedtls_aes_crypt_ctr(&ctx, len, &ncOff, nonce, streamBlock, in, out);
        mesh_crypto_detail::secureZero(streamBlock, sizeof(streamBlock));
    }
    mbedtls_aes_free(&ctx);
    mesh_crypto_detail::secureZero(nonce, sizeof(nonce));
    return rc == 0;
#else
    mesh_crypto_detail::aesCtrCryptHost(key, keyLen, nonce, in, out, len);
    mesh_crypto_detail::secureZero(nonce, sizeof(nonce));
    return true;
#endif
}
