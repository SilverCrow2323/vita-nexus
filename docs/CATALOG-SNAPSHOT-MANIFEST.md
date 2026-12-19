# VITA NEXUS · Public catalog snapshot manifest

> **DATA DROP / VERIFIED METADATA ONLY**  
> This manifest records the exact public JSON snapshot used by the web companion and native read-only catalog index. It does not describe game binaries or package availability.

## Snapshot identity

- File: `web/data/catalog.json`
- Schema version: `1.0.0`
- Generated at (UTC): `2026-12-19T10:00:22Z`
- SHA-256: `4dc6f9a831aa033743116081f7899f6ba960dba80f5f5566a38f850dcc66b2b5`
- Git blob SHA-1: `367b6dd167ef47d728b4a986b51e9df101b74acb`
- Import workflow: [#50473663875](https://github.com/SilverCrow2323/vita-nexus/actions/runs/50473663875)

## Canonical counts

| Record type | Count |
|---|---:|
| Games | **10,165** |
| Releases | **12,790** |
| Homebrew entries | **4,899** |

## Source rows

| Source | Dataset | Fetched at (UTC) | Accepted rows |
|---|---|---|---:|
| NoPayStation | `PSV_GAMES` | `2026-12-19T10:00:21Z` | 3,784 |
| NoPayStation | `PSP_GAMES` | `2026-12-19T10:00:21Z` | 2,459 |
| NoPayStation | `PSX_GAMES` | `2026-12-19T10:00:21Z` | 1,648 |
| VitaHomebrewDB | `apps.json` | `2026-12-19T10:00:22Z` | 1,733 |
| VitaHomebrewDB | `psp_apps.json` | `2026-12-19T10:00:22Z` | 3,166 |

The NPS importer records accepted, deduplicated rows per source dataset and reports malformed rows in its source notes. VitaHomebrewDB rows are normalized to descriptive metadata; the homebrew total above is recalculated from canonical release records.

## Integrity boundary

- The snapshot is metadata-only.
- Package URLs, zRIF/license values, checksums, package digests and binary payloads are excluded.
- Artwork remains an attributed external reference; this repository does not mirror protected game content.
- The native Vita build compiles a read-only C index from this exact JSON and embeds its schema version, generation timestamp and source SHA-256.

The catalog-summary regression test recalculates the counts and SHA-256 from the checked-in JSON and verifies that this manifest, README and roadmap agree. The catalog sync workflow regenerates these documents in the same commit as each refreshed snapshot.
