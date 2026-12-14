# VITA NEXUS · Public catalog snapshot manifest

> **DATA DROP / VERIFIED METADATA ONLY**  
> This manifest records the exact public JSON snapshot used by the web companion and native read-only catalog index. It does not describe game binaries or package availability.

## Snapshot identity

- File: `web/data/catalog.json`
- Schema version: `1.0.0`
- Generated at (UTC): `2026-12-14T20:48:36Z`
- SHA-256: `41374eeb704043683853456e0c37aac474df1d9c113e050fc2fd68061d8913e9`
- Git blob SHA-1: `855bda6693e8bd71941542d12dcbc008d14a741f`
- Import workflow: [#49389211293](https://github.com/SilverCrow2323/vita-nexus/actions/runs/49389211293)

## Canonical counts

| Record type | Count |
|---|---:|
| Games | **10,128** |
| Releases | **12,753** |
| Homebrew entries | **4,862** |

## Source rows

| Source | Dataset | Fetched at (UTC) | Accepted rows |
|---|---|---|---:|
| NoPayStation | `PSV_GAMES` | `2026-12-14T20:48:35Z` | 3,784 |
| NoPayStation | `PSP_GAMES` | `2026-12-14T20:48:35Z` | 2,459 |
| NoPayStation | `PSX_GAMES` | `2026-12-14T20:48:35Z` | 1,648 |
| VitaHomebrewDB | `apps.json` | `2026-12-14T20:48:36Z` | 1,696 |
| VitaHomebrewDB | `psp_apps.json` | `2026-12-14T20:48:36Z` | 3,166 |

The NPS importer records accepted, deduplicated rows per source dataset and reports malformed rows in its source notes. VitaHomebrewDB rows are normalized to descriptive metadata; the homebrew total above is recalculated from canonical release records.

## Integrity boundary

- The snapshot is metadata-only.
- Package URLs, zRIF/license values, checksums, package digests and binary payloads are excluded.
- Artwork remains an attributed external reference; this repository does not mirror protected game content.
- The native Vita build compiles a read-only C index from this exact JSON and embeds its schema version, generation timestamp and source SHA-256.

The catalog-summary regression test recalculates the counts and SHA-256 from the checked-in JSON and verifies that this manifest, README and roadmap agree. The catalog sync workflow regenerates these documents in the same commit as each refreshed snapshot.
