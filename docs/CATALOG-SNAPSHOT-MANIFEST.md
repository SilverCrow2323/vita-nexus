# VITA NEXUS · Public catalog snapshot manifest

> **DATA DROP / VERIFIED METADATA ONLY**  
> This manifest records the exact public JSON snapshot used by the web companion and native read-only catalog index. It does not describe game binaries or package availability.

## Snapshot identity

- File: `web/data/catalog.json`
- Schema version: `1.0.0`
- Generated at (UTC): `2026-12-28T13:01:43Z`
- SHA-256: `f11cea05b1c04173a6f204bdc522f84cc2f195aca3c73309cdb196db50f9759c`
- Git blob SHA-1: `99487f4bb5608db590041c873572890c1bb9072a`
- Import workflow: [#52300368568](https://github.com/SilverCrow2323/vita-nexus/actions/runs/52300368568)

## Canonical counts

| Record type | Count |
|---|---:|
| Games | **10,530** |
| Releases | **13,155** |
| Homebrew entries | **5,264** |

## Source rows

| Source | Dataset | Fetched at (UTC) | Accepted rows |
|---|---|---|---:|
| NoPayStation | `PSV_GAMES` | `2026-12-28T13:01:42Z` | 3,784 |
| NoPayStation | `PSP_GAMES` | `2026-12-28T13:01:42Z` | 2,459 |
| NoPayStation | `PSX_GAMES` | `2026-12-28T13:01:42Z` | 1,648 |
| VitaHomebrewDB | `apps.json` | `2026-12-28T13:01:43Z` | 2,032 |
| VitaHomebrewDB | `psp_apps.json` | `2026-12-28T13:01:43Z` | 3,232 |

The NPS importer records accepted, deduplicated rows per source dataset and reports malformed rows in its source notes. VitaHomebrewDB rows are normalized to descriptive metadata; the homebrew total above is recalculated from canonical release records.

## Integrity boundary

- The snapshot is metadata-only.
- Package URLs, zRIF/license values, checksums, package digests and binary payloads are excluded.
- Artwork remains an attributed external reference; this repository does not mirror protected game content.
- The native Vita build compiles a read-only C index from this exact JSON and embeds its schema version, generation timestamp and source SHA-256.

The catalog-summary regression test recalculates the counts and SHA-256 from the checked-in JSON and verifies that this manifest, README and roadmap agree. The catalog sync workflow regenerates these documents in the same commit as each refreshed snapshot.
