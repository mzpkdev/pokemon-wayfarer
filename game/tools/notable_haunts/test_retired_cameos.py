"""Wayfarer retires the HNS leader cameos and the Saffron Dojo rematch room: haunts stand in their place.

Each cameo object, and each of the rematch room's seats, keeps its place in Wayfarer's templates, so no later
object's local id shifts under an old save, but carries the retired flag, which always reads as set. No script
Wayfarer compiles shows a cameo, opens a Dojo seat, or fights or pays a leader in the rematch room, which is the
Dojo back room haunt; only its Battle Point shop row stays. The HNS build keeps all of it.
"""

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MAPS = ROOT / "data" / "maps"

# Each leader's cameo: its map and the flag that hides it.
CAMEOS = {
    "Brock": ("DiglettsCave_EntranceNorth_hns", "FLAG_HIDE_DIGLETT_BROCK"),
    "Misty": ("Route25_hns", "FLAG_HIDE_CAPE_MISTY"),
    "Lt. Surge": ("Route10_hns", "FLAG_HIDE_PLANT_SURGE"),
    "Erika": ("CeladonCity_hns", "FLAG_HIDE_FOUNTAIN_ERIKA"),
    "Janine": ("ReceptionGate_hns", "FLAG_HIDE_ROUTE22_JANINE"),
    "Sabrina": ("OlivineCity_PortOutside_hns", "FLAG_HIDE_OLIVINE_SABRINA"),
    "Falkner": ("CeladonCity_DepartmentStore_5F_hns", "FLAG_HIDE_CELADON_FALKNER"),
    "Bugsy": ("ViridianForest_hns", "FLAG_HIDE_VIRIDIAN_BUGSY"),
    "Whitney": ("GoldenrodCity_DepartmentStore_6F_hns", "FLAG_HIDE_DEPTSTORE_WHITNEY"),
    "Morty": ("BellchimeTrail_hns", "FLAG_HIDE_BELLCHIME_MORTY"),
    "Jasmine": ("OlivineCity_Cafe_hns", "FLAG_HIDE_CAFE_JASMINE"),
    "Pryce": ("LakeOfRage_hns", "FLAG_HIDE_LAKE_PRYCE"),
    "Clair": ("DragonsDen_Cavern_hns", "FLAG_HIDE_DEN_CLAIR"),
}
CAMEO_FLAGS = {flag for _, flag in CAMEOS.values()}
# Objects each cameo map already left out of Wayfarer before the cameos retired. Retiring adds none, so every
# object keeps the local id an old save's templates hold.
EXCLUDED_BEFORE = {"Route10_hns": 1}
RETIRED_FLAG = "FLAG_WAYFARER_RETIRED_OBJECT"
# Maps Wayfarer doesn't build: it uses FRLG Cinnabar, so HNS Cinnabar and its Blaine cameo never load.
NOT_IN_WAYFARER = {"CinnabarIsland_hns"}
DOJO_ROOM = "SaffronCity_FightingDojoVIP_hns"


def wayfarer_lines(text):
    """The lines a Wayfarer build may assemble. Only `IS_WAYFARER` and `!IS_WAYFARER` are resolved: a branch
    they rule out is dropped, and any other condition (an `IS_WAYFARER && X` branch, its `#else`, an `#elif`)
    may be compiled, so its lines are checked too."""
    def resolve(cond):
        cond = cond.strip()
        if cond == "!IS_WAYFARER":
            return False
        if cond == "IS_WAYFARER":
            return True
        return None

    out, stack = [], []  # each frame: [this branch compiled?, an earlier branch compiled?]
    for line in text.splitlines():
        directive = line.strip()
        if directive.startswith("#ifdef") or directive.startswith("#ifndef"):
            stack.append([None, None])
            continue
        if directive.startswith("#if"):
            state = resolve(directive[3:])
            stack.append([state, state])
            continue
        if directive.startswith("#elif") or directive.startswith("#else"):
            frame = stack[-1]
            if frame[1] is True:
                frame[0] = False
            else:
                state = resolve(directive[5:]) if directive.startswith("#elif") else True
                frame[0] = None if frame[1] is None and state is not False else state
                frame[1] = True if state is True and frame[1] is False else (None if state is not False else frame[1])
            continue
        if directive.startswith("#endif"):
            stack.pop()
            continue
        if all(state is not False for state, _ in stack):
            out.append(line)
    return out


