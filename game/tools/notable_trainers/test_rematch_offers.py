"""Every Gym rematch offer reads true in every state it can show in (gym-leader-rematches.md, Lines).

The offer can come right after the badge battle, in the same visit, and also days later. So no offer may assume a
previous visit or time passed since the badge: no "back again", "I sensed your return", "since our battle", "at
last". A second battle is always true, so "again" in that sense is allowed for the leaders in SECOND_BATTLE only.
"""

import re
import unittest
from pathlib import Path

import generate

GAME = Path(__file__).resolve().parents[2]
MAPS = GAME / "data/maps"
SEATS = GAME / "src/gym_rematch.c"

# Phrases that assume the player left and came back, or that time passed since the badge battle.
PREVIOUS_VISIT = [
    r"(?<!hold )\bback\b",  # "come back", "back again"; holding back is no visit
    r"\breturn(s|ed)?\b",
    r"\bsince\b",
    r"\blast (met|battled|time)\b",
    r"\bat last\b",
    r"\bwould come\b",
    r"\bsee you\b",
    r"\bcome a long way\b",
    r"\bI've been\b",  # "I've been training (busy) …": time spent apart
]
# A second battle: true right after the badge battle too, but only allowed where a leader's voice needs it.
SECOND_BATTLE_PHRASES = [r"\bagain\b", r"\bonce more\b"]
SECOND_BATTLE = {"CLAIR", "WINONA", "TATE_LIZA"}
# The native Hoenn household's father line, which replaces Norman's visitor offer (GymRematch_BufferOffer).
FATHER_OFFER = ("NORMAN", "PetalburgCity_Gym_Text_NormanRematchOffer")


def script_texts():
    texts = {}
    for path in [*MAPS.glob("*/scripts.inc"), *MAPS.glob("*.inc")]:
        for match in re.finditer(r'^(\w+)::?\n((?:\t\.string "[^\n]*\n)+)', path.read_text(), re.M):
            texts[match.group(1)] = "".join(re.findall(r'\.string "(.*)"', match.group(2)))
    return texts


def offers():
    seats = SEATS.read_text()
    found = [seat for seat in re.findall(r"SEAT\((\w+), \w+, \w+, (\w+), \w+\)", seats) if seat[1] != "offer"]
    if FATHER_OFFER[1] in seats:
        found.append(FATHER_OFFER)
    return found


class RematchOfferTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.texts = script_texts()
        cls.offers = offers()

    def text(self, label):
        self.assertIn(label, self.texts, f"{label}: no .string text in data/maps")
        return self.texts[label]

    def test_every_wired_seat_has_an_offer(self):
        self.assertGreaterEqual(len(self.offers), 24)
        self.assertIn(FATHER_OFFER, self.offers)

    def test_no_offer_assumes_a_previous_visit(self):
        for character, label in self.offers:
            words = re.sub(r"\\[npl]", " ", self.text(label))
            for phrase in PREVIOUS_VISIT:
                self.assertIsNone(re.search(phrase, words, re.I), f"{character} ({label}): {phrase!r} in {words!r}")
            if character not in SECOND_BATTLE:
                for phrase in SECOND_BATTLE_PHRASES:
                    self.assertIsNone(re.search(phrase, words, re.I), f"{character} ({label}): {phrase!r} in {words!r}")

    def test_the_second_battle_allowlist_is_used(self):
        # Each allowlisted leader's offer does say "again" or "once more", so the list never outlives its need.
        allowed = {character: label for character, label in self.offers if character in SECOND_BATTLE}
        self.assertEqual(set(allowed), SECOND_BATTLE)
        for character, label in allowed.items():
            words = re.sub(r"\\[npl]", " ", self.text(label))
            self.assertTrue(any(re.search(phrase, words, re.I) for phrase in SECOND_BATTLE_PHRASES), character)

    def test_every_offer_line_fits_the_message_box(self):
        widths = generate.glyph_widths()
        for character, label in self.offers:
            for line in re.split(r"\\[npl]|\$", self.text(label)):
                pixels = generate.text_pixels(line, widths)
                self.assertLessEqual(pixels, generate.MESSAGE_LINE_PIXELS, f"{character}: {line!r} is {pixels} px")


if __name__ == "__main__":
    unittest.main()
