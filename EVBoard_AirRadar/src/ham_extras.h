#pragma once

// ============================================================================
// ham_extras.h — Pure Amateur Radio & Navigation Helpers (Header-Only)
//
// Zero ESP32/Arduino dependencies; compiles cleanly under ESP32-S3 Arduino
// core 3.x, PlatformIO, and host g++ -std=c++17.
// ============================================================================

#include <ctype.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

// ----------------------------------------------------------------------------
// 1. Strict 2-hex NMEA-0183 checksum validator
//    Requires leading '$', non-empty payload, '*HH' where both H are valid
//    hex digits [0-9A-Fa-f], followed immediately by '\0', '\r', or '\n',
//    matching the XOR of all bytes strictly between '$' and '*'.
// ----------------------------------------------------------------------------
static inline bool nmeaChecksumValid(const char *line) {
    if (!line || line[0] != '$') return false;

    auto hexNib = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        return -1;
    };

    uint8_t calc = 0;
    const char *p = line + 1;
    while (*p != '\0' && *p != '*') {
        if (*p == '\r' || *p == '\n' || *p == '$') return false;
        calc ^= (uint8_t)(*p);
        ++p;
    }

    // Must have found '*' with at least one payload character before it
    if (*p != '*' || p == line + 1) return false;

    const int hi = hexNib(p[1]);
    const int lo = hexNib(p[2]);
    if (hi < 0 || lo < 0) return false;

    const char term = p[3];
    if (term != '\0' && term != '\r' && term != '\n') return false;

    const uint8_t expected = (uint8_t)((hi << 4) | lo);
    return calc == expected;
}

// ----------------------------------------------------------------------------
// 2. RGB565 -> RGB888 bit-replicated converter
//    Maps 0x0000 -> (0, 0, 0) and 0xFFFF -> (255, 255, 255) accurately.
// ----------------------------------------------------------------------------
static inline void rgb565ToRgb888(uint16_t px, uint8_t &r, uint8_t &g, uint8_t &b) {
    const uint8_t r5 = (uint8_t)((px >> 11) & 0x1Fu);
    const uint8_t g6 = (uint8_t)((px >> 5) & 0x3Fu);
    const uint8_t b5 = (uint8_t)(px & 0x1Fu);
    r = (uint8_t)((r5 << 3) | (r5 >> 2));
    g = (uint8_t)((g6 << 2) | (g6 >> 4));
    b = (uint8_t)((b5 << 3) | (b5 >> 2));
}

// ----------------------------------------------------------------------------
// 3. Improved ITU Prefix Core Extractor
//    - Strips APRS SSID ("-7", "-15")
//    - Strips trailing amateur operating suffixes (/P, /M, /MM, /AM, /QRP,
//      /LH, /POTA, /SOTA, /YL, /AG, /B, /R, /T, /AE, /KT, /WWFF, /0../9)
//    - Selects the operating country prefix in compound calls:
//        DL/TA1ABC -> DL, VP2E/W1A -> VP2E, TA1ABC/POTA -> TA1ABC,
//        W1AW/KH6 -> KH6, HB9/TA1ABC/P -> HB9
// ----------------------------------------------------------------------------
namespace ham_extras_detail {

static inline bool isTrailingAmateurSuffix(const char *tok) {
    if (!tok || tok[0] == '\0') return false;
    // Single-digit call-area indicator /0../9
    if (tok[0] >= '0' && tok[0] <= '9' && tok[1] == '\0') return true;

    static const char *const SUFFIXES[] = {
        "P", "M", "MM", "AM", "QRP", "LH", "POTA", "SOTA",
        "YL", "AG", "B", "R", "T", "AE", "KT", "WWFF"
    };
    for (size_t i = 0; i < sizeof(SUFFIXES) / sizeof(SUFFIXES[0]); ++i) {
        if (strcmp(tok, SUFFIXES[i]) == 0) return true;
    }
    return false;
}

// Returns true if token is unambiguously a short country prefix (no digits at
// all, like "DL", "F", "OH", or ends with a digit, like "KH6", "EA8", "3DA0").
static inline bool isPurePrefixToken(const char *tok) {
    const size_t len = strlen(tok);
    if (len == 0 || len > 4) return false;

    bool hasDigit = false;
    for (size_t i = 0; i < len; ++i) {
        if (tok[i] >= '0' && tok[i] <= '9') hasDigit = true;
    }
    if (!hasDigit) return true;
    return (tok[len - 1] >= '0' && tok[len - 1] <= '9');
}

} // namespace ham_extras_detail

