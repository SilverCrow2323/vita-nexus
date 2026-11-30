# VITA NEXUS · Public catalog snapshot manifest

> **DATA DROP / VERIFIED METADATA ONLY**  
> This manifest records the exact public JSON snapshot used by the web companion and native read-only catalog index. It does not describe game binaries or package availability.

## Snapshot identity

- File: `web/data/catalog.json`
- Schema version: `1.0.0`
- Generated at (UTC): `2026-11-30T15:23:20Z`
- SHA-256: `d41ba573e1385f823587fb5c8d9a6d372ee413fdaf8842b8cf89b50f62e32292`
- Git blob SHA-1: `6df0ea4ca7c697c2cd3d186f68f2c7cfbd5a0982`
- Import workflow: [#46449701059](https://github.com/SilverCrow2323/vita-nexus/actions/runs/46449701059)

## Canonical counts

| Record type | Count |
|---|---:|
| Games | **9,967** |
| Releases | **12,592** |
| Homebrew entries | **4,701** |

## Source rows

| Source | Dataset | Fetched at (UTC) | Accepted rows |
|---|---|---|---:|
| NoPayStation | `PSV_GAMES` | `2026-11-30T15:23:19Z` | 3,784 |
| NoPayStation | `PSP_GAMES` | `2026-11-30T15:23:19Z` | 2,459 |
| NoPayStation | `PSX_GAMES` | `2026-11-30T15:23:19Z` | 1,648 |
| VitaHomebrewDB | `apps.json` | `2026-11-30T15:23:20Z` | 1,538 |
| VitaHomebrewDB | `psp_apps.json` | `2026-11-30T15:23:20Z` | 3,163 |

The NPS importer records accepted, deduplicated rows per source dataset and reports malformed rows in its source notes. VitaHomebrewDB rows are normalized to descriptive metadata; the homebrew total above is recalculated from canonical release records.

## Integrity boundary

- The snapshot is metadata-only.
- Package URLs, zRIF/license values, checksums, package digests and binary payloads are excluded.
- Artwork remains an attributed external reference; this repository does not mirror protected game content.
- The native Vita build compiles a read-only C index from this exact JSON and embeds its schema version, generation timestamp and source SHA-256.

The catalog-summary regression test recalculates the counts and SHA-256 from the checked-in JSON and verifies that this manifest, README and roadmap agree. The catalog sync workflow regenerates these documents in the same commit as each refreshed snapshot.
