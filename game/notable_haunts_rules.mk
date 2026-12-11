# Notable haunts: the haunt catalog (tools/notable_haunts, roadmap notable-haunts.md). The generated headers are
# committed; the audit checks the catalog's tags and that the headers are current. Its map checks read the Wayfarer
# map version's mapjson outputs, so on that version the test depends on them and fails rather than skip.

.PHONY: notable-haunts-audit notable-haunts-test
notable-haunts-audit:
	PYTHONDONTWRITEBYTECODE=1 python3 tools/notable_haunts/generate.py --check

ifeq ($(MAP_VERSION),wayfarer)
notable-haunts-test: $(MAP_EVENTS) $(MAP_CONNECTIONS) $(MAP_HEADERS) $(MAPS_DIR)/groups.inc $(INCLUDECONSTS_OUTDIR)/map_groups.h $(MAP_VERSION_STAMP)
notable-haunts-test: NOTABLE_HAUNTS_REQUIRE_MAPS := 1
endif
notable-haunts-test:
	NOTABLE_HAUNTS_REQUIRE_MAPS=$(NOTABLE_HAUNTS_REQUIRE_MAPS) PYTHONDONTWRITEBYTECODE=1 python3 -m unittest discover -s tools/notable_haunts -p 'test_*.py' -q