static inline void hamPrefixCore(const char *raw, char *out, size_t outSz) {
    if (!out || outSz == 0) return;
    out[0] = '\0';
    if (!raw) return;

    // Trim leading/trailing whitespace and uppercase into scratch buffer
    while (*raw == ' ' || *raw == '\t' || *raw == '\r' || *raw == '\n') ++raw;
    char buf[64];
    size_t n = 0;
    while (*raw != '\0' && n + 1 < sizeof(buf)) {
        const unsigned char ch = (unsigned char)*raw++;
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') break;
        buf[n++] = (char)toupper(ch);
    }
    buf[n] = '\0';
    if (n == 0) return;

    // Split on '/' into up to 4 non-empty segments, stripping any '-SSID' per segment
    char *parts[4];
    int partCount = 0;
    char *p = buf;
    while (*p != '\0' && partCount < 4) {
        while (*p == '/') ++p;
        if (*p == '\0') break;
        char *seg = p;
        while (*p != '\0' && *p != '/') ++p;
        if (*p == '/') *p++ = '\0';

        // Strip APRS SSID ('-...') from segment
        char *dash = strchr(seg, '-');
        if (dash) *dash = '\0';

        if (seg[0] != '\0') parts[partCount++] = seg;
    }

    if (partCount == 0) return;

    // Strip known trailing amateur modifiers from the right (keep at least 1 segment)
    while (partCount > 1 && ham_extras_detail::isTrailingAmateurSuffix(parts[partCount - 1])) {
        --partCount;
    }

    const char *chosen = parts[0];
    if (partCount >= 2) {
        if (ham_extras_detail::isPurePrefixToken(parts[0])) {
            chosen = parts[0]; // e.g. DL/TA1ABC, EA8/G3XYZ, 3DA0/W1A
        } else if (ham_extras_detail::isPurePrefixToken(parts[1])) {
            chosen = parts[1]; // e.g. TA1ABC/DL, W1AW/KH6
        } else {
            // Standard CEPT/ITU compound order is <operating_prefix>/<home_call>
            // e.g. VP2E/W1A -> VP2E
            chosen = parts[0];
        }
    }

    const size_t copyLen = strlen(chosen);
    const size_t clamped = (copyLen < outSz - 1) ? copyLen : (outSz - 1);
    memcpy(out, chosen, clamped);
    out[clamped] = '\0';
}

// ----------------------------------------------------------------------------
// 4. HF Band Condition Matrix (80m, 40m, 30m, 20m, 17m, 15m, 12m, 10m)
//    Ratings: 0 = POOR, 1 = FAIR, 2 = GOOD
// ----------------------------------------------------------------------------
static constexpr uint8_t HAM_BAND_POOR = 0;
static constexpr uint8_t HAM_BAND_FAIR = 1;
static constexpr uint8_t HAM_BAND_GOOD = 2;

struct HfBandCond {
    const char *band;
    uint8_t dayRating;
    uint8_t nightRating;
};

