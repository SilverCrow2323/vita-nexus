# Catalogue Source URL Validation

VITA NEXUS imports metadata from multiple providers and datasets. A source URL is provenance metadata, not an arbitrary display string. Validation now rejects embedded whitespace and Unicode control, format or surrogate code points, in addition to the existing HTTPS-only, host, user-info, query, fragment and port restrictions.

This prevents invisible bidirectional or zero-width formatting characters from changing how a source URL is reviewed or copied. The rule applies before the source/dataset pair is accepted into the catalogue snapshot.

The host regression covers ordinary embedded spaces, newline, right-to-left override and zero-width space. It does not fetch providers or prove that a source is authentic; provenance still depends on the reviewed source registry, snapshot manifest and upstream evidence.
