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
    # "come back", "back again". Holding back is no visit, nor a visit still to come ("when you come back").
    r"(?<!hold )(?<!when you come )\bback\b",
    r"\breturn(s|ed)?\b",
    r"\bsince\b",
    r"\blast (met|battled|time)\b",
    r"\bat last\b",
    r"\b(would|you'd|you would) come\b",
    r"\bsee you\b",
    r"\bcome a long way\b",
    r"\bbeen a while\b",
    r"\blong time\b",
    r"\b(have|I've|you've) (grown|become)\b",  # growth the leader watched happen
    r"\b(I've|I have) been\b",  # "I've been training (busy) …": time spent apart
]
# A second battle: true right after the badge battle too, but only allowed where a leader's voice needs it.
SECOND_BATTLE_PHRASES = [r"\bagain\b", r"\bonce more\b"]
SECOND_BATTLE = {"CLAIR", "WINONA", "TATE_LIZA"}
# Texts shown in place of an offer, at the same talk (GymRematch_BufferOffer): the native Hoenn household's father
# line, for Norman's visitor offer, and Tate & Liza's need-two line, when the party can't field a double.
OFFER_STAND_INS = [
    ("NORMAN", "PetalburgCity_Gym_Text_NormanRematchOffer"),
    ("TATE_LIZA", "MossdeepCity_Gym_Text_TateAndLizaRematchNeedTwoMons"),
]
FATHER_OFFER = OFFER_STAND_INS[0]
# The build's conditionals (Wayfarer on HNS); a text behind any other condition fails loudly.
CONDITIONS = {"IS_WAYFARER": True, "IS_HNS": True, "IS_FRLG": False}


def script_texts():
    """Each label's raw lines, up to the next label."""
    texts = {}
    for path in [*MAPS.glob("*/scripts.inc"), *MAPS.glob("*.inc")]:
        label = None
        for line in path.read_text().splitlines():
            match = re.match(r"(\w+)::?$", line)
            if match:
                label = match.group(1)
                texts[label] = (path, [])
            elif label is not None:
                texts[label][1].append(line)
    return texts


def text_of(label, path, lines):
    """The label's text as the build shows it: every .string up to the "$", through #if branches. Anything it can't
    read (another directive, a space indent, no "$") is an error, never a shorter text."""
    where, text, taking = f"{label} ({path.name})", [], [True]
    for line in lines:
        if line.startswith("#if "):
            condition = line[4:].strip()
            if condition not in CONDITIONS:
                raise ValueError(f"{where}: unknown condition {line!r}")
            taking.append(taking[-1] and CONDITIONS[condition])
        elif line.strip() == "#else":
            taking[-1] = taking[-2] and not taking[-1]
        elif line.strip() == "#endif":
            taking.pop()
        elif not line.strip() or line.lstrip().startswith("@"):
            continue
        elif line.startswith('\t.string "') and line.endswith('"'):
            if taking[-1]:
                text.append(line[len('\t.string "'):-1])
                if text[-1].endswith("$"):
                    return "".join(text)
        else:
            raise ValueError(f"{where}: can't read {line!r}")
    raise ValueError(f"{where}: no closing $")


def offers():
    seats = SEATS.read_text()
    found = [seat for seat in re.findall(r"SEAT\((\w+), \w+, \w+, (\w+), \w+\)", seats) if seat[1] != "offer"]
    found += [stand_in for stand_in in OFFER_STAND_INS if stand_in[1] in seats]
    return found


class RematchOfferTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.texts = script_texts()
        cls.offers = offers()

    def text(self, label):
        self.assertIn(label, self.texts, f"{label}: no such label in data/maps")
        return text_of(label, *self.texts[label])

    def test_every_wired_seat_has_an_offer(self):
        self.assertGreaterEqual(len(self.offers), 24)
        for stand_in in OFFER_STAND_INS:
            self.assertIn(stand_in, self.offers)

    def test_a_text_it_cant_read_fails_loudly(self):
        path = Path("x.inc")
        self.assertEqual(text_of("A", path, ['\t.string "Hi\\n"', "#if IS_WAYFARER", '\t.string "W$"', "#else",
                                             '\t.string "F$"', "#endif"]), "Hi\\nW$")
        for lines in (['\t.string "Hi\\n"'], ['    .string "Hi$"'], ["#if IS_OTHER", '\t.string "Hi$"', "#endif"],
                      ['\t.string "Hi\\n"', "\tmsgbox Text"]):
            with self.assertRaises(ValueError, msg=lines):
                text_of("A", path, lines)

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
        allowed = {character for character, _ in self.offers if character in SECOND_BATTLE}
        self.assertEqual(allowed, SECOND_BATTLE)
        for character in allowed:
            words = " ".join(re.sub(r"\\[npl]", " ", self.text(label)) for who, label in self.offers if who == character)
            self.assertTrue(any(re.search(phrase, words, re.I) for phrase in SECOND_BATTLE_PHRASES), character)

    def test_every_offer_line_fits_the_message_box(self):
        widths = generate.glyph_widths()
        for character, label in self.offers:
            for line in re.split(r"\\[npl]|\$", self.text(label)):
                pixels = generate.text_pixels(line, widths)
                self.assertLessEqual(pixels, generate.MESSAGE_LINE_PIXELS, f"{character}: {line!r} is {pixels} px")


if __name__ == "__main__":
    unittest.main()
