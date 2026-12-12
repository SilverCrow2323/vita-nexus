# VITA NEXUS · Public catalog snapshot manifest

> **DATA DROP / VERIFIED METADATA ONLY**  
> This manifest records the exact public JSON snapshot used by the web companion and native read-only catalog index. It does not describe game binaries or package availability.

## Snapshot identity

- File: `web/data/catalog.json`
- Schema version: `1.0.0`
- Generated at (UTC): `2026-12-12T19:36:52Z`
- SHA-256: `c6ffb054c6965bafaf44308321602b0719edf6f03bcb35d311102c2f44d704fd`
- Git blob SHA-1: `3c05ba039a12ef0afbb66eecd58da094d55dd610`
- Import workflow: [#49017167408](https://github.com/SilverCrow2323/vita-nexus/actions/runs/49017167408)

## Canonical counts

| Record type | Count |
|---|---:|
| Games | **10,102** |
| Releases | **12,727** |
| Homebrew entries | **4,836** |

## Source rows

| Source | Dataset | Fetched at (UTC) | Accepted rows |
|---|---|---|---:|
| NoPayStation | `PSV_GAMES` | `2026-12-12T19:36:51Z` | 3,784 |
| NoPayStation | `PSP_GAMES` | `2026-12-12T19:36:51Z` | 2,459 |
| NoPayStation | `PSX_GAMES` | `2026-12-12T19:36:51Z` | 1,648 |
| VitaHomebrewDB | `apps.json` | `2026-12-12T19:36:52Z` | 1,670 |
| VitaHomebrewDB | `psp_apps.json` | `2026-12-12T19:36:52Z` | 3,166 |

The NPS importer records accepted, deduplicated rows per source dataset and reports malformed rows in its source notes. VitaHomebrewDB rows are normalized to descriptive metadata; the homebrew total above is recalculated from canonical release records.

## Integrity boundary

- The snapshot is metadata-only.
- Package URLs, zRIF/license values, checksums, package digests and binary payloads are excluded.
- Artwork remains an attributed external reference; this repository does not mirror protected game content.
- The native Vita build compiles a read-only C index from this exact JSON and embeds its schema version, generation timestamp and source SHA-256.

The catalog-summary regression test recalculates the counts and SHA-256 from the checked-in JSON and verifies that this manifest, README and roadmap agree. The catalog sync workflow regenerates these documents in the same commit as each refreshed snapshot.
