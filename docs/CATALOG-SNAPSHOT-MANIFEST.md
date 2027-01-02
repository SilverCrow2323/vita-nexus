# VITA NEXUS · Public catalog snapshot manifest

> **DATA DROP / VERIFIED METADATA ONLY**  
> This manifest records the exact public JSON snapshot used by the web companion and native read-only catalog index. It does not describe game binaries or package availability.

## Snapshot identity

- File: `web/data/catalog.json`
- Schema version: `1.0.0`
- Generated at (UTC): `2027-01-02T11:26:52Z`
- SHA-256: `2e54f34fce9aff284508007f7c763ebf3cbcda189492223e1bb783a4992af0c2`
- Git blob SHA-1: `9e1d9c7de8384ee56e6927583d01d00f6b726437`
- Import workflow: [#53290803103](https://github.com/SilverCrow2323/vita-nexus/actions/runs/53290803103)

## Canonical counts

| Record type | Count |
|---|---:|
| Games | **10,637** |
| Releases | **13,262** |
| Homebrew entries | **5,371** |

## Source rows

| Source | Dataset | Fetched at (UTC) | Accepted rows |
|---|---|---|---:|
| NoPayStation | `PSV_GAMES` | `2027-01-02T11:26:51Z` | 3,784 |
| NoPayStation | `PSP_GAMES` | `2027-01-02T11:26:51Z` | 2,459 |
| NoPayStation | `PSX_GAMES` | `2027-01-02T11:26:51Z` | 1,648 |
| VitaHomebrewDB | `apps.json` | `2027-01-02T11:26:52Z` | 2,139 |
| VitaHomebrewDB | `psp_apps.json` | `2027-01-02T11:26:52Z` | 3,232 |

The NPS importer records accepted, deduplicated rows per source dataset and reports malformed rows in its source notes. VitaHomebrewDB rows are normalized to descriptive metadata; the homebrew total above is recalculated from canonical release records.

## Integrity boundary

- The snapshot is metadata-only.
- Package URLs, zRIF/license values, checksums, package digests and binary payloads are excluded.
- Artwork remains an attributed external reference; this repository does not mirror protected game content.
- The native Vita build compiles a read-only C index from this exact JSON and embeds its schema version, generation timestamp and source SHA-256.

The catalog-summary regression test recalculates the counts and SHA-256 from the checked-in JSON and verifies that this manifest, README and roadmap agree. The catalog sync workflow regenerates these documents in the same commit as each refreshed snapshot.
