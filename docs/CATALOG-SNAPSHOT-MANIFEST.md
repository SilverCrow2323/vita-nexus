# VITA NEXUS · Public catalog snapshot manifest

> **DATA DROP / VERIFIED METADATA ONLY**  
> This manifest records the exact public JSON snapshot used by the web companion and native read-only catalog index. It does not describe game binaries or package availability.

## Snapshot identity

- File: `web/data/catalog.json`
- Schema version: `1.0.0`
- Generated at (UTC): `2026-12-08T15:28:49Z`
- SHA-256: `97f8f1368fe9ce74d3767e4ad61dc7be3161301790290d197fcb509310d226fc`
- Git blob SHA-1: `2018d05fc3135505eaaa277a77c743b927a1be1a`
- Import workflow: [#48094011745](https://github.com/SilverCrow2323/vita-nexus/actions/runs/48094011745)

## Canonical counts

| Record type | Count |
|---|---:|
| Games | **9,967** |
| Releases | **12,592** |
| Homebrew entries | **4,701** |

## Source rows

| Source | Dataset | Fetched at (UTC) | Accepted rows |
|---|---|---|---:|
| NoPayStation | `PSV_GAMES` | `2026-12-08T15:28:46Z` | 3,784 |
| NoPayStation | `PSP_GAMES` | `2026-12-08T15:28:46Z` | 2,459 |
| NoPayStation | `PSX_GAMES` | `2026-12-08T15:28:46Z` | 1,648 |
| VitaHomebrewDB | `apps.json` | `2026-12-08T15:28:49Z` | 1,538 |
| VitaHomebrewDB | `psp_apps.json` | `2026-12-08T15:28:49Z` | 3,163 |

The NPS importer records accepted, deduplicated rows per source dataset and reports malformed rows in its source notes. VitaHomebrewDB rows are normalized to descriptive metadata; the homebrew total above is recalculated from canonical release records.

## Integrity boundary

- The snapshot is metadata-only.
- Package URLs, zRIF/license values, checksums, package digests and binary payloads are excluded.
- Artwork remains an attributed external reference; this repository does not mirror protected game content.
- The native Vita build compiles a read-only C index from this exact JSON and embeds its schema version, generation timestamp and source SHA-256.

The catalog-summary regression test recalculates the counts and SHA-256 from the checked-in JSON and verifies that this manifest, README and roadmap agree. The catalog sync workflow regenerates these documents in the same commit as each refreshed snapshot.
