
    def test_rejects_embedded_whitespace_and_unicode_format_controls_in_source_urls(self):
        for url in (
            "https://example.com/feed with-space.tsv",
            "https://example.com/feed\\u202e.tsv",
            "https://example.com/feed\\u200b.tsv",
            "https://example.com/feed\\n.tsv",
        ):
            with self.subTest(url=url):
                data = self.valid_catalog()
                data["sources"][0]["url"] = url
                with self.assertRaisesRegex(ValueError, "must use HTTPS"):
                    validate_catalog(data)


class CatalogSnapshotDocumentationTests(unittest.TestCase):
    def test_public_snapshot_counts_and_provenance_match_docs(self):
        root = Path(__file__).resolve().parents[2]
        snapshot_path = root / "web" / "data" / "catalog.json"
        raw_snapshot = snapshot_path.read_bytes()
        snapshot = json.loads(raw_snapshot)
        games = snapshot["games"]
        releases = [release for game in games for release in game["releases"]]
        homebrew = sum(1 for release in releases if release["platform"] == "homebrew")
        digest = hashlib.sha256(raw_snapshot).hexdigest()

        manifest = (root / "docs" / "CATALOG-SNAPSHOT-MANIFEST.md").read_text(encoding="utf-8")
        self.assertIn(f"Schema version: `{snapshot['schemaVersion']}`", manifest)
        self.assertIn(f"Generated at (UTC): `{snapshot['generatedAt']}`", manifest)
        self.assertIn(f"| Games | **{len(games):,}** |", manifest)
        self.assertIn(f"| Releases | **{len(releases):,}** |", manifest)
        self.assertIn(f"| Homebrew entries | **{homebrew:,}** |", manifest)
        self.assertIn(f"SHA-256: `{digest}`", manifest)

        readme = (root / "README.md").read_text(encoding="utf-8")
        self.assertIn(f"| Canonical game records | **{len(games):,}** |", readme)
        self.assertIn(f"| Release records | **{len(releases):,}** |", readme)
        self.assertIn(f"| Vita + PSP homebrew entries | **{homebrew:,}** |", readme)
        self.assertIn("docs/CATALOG-SNAPSHOT-MANIFEST.md", readme)

        roadmap = (root / "docs" / "ROADMAP.md").read_text(encoding="utf-8")
        self.assertIn(f"**{len(games):,} games / {len(releases):,} releases**", roadmap)
        self.assertIn("CATALOG-SNAPSHOT-MANIFEST.md", roadmap)



if __name__ == "__main__":
    unittest.main()