static inline void hamComputeHfBands(float sfi, float kp, float bz, HfBandCond out[8]) {
    if (!out) return;

    // Sanitize inputs
    if (!(sfi >= 0.0f)) sfi = 70.0f;
    if (!(kp >= 0.0f))  kp  = 2.0f;
    if (!(bz == bz))    bz  = 0.0f; // NaN guard

    // Southward IMF Bz (< -3 nT) intensifies geomagnetic coupling into the ionosphere
    const float bzPenalty = (bz < -3.0f) ? ((-bz - 3.0f) * 0.25f) : 0.0f;
    const float effKp = kp + bzPenalty;

    auto rateBand = [](float sfiVal, float kpVal,
                       float sfiFair, float sfiGood,
                       float kpMaxFair, float kpMaxGood) -> uint8_t {
        if (kpVal >= kpMaxFair || sfiVal < sfiFair) return HAM_BAND_POOR;
        if (kpVal < kpMaxGood && sfiVal >= sfiGood) return HAM_BAND_GOOD;
        return HAM_BAND_FAIR;
    };

    // 80m (3.5 MHz): D-layer absorption keeps daytime DX poor; night excels when quiet
    out[0] = {
        "80m",
        HAM_BAND_POOR,
        rateBand(sfi, effKp, 0.0f, 0.0f, 5.5f, 3.8f)
    };

    // 40m (7 MHz): Fair regional daytime; reliable good night band when quiet
    out[1] = {
        "40m",
        (effKp < 4.5f) ? HAM_BAND_FAIR : HAM_BAND_POOR,
        rateBand(sfi, effKp, 0.0f, 0.0f, 6.0f, 4.2f)
    };

    // 30m (10 MHz): Transition band, open both day and night in moderate conditions
    out[2] = {
        "30m",
        rateBand(sfi, effKp, 60.0f, 85.0f, 5.2f, 3.5f),
        rateBand(sfi, effKp, 65.0f, 95.0f, 5.2f, 3.5f)
    };

    // 20m (14 MHz): Primary daytime DX workhorse; stays open at night under high SFI
    out[3] = {
        "20m",
        rateBand(sfi, effKp, 65.0f, 90.0f, 5.5f, 3.8f),
        rateBand(sfi, effKp, 95.0f, 140.0f, 4.5f, 3.2f)
    };

    // 17m (18 MHz)
    out[4] = {
        "17m",
        rateBand(sfi, effKp, 85.0f, 110.0f, 5.0f, 3.5f),
        rateBand(sfi, effKp, 125.0f, 175.0f, 4.0f, 3.0f)
    };

    // 15m (21 MHz)
    out[5] = {
        "15m",
        rateBand(sfi, effKp, 95.0f, 125.0f, 4.5f, 3.5f),
        rateBand(sfi, effKp, 165.0f, 210.0f, 3.5f, 2.5f)
    };

    // 12m (24 MHz)
    out[6] = {
        "12m",
        rateBand(sfi, effKp, 115.0f, 145.0f, 4.5f, 3.5f),
        rateBand(sfi, effKp, 195.0f, 240.0f, 3.0f, 2.2f)
    };

    // 10m (28 MHz)
    out[7] = {
        "10m",
        rateBand(sfi, effKp, 125.0f, 160.0f, 4.5f, 3.5f),
        (sfi >= 220.0f && effKp < 2.5f) ? HAM_BAND_FAIR : HAM_BAND_POOR
    };
}

// ----------------------------------------------------------------------------
// 5. Free-Space Path Loss (FSPL) & Link Budget
// ----------------------------------------------------------------------------
static inline float hamFsplDb(float km, float freqMhz) {
    if (km <= 0.001f) km = 0.001f;
    if (freqMhz <= 0.001f) freqMhz = 0.001f;
    return 32.44f + 20.0f * log10f(km) + 20.0f * log10f(freqMhz);
}

static inline float hamEstRxDbm(float txWatts, float txGainDbi, float rxGainDbi,
                                float fsplDb, float extraLossDb = 0.0f) {
    if (txWatts <= 1e-9f) txWatts = 1e-9f;
    const float txDbm = 30.0f + 10.0f * log10f(txWatts);
    return txDbm + txGainDbi + rxGainDbi - fsplDb - extraLossDb;
}

// ----------------------------------------------------------------------------
// 6. Satellite Eclipse / Sunlit Earth Shadow Calculator (ECI Cylindrical Model)
// ----------------------------------------------------------------------------
static inline void satSunEciUnit(time_t unixTime, double &sx, double &sy, double &sz) {
    constexpr double DEG2RAD = 0.017453292519943295769;
    // Julian Date from Unix epoch (1970-01-01 00:00:00 UTC = JD 2440587.5)
    const double jd = (double)unixTime / 86400.0 + 2440587.5;
    const double n  = jd - 2451545.0; // Days since J2000.0

    // Low-precision solar coordinates (USNO / Astronomical Almanac, ~0.01 deg accuracy)
    double L = fmod(280.460 + 0.9856474 * n, 360.0);
    if (L < 0.0) L += 360.0;
    double g = fmod(357.528 + 0.9856003 * n, 360.0);
    if (g < 0.0) g += 360.0;

    const double gRad   = g * DEG2RAD;
    const double lam    = L + 1.915 * sin(gRad) + 0.020 * sin(2.0 * gRad);
    const double lamRad = lam * DEG2RAD;
    const double epsRad = (23.439 - 0.0000004 * n) * DEG2RAD;

    sx = cos(lamRad);
    sy = cos(epsRad) * sin(lamRad);
    sz = sin(epsRad) * sin(lamRad);
}

