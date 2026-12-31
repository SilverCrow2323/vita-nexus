# VITA NEXUS · Public catalog snapshot manifest

> **DATA DROP / VERIFIED METADATA ONLY**  
> This manifest records the exact public JSON snapshot used by the web companion and native read-only catalog index. It does not describe game binaries or package availability.

## Snapshot identity

- File: `web/data/catalog.json`
- Schema version: `1.0.0`
- Generated at (UTC): `2026-12-31T12:17:14Z`
- SHA-256: `d89bf9ff673f6b361cac9c7875664344a5db826b8f4ce3ed63622421f98cc147`
- Git blob SHA-1: `2b3ad6724365a6ff1662e17110c7ac2cb7193219`
- Import workflow: [#52963054189](https://github.com/SilverCrow2323/vita-nexus/actions/runs/52963054189)

## Canonical counts

| Record type | Count |
|---|---:|
| Games | **10,612** |
| Releases | **13,237** |
| Homebrew entries | **5,346** |

## Source rows

| Source | Dataset | Fetched at (UTC) | Accepted rows |
|---|---|---|---:|
| NoPayStation | `PSV_GAMES` | `2026-12-31T12:17:13Z` | 3,784 |
| NoPayStation | `PSP_GAMES` | `2026-12-31T12:17:13Z` | 2,459 |
| NoPayStation | `PSX_GAMES` | `2026-12-31T12:17:13Z` | 1,648 |
| VitaHomebrewDB | `apps.json` | `2026-12-31T12:17:14Z` | 2,114 |
| VitaHomebrewDB | `psp_apps.json` | `2026-12-31T12:17:14Z` | 3,232 |

The NPS importer records accepted, deduplicated rows per source dataset and reports malformed rows in its source notes. VitaHomebrewDB rows are normalized to descriptive metadata; the homebrew total above is recalculated from canonical release records.

## Integrity boundary

- The snapshot is metadata-only.
- Package URLs, zRIF/license values, checksums, package digests and binary payloads are excluded.
- Artwork remains an attributed external reference; this repository does not mirror protected game content.
- The native Vita build compiles a read-only C index from this exact JSON and embeds its schema version, generation timestamp and source SHA-256.

The catalog-summary regression test recalculates the counts and SHA-256 from the checked-in JSON and verifies that this manifest, README and roadmap agree. The catalog sync workflow regenerates these documents in the same commit as each refreshed snapshot.
