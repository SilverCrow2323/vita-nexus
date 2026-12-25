# VITA NEXUS · Public catalog snapshot manifest

> **DATA DROP / VERIFIED METADATA ONLY**  
> This manifest records the exact public JSON snapshot used by the web companion and native read-only catalog index. It does not describe game binaries or package availability.

## Snapshot identity

- File: `web/data/catalog.json`
- Schema version: `1.0.0`
- Generated at (UTC): `2026-12-25T11:29:42Z`
- SHA-256: `16a2cdbead0c8557ef2c361f949dc05c56682f40d1263fd9913035f5a2944a56`
- Git blob SHA-1: `425357ebac6d2339657b48ae433b95d2aff28bc2`
- Import workflow: [#51778009023](https://github.com/SilverCrow2323/vita-nexus/actions/runs/51778009023)

## Canonical counts

| Record type | Count |
|---|---:|
| Games | **10,442** |
| Releases | **13,067** |
| Homebrew entries | **5,176** |

## Source rows

| Source | Dataset | Fetched at (UTC) | Accepted rows |
|---|---|---|---:|
| NoPayStation | `PSV_GAMES` | `2026-12-25T11:29:40Z` | 3,784 |
| NoPayStation | `PSP_GAMES` | `2026-12-25T11:29:40Z` | 2,459 |
| NoPayStation | `PSX_GAMES` | `2026-12-25T11:29:40Z` | 1,648 |
| VitaHomebrewDB | `apps.json` | `2026-12-25T11:29:42Z` | 1,944 |
| VitaHomebrewDB | `psp_apps.json` | `2026-12-25T11:29:42Z` | 3,232 |

The NPS importer records accepted, deduplicated rows per source dataset and reports malformed rows in its source notes. VitaHomebrewDB rows are normalized to descriptive metadata; the homebrew total above is recalculated from canonical release records.

## Integrity boundary

- The snapshot is metadata-only.
- Package URLs, zRIF/license values, checksums, package digests and binary payloads are excluded.
- Artwork remains an attributed external reference; this repository does not mirror protected game content.
- The native Vita build compiles a read-only C index from this exact JSON and embeds its schema version, generation timestamp and source SHA-256.

The catalog-summary regression test recalculates the counts and SHA-256 from the checked-in JSON and verifies that this manifest, README and roadmap agree. The catalog sync workflow regenerates these documents in the same commit as each refreshed snapshot.
