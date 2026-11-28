# SPDW USB Bridge

A PS Vita USB Mass Storage bridge for VITA NEXUS / SPDW Vita. It exposes a selected Vita storage volume to a connected PC as a real USB mass-storage disk.

## Target profile

- PS Vita 1000 OLED, firmware 3.65 Ensō
- YAMT + SD2Vita
- Default logical target: `ux0:` (expected to resolve to SD2Vita on the user's setup)
- Additional selectable volumes: `uma0:`, `imc0:`, `xmc0:`, when present
- Quick controls: QuickMenuReborn
- Modes: automatic cable detection and manual Quick Menu control

## Behaviour

1. The resident service remains ARMED; it does not expose a disk until a USB data cable is connected.
2. The selected logical mount point is resolved to its current physical block device at runtime. No fixed YAMT mapping is assumed.
3. Before export, the adapter must verify the backing device and cleanly detach/quiesce the selected filesystem.
4. The PC sees the selected volume as a USB Mass Storage disk, not as Content Manager or MTP.
5. On safe stop/eject or cable removal, the bridge stops USB Mass Storage and restores the Vita mount.

USB Mass Storage is host-enumerated: the Vita cannot appear as a disk when no USB data connection exists. “Always active” means always armed, with automatic activation as soon as the cable is connected.

## Storage targets

The portable target catalogue currently includes `ux0:`, `uma0:`, `imc0:` and `xmc0:`. These are logical mount points. YAMT/StorageMgr configuration can change their backing devices, so the Vita adapter must resolve each mapping at runtime.

`ur0:` is intentionally excluded from the selectable list: it is system storage and is not part of the initial safe-export scope. A target that is absent, unresolved, mounted/busy, or uses an unsupported filesystem is rejected before USB startup.

## Safety

- Never let the Vita and PC mount the same filesystem read/write simultaneously.
- Stop conflicting MTP/USB services and close applications holding storage handles.
- Resolve and verify the selected mount's physical backing device for every session.
- Cleanly detach/quiesce the selected filesystem before raw block export; restore it after USB stop.
- If the mapping or safe detach cannot be positively verified, refuse to start.
- Do not edit YAMT configuration or permanently redirect mount points.
- A failed stop or restore is a hard error. Do not claim safe disconnect completed.

## Layout

- `src/bridge_state.*`: portable session state machine.
- `src/storage_target.*`: logical volume catalogue and fail-closed export validation.
- `tests/`: host regression tests.
- `DESIGN.md`: system architecture and release gates.
- `docs/ADAPTER-CONTRACT.md`: Vita adapter requirements.

The current milestone adds and tests the storage-target layer. It is not yet a Vita installable binary: the VitaSDK adapter, kernel helper, QuickMenuReborn widget and hardware validation remain separate integration work.

## Host tests

Build and run with CMake:

    cmake -S . -B build -DBUILD_TESTING=ON
    cmake --build build
    ctest --test-dir build --output-on-failure

## Upstream research and attribution

- TheOfficialFloW, VitaShell: reference implementation for USB Mass Storage startup/stop and supported storage-device selection.
- Ibrahim778, QuickMenuReborn: user-plugin widget API. QuickMenuReborn does not host kernel plugins; the UI/controller must be a user plugin and communicate with any kernel helper through the supported user/kernel boundary.
- BMK-Studio, VitaConnectEverywhere, GPL-3.0: additional reference for storage mount handling and the VitaShell-derived USB helper.

No upstream implementation files are copied into this milestone. Any later adaptation of GPL-3.0 code must preserve copyright notices, provide corresponding source and remain GPL-3.0-compatible.