class RetiredCameosTest(unittest.TestCase):
    def test_every_cameo_object_is_kept_hidden_in_wayfarer(self):
        for leader, (map_name, flag) in CAMEOS.items():
            with self.subTest(leader=leader):
                objects = json.loads((MAPS / map_name / "map.json").read_text())["object_events"]
                cameo = [o for o in objects if o.get("flag") == flag]
                self.assertEqual(len(cameo), 1)
                self.assertNotIn("wayfarer_exclude", cameo[0])
                self.assertEqual(cameo[0].get("wayfarer_flag"), RETIRED_FLAG)
                self.assertEqual(cameo[0].get("wayfarer_script"), "0x0")

    def test_retiring_a_cameo_shifts_no_local_id(self):
        for map_name in sorted({map_name for map_name, _ in CAMEOS.values()}):
            with self.subTest(map=map_name):
                objects = json.loads((MAPS / map_name / "map.json").read_text())["object_events"]
                excluded = sum(1 for o in objects if o.get("wayfarer_exclude") or o.get("wayfarer_only"))
                self.assertEqual(excluded, EXCLUDED_BEFORE.get(map_name, 0))

    def test_no_script_sets_or_clears_the_retired_flag(self):
        for path in sorted(MAPS.glob("*/scripts.inc")) + sorted((ROOT / "data" / "scripts").glob("*.inc")):
            with self.subTest(path=path.name):
                self.assertNotIn(RETIRED_FLAG, path.read_text())

    def test_no_wayfarer_script_shows_a_cameo_or_opens_a_dojo_seat(self):
        shows = re.compile(r"clearflag (" + "|".join(sorted(CAMEO_FLAGS)) + r")\b")
        opens = re.compile(r"clearflag FLAG_HIDE_DOJO_\w+")
        for path in sorted(MAPS.glob("*/scripts.inc")):
            if path.parent.name in NOT_IN_WAYFARER:
                continue
            for line in wayfarer_lines(path.read_text()):
                with self.subTest(map=path.parent.name, line=line.strip()):
                    self.assertIsNone(shows.search(line))
                    self.assertIsNone(opens.search(line))

    def test_the_dojo_back_room_keeps_only_its_battle_point_shop(self):
        # The room is a haunt in Wayfarer: its seats, their POKeMON, the nurse and the clerk are retired (kept, so
        # the shop row keeps its local ids, but never shown), and only the Battle Point exchange clerks and move
        # tutors stay.
        shop = ("BattleFrontier_ExchangeServiceCorner_", "TrainerHill_Courtyard_")
        objects = json.loads((MAPS / DOJO_ROOM / "map.json").read_text())["object_events"]
        self.assertFalse([o for o in objects if o.get("wayfarer_exclude") or o.get("wayfarer_only")])
        retired = [o for o in objects if o.get("wayfarer_flag") == RETIRED_FLAG]
        self.assertTrue(all(o.get("wayfarer_script") == "0x0" for o in retired))
        kept = [o["script"] for o in objects if o.get("wayfarer_flag") != RETIRED_FLAG]
        self.assertEqual(len(kept), 10)
        self.assertTrue(all(script.startswith(shop) for script in kept), kept)

    def test_no_wayfarer_script_pays_a_dojo_rematch(self):
        lines = wayfarer_lines((MAPS / DOJO_ROOM / "scripts.inc").read_text())
        for line in lines:
            with self.subTest(line=line.strip()):
                self.assertNotRegex(line, r"\b(trainerbattle\w*|givebp|callnative SyncBlueDojoVisibility)\b")

    def test_the_resolver_drops_hns_only_blocks(self):
        text = "a\n#if !IS_WAYFARER\nb\n#else\nc\n#endif\n#if IS_WAYFARER && X\nd\n#endif\n#if FOO\ne\n#endif\n"
        self.assertEqual(wayfarer_lines(text), ["a", "c", "d", "e"])

    def test_the_resolver_keeps_branches_it_cannot_rule_out(self):
        text = ("#if IS_WAYFARER && X\na\n#else\nb\n#endif\n"
                "#if IS_WAYFARER\nc\n#elif FOO\nd\n#else\ne\n#endif\n"
                "#if !IS_WAYFARER\nf\n#elif FOO\ng\n#else\nh\n#endif\n"
                "#if !IS_WAYFARER\ni\n#elif IS_WAYFARER\nj\n#else\nk\n#endif\n")
        self.assertEqual(wayfarer_lines(text), ["a", "b", "c", "g", "h", "j"])


if __name__ == "__main__":
    unittest.main()
