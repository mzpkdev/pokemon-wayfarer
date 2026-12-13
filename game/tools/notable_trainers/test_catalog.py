"""Reject authored content that the runtime or pool rules cannot accept."""

import copy
import json
import unittest

import generate


class CatalogValidationTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.catalog = json.loads(generate.CATALOG.read_text())

    def with_pool(self, pool):
        catalog = copy.deepcopy(self.catalog)
        catalog["trainers"][0]["movePool"] = pool
        return catalog

    def test_current_catalog(self):
        generate.validate(self.catalog)

    def without_natures(self):
        catalog = copy.deepcopy(self.catalog)
        for trainer in catalog["trainers"]:
            for slot in trainer["roster"]:
                slot["nature"] = None
        return catalog

    def test_authored_nature_reaches_generated_roster(self):
        catalog = self.without_natures()
        slot = catalog["trainers"][0]["roster"][0]
        for nature in ("Adamant", "Hardy"):
            with self.subTest(nature=nature):
                slot["nature"] = nature
                generate.validate(catalog)
                _, table, _ = generate.generate(catalog)
                self.assertIn(f".nature = NATURE_{nature.upper()}", table)

    def test_unset_nature_preserves_constructor_default(self):
        catalog = self.without_natures()
        slot = catalog["trainers"][0]["roster"][0]
        slot["nature"] = None
        expected = generate.generate(catalog)
        del slot["nature"]
        generate.validate(catalog)
        self.assertEqual(generate.generate(catalog), expected)
        self.assertNotIn(".nature =", expected[1])

    def test_invalid_nature_is_rejected(self):
        for nature in ("Unknown", "Random", "May Synchronize", "", 0, True):
            with self.subTest(nature=nature), self.assertRaisesRegex(ValueError, "unknown nature"):
                catalog = copy.deepcopy(self.catalog)
                catalog["trainers"][0]["roster"][0]["nature"] = nature
                generate.validate(catalog)

    def test_runtime_pool_capacity(self):
        pool = [{"move": "Bind"}] * 32
        generate.validate(self.with_pool(pool))
        with self.assertRaisesRegex(ValueError, "1..32 entries"):
            generate.validate(self.with_pool(pool + [{"move": "Bind"}]))

    def test_from_level_is_explicit_integer_in_range(self):
        for value in (0, -1, 101, True, 1.5, "20", None):
            with self.subTest(value=value), self.assertRaisesRegex(ValueError, "fromLevel"):
                generate.validate(self.with_pool([{"move": "Bind", "fromLevel": value}]))
        for entry in ({"move": "Bind"}, {"move": "Bind", "fromLevel": 1},
                      {"move": "Bind", "fromLevel": 100}):
            generate.validate(self.with_pool([entry]))

    def test_multiple_frustration_categories(self):
        with self.assertRaisesRegex(ValueError, "at most one frustration category"):
            generate.validate(self.with_pool([{"move": "Bind"}, {"move": "Hypnosis"}]))

    def test_evasion_cannot_pair_with_toxic(self):
        for move in ("Toxic", "Toxic Spikes"):
            with self.subTest(move=move), self.assertRaisesRegex(ValueError, "never pairs"):
                generate.validate(self.with_pool([{"move": "Double Team"}, {"move": move}]))

    def test_move_name_normalization_does_not_bypass_pool_rules(self):
        with self.assertRaisesRegex(ValueError, "never pairs"):
            generate.validate(self.with_pool([{"move": "Double-Team"}, {"move": "toxic"}]))

    def test_secondary_effects_and_same_category_are_allowed(self):
        generate.validate(self.with_pool([{"move": move} for move in
                          ("Hypnosis", "Yawn", "Hurricane", "Muddy Water", "Toxic")]))

    def test_none_is_not_a_move(self):
        with self.assertRaisesRegex(ValueError, "invalid move pool"):
            generate.validate(self.with_pool([{"move": "None"}]))

    def with_voice(self, **changes):
        catalog = copy.deepcopy(self.catalog)
        catalog["trainers"][0]["voice"].update(changes)
        return catalog

    def test_every_trainer_has_all_fifteen_voice_bits(self):
        self.assertEqual(len(generate.VOICE_BITS), 15)
        for trainer in self.catalog["trainers"]:
            self.assertEqual(set(trainer["voice"]), set(generate.VOICE_BITS), trainer["name"])
            self.assertIn("{PLAYER}", trainer["voice"]["heard"], trainer["name"])

    def test_voice_bits_are_complete_and_printable(self):
        with self.assertRaisesRegex(ValueError, "exactly"):
            catalog = copy.deepcopy(self.catalog)
            del catalog["trainers"][0]["voice"]["bye"]
            generate.validate(catalog)
        with self.assertRaisesRegex(ValueError, "must address"):
            generate.validate(self.with_voice(heard="Hello there."))
        with self.assertRaisesRegex(ValueError, "only"):
            generate.validate(self.with_voice(meet="I'm from {LOCAL}!"))
        generate.validate(self.with_voice(ask="Hey! {ACE} wants a word.", quirk="{BUDDY} and {ACE}!"))
        with self.assertRaisesRegex(ValueError, "charmap"):
            generate.validate(self.with_voice(meet="*Poof!*"))

    def test_again_can_play_immediately_after_a_badge_battle(self):
        for line in ("Hah! Back again! You're getting to be a familiar face!",
                     "Ah, hello again. I'm glad to see you back.",
                     "Oh, hello again! Good to see you back.",
                     "I sensed your return.", "You've returned!", "Last time...",
                     "I missed you!", "It's been a while.", "Missed ya!", "It's been ages!"):
            with self.subTest(line=line), self.assertRaisesRegex(ValueError, "voice again must not assume"):
                generate.validate(self.with_voice(again=line))

    def test_again_allows_back_without_a_previous_visit(self):
        for line in ("I've got your back!", "Back-to-back battles!", "Back to training!",
                     "I won't hold back.", "I'll be here when you come back."):
            with self.subTest(line=line):
                generate.validate(self.with_voice(again=line))

    def test_voice_must_fit_one_message_box(self):
        with self.assertRaisesRegex(ValueError, "one message box"):
            # 69 characters, within the length rule, but too wide in pixels.
            generate.validate(self.with_voice(meet=" ".join(["===="] * 14)[:69]))

    def test_voice_breaks_keep_every_word(self):
        widths = generate.glyph_widths()
        for trainer in self.catalog["trainers"]:
            for bit, text in trainer["voice"].items():
                (box,) = generate.wrap_voice(text, widths)
                self.assertEqual(" ".join(box).split(), text.split(), f"{trainer['name']} {bit}")
                for line in box:
                    self.assertLessEqual(generate.text_pixels(line, widths), generate.MESSAGE_LINE_PIXELS)

    def test_generated_voices_use_the_buddy_variable_and_line_breaks(self):
        voices = generate.generate_voices(self.catalog)
        self.assertIn("{STR_VAR_1}", voices)
        self.assertNotIn("{BUDDY}", voices)
        self.assertIn("\\n", voices)
        contacts = sum("phone" in t for t in self.catalog["trainers"])
        self.assertEqual(voices.count("_(\""),
                         len(self.catalog["trainers"]) * len(generate.VOICE_BITS) + contacts * len(generate.PHONE_BITS))

    def test_every_contact_has_phone_lines_and_tate_liza_none(self):
        # The game treats everyone but Tate & Liza as a possible contact (notable_phone.c), so the trainers without
        # phone lines must be exactly them.
        self.assertEqual([t["slug"] for t in self.catalog["trainers"] if "phone" not in t], ["tate-liza"])
        for trainer in self.catalog["trainers"]:
            if trainer["league"]["enabled"]:
                self.assertEqual(set(trainer["phone"]), set(generate.PHONE_BITS), trainer["name"])
            else:
                self.assertNotIn("phone", trainer, trainer["name"])
        voices = generate.generate_voices(self.catalog)
        self.assertNotIn("TATE_LIZA_CALL", voices)
        self.assertIn(".callHello = sNotableVoice_BROCK_CALL_HELLO,", voices)

    def test_phone_lines_are_checked_and_fit_the_phone_box(self):
        catalog = copy.deepcopy(self.catalog)
        del catalog["trainers"][0]["phone"]
        with self.assertRaisesRegex(ValueError, "needs phone lines"):
            generate.validate(catalog)
        catalog = copy.deepcopy(self.catalog)
        del catalog["trainers"][0]["phone"]["bye"]
        with self.assertRaisesRegex(ValueError, "phone needs exactly"):
            generate.validate(catalog)
        catalog = copy.deepcopy(self.catalog)
        tate_liza = next(t for t in catalog["trainers"] if not t["league"]["enabled"])
        tate_liza["phone"] = dict(catalog["trainers"][0]["phone"])
        with self.assertRaisesRegex(ValueError, "gives no number"):
            generate.validate(catalog)
        # A line that fits the field box can still be too wide for the narrower phone box.
        widths = generate.glyph_widths()
        text = "Hey, {PLAYER}! " + " ".join(["mmmm"] * 12)
        self.assertEqual(len(generate.wrap_voice(text, widths)), 1)
        catalog = copy.deepcopy(self.catalog)
        catalog["trainers"][0]["phone"]["hello"] = text
        with self.assertRaisesRegex(ValueError, "phone hello does not fit"):
            generate.validate(catalog)
        for trainer in self.catalog["trainers"]:
            for bit, text in trainer.get("phone", {}).items():
                (box,) = generate.wrap_voice(text, widths, generate.PHONE_LINE_PIXELS)
                self.assertEqual(" ".join(box).split(), text.split(), f"{trainer['name']} {bit}")
                for line in box:
                    self.assertLessEqual(generate.text_pixels(line, widths), generate.PHONE_LINE_PIXELS)

    def test_item_is_only_in_gift_and_gift_always_names_it(self):
        with self.assertRaisesRegex(ValueError, "gift must name"):
            generate.validate(self.with_voice(gift="Take this."))
        with self.assertRaisesRegex(ValueError, "gift must name"):
            generate.validate(self.with_voice(praise="Nice! Have a {ITEM}."))
        catalog = copy.deepcopy(self.catalog)
        catalog["trainers"][0]["phone"]["hello"] = "Hi! Here's {ACE}."
        with self.assertRaisesRegex(ValueError, "phone hello may use only"):
            generate.validate(catalog)

    def test_voice_is_at_most_seventy_characters(self):
        # 71 narrow characters fit the box in pixels but break the authored length rule.
        line = "il " * 23 + "i"
        self.assertEqual(len(line), 70)
        self.assertEqual(len(generate.wrap_voice(line + "l", generate.glyph_widths())), 1)
        generate.validate(self.with_voice(ask=line))
        with self.assertRaisesRegex(ValueError, "longer than 70"):
            generate.validate(self.with_voice(ask=line + "l"))

    def test_gift_is_measured_with_the_longest_item_in_the_pool(self):
        # 60 characters of text: with POTION (6) the line is 66, with PEWTER CRUNCHIES (16) it is 76.
        gift = "Take this {ITEM}. " + "xx " * 15 + "and"
        catalog = self.with_voice(gift=gift)
        catalog["trainers"][0]["rewardPool"] = [{"item": "ITEM_POTION", "fromProgress": 0}]
        generate.validate(catalog)
        catalog["trainers"][0]["rewardPool"].append({"item": "ITEM_PEWTER_CRUNCHIES", "fromProgress": 0})
        with self.assertRaisesRegex(ValueError, "gift is longer than 70"):
            generate.validate(catalog)

    def test_generated_gift_and_ace_use_their_string_variables(self):
        catalog = self.with_voice(quirk="{ACE} is my pride.")
        voices = generate.generate_voices(catalog)
        self.assertIn('sNotableVoice_BROCK_GIFT[] = _("Take this {STR_VAR_2}.', voices)
        self.assertIn('sNotableVoice_BROCK_QUIRK[] = _("{STR_VAR_3} is my pride.");', voices)
        self.assertIn(".notReady = sNotableVoice_BROCK_NOT_READY,", voices)
        self.assertNotIn("{ITEM}", voices)
        self.assertNotIn("{ACE}", voices)

    def test_ace_is_only_in_haunt_bits(self):
        # The talk flow prints these six and fills only {BUDDY}, so {ACE} there would print a stale string.
        self.assertEqual(generate.TALK_FLOW_BITS, ("meet", "heard", "again", "hello", "close", "bye"))
        for bit in generate.TALK_FLOW_BITS:
            with self.subTest(bit=bit), self.assertRaisesRegex(ValueError, f"voice {bit} may use only"):
                generate.validate(self.with_voice(**{bit: "{PLAYER}! This is {ACE}."}))
        for bit in ("notYet", "news", "ask", "yes", "no", "notReady", "praise", "quirk"):
            with self.subTest(bit=bit):
                generate.validate(self.with_voice(**{bit: "Look at {ACE}!"}))
        generate.validate(self.with_voice(gift="{ACE} found this {ITEM}."))

    def test_tate_liza_alternate_halves_in_every_bit(self):
        catalog = copy.deepcopy(self.catalog)
        duo = next(t for t in catalog["trainers"] if t["slug"] == "tate-liza")
        duo["voice"]["yes"] = "TATE: Yay!"
        with self.assertRaisesRegex(ValueError, "alternate halves"):
            generate.validate(catalog)

    def with_rewards(self, pool):
        catalog = copy.deepcopy(self.catalog)
        catalog["trainers"][0]["rewardPool"] = pool
        return catalog

    def test_every_trainer_has_a_reward_pool(self):
        for trainer in self.catalog["trainers"]:
            self.assertTrue(5 <= len(trainer["rewardPool"]) <= 6, trainer["name"])
        _, table, _ = generate.generate(self.catalog)
        self.assertIn("{ITEM_PEWTER_CRUNCHIES, 0},\n    {ITEM_HARD_STONE, 0},\n    {ITEM_NONE, 40},", table)
        self.assertIn(".rewardPoolCount = ARRAY_COUNT(sNotableRewardPool_BROCK),", table)

    def test_reward_pool_holds_one_to_fifteen_entries(self):
        item = {"item": "ITEM_POTION", "fromProgress": 0}
        generate.validate(self.with_rewards([item] * 15))
        for pool in ([], [item] * 16, None):
            with self.subTest(size=None if pool is None else len(pool)), \
                    self.assertRaisesRegex(ValueError, "1..15 entries"):
                generate.validate(self.with_rewards(pool))

    def test_reward_items_exist_and_are_never_none(self):
        for item in ("ITEM_NONE", "ITEM_NOT_A_THING", "Potion"):
            with self.subTest(item=item), self.assertRaisesRegex(ValueError, "unknown reward item"):
                generate.validate(self.with_rewards([{"item": item, "fromProgress": 0}]))

    def test_reward_gates_are_whole_and_never_decrease(self):
        for gate in (-1, 1.5, "40", None, True):
            with self.subTest(gate=gate), self.assertRaisesRegex(ValueError, "whole number"):
                generate.validate(self.with_rewards([{"lesson": True, "fromProgress": gate}]))
        with self.assertRaisesRegex(ValueError, "never decrease"):
            generate.validate(self.with_rewards([{"item": "ITEM_POTION", "fromProgress": 50},
                                                 {"lesson": True, "fromProgress": 40}]))
        generate.validate(self.with_rewards([{"item": "ITEM_POTION", "fromProgress": 40},
                                             {"lesson": True, "fromProgress": 40}]))

    def test_reward_entry_is_an_item_or_a_lesson(self):
        for entry in ({"fromProgress": 0}, {"lesson": False, "fromProgress": 0},
                      {"lesson": True, "item": "ITEM_POTION", "fromProgress": 0}):
            with self.subTest(entry=entry), self.assertRaisesRegex(ValueError, "an item or a lesson"):
                generate.validate(self.with_rewards([entry]))

    def test_buddy_is_a_roster_slot(self):
        for value in (0, 7, True, "1", None):
            with self.subTest(value=value), self.assertRaisesRegex(ValueError, "buddy"):
                catalog = copy.deepcopy(self.catalog)
                catalog["trainers"][0]["buddySlot"] = value
                generate.validate(catalog)


if __name__ == "__main__":
    unittest.main()
