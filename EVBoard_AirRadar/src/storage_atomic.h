#pragma once

// ============================================================================
// storage_atomic.h — Unified FFat Recursive Mutex & Atomic File Writer
//
// Prevents cross-task FFat corruption and eliminates data loss on mid-write
// failures or power loss by writing to "<path>.tmp", verifying exact written
// byte count, flushing/closing, removing old "<path>" ONLY after ".tmp"
// succeeds, and renaming "<path>.tmp" -> "<path>".
//
// Compatible with ESP32-S3 Arduino core 3.x (FFat / LittleFS / FS) and host
// C++17 unit tests via duck-typed FS / File interfaces.
// ============================================================================

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "ham_extras.h"

#ifdef ARDUINO
#include <FS.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
#else
#include <mutex>
#endif

// ----------------------------------------------------------------------------
// 1. Unified Recursive Filesystem Mutex (fsLock / fsUnlock / FsLockGuard)
// ----------------------------------------------------------------------------
namespace storage_atomic_detail {

#ifdef ARDUINO
static inline SemaphoreHandle_t fsGetMutex() {
    static SemaphoreHandle_t mtx = xSemaphoreCreateRecursiveMutex();
    return mtx;
}
#else
static inline std::recursive_mutex &fsGetHostMutex() {
    static std::recursive_mutex mtx;
    return mtx;
}
#endif

static inline void putLe16(uint8_t *dst, uint16_t v) {
    dst[0] = (uint8_t)(v & 0xFFu);
    dst[1] = (uint8_t)((v >> 8) & 0xFFu);
}

static inline void putLe32(uint8_t *dst, uint32_t v) {
    dst[0] = (uint8_t)(v & 0xFFu);
    dst[1] = (uint8_t)((v >> 8) & 0xFFu);
    dst[2] = (uint8_t)((v >> 16) & 0xFFu);
    dst[3] = (uint8_t)((v >> 24) & 0xFFu);
}

static inline uint16_t getLe16(const uint8_t *src) {
    return (uint16_t)((uint16_t)src[0] | ((uint16_t)src[1] << 8));
}

static inline uint32_t getLe32(const uint8_t *src) {
    return (uint32_t)src[0] |
           ((uint32_t)src[1] << 8) |
           ((uint32_t)src[2] << 16) |
           ((uint32_t)src[3] << 24);
}

template <typename FileT>
static inline bool writeAllExact(FileT &f, const void *data, size_t len) {
    if (len == 0) return true;
    if (!data) return false;
    const uint8_t *p = (const uint8_t *)data;
    size_t remaining = len;
    while (remaining > 0) {
        const size_t chunk = (remaining > 4096) ? 4096 : remaining;
        const size_t w = f.write(p, chunk);
        if (w != chunk) return false;
        p += w;
        remaining -= w;
    }
    return true;
}

template <typename FileT>
static inline bool readAllExact(FileT &f, void *out, size_t len) {
    if (len == 0) return true;
    if (!out) return false;
    uint8_t *p = (uint8_t *)out;
    size_t remaining = len;
    while (remaining > 0) {
        const size_t chunk = (remaining > 4096) ? 4096 : remaining;
        const size_t r = f.read(p, chunk);
        if (r == 0) return false;
        p += r;
        remaining -= r;
    }
    return true;
}

} // namespace storage_atomic_detail

static inline bool fsLock(uint32_t timeoutMs = 10000) {
#ifdef ARDUINO
    SemaphoreHandle_t mtx = storage_atomic_detail::fsGetMutex();
    if (!mtx) return false;
    const TickType_t ticks = (timeoutMs == 0xFFFFFFFFu)
                                 ? portMAX_DELAY
                                 : pdMS_TO_TICKS(timeoutMs);
    return xSemaphoreTakeRecursive(mtx, ticks) == pdTRUE;
#else
    (void)timeoutMs;
    storage_atomic_detail::fsGetHostMutex().lock();
    return true;
#endif
}

static inline void fsUnlock() {
#ifdef ARDUINO
    SemaphoreHandle_t mtx = storage_atomic_detail::fsGetMutex();
    if (mtx) xSemaphoreGiveRecursive(mtx);
#else
    storage_atomic_detail::fsGetHostMutex().unlock();
#endif
}

struct FsLockGuard {
    bool locked;
    explicit FsLockGuard(uint32_t timeoutMs = 10000) : locked(fsLock(timeoutMs)) {}
    ~FsLockGuard() {
        if (locked) fsUnlock();
    }
    FsLockGuard(const FsLockGuard &) = delete;
    FsLockGuard &operator=(const FsLockGuard &) = delete;
};