static inline bool satIsSunlit(double rxKm, double ryKm, double rzKm, time_t unixTime) {
    constexpr double R_EARTH_KM = 6378.137;
    double sx = 0.0, sy = 0.0, sz = 0.0;
    satSunEciUnit(unixTime, sx, sy, sz);

    const double dot = rxKm * sx + ryKm * sy + rzKm * sz;
    if (dot >= 0.0) return true; // Sunward hemisphere

    const double r2 = rxKm * rxKm + ryKm * ryKm + rzKm * rzKm;
    double perp2 = r2 - dot * dot;
    if (perp2 < 0.0) perp2 = 0.0;
    return perp2 >= (R_EARTH_KM * R_EARTH_KM);
}

// ----------------------------------------------------------------------------
// 7. Koch Morse Character Order (40 chars) & Farnsworth Spacing Timing Helper
// ----------------------------------------------------------------------------
static constexpr size_t HAM_KOCH_COUNT = 40;
static constexpr char   HAM_KOCH_ORDER[41] =
    "KMRSUAPTLOWI.NJEF0Y,VG5/Q9ZH38B?427C1D6X";

// Computes Morse gap duration in milliseconds using ARRL Farnsworth timing.
//   charWpm : character (dit/dah) speed in WPM (clamped >= 1)
//   effWpm  : effective overall speed in WPM (if <= 0 or >= charWpm, standard timing)
//   units   : standard gap length in dit units (1 = intra-char, 3 = inter-char, 7 = inter-word)
static inline int hamMorseGapMs(int charWpm, int effWpm, int units) {
    if (units <= 0) return 0;
    if (charWpm < 1) charWpm = 1;

    const double ditMs = 1200.0 / (double)charWpm;
    // Intra-character gaps (1 unit) and non-Farnsworth speeds use pure character speed
    if (units == 1 || effWpm <= 0 || effWpm >= charWpm) {
        return (int)lround((double)units * ditMs);
    }

    // ARRL Farnsworth formula:
    //   PARIS = 31 character/intra-char units + 19 inter-char/inter-word units.
    //   ta = (60 / effWpm) - (37.2 / charWpm) seconds spread across 19 spacing units.
    const double taMs = (60000.0 / (double)effWpm) - (37200.0 / (double)charWpm);
    const double unitGapMs = taMs / 19.0;
    return (int)lround((double)units * unitGapMs);
}

// ----------------------------------------------------------------------------
// 8. IEEE 802.3 CRC32 (polynomial 0xEDB88320, nibble-table for low footprint)
// ----------------------------------------------------------------------------
static inline uint32_t hamCrc32Init() {
    return 0xFFFFFFFFu;
}

static inline uint32_t hamCrc32Step(uint32_t crc, const void *data, size_t len) {
    if (!data || len == 0) return crc;
    static constexpr uint32_t TBL[16] = {
        0x00000000u, 0x1db71064u, 0x3b6e20c8u, 0x26d930acu,
        0x76dc4190u, 0x6b6b51f4u, 0x4db26158u, 0x5005713cu,
        0xedb88320u, 0xf00f9344u, 0xd6d6a3e8u, 0xcb61b38cu,
        0x9b64c2b0u, 0x86d3d2d4u, 0xa00ae278u, 0xbdbdf21cu
    };
    const uint8_t *p = (const uint8_t *)data;
    for (size_t i = 0; i < len; ++i) {
        crc ^= (uint32_t)p[i];
        crc = (crc >> 4) ^ TBL[crc & 0x0Fu];
        crc = (crc >> 4) ^ TBL[crc & 0x0Fu];
    }
    return crc;
}

static inline uint32_t hamCrc32Final(uint32_t crc) {
    return crc ^ 0xFFFFFFFFu;
}

static inline uint32_t hamCrc32(const void *data, size_t len) {
    return hamCrc32Final(hamCrc32Step(hamCrc32Init(), data, len));
}
