#include "storage_target.h"
#include <stddef.h>

/*
 * These are logical mount points, not hard-coded raw device paths.
 * YAMT/StorageMgr can change which physical block device backs each mount.
 * The Vita adapter must resolve that mapping at runtime for every session.
 */
static const SpdwStorageTargetInfo targets[] = {
    { SPDW_STORAGE_UX0,  "ux0: (Primary storage)", "ux0:", 1 },
    { SPDW_STORAGE_UMA0, "uma0: (Secondary storage)", "uma0:", 1 },
    { SPDW_STORAGE_IMC0, "imc0: (Internal memory card)", "imc0:", 1 },
    { SPDW_STORAGE_XMC0, "xmc0: (Sony memory card)", "xmc0:", 1 }
};

size_t spdw_storage_target_count(void) {
    return sizeof(targets) / sizeof(targets[0]);
}

const SpdwStorageTargetInfo *spdw_storage_target_at(size_t index) {
    return index < spdw_storage_target_count() ? &targets[index] : NULL;
}

const SpdwStorageTargetInfo *spdw_storage_target_get(SpdwStorageTargetId id) {
    size_t i;
    for (i = 0; i < spdw_storage_target_count(); ++i) {
        if (targets[i].id == id) return &targets[i];
    }
    return NULL;
}

SpdwStorageCheck spdw_storage_target_validate(SpdwStorageTargetId id,
                                               const SpdwStorageResolution *r) {
    if (!spdw_storage_target_get(id)) return SPDW_STORAGE_ERR_UNKNOWN_TARGET;
    if (!r || !r->present) return SPDW_STORAGE_ERR_NOT_PRESENT;
    if (!r->block_device || r->block_device[0] == '\0') return SPDW_STORAGE_ERR_INVALID_DEVICE;
    if (!r->backing_verified) return SPDW_STORAGE_ERR_UNVERIFIED_BACKING;
    /* A mounted filesystem must be cleanly detached before raw block export. */
    if (!r->mount_detached) return SPDW_STORAGE_ERR_MOUNT_BUSY;
    if (!r->filesystem_supported) return SPDW_STORAGE_ERR_UNSUPPORTED_FILESYSTEM;
    return SPDW_STORAGE_OK;
}

const char *spdw_storage_check_name(SpdwStorageCheck check) {
    switch (check) {
    case SPDW_STORAGE_OK: return "OK";
    case SPDW_STORAGE_ERR_UNKNOWN_TARGET: return "UNKNOWN_TARGET";
    case SPDW_STORAGE_ERR_NOT_PRESENT: return "NOT_PRESENT";
    case SPDW_STORAGE_ERR_UNVERIFIED_BACKING: return "UNVERIFIED_BACKING";
    case SPDW_STORAGE_ERR_MOUNT_BUSY: return "MOUNT_BUSY";
    case SPDW_STORAGE_ERR_UNSUPPORTED_FILESYSTEM: return "UNSUPPORTED_FILESYSTEM";
    case SPDW_STORAGE_ERR_INVALID_DEVICE: return "INVALID_DEVICE";
    default: return "UNKNOWN";
    }
}