// ----------------------------------------------------------------------------
// 2. Atomic File Writers (buffer & chunked callback variants)
//
// Sequence:
//   1. Lock FS mutex
//   2. Write entire new content to "<path>.tmp"
//   3. Verify exact byte count, flush(), close()
//   4. ONLY if step 2-3 succeeded: remove old "<path>" (if present)
//   5. Rename "<path>.tmp" -> "<path>"
//   6. On any error before step 4: remove "<path>.tmp", leave "<path>" intact!
// ----------------------------------------------------------------------------
// Power lost after the old file was removed but before the rename: only "<path>.tmp" exists, and it is
// complete (the old file is removed only after the .tmp was fully written and closed). Put it back.
template <typename FsT>
static inline bool fsAtomicRecover(FsT &fs, const char *path) {
    if (!path || path[0] == '\0') return false;
    char tmpPath[160];
    const size_t pathLen = strlen(path);
    if (pathLen + 5 >= sizeof(tmpPath)) return false;
    memcpy(tmpPath, path, pathLen);
    memcpy(tmpPath + pathLen, ".tmp", 5);
    FsLockGuard guard;
    if (!guard.locked) return false;
    if (fs.exists(path) || !fs.exists(tmpPath)) return false;
    return fs.rename(tmpPath, path);
}

template <typename FsT, typename WriteFn>
static inline bool fsAtomicWriteChunked(FsT &fs, const char *path, WriteFn &&writer) {
    if (!path || path[0] == '\0') return false;

    const size_t pathLen = strlen(path);
    char tmpPath[160];
    if (pathLen + 5 >= sizeof(tmpPath)) return false;
    memcpy(tmpPath, path, pathLen);
    memcpy(tmpPath + pathLen, ".tmp", 5);

    FsLockGuard guard;
    if (!guard.locked) return false;

    fsAtomicRecover(fs, path);          // a finished .tmp without its file is the last good copy: keep it
    if (fs.exists(tmpPath)) {
        fs.remove(tmpPath);
    }

    auto f = fs.open(tmpPath, "w");
    if (!f) {
        return false;
    }

    const bool writeOk = writer(f);
    if (writeOk) {
        f.flush();
    }
    f.close();

    if (!writeOk) {
        fs.remove(tmpPath);
        return false;
    }

    // Old file is only removed AFTER the complete .tmp file was flushed & closed
    if (fs.exists(path)) {
        if (!fs.remove(path)) {
            fs.remove(tmpPath);
            return false;
        }
    }

    if (!fs.rename(tmpPath, path)) {
        fs.remove(tmpPath);
        return false;
    }

    return true;
}

template <typename FsT>
static inline bool fsAtomicWrite(FsT &fs, const char *path, const void *data, size_t len) {
    if (len > 0 && !data) return false;
    return fsAtomicWriteChunked(fs, path, [data, len](auto &f) -> bool {
        return storage_atomic_detail::writeAllExact(f, data, len);
    });
}

// 3-argument overload forwarding chunked callback directly to fsAtomicWriteChunked
template <typename FsT, typename WriteFn>
static inline bool fsAtomicWrite(FsT &fs, const char *path, WriteFn &&writer) {
    return fsAtomicWriteChunked(fs, path, static_cast<WriteFn &&>(writer));
}

// ----------------------------------------------------------------------------
// 3. CRC32-Protected Atomic Storage Format
//
// On-disk 16-byte little-endian header followed by `payloadLen` raw bytes:
//   [0..3]   uint32_t magic      caller-defined format identifier
//   [4..5]   uint16_t version    schema version (>= 1 recommended)
//   [6..7]   uint16_t flags      reserved (0)
//   [8..11]  uint32_t payloadLen byte length of payload
//   [12..15] uint32_t crc32      IEEE 802.3 CRC32 over header[0..11] + payload
// ----------------------------------------------------------------------------
static constexpr size_t FS_CRC_HEADER_SIZE = 16;

enum FsReadStatus : uint8_t {
    FS_READ_OK        = 0, // Valid CRC-protected payload read
    FS_READ_LEGACY    = 1, // Legacy (non-CRC) file read via fallback
    FS_READ_NOT_FOUND = 2, // File does not exist or is empty
    FS_READ_CORRUPT   = 3, // Magic, version, length, or CRC32 check failed
    FS_READ_TOO_LARGE = 4  // Payload exceeds caller's buffer capacity
};

