"""Every Gym Leader's own Gym greets by the leader's friendship once nothing is owed (see include/notable_talk.h),
and the Gyms with a rematch seat offer the day's rematch right after that greeting (gym-leader-rematches.md)."""

import json
import re
import unittest
from pathlib import Path

GAME = Path(__file__).resolve().parents[2]
ROUTINES = GAME / "tools/wayfarer_world/routines.json"
MAPS = GAME / "data/maps"
# Wayfarer runs this Gym's script from a separate file instead of the map's scripts.inc.
SCRIPT_FILES = {"CinnabarIsland_Gym_Frlg": MAPS / "wayfarer_cinnabar_full_scripts.inc"}
# Giovanni leaves for good with the TM: his object is removed, so no post-battle line is left to wrap.
NO_POST_BATTLE_LINE = {"NOTABLE_TRAINER_GIOVANNI"}
# Leaders outside the simulated roster whose Gym still greets (one id for the pair; both objects share a script).
EXTRA = {"MossdeepCity_Gym": "NOTABLE_TRAINER_TATE_LIZA"}
# The day's rematch offer, where the Gym has one, sits between the greeting and the Gym's own line.
REMATCH_HOOK = "\tcall GymRematch_EventScript_TryOffer\n"
GREETING = re.compile(
    r"setvar VAR_0x8004, (NOTABLE_TRAINER_\w+)\n\tcall NotableTalk_EventScript_Greeting\n"
    r"(?:\tcall GymRematch_EventScript_TryOffer\n)?(?:#endif\n)?"
    r"\tmsgbox [^\n]+\n(?:#if IS_WAYFARER\n)?\tcall NotableTalk_EventScript_Farewell\n"
)


def gyms():
    for trainer in json.loads(ROUTINES.read_text())["trainers"]:
        if trainer.get("gym") and trainer["character"] not in NO_POST_BATTLE_LINE:
            yield trainer["gym"], trainer["character"]
    yield from EXTRA.items()


class GymTalkTests(unittest.TestCase):
    def test_each_leader_gym_greets_with_its_own_id(self):
        count = 0
        for gym, character in gyms():
            path = SCRIPT_FILES.get(gym, MAPS / gym / "scripts.inc")
            ids = set(GREETING.findall(path.read_text()))
            self.assertEqual(ids, {character}, f"{gym}: greeting ids {ids}, expected {character}")
            count += 1
        self.assertEqual(count, 23)

    def test_rematch_gyms_offer_after_the_greeting(self):
        # The wired seats of src/gym_rematch.c: Kanto's and Johto's Gyms on HNS maps, and Hoenn's.
        wired = {
            "NOTABLE_TRAINER_" + name
            for name in (
                "BROCK MISTY LT_SURGE ERIKA JANINE SABRINA "
                "FALKNER BUGSY WHITNEY MORTY CHUCK JASMINE PRYCE CLAIR "
                "ROXANNE BRAWLY WATTSON FLANNERY NORMAN WINONA TATE_LIZA JUAN"
            ).split()
        }
        seats = (GAME / "src/gym_rematch.c").read_text()
        # A held seat is wired but offers nowhere yet; its Gym keeps the hook, so wiring it back is the seat alone.
        wired_in_c = set(re.findall(r"^    (?:SEAT|HELD)\(\w+, (\w+),", seats, re.M))
        held_in_c = set(re.findall(r"^    HELD\(\w+, (\w+),", seats, re.M))
        self.assertEqual({"NOTABLE_TRAINER_" + name for name in wired_in_c}, wired)
        self.assertEqual(held_in_c, {"TATE_LIZA"})
        hooked = re.compile(
            r"setvar VAR_0x8004, (NOTABLE_TRAINER_\w+)\n\tcall NotableTalk_EventScript_Greeting\n" + re.escape(REMATCH_HOOK)
        )
        for gym, character in gyms():
            path = SCRIPT_FILES.get(gym, MAPS / gym / "scripts.inc")
            text = path.read_text()
            if character in wired:
                self.assertIn(character, hooked.findall(text), f"{gym}: no rematch offer after the greeting")
            else:
                self.assertNotIn(REMATCH_HOOK, text, f"{gym}: a rematch offer with no seat")

    def test_norman_offers_in_both_native_household_talks(self):
        # At home he is the player's father: no greeting, the offer first, in each of his post-badge talks.
        text = (MAPS / "PetalburgCity_Gym/scripts.inc").read_text()
        for label in (
            "PetalburgCity_Gym_EventScript_ShowDadGoingToKeepTrainingNative",
            "PetalburgCity_Gym_EventScript_ShowDadNoAmountOfTrainingIsEnoughNative",
        ):
            hook = re.search(
                re.escape(label) + r"::\n(?:\t@[^\n]*\n)*"
                r"\tsetvar VAR_0x8004, NOTABLE_TRAINER_NORMAN\n" + re.escape(REMATCH_HOOK),
                text,
            )
            self.assertIsNotNone(hook, f"{label}: no rematch offer")


if __name__ == "__main__":
    unittest.main()
