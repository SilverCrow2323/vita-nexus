# Vita Adapter Contract

The Vita adapter implements the platform-specific work behind the portable controller. It is separate from the QuickMenuReborn widget callbacks.

## Required operations

- Read cable state using the supported UDCD device-state API.
- Validate console model and supported firmware.
- Enumerate available logical storage targets: ux0, uma0, imc0 and xmc0.
- Resolve each selected mount to its current physical block-device mapping at runtime.
- Verify that the resolved block device is genuinely backing the selected mount.
- Flush and detach/quiesce the selected filesystem before raw block export.
- Start USB Mass Storage using the established VitaShell-compatible lifecycle.
- Stop USB Mass Storage, restore MTP and reattach/remount the volume.
- Verify that the restored mount is readable before reporting success.
- Persist settings atomically under an app-owned data directory.
- Send status updates to the UI without blocking the Quick Menu callback thread.

## Fail-closed validation

Before USB startup, pass the selected target and its resolution through `storage_target.h`. The resolver must provide:

- physical block-device path;
- device presence;
- positive backing-mount verification;
- confirmation that the Vita filesystem has been detached/quiesced;
- confirmation that the filesystem is supported by the USB storage path.

If any check fails, startup is refused. Never substitute a different disk or silently fall back to another mount.

## Invariants

1. No START action unless cable state is PRESENT.
2. No START action unless the selected mount's backing device has been positively verified.
3. No raw export while the Vita filesystem is mounted and writable.
4. No second USB driver instance.
5. No YAMT configuration edits or permanent mount redirection.
6. Every successful START must eventually have one successful STOP and mount restoration.
7. If STOP or restoration fails, retain ERROR and block another START until recovery.
8. Settings writes use temporary-file plus rename.
9. Cable polling must debounce transitions and tolerate UNKNOWN.

## Threading and QuickMenuReborn

QuickMenuReborn hosts user plugins, not kernel plugins. The SPDW Quick Menu component must therefore be userland. Its callbacks only enqueue commands. A dedicated worker performs the slow Vita system calls and reports START_SUCCEEDED, START_FAILED, STOP_SUCCEEDED or STOP_FAILED. All state transitions are serialized.

A kernel helper may be loaded for the USB device driver or narrowly scoped kernel functionality, but it is not itself a QuickMenuReborn widget plugin.

## Known VitaShell-compatible USB lifecycle

The upstream VitaShell implementation provides a concrete reference sequence: load the USB device module, stop MTP, set the virtual storage device descriptor, set the image/device path, start VStor; on stop, stop VStor, restart MTP, unload the helper and restore mount state.

VitaShell's helper also applies a VStor driver patch for exFAT support and removes an image-path length limitation. Those patches must be reviewed and attributed before any adaptation. Do not copy offsets or assume they are valid on firmware outside the supported 3.65 profile.

## Open integration checks

- Implement and validate the read-only, firmware-gated 3.65 mount resolver documented in [PSVITA-3.65-MOUNT-MAPPING.md](PSVITA-3.65-MOUNT-MAPPING.md). The SceIofilemgr offset and private mount-record layout must be checked before use; they are not public stable APIs.
- Confirm the safe detach/reattach API and failure rollback for each mount target.
- Confirm the correct USB device helper path and taiHEN lifecycle for the chosen install layout.
- Confirm whether cable removal is reliably surfaced by sceUdcdGetDeviceState while VStor is active.
- Confirm MTP restoration behaviour after each possible partial-start failure.
- Confirm the PC-side filesystem/partition layout for each exported device.

These checks are mandatory before writing or shipping the low-level storage adapter.
