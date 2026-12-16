# VITA NEXUS · Public catalog snapshot manifest

> **DATA DROP / VERIFIED METADATA ONLY**  
> This manifest records the exact public JSON snapshot used by the web companion and native read-only catalog index. It does not describe game binaries or package availability.

## Snapshot identity

- File: `web/data/catalog.json`
- Schema version: `1.0.0`
- Generated at (UTC): `2026-12-16T15:22:25Z`
- SHA-256: `2c0c487ebf6aa34972b694fad434535a06744ca50f8597b7c0cde58748596739`
- Git blob SHA-1: `9c13519aaf2c72501258b882b7d6c2084cd5d04e`
- Import workflow: [#49831713452](https://github.com/SilverCrow2323/vita-nexus/actions/runs/49831713452)

## Canonical counts

| Record type | Count |
|---|---:|
| Games | **10,147** |
| Releases | **12,772** |
| Homebrew entries | **4,881** |

## Source rows

| Source | Dataset | Fetched at (UTC) | Accepted rows |
|---|---|---|---:|
| NoPayStation | `PSV_GAMES` | `2026-12-16T15:22:24Z` | 3,784 |
| NoPayStation | `PSP_GAMES` | `2026-12-16T15:22:24Z` | 2,459 |
| NoPayStation | `PSX_GAMES` | `2026-12-16T15:22:24Z` | 1,648 |
| VitaHomebrewDB | `apps.json` | `2026-12-16T15:22:25Z` | 1,715 |
| VitaHomebrewDB | `psp_apps.json` | `2026-12-16T15:22:25Z` | 3,166 |

The NPS importer records accepted, deduplicated rows per source dataset and reports malformed rows in its source notes. VitaHomebrewDB rows are normalized to descriptive metadata; the homebrew total above is recalculated from canonical release records.

## Integrity boundary

- The snapshot is metadata-only.
- Package URLs, zRIF/license values, checksums, package digests and binary payloads are excluded.
- Artwork remains an attributed external reference; this repository does not mirror protected game content.
- The native Vita build compiles a read-only C index from this exact JSON and embeds its schema version, generation timestamp and source SHA-256.

The catalog-summary regression test recalculates the counts and SHA-256 from the checked-in JSON and verifies that this manifest, README and roadmap agree. The catalog sync workflow regenerates these documents in the same commit as each refreshed snapshot.
