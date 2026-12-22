# VITA NEXUS · Public catalog snapshot manifest

> **DATA DROP / VERIFIED METADATA ONLY**  
> This manifest records the exact public JSON snapshot used by the web companion and native read-only catalog index. It does not describe game binaries or package availability.

## Snapshot identity

- File: `web/data/catalog.json`
- Schema version: `1.0.0`
- Generated at (UTC): `2026-12-22T11:31:52Z`
- SHA-256: `6dce31d219190e47b0928192feb9c7fd5e85423245675b31c45059288e58697d`
- Git blob SHA-1: `e7591c7336b106b81c8e5b10f48f0f0557b9e7fa`
- Import workflow: [#51046533069](https://github.com/SilverCrow2323/vita-nexus/actions/runs/51046533069)

## Canonical counts

| Record type | Count |
|---|---:|
| Games | **10,200** |
| Releases | **12,825** |
| Homebrew entries | **4,934** |

## Source rows

| Source | Dataset | Fetched at (UTC) | Accepted rows |
|---|---|---|---:|
| NoPayStation | `PSV_GAMES` | `2026-12-22T11:31:51Z` | 3,784 |
| NoPayStation | `PSP_GAMES` | `2026-12-22T11:31:51Z` | 2,459 |
| NoPayStation | `PSX_GAMES` | `2026-12-22T11:31:51Z` | 1,648 |
| VitaHomebrewDB | `apps.json` | `2026-12-22T11:31:52Z` | 1,768 |
| VitaHomebrewDB | `psp_apps.json` | `2026-12-22T11:31:52Z` | 3,166 |

The NPS importer records accepted, deduplicated rows per source dataset and reports malformed rows in its source notes. VitaHomebrewDB rows are normalized to descriptive metadata; the homebrew total above is recalculated from canonical release records.

## Integrity boundary

- The snapshot is metadata-only.
- Package URLs, zRIF/license values, checksums, package digests and binary payloads are excluded.
- Artwork remains an attributed external reference; this repository does not mirror protected game content.
- The native Vita build compiles a read-only C index from this exact JSON and embeds its schema version, generation timestamp and source SHA-256.

The catalog-summary regression test recalculates the counts and SHA-256 from the checked-in JSON and verifies that this manifest, README and roadmap agree. The catalog sync workflow regenerates these documents in the same commit as each refreshed snapshot.
