# VITA NEXUS · Public catalog snapshot manifest

> **DATA DROP / VERIFIED METADATA ONLY**  
> This manifest records the exact public JSON snapshot used by the web companion and native read-only catalog index. It does not describe game binaries or package availability.

## Snapshot identity

- File: `web/data/catalog.json`
- Schema version: `1.0.0`
- Generated at (UTC): `2026-12-18T10:30:41Z`
- SHA-256: `da0f53d4e9fa623ca07a89bfaf8926da99ec1ee51aac10b993ce6333b754af06`
- Git blob SHA-1: `a2cd83f766d1e00f3b093a3ad350d79737516f13`
- Import workflow: [#50276578874](https://github.com/SilverCrow2323/vita-nexus/actions/runs/50276578874)

## Canonical counts

| Record type | Count |
|---|---:|
| Games | **10,161** |
| Releases | **12,786** |
| Homebrew entries | **4,895** |

## Source rows

| Source | Dataset | Fetched at (UTC) | Accepted rows |
|---|---|---|---:|
| NoPayStation | `PSV_GAMES` | `2026-12-18T10:30:40Z` | 3,784 |
| NoPayStation | `PSP_GAMES` | `2026-12-18T10:30:40Z` | 2,459 |
| NoPayStation | `PSX_GAMES` | `2026-12-18T10:30:40Z` | 1,648 |
| VitaHomebrewDB | `apps.json` | `2026-12-18T10:30:41Z` | 1,729 |
| VitaHomebrewDB | `psp_apps.json` | `2026-12-18T10:30:41Z` | 3,166 |

The NPS importer records accepted, deduplicated rows per source dataset and reports malformed rows in its source notes. VitaHomebrewDB rows are normalized to descriptive metadata; the homebrew total above is recalculated from canonical release records.

## Integrity boundary

- The snapshot is metadata-only.
- Package URLs, zRIF/license values, checksums, package digests and binary payloads are excluded.
- Artwork remains an attributed external reference; this repository does not mirror protected game content.
- The native Vita build compiles a read-only C index from this exact JSON and embeds its schema version, generation timestamp and source SHA-256.

The catalog-summary regression test recalculates the counts and SHA-256 from the checked-in JSON and verifies that this manifest, README and roadmap agree. The catalog sync workflow regenerates these documents in the same commit as each refreshed snapshot.
