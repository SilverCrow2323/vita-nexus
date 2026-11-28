# SPDW USB Bridge — Technical Design

## Architecture

1. Policy/state machine (portable C) decides whether to start, stop, wait or report an error.
2. Vita USB adapter polls sceUdcdGetDeviceState, loads the USB device kernel module, configures sceUsbstorVStor and restores MTP on shutdown.
3. Storage adapter verifies that YAMT-backed ux0: is the SD2Vita device before exporting its raw block device.
4. QuickMenuReborn adapter exposes AUTO armed, USB status, Connect, Stop and Safe Disconnect.

The state machine has no Vita SDK dependencies. Hardware operations are injected by the adapter.

## State model

- DISARMED: automatic mode disabled and no USB session.
- ARMED: automatic mode enabled; waiting for a cable.
- STARTING: validated start operation is in progress.
- ACTIVE: USB Mass Storage is running.
- STOPPING: USB stop and MTP/storage restoration are in progress.
- ERROR: operation failed; explicit recovery/retry is required.

The controller produces at most one action per event. Hardware completion is reported as a later event; no blocking USB operation runs inside a Quick Menu callback.

## Automatic + manual mode

Default configuration: auto_connect=true, manual_controls=true, storage_target=sd2vita_ux0.

- Cable connected while ARMED -> START.
- Cable removed while ACTIVE -> STOP.
- Unknown cable state -> never start automatically.
- USB already active -> never start a second session.
- Manual CONNECT without cable -> remain ARMED and show "Connect USB cable".
- Manual STOP while ACTIVE -> STOP.
- STOP failure -> ERROR; never show "Disconnected".

## SD2Vita / YAMT boundary

The expected block-device identifier is sdstor0:gcd-lp-ign-entire, as used by the SD2Vita path in VitaConnectEverywhere. This identifier alone does not prove that it currently backs ux0:.

Before exposing the device, the Vita adapter must confirm that active ux0: is backed by SD2Vita. If the mount cannot be inspected reliably on the running firmware/YAMT combination, startup is refused. The plugin must not edit ur0:tai/config.txt, unload/replace YAMT, permanently redirect ux0:, or fall back to Sony/internal storage.

## USB lifecycle

### Start transaction

1. Confirm Vita model, firmware support and cable presence.
2. Confirm ux0: is SD2Vita and resolve the exact block device.
3. Close conflicting storage users and stop MTP using supported APIs.
4. Load the USB device kernel module and install only required patches.
5. Set the USB storage descriptor and block-device path.
6. Start USB Mass Storage.
7. Report STARTED only after all steps succeed.

### Stop transaction

1. Stop USB Mass Storage and wait for completion.
2. Restore MTP.
3. Unload the USB device kernel module.
4. Restore the original mount state and verify ux0: is accessible.
5. Report STOPPED only after successful restoration.

If any step fails, retain ERROR and log the failing stage. Never force-unmount a busy filesystem.

## Quick Menu widgets

- Status: AUTO ARMED, WAITING FOR CABLE, USB ACTIVE, STOPPING or ERROR.
- AUTO checkbox: enables/disables cable-triggered startup.
- CONNECT: manual start request.
- STOP: orderly shutdown.
- SAFE DISCONNECT: available only while ACTIVE; performs the same verified stop transaction.

Callbacks enqueue commands; they do not execute storage operations synchronously.

## Compatibility and release gates

Initial target: PS Vita 1000, firmware 3.65 Ensō, YAMT, SD2Vita. Other firmware versions and PSTV are out of scope until tested.

Release gates:
- Host state-machine tests pass.
- VitaSDK compile and link succeed.
- Quick Menu callbacks do not block or race.
- Start/stop rollback verified on device.
- PC detects a disk and reads/writes test files.
- Repeated plug/unplug cycles do not lose ux0:.
- Safe disconnect tested after PC eject and forced cable removal.
- A backup exists before the first read/write test.

The portable tests cover policy only. They do not emulate Vita hardware or certify USB Mass Storage.
