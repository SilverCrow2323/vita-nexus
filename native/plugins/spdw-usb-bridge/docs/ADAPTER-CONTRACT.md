# Vita Adapter Contract

The platform adapter is responsible for translating Vita events and USB operations into state-machine events. It must remain separate from the QuickMenuReborn UI.

## Required operations

- Read cable state using the supported UDCD device-state API.
- Validate the console model and supported firmware.
- Resolve and verify the active ux0 backing device using the mount information available on the supported firmware.
- Start USB Mass Storage using the established VitaShell-compatible USB device lifecycle.
- Stop USB Mass Storage, restore MTP and verify filesystem availability.
- Persist settings atomically under an app-owned data directory.
- Send status updates to the UI without blocking the Quick Menu callback thread.

## Invariants

1. No START action unless cable state is PRESENT.
2. No START action unless SD2Vita backing ux0 has been positively verified.
3. No second USB driver instance.
4. No YAMT configuration edits or mount redirection.
5. Every successful START must eventually have one successful STOP.
6. If STOP fails, retain ERROR and block another START until recovery.
7. Settings writes use temporary-file plus rename.
8. The cable polling worker must debounce state transitions and tolerate UNKNOWN.

## Threading

The Quick Menu callback only enqueues a command. A dedicated worker consumes commands and performs the slow Vita system calls. The worker reports START_SUCCEEDED, START_FAILED, STOP_SUCCEEDED or STOP_FAILED back to the controller. All state transitions are serialized.

## Open integration checks

- Confirm the exact mount metadata API and YAMT representation on firmware 3.65.
- Confirm whether exporting sdstor0:gcd-lp-ign-entire while mounted as ux0 requires a controlled unmount or a supported shared-access path.
- Confirm the USB device kernel module path and required taiHEN hooks.
- Confirm whether cable removal is reliably surfaced by sceUdcdGetDeviceState while VStor is active.
- Confirm MTP restoration behaviour after failed partial startup.

These checks are mandatory before writing the low-level adapter. The current controller intentionally refuses to guess at undocumented mount internals.
