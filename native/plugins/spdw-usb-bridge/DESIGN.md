# SPDW USB Bridge — Technical Design

## Product behaviour

SPDW USB Bridge exposes one selected PS Vita storage volume to a PC as a USB Mass Storage disk. It is not Content Manager, MTP browsing, FTP, or a file-transfer wrapper.

The service remains armed in the background. When a data cable is connected, it starts the selected storage export automatically. The Quick Menu also provides manual Connect and Stop controls.

## Architecture

1. **Portable policy core:** session state machine, target catalogue and fail-closed validation. No Vita SDK dependencies.
2. **Vita user adapter:** cable polling, logical mount discovery, filesystem quiescing, MTP coordination and USB Mass Storage lifecycle.
3. **USB kernel helper:** VitaShell-compatible USB device module and only the kernel patches required by the supported filesystem/firmware combination.
4. **QuickMenuReborn UI:** a user plugin that presents target selection, AUTO, status, Connect and Stop. QuickMenuReborn does not host kernel plugins; blocking storage work must not run inside widget callbacks.

The user plugin communicates with the adapter worker through a serialized command queue. If a separate kernel helper is required, the user plugin uses an explicit supported user/kernel interface; the UI itself remains userland.

## Storage target model

The UI selects a logical volume, not a hard-coded block-device string:

- `ux0:` — primary storage; on the initial device profile this should resolve to SD2Vita under YAMT.
- `uma0:` — secondary storage, if mounted.
- `imc0:` — internal memory card, if available.
- `xmc0:` — Sony memory card, if available.

The backing block device is resolved at runtime for every session. Never assume that `ux0:` is SD2Vita solely because the console normally uses YAMT; mount settings can be changed. `ur0:` is excluded from the initial target list.

The USB Mass Storage driver exports a block device, not a Vita pathname. Therefore a logical target must be translated into its physical backing device, then safely detached from Vita filesystem access before export. A target is rejected if its backing device is unknown, it is absent, its filesystem is unsupported, or it cannot be cleanly detached.

## State model

- DISARMED: automatic mode disabled and no USB session.
- ARMED: automatic mode enabled; waiting for a cable.
- STARTING: validated start operation is in progress.
- ACTIVE: USB Mass Storage is running.
- STOPPING: USB stop and mount/MTP restoration are in progress.
- ERROR: operation failed; explicit recovery/retry is required.

The controller produces at most one action per event. Hardware operations report completion as later events; no blocking USB operation runs inside a Quick Menu callback.

## Automatic + manual mode

Default configuration: `auto_connect=true`, `manual_controls=true`, `storage_target=ux0`.

- Cable connected while ARMED -> START after target validation and safe detach.
- Cable removed while ACTIVE -> STOP and restore the mount.
- Unknown cable state -> never start automatically.
- USB already active -> never start a second session.
- Manual CONNECT without cable -> remain armed and show “Connect USB cable”.
- Manual STOP while ACTIVE -> STOP.
- STOP or mount-restore failure -> ERROR; never show “Disconnected”.

## USB lifecycle

### Start transaction

1. Confirm Vita model, firmware support and cable presence.
2. Resolve selected logical mount to its current physical block device.
3. Verify that the resolved device is the selected mount's backing device.
4. Stop conflicting MTP/USB services and close storage users.
5. Flush and detach/quiesce the selected filesystem using a verified method.
6. Load the USB device kernel helper and install only required patches.
7. Configure the USB storage descriptor and resolved block-device path.
8. Start USB Mass Storage and report ACTIVE only after success.

### Stop transaction

1. Stop USB Mass Storage and wait for completion.
2. Restore MTP.
3. Unload the USB device helper and release its hooks.
4. Reattach/remount the selected volume and verify it is readable.
5. Report STOPPED only after successful restoration.

If any step fails, retain ERROR and log the failing stage. Never force-unmount a busy filesystem or start a second export to “recover”.

## Quick Menu widgets

- Target selector: ux0 / uma0 / imc0 / xmc0; unavailable targets are disabled or omitted.
- Status: AUTO ARMED, WAITING FOR CABLE, USB ACTIVE, STOPPING or ERROR.
- AUTO checkbox: enables/disables cable-triggered startup.
- CONNECT: manual start request.
- STOP: orderly shutdown.

Callbacks enqueue commands; they do not execute storage operations synchronously.

## Compatibility and release gates

Initial target: PS Vita 1000, firmware 3.65 Ensō, YAMT, SD2Vita. Other firmware versions and PSTV are out of scope until tested.

Release gates:
- Host state-machine and target-validation tests pass.
- VitaSDK compile and link succeed.
- Quick Menu callbacks do not block or race.
- Every listed mount resolves correctly under the target YAMT configuration.
- Start/stop rollback verified on device.
- PC detects a disk and reads/writes test files.
- Repeated plug/unplug cycles do not lose data or mount state.
- Safe disconnect tested after PC eject and forced cable removal.
- A full backup exists before the first read/write test.

Portable tests cover policy only. They do not emulate Vita hardware or certify USB Mass Storage.
