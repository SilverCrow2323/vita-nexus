# VITA NEXUS — Release Qualification

## Product boundary

VITA NEXUS is a PS Vita native catalog/library shell with a static web companion. The public catalog is metadata-only; it does not redistribute commercial game payloads. SQLite host migration tooling is not yet linked into the native Vita runtime. Installed-title scanning and automatic playtime tracking remain future phases.

## Automated acceptance

- Canonical schema and catalog totals match their source arrays.
- Provider/dataset pairs are unique and every release resolves to one registered pair.
- Game and release IDs are case-insensitively unique.
- Source and artwork URLs are HTTPS, host-bearing, credential-free, query-free, fragment-free, and reject whitespace, Unicode controls and ambiguous backslashes.
- Catalog snapshot manifest SHA-256, source provenance and generated timestamp match the checked-in snapshot.
- VitaSDK native build, host C tests, importer tests, browser logic and accessibility tests pass.

## Vita acceptance

Record Vita 1000/2000 model, firmware, storage layout, VitaSDK revision, VPK SHA-256 and exact catalog snapshot hash. Verify controller/touch input, navigation, low-storage/offline states, corrupt catalog handling, profile backup/restore, suspend/resume and safe read-only discovery. Do not claim automatic playtime tracking until the tracker and crash recovery are implemented and tested.

## Release blockers

- Dirty or divergent PR branch not reconciled with main.
- Native build or package metadata mismatch.
- Missing/corrupt snapshot or provenance mismatch.
- Any write-capable scan or profile operation without atomic backup/rollback.
- Missing physical Vita validation for the exact release candidate.

## Target

Target artifact: PS Vita VPK plus static web companion and a versioned metadata snapshot. No new release version is assigned. Keep the current PR open and revisionable; resolve merge conflicts before considering integration or publication.
