# VITA NEXUS · Public catalog snapshot manifest

> **DATA DROP / VERIFIED METADATA ONLY**  
> This manifest records the exact public JSON snapshot used by the web companion and native read-only catalog index. It does not describe game binaries or package availability.

## Snapshot identity

- File: `web/data/catalog.json`
- Schema version: `1.0.0`
- Generated at (UTC): `2026-12-26T10:57:21Z`
- SHA-256: `400a65f253bd7aba65cb37cd67a5e959923d0a095ec7592148e1c91f4d2f5aed`
- Git blob SHA-1: `fe3eb487d455f40d47bc6d66a179d42b4193ebe8`
- Import workflow: [#51937783096](https://github.com/SilverCrow2323/vita-nexus/actions/runs/51937783096)

## Canonical counts

| Record type | Count |
|---|---:|
| Games | **10,465** |
| Releases | **13,090** |
| Homebrew entries | **5,199** |

## Source rows

| Source | Dataset | Fetched at (UTC) | Accepted rows |
|---|---|---|---:|
| NoPayStation | `PSV_GAMES` | `2026-12-26T10:57:20Z` | 3,784 |
| NoPayStation | `PSP_GAMES` | `2026-12-26T10:57:20Z` | 2,459 |
| NoPayStation | `PSX_GAMES` | `2026-12-26T10:57:20Z` | 1,648 |
| VitaHomebrewDB | `apps.json` | `2026-12-26T10:57:21Z` | 1,967 |
| VitaHomebrewDB | `psp_apps.json` | `2026-12-26T10:57:21Z` | 3,232 |

The NPS importer records accepted, deduplicated rows per source dataset and reports malformed rows in its source notes. VitaHomebrewDB rows are normalized to descriptive metadata; the homebrew total above is recalculated from canonical release records.

## Integrity boundary

- The snapshot is metadata-only.
- Package URLs, zRIF/license values, checksums, package digests and binary payloads are excluded.
- Artwork remains an attributed external reference; this repository does not mirror protected game content.
- The native Vita build compiles a read-only C index from this exact JSON and embeds its schema version, generation timestamp and source SHA-256.

The catalog-summary regression test recalculates the counts and SHA-256 from the checked-in JSON and verifies that this manifest, README and roadmap agree. The catalog sync workflow regenerates these documents in the same commit as each refreshed snapshot.
