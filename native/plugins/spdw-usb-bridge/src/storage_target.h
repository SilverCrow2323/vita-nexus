#ifndef SPDW_USB_BRIDGE_STORAGE_TARGET_H
#define SPDW_USB_BRIDGE_STORAGE_TARGET_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    SPDW_STORAGE_UX0 = 0,
    SPDW_STORAGE_UMA0,
    SPDW_STORAGE_IMC0,
    SPDW_STORAGE_XMC0,
    SPDW_STORAGE_TARGET_COUNT
} SpdwStorageTargetId;

typedef struct {
    SpdwStorageTargetId id;
    const char *label;
    const char *mount_point;
    int requires_mount_resolution;
} SpdwStorageTargetInfo;

typedef struct {
    const char *block_device;
    int present;
    int backing_verified;
    int mount_detached;
    int filesystem_supported;
} SpdwStorageResolution;

typedef enum {
    SPDW_STORAGE_OK = 0,
    SPDW_STORAGE_ERR_UNKNOWN_TARGET,
    SPDW_STORAGE_ERR_NOT_PRESENT,
    SPDW_STORAGE_ERR_UNVERIFIED_BACKING,
    SPDW_STORAGE_ERR_MOUNT_BUSY,
    SPDW_STORAGE_ERR_UNSUPPORTED_FILESYSTEM,
    SPDW_STORAGE_ERR_INVALID_DEVICE
} SpdwStorageCheck;

size_t spdw_storage_target_count(void);
const SpdwStorageTargetInfo *spdw_storage_target_at(size_t index);
const SpdwStorageTargetInfo *spdw_storage_target_get(SpdwStorageTargetId id);
SpdwStorageCheck spdw_storage_target_validate(SpdwStorageTargetId id,
                                               const SpdwStorageResolution *resolution);
const char *spdw_storage_check_name(SpdwStorageCheck check);

#ifdef __cplusplus
}
#endif
#endif
