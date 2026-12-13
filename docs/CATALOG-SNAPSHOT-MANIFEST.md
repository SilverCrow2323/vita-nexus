# VITA NEXUS · Public catalog snapshot manifest

> **DATA DROP / VERIFIED METADATA ONLY**  
> This manifest records the exact public JSON snapshot used by the web companion and native read-only catalog index. It does not describe game binaries or package availability.

## Snapshot identity

- File: `web/data/catalog.json`
- Schema version: `1.0.0`
- Generated at (UTC): `2026-12-13T19:02:31Z`
- SHA-256: `62c75ae1439ffc06c792c8a38f6cb7ba09869630f524c24f1602bd3dce39e73b`
- Git blob SHA-1: `c9250c4e58e61e99af6f2fb2a6980d3a9a09a566`
- Import workflow: [#49150586013](https://github.com/SilverCrow2323/vita-nexus/actions/runs/49150586013)

## Canonical counts

| Record type | Count |
|---|---:|
| Games | **10,112** |
| Releases | **12,737** |
| Homebrew entries | **4,846** |

## Source rows

| Source | Dataset | Fetched at (UTC) | Accepted rows |
|---|---|---|---:|
| NoPayStation | `PSV_GAMES` | `2026-12-13T19:02:30Z` | 3,784 |
| NoPayStation | `PSP_GAMES` | `2026-12-13T19:02:30Z` | 2,459 |
| NoPayStation | `PSX_GAMES` | `2026-12-13T19:02:30Z` | 1,648 |
| VitaHomebrewDB | `apps.json` | `2026-12-13T19:02:31Z` | 1,680 |
| VitaHomebrewDB | `psp_apps.json` | `2026-12-13T19:02:31Z` | 3,166 |

The NPS importer records accepted, deduplicated rows per source dataset and reports malformed rows in its source notes. VitaHomebrewDB rows are normalized to descriptive metadata; the homebrew total above is recalculated from canonical release records.

## Integrity boundary

- The snapshot is metadata-only.
- Package URLs, zRIF/license values, checksums, package digests and binary payloads are excluded.
- Artwork remains an attributed external reference; this repository does not mirror protected game content.
- The native Vita build compiles a read-only C index from this exact JSON and embeds its schema version, generation timestamp and source SHA-256.

The catalog-summary regression test recalculates the counts and SHA-256 from the checked-in JSON and verifies that this manifest, README and roadmap agree. The catalog sync workflow regenerates these documents in the same commit as each refreshed snapshot.
