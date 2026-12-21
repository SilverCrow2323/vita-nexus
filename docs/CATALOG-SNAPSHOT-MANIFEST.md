# VITA NEXUS · Public catalog snapshot manifest

> **DATA DROP / VERIFIED METADATA ONLY**  
> This manifest records the exact public JSON snapshot used by the web companion and native read-only catalog index. It does not describe game binaries or package availability.

## Snapshot identity

- File: `web/data/catalog.json`
- Schema version: `1.0.0`
- Generated at (UTC): `2026-12-21T11:46:13Z`
- SHA-256: `35f7f215db95623c4ed86d62bd14a35775a516f9a27ff18f6e9f17a2751038f9`
- Git blob SHA-1: `b9770585b04afdc49dcef38ecd244aee4f8d0368`
- Import workflow: [#50793535541](https://github.com/SilverCrow2323/vita-nexus/actions/runs/50793535541)

## Canonical counts

| Record type | Count |
|---|---:|
| Games | **10,182** |
| Releases | **12,807** |
| Homebrew entries | **4,916** |

## Source rows

| Source | Dataset | Fetched at (UTC) | Accepted rows |
|---|---|---|---:|
| NoPayStation | `PSV_GAMES` | `2026-12-21T11:46:12Z` | 3,784 |
| NoPayStation | `PSP_GAMES` | `2026-12-21T11:46:12Z` | 2,459 |
| NoPayStation | `PSX_GAMES` | `2026-12-21T11:46:12Z` | 1,648 |
| VitaHomebrewDB | `apps.json` | `2026-12-21T11:46:13Z` | 1,750 |
| VitaHomebrewDB | `psp_apps.json` | `2026-12-21T11:46:13Z` | 3,166 |

The NPS importer records accepted, deduplicated rows per source dataset and reports malformed rows in its source notes. VitaHomebrewDB rows are normalized to descriptive metadata; the homebrew total above is recalculated from canonical release records.

## Integrity boundary

- The snapshot is metadata-only.
- Package URLs, zRIF/license values, checksums, package digests and binary payloads are excluded.
- Artwork remains an attributed external reference; this repository does not mirror protected game content.
- The native Vita build compiles a read-only C index from this exact JSON and embeds its schema version, generation timestamp and source SHA-256.

The catalog-summary regression test recalculates the counts and SHA-256 from the checked-in JSON and verifies that this manifest, README and roadmap agree. The catalog sync workflow regenerates these documents in the same commit as each refreshed snapshot.
