# PS Vita 3.65 mount-to-device resolution notes

## Why this layer exists

The USB Mass Storage API consumes a block-device path, not a Vita mount name such as `ux0:`. The selected mount must therefore be resolved at runtime. On the initial profile (PS Vita 1000, firmware 3.65 Ensō, YAMT + SD2Vita), the expected result for `ux0:` is normally the SD2Vita block device, but this must be read from the active mount table rather than assumed.

## Verified upstream behaviour

TheOfficialFloW's VitaShell source selects the following device paths for its USB storage modes:

- SD2Vita: `sdstor0:gcd-lp-ign-entire`
- Sony memory card: `sdstor0:xmc-lp-ign-userext`, falling back to `sdstor0:int-lp-ign-userext`
- PSVSD: `sdstor0:uma-pp-act-a`, falling back to `sdstor0:uma-lp-act-entire`

VitaShell then loads its USB device helper, stops MTP, sets the VStor descriptor and device path, and starts USB Mass Storage. On shutdown it stops VStor, restarts MTP, unloads the helper and remounts storage. These are implementation references, not proof that every target can be safely exported while mounted.

## Firmware 3.65 mount metadata

VitaShell-derived projects and StorageMgr inspect the I/O mount table through the internal `sceIoFindMountPoint` routine. The 3.65 retail module signature used by these projects is:

- SceIofilemgr module NID: `0xA96ACE9D`
- `sceIoFindMountPoint` text offset: `0x182F5`

The relevant mount-point IDs used by the established Vita storage stack are:

| Mount | ID |
|---|---:|
| ux0: | 0x800 |
| imc0: | 0xD00 |
| xmc0: | 0xE00 |
| uma0: | 0xF00 |

The mount record contains a device pointer; its `blkdev` member identifies the currently configured backing block device. Reading this value is the required basis for resolving YAMT/StorageMgr mappings.

## Implementation boundary

The offset and mount-record layout are private kernel internals, not a stable public VitaSDK API. The resolver must therefore be a small, read-only, firmware-gated kernel helper:

1. Verify the running firmware and exact SceIofilemgr module NID before using the offset.
2. Resolve only the requested mount ID.
3. Validate every pointer before reading the device record.
4. Copy a bounded block-device string to the user plugin; never return a kernel pointer.
5. Never modify mount records, redirect ux0, or change YAMT settings.
6. Return an explicit unsupported/error result if the signature, pointer chain or mount is unavailable.

Do not generalize the 3.65 offset to other firmware versions. Other firmware builds require separately verified offsets and device-layout checks.

## Filesystem handoff remains a separate gate

Knowing the block-device path does not prove that the filesystem can safely be exported. Before starting VStor, the adapter must use a verified VitaShell/YAMT-compatible handoff that prevents concurrent Vita and PC writes. After VStor stops, it must restore the mount and verify the volume is readable. Until that transaction is implemented and tested on hardware, the bridge must refuse to export.

## References

- VitaShell USB path selection and VStor lifecycle: https://github.com/TheOfficialFloW/VitaShell/blob/master/main.c and https://github.com/TheOfficialFloW/VitaShell/blob/master/usb.c
- VitaShell USB device helper: https://github.com/TheOfficialFloW/VitaShell/blob/master/modules/usbdevice/main.c
- StorageMgr mount table and device mappings: https://github.com/TeamFAPS/PSVita-StorageMgr
- VitaConnectEverywhere's VitaShell-derived 3.65 mount helper: https://github.com/BMK-Studio/VitaConnectEverywhere
- YAMT storage mapping guide: https://github.com/hacks-guide/Guide_Vita/blob/master/docs/yamt.md