template <typename FsT>
static inline bool fsAtomicWriteWithCrc(FsT &fs, const char *path,
                                        uint32_t magic, uint16_t version,
                                        const void *payload, size_t payloadLen) {
    if (payloadLen > 0 && !payload) return false;

    uint8_t hdr[FS_CRC_HEADER_SIZE];
    storage_atomic_detail::putLe32(hdr + 0, magic);
    storage_atomic_detail::putLe16(hdr + 4, version);
    storage_atomic_detail::putLe16(hdr + 6, 0u);
    storage_atomic_detail::putLe32(hdr + 8, (uint32_t)payloadLen);

    uint32_t crc = hamCrc32Init();
    crc = hamCrc32Step(crc, hdr, 12);
    crc = hamCrc32Step(crc, payload, payloadLen);
    storage_atomic_detail::putLe32(hdr + 12, hamCrc32Final(crc));

    return fsAtomicWriteChunked(fs, path, [&hdr, payload, payloadLen](auto &f) -> bool {
        if (!storage_atomic_detail::writeAllExact(f, hdr, FS_CRC_HEADER_SIZE)) {
            return false;
        }
        return storage_atomic_detail::writeAllExact(f, payload, payloadLen);
    });
}

// Reads a CRC-protected file written by fsAtomicWriteWithCrc.
// - If `expectedVersion != 0`, requires exact version match.
// - If `allowLegacyFallback == true` and file lacks `expectedMagic` (or is
//   shorter than 16 bytes), reads the raw file contents and returns FS_READ_LEGACY.
// - Always validates magic, length, and IEEE 802.3 CRC32 for framed files.
template <typename FsT>
static inline FsReadStatus fsReadWithCrc(FsT &fs, const char *path,
                                         uint32_t expectedMagic, uint16_t expectedVersion,
                                         void *outBuf, size_t maxLen, size_t *outLen,
                                         bool allowLegacyFallback = false,
                                         uint16_t *outVersion = nullptr) {
    if (outLen) *outLen = 0;
    if (!path || path[0] == '\0') return FS_READ_NOT_FOUND;

    FsLockGuard guard;
    if (!guard.locked) return FS_READ_CORRUPT;

    fsAtomicRecover(fs, path);
    if (!fs.exists(path)) return FS_READ_NOT_FOUND;

    auto f = fs.open(path, "r");
    if (!f) return FS_READ_NOT_FOUND;

    const size_t fileSize = (size_t)f.size();
    if (fileSize == 0) {
        f.close();
        return FS_READ_NOT_FOUND;
    }

    uint8_t hdr[FS_CRC_HEADER_SIZE];
    const size_t prefixLen = (fileSize < FS_CRC_HEADER_SIZE) ? fileSize : FS_CRC_HEADER_SIZE;
    if (!storage_atomic_detail::readAllExact(f, hdr, prefixLen)) {
        f.close();
        return FS_READ_CORRUPT;
    }

    // Check whether file carries our CRC header magic
    if (fileSize >= FS_CRC_HEADER_SIZE &&
        storage_atomic_detail::getLe32(hdr + 0) == expectedMagic) {
        const uint16_t ver        = storage_atomic_detail::getLe16(hdr + 4);
        const uint32_t payloadLen = storage_atomic_detail::getLe32(hdr + 8);
        const uint32_t storedCrc  = storage_atomic_detail::getLe32(hdr + 12);

        if (outVersion) *outVersion = ver;
        if (expectedVersion != 0 && ver != expectedVersion) {
            f.close();
            return FS_READ_CORRUPT;
        }
        if ((size_t)payloadLen != fileSize - FS_CRC_HEADER_SIZE) {
            f.close();
            return FS_READ_CORRUPT;
        }
        if ((size_t)payloadLen > maxLen || (payloadLen > 0 && !outBuf)) {
            f.close();
            return FS_READ_TOO_LARGE;
        }

        if (!storage_atomic_detail::readAllExact(f, outBuf, (size_t)payloadLen)) {
            f.close();
            return FS_READ_CORRUPT;
        }
        f.close();

        uint32_t crc = hamCrc32Init();
        crc = hamCrc32Step(crc, hdr, 12);
        crc = hamCrc32Step(crc, outBuf, (size_t)payloadLen);
        if (hamCrc32Final(crc) != storedCrc) {
            return FS_READ_CORRUPT;
        }

        if (outLen) *outLen = (size_t)payloadLen;
        return FS_READ_OK;
    }

    // Legacy non-CRC fallback path
    if (!allowLegacyFallback) {
        f.close();
        return FS_READ_CORRUPT;
    }
    if (fileSize > maxLen || !outBuf) {
        f.close();
        return FS_READ_TOO_LARGE;
    }

    uint8_t *dst = (uint8_t *)outBuf;
    memcpy(dst, hdr, prefixLen);
    if (fileSize > prefixLen) {
        if (!storage_atomic_detail::readAllExact(f, dst + prefixLen, fileSize - prefixLen)) {
            f.close();
            return FS_READ_CORRUPT;
        }
    }
    f.close();

    if (outLen) *outLen = fileSize;
    return FS_READ_LEGACY;
}
