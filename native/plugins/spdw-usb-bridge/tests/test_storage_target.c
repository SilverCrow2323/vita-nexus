#include "storage_target.h"
#include <assert.h>
#include <stdio.h>

static SpdwStorageResolution valid_resolution(void) {
    SpdwStorageResolution r = { "sdstor0:gcd-lp-ign-entire", 1, 1, 1, 1 };
    return r;
}

static void test_catalog(void) {
    assert(spdw_storage_target_count() == SPDW_STORAGE_TARGET_COUNT);
    assert(spdw_storage_target_get(SPDW_STORAGE_UX0) != NULL);
    assert(spdw_storage_target_get(SPDW_STORAGE_UMA0) != NULL);
    assert(spdw_storage_target_get(SPDW_STORAGE_IMC0) != NULL);
    assert(spdw_storage_target_get(SPDW_STORAGE_XMC0) != NULL);
    assert(spdw_storage_target_at(SPDW_STORAGE_TARGET_COUNT) == NULL);
}

static void test_valid_target(void) {
    SpdwStorageResolution r = valid_resolution();
    assert(spdw_storage_target_validate(SPDW_STORAGE_UX0, &r) == SPDW_STORAGE_OK);
}

static void test_missing_device(void) {
    SpdwStorageResolution r = valid_resolution();
    r.present = 0;
    assert(spdw_storage_target_validate(SPDW_STORAGE_UX0, &r) == SPDW_STORAGE_ERR_NOT_PRESENT);
}

static void test_unverified_mapping(void) {
    SpdwStorageResolution r = valid_resolution();
    r.backing_verified = 0;
    assert(spdw_storage_target_validate(SPDW_STORAGE_UX0, &r) == SPDW_STORAGE_ERR_UNVERIFIED_BACKING);
}

static void test_mounted_filesystem_blocked(void) {
    SpdwStorageResolution r = valid_resolution();
    r.mount_detached = 0;
    assert(spdw_storage_target_validate(SPDW_STORAGE_UX0, &r) == SPDW_STORAGE_ERR_MOUNT_BUSY);
}

static void test_unknown_filesystem_blocked(void) {
    SpdwStorageResolution r = valid_resolution();
    r.filesystem_supported = 0;
    assert(spdw_storage_target_validate(SPDW_STORAGE_UX0, &r) == SPDW_STORAGE_ERR_UNSUPPORTED_FILESYSTEM);
}

static void test_invalid_device_path(void) {
    SpdwStorageResolution r = valid_resolution();
    r.block_device = "";
    assert(spdw_storage_target_validate(SPDW_STORAGE_UX0, &r) == SPDW_STORAGE_ERR_INVALID_DEVICE);
}

static void test_unknown_target(void) {
    SpdwStorageResolution r = valid_resolution();
    assert(spdw_storage_target_validate((SpdwStorageTargetId)99, &r) == SPDW_STORAGE_ERR_UNKNOWN_TARGET);
}

int main(void) {
    test_catalog();
    test_valid_target();
    test_missing_device();
    test_unverified_mapping();
    test_mounted_filesystem_blocked();
    test_unknown_filesystem_blocked();
    test_invalid_device_path();
    test_unknown_target();
    puts("SPDW USB Bridge storage target tests: 8/8 passed");
    return 0;
}
