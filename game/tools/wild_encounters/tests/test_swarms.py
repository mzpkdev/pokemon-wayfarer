"""Daily swarm lists: the shipped data is sound and the checker catches each broken rule."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "v2"))
import swarms  # noqa: E402
import v2_emit  # noqa: E402


class SwarmTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.data = v2_emit._json(swarms.DATA)

    def errors_with(self, region, pair):
        data = {name: list(pairs) for name, pairs in self.data.items()}
        data[region] = data[region] + [pair]
        return swarms.check(data)

    def test_shipped_lists_are_sound(self):
        self.assertEqual(swarms.check(self.data), [])

    def test_every_swarm_is_a_visitor_or_a_local_rarity(self):
        _, tables, meta = v2_emit.load()
        lines = v2_emit.Lines(v2_emit._json(v2_emit.DATA_DIR / "species.json"))
        every, _ = swarms.line_shares(tables, meta, lines)
        visitors = sum(lines.root(cap) not in every[region] for region, pairs in self.data.items() for _, cap in pairs)
        total = sum(len(pairs) for pairs in self.data.values())
        # About two in three swarms are visitors (the daily swarms spec, "The lists").
        self.assertGreater(visitors * 100 // total, 60)
        self.assertLess(visitors * 100 // total, 75)

    def test_a_safari_zone_counts_for_its_region(self):
        _, _, meta = v2_emit.load()
        self.assertEqual(swarms.region_of("MAP_FUCHSIA_CITY_SAFARI_ZONE_BEACH_HNS", meta), "Kanto")
        self.assertEqual(swarms.region_of("MAP_SAFARI_ZONE_NORTH", meta), "Hoenn")
        self.assertEqual(swarms.region_of("MAP_NATIONAL_PARK_BUG_CONTEST_HNS:TUESDAY", meta), "Johto")

    def test_each_rule_is_enforced(self):
        for region, pair, message in (
            ("Kanto", ["MAP_ROUTE1_HNS", "PIDGEOT"], "already lives there"),
            ("Kanto", ["MAP_ROUTE29_HNS", "TANGELA"], "the map is in Johto"),
            ("Kanto", ["MAP_PALLET_TOWN_HNS", "TANGELA"], "no land table"),
            ("Kanto", ["MAP_ROUTE1_HNS", "KANGASKHAN"], "isn't allowed in Road"),
            ("Kanto", ["MAP_ROUTE1_HNS", "ARCANINE"], "non-level evolution"),
            ("Kanto", ["MAP_ROUTE1_HNS", "LINOONE"], "listed twice"),
            ("Kanto", ["MAP_ROUTE1_HNS", "DODRIO"], "too common to swarm there"),
            ("Sinjoh", ["MAP_ROUTE50_HNS", "ABSOL"], "a visitor can't be a prowler"),
            ("Kanto", ["MAP_ROUTE1_HNS", "EMOLGA"], "a visitor must be common at home"),
            ("Johto", ["MAP_ROUTE29_HNS", "SPRITZEE"], "too common to swarm there"),
            ("Sevii", ["MAP_ONE_ISLAND_KINDLE_ROAD", "SPRITZEE"], "a visitor must be common at home"),
            ("Kanto", ["MAP_ROUTE1_HNS", "NOT_A_MON"], "unknown species"),
        ):
            with self.subTest(pair=pair):
                self.assertTrue(any(message in error for error in self.errors_with(region, pair)), self.errors_with(region, pair))


if __name__ == "__main__":
    unittest.main()
