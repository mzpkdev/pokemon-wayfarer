"""Wayfarer retires the HNS leader cameos: haunts stand in their place.

Each cameo object is left out of the Wayfarer ROM, and no script Wayfarer compiles shows a cameo or opens a
leader's Saffron Dojo seat. The HNS build keeps both.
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
# Maps Wayfarer doesn't build: it uses FRLG Cinnabar, so HNS Cinnabar and its Blaine cameo never load.
NOT_IN_WAYFARER = {"CinnabarIsland_hns"}


def wayfarer_lines(text):
    """The lines a Wayfarer build assembles: `#if` blocks on IS_WAYFARER are resolved, and any other
    condition counts as compiled, so a line under it is checked too."""
    out, stack = [], []
    for line in text.splitlines():
        directive = line.strip()
        if directive.startswith("#if"):
            cond = directive[3:].strip()
            if cond == "!IS_WAYFARER":
                stack.append(False)
            elif cond == "IS_WAYFARER" or cond.startswith("IS_WAYFARER &&"):
                stack.append(True)
            else:
                stack.append(None)
            continue
        if directive.startswith("#else"):
            stack[-1] = None if stack[-1] is None else not stack[-1]
            continue
        if directive.startswith("#endif"):
            stack.pop()
            continue
        if all(state is not False for state in stack):
            out.append(line)
    return out


class RetiredCameosTest(unittest.TestCase):
    def test_every_cameo_object_is_left_out_of_wayfarer(self):
        for leader, (map_name, flag) in CAMEOS.items():
            with self.subTest(leader=leader):
                objects = json.loads((MAPS / map_name / "map.json").read_text())["object_events"]
                cameo = [o for o in objects if o.get("flag") == flag]
                self.assertEqual(len(cameo), 1)
                self.assertIs(cameo[0].get("wayfarer_exclude"), True)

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

    def test_the_resolver_drops_hns_only_blocks(self):
        text = "a\n#if !IS_WAYFARER\nb\n#else\nc\n#endif\n#if IS_WAYFARER && X\nd\n#endif\n#if FOO\ne\n#endif\n"
        self.assertEqual(wayfarer_lines(text), ["a", "c", "d", "e"])


if __name__ == "__main__":
    unittest.main()
