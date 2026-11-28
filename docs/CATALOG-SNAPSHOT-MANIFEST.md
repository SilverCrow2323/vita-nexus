# VITA NEXUS · Public catalog snapshot manifest

> **DATA DROP / VERIFIED METADATA ONLY**  
> This manifest records the exact public JSON snapshot used by the web companion and native read-only catalog index. It does not describe game binaries or package availability.

## Snapshot identity

- File: `web/data/catalog.json`
- Schema version: `1.0.0`
- Generated at (UTC): `2026-11-27T13:49:24Z`
- SHA-256: `c390114a0f693c09f343e445521fd214384a9711b392295f758e96e07a5d1bbd`
- Git blob SHA-1: `f8172f86f84328d1bdcd297837af77f943ad35b9`
- Import workflow: [#46010400444](https://github.com/SilverCrow2323/vita-nexus/actions/runs/46010400444)

## Canonical counts

| Record type | Count |
|---|---:|
| Games | **9,967** |
| Releases | **12,592** |
| Homebrew entries | **4,701** |

## Source rows

| Source | Dataset | Source URL | Fetched at (UTC) | Accepted rows |
|---|---|---|---|---:|
| NoPayStation | `PSV_GAMES` | `https://nopaystation.org/tsv/PSV_GAMES.tsv` | `2026-11-27T13:49:23Z` | 3,784 |
| NoPayStation | `PSP_GAMES` | `https://nopaystation.org/tsv/PSP_GAMES.tsv` | `2026-11-27T13:49:23Z` | 2,459 |
| NoPayStation | `PSX_GAMES` | `https://nopaystation.org/tsv/PSX_GAMES.tsv` | `2026-11-27T13:49:23Z` | 1,648 |
| VitaHomebrewDB | `apps.json` | `https://github.com/DrDecki/VitaHomebrewDB` | `2026-11-27T13:49:24Z` | 1,538 |
| VitaHomebrewDB | `psp_apps.json` | `https://github.com/DrDecki/VitaHomebrewDB` | `2026-11-27T13:49:24Z` | 3,163 |

The NPS importer records accepted, deduplicated rows per source dataset and reports malformed rows in its source notes. VitaHomebrewDB rows are normalized to descriptive metadata; the homebrew total above is recalculated from canonical release records.

## Integrity boundary

- The snapshot is metadata-only.
- Package URLs, zRIF/license values, checksums, package digests and binary payloads are excluded.
- Artwork remains an attributed external reference; this repository does not mirror protected game content.
- The native Vita build compiles a read-only C index from this exact JSON and embeds its schema version, generation timestamp and source SHA-256.

The catalog-summary regression test recalculates the counts and SHA-256 from the checked-in JSON and verifies that this manifest, README and roadmap agree. The catalog sync workflow regenerates these documents in the same commit as each refreshed snapshot.
