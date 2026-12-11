"""Guard: each notable trainer's first encounter alias is their own League encounter, of their own class.

GetNotableTrainerEncounterForCharacter returns the first alias, and a spar, the walk partner, a swap, and a haunt
quest's prize-money fallback take the trainer's class, name, and picture from it. A namesake listed first (Emerald's
School Kid Karen, the Triathlete Jasmine) would put the wrong class in all of them, so the class is pinned here.
The ROM test build carries the test trainer table, so this reads the trainer data sources instead.
"""

import json
import re
import unittest
from pathlib import Path

GAME = Path(__file__).resolve().parents[2]
CATALOG = GAME / "tools/notable_trainers/catalog.json"
DATA = GAME / "src/data"

EXPECTED = {
    "brock": "TRAINER_CLASS_LEADER_KANTO_HNS",
    "misty": "TRAINER_CLASS_LEADER_KANTO_HNS",
    "lt-surge": "TRAINER_CLASS_LEADER_KANTO_HNS",
    "erika": "TRAINER_CLASS_LEADER_KANTO_HNS",
    "janine": "TRAINER_CLASS_LEADER_KANTO_HNS",
    "sabrina": "TRAINER_CLASS_LEADER_KANTO_HNS",
    "blaine": "TRAINER_CLASS_LEADER_KANTO_HNS",
    "giovanni": "TRAINER_CLASS_LEADER_FRLG",
    "blue": "TRAINER_CLASS_CHAMPION_FRLG",
    "lorelei": "TRAINER_CLASS_ELITE_FOUR_FRLG",
    "bruno": "TRAINER_CLASS_ELITE_FOUR_FRLG",
    "agatha": "TRAINER_CLASS_ELITE_FOUR_FRLG",
    "koga": "TRAINER_CLASS_ELITE_FOUR_HNS",
    "lance": "TRAINER_CLASS_ELITE_FOUR_FRLG",
    "falkner": "TRAINER_CLASS_LEADER_HNS",
    "bugsy": "TRAINER_CLASS_LEADER_HNS",
    "whitney": "TRAINER_CLASS_LEADER_HNS",
    "morty": "TRAINER_CLASS_LEADER_HNS",
    "chuck": "TRAINER_CLASS_LEADER_HNS",
    "jasmine": "TRAINER_CLASS_LEADER_HNS",
    "pryce": "TRAINER_CLASS_LEADER_HNS",
    "clair": "TRAINER_CLASS_LEADER_HNS",
    "will": "TRAINER_CLASS_ELITE_FOUR_HNS",
    "karen": "TRAINER_CLASS_ELITE_FOUR_HNS",
    "roxanne": "TRAINER_CLASS_LEADER",
    "brawly": "TRAINER_CLASS_LEADER",
    "wattson": "TRAINER_CLASS_LEADER",
    "flannery": "TRAINER_CLASS_LEADER",
    "norman": "TRAINER_CLASS_LEADER",
    "winona": "TRAINER_CLASS_LEADER",
    "tate-liza": "TRAINER_CLASS_LEADER",
    "juan": "TRAINER_CLASS_LEADER",
    "sidney": "TRAINER_CLASS_ELITE_FOUR",
    "phoebe": "TRAINER_CLASS_ELITE_FOUR",
    "glacia": "TRAINER_CLASS_ELITE_FOUR",
    "drake": "TRAINER_CLASS_ELITE_FOUR",
    "wallace": "TRAINER_CLASS_CHAMPION",
    "steven": "TRAINER_CLASS_RIVAL",
}


def trainer_classes():
    """Each trainer ID's class, from the .party sources and the hand-written trainer tables."""
    classes = {}
    for party in sorted(DATA.glob("trainers*.party")):
        trainer = None
        for line in party.read_text(encoding="utf-8").splitlines():
            header = re.match(r"=== (TRAINER_\w+) ===", line)
            if header:
                trainer = header.group(1)
            elif trainer and line.startswith("Class:"):
                name = line.split(":", 1)[1].strip()
                classes.setdefault(trainer, "TRAINER_CLASS_" + re.sub(r"\W+", "_", name).upper())
                trainer = None
    for table in sorted(DATA.glob("trainers_wayfarer_*.h")):
        if table.with_suffix(".party").exists():
            continue
        trainer = None
        for line in table.read_text(encoding="utf-8").splitlines():
            header = re.match(r"\s*\[(TRAINER_\w+)\]\s*=", line)
            if header:
                trainer = header.group(1)
            field = re.search(r"\.trainerClass\s*=\s*(TRAINER_CLASS_\w+)", line)
            if field and trainer:
                classes.setdefault(trainer, field.group(1))
                trainer = None
    return classes


class FirstAliasClassTest(unittest.TestCase):
    def test_first_alias_is_the_league_encounter_of_the_expected_class(self):
        trainers = json.loads(CATALOG.read_text(encoding="utf-8"))["trainers"]
        classes = trainer_classes()
        self.assertEqual(sorted(t["slug"] for t in trainers), sorted(EXPECTED))
        for trainer in trainers:
            first = trainer["encounterIds"][0]
            with self.subTest(trainer=trainer["slug"]):
                self.assertEqual(first, trainer["league"]["sourceTrainerId"])
                self.assertEqual(classes.get(first), EXPECTED[trainer["slug"]])


if __name__ == "__main__":
    unittest.main()
