# SPDW USB Bridge

A PS Vita USB Mass Storage controller for the VITA NEXUS / SPDW Vita environment.

## Target profile

- PS Vita 1000 OLED, firmware 3.65 Ensō
- YAMT + SD2Vita
- Export target: the SD2Vita block device currently backing ux0:
- Quick controls: QuickMenuReborn
- Modes: automatic cable detection and manual Quick Menu control

## Behaviour

1. AUTO ARMED is the normal idle state. No disk is exposed while the cable is absent.
2. When a USB data cable is detected, the service validates the configured SD2Vita block device and starts USB Mass Storage.
3. The Quick Menu can request a manual start or stop.
4. Cable removal triggers orderly USB shutdown and storage recovery.
5. The plugin never changes YAMT configuration or permanently redirects ux0:.

USB Mass Storage is host-enumerated: the Vita cannot appear as a disk when no USB data connection exists. Always active therefore means always armed, with automatic activation as soon as the cable is connected.

## Safety

- Never export ux0: while the Vita is concurrently writing to it.
- Stop conflicting MTP/USB services and close applications holding storage handles.
- Verify that ux0: is backed by SD2Vita before exporting the raw block device.
- If the active backing device cannot be identified, refuse to start.
- Do not edit taiHEN configuration, unload YAMT, or permanently redirect ux0:.
- A failed stop is a hard error. Do not claim safe disconnect completed.

## Layout

- src/bridge_state.h and src/bridge_state.c: portable state machine.
- tests/test_bridge_state.c: host regression tests.
- DESIGN.md: Vita integration and device test plan.

This milestone implements and tests controller policy. The VitaSDK adapter (USB driver lifecycle, QuickMenuReborn callbacks and cable polling) is a separate hardware-facing layer and is not yet a release binary.

## Host tests

    cc -std=c11 -Wall -Wextra -Werror -pedantic -Isrc src/bridge_state.c tests/test_bridge_state.c -o /tmp/spdw-usb-bridge-tests
    /tmp/spdw-usb-bridge-tests

## Upstream research and attribution

Research references:
- BMK-Studio, VitaConnectEverywhere, GPL-3.0. Its source credits TheOfficialFloW for VitaShell USB storage code, Ibrahim778 for USBDisable and teakhanirons for FTPEverywhere.
- Ibrahim778, QuickMenuReborn, Quick Menu widget API.

No upstream source files are copied into this initial controller milestone. Any later adaptation of GPL-3.0 code must preserve copyright notices, provide corresponding source and remain GPL-3.0-compatible.
