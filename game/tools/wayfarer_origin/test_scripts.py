"""Execute the origin-sensitive portions of Johto's actual preprocessed scripts.

This checks script transactions and interception, not emulator presentation.
Engine delivery and menus are deterministic inputs to the small interpreter.
"""
from pathlib import Path
import json
import re
import subprocess
import unittest

GAME = Path(__file__).resolve().parents[2]
CONSTANTS = {'FALSE': 0, 'TRUE': 1, 'NO': 0, 'YES': 1,
             'MON_GIVEN_TO_PARTY': 0, 'MON_GIVEN_TO_PC': 1, 'MON_CANT_GIVE': 2,
             'HOENN_STARTER_CHOICE_TREECKO': 0, 'HOENN_STARTER_CHOICE_TORCHIC': 1,
             'HOENN_STARTER_CHOICE_MUDKIP': 2, 'HOENN_STARTER_CHOICE_NONE': 65535,
             'ORIGIN_SCENE_VISITOR': 0, 'ORIGIN_SCENE_NATIVE': 1, 'ORIGIN_SCENE_AUTHORED': 2,
             'STARTER_GIFT_STATUS_NONE': 0, 'STARTER_GIFT_STATUS_UNEARNED': 1,
             'STARTER_GIFT_STATUS_OFFERED': 2, 'PARTY_NOTHING_CHOSEN': 255}


def source(map_name, wayfarer=True):
    return subprocess.check_output([
        'cpp', '-P', '-x', 'assembler-with-cpp', f'-I{GAME / "include"}',
        f'-DIS_WAYFARER={int(wayfarer)}', '-DWAYFARER_LEAGUE_CIRCUIT_ENABLED=1',
        str(GAME / 'data/maps' / map_name / 'scripts.inc'),
    ], text=True)


class Script:
    def __init__(self, map_name, *, native=False, policy=0, answers=(), delivery=0):
        self.lines = source(map_name).splitlines()
        self.labels = {line.strip().rstrip(':'): i + 1 for i, line in enumerate(self.lines)
                       if re.fullmatch(r'\w+:+', line.strip())}
        self.vars = {}
        self.flags = set()
        self.answers = iter(answers)
        self.delivery = delivery
        self.native = native
        self.johto = native
        self.hoenn = False
        self.starter_slot = 3
        self.policy = policy
        # Elm's regional starter gift: taken (or never offered) unless a test opens it, and the
        # party slot the player shows (PARTY_NOTHING_CHOSEN for a cancel) and whether it hatched.
        self.starter_gift_status = 0
        self.shown_slot = 0
        self.shown_hatched = False
        self.effects = []
        self.grants = []
        self.calls = []
        self.messages = []
        self.stopped = None

    def value(self, name):
        if name in self.vars:
            return self.vars[name]
        if name in CONSTANTS:
            return CONSTANTS[name]
        try:
            return int(name, 0)
        except ValueError:
            return name

    def run(self, label, stop=()):
        pc = self.labels[label]
        stack = []
        switch_value = None
        for _ in range(500):
            raw = self.lines[pc].strip()
            pc += 1
            if raw.rstrip(':') in stop:
                self.stopped = raw.rstrip(':')
                return
            if not raw or raw.startswith(('@', '.', '#')) or raw.endswith(':'):
                continue
            # Assembly indentation may use tabs between command and arguments.
            parts = raw.split(None, 1)
            command = parts[0]
            args = [x.strip() for x in parts[1].split(',')] if len(parts) > 1 else []
            if command == 'end':
                return
            if command == 'return':
                pc = stack.pop()
            elif command in ('setvar', 'copyvar'):
                self.vars[args[0]] = self.value(args[1])
            elif command in ('setflag', 'clearflag'):
                (self.flags.add if command == 'setflag' else self.flags.discard)(args[0])
            elif command == 'switch':
                switch_value = self.value(args[0])
            elif command == 'case':
                if self.value(args[0]) == switch_value:
                    pc = self.labels[args[1]]
            elif command == 'bufferspeciesname':
                self.vars[args[0]] = self.value(args[1])
            elif command == 'specialvar':
                fn = args[1]
                self.vars[args[0]] = ({'WayfarerDispatchOriginScene': self.policy,
                                     'WayfarerUsesNativeJohtoOpening': int(self.native),
                                     'WayfarerIsJohtoOrigin': int(self.johto),
                                     'WayfarerIsHoennOrigin': int(self.hoenn),
                                     'WayfarerGetOriginStarterSlot': self.starter_slot,
                                     'WayfarerGetJohtoStarterSpecies': 'selected-species',
                                     'GetInGameTradeSpeciesInfo': 0,
                                     'IsNuzlockeNicknamingActive': 0,
                                     'StarterGift_GetStatus': self.starter_gift_status,
                                     'IsPartyMonHatched': int(self.shown_hatched)}[fn])
            elif command == 'special' and args[0] == 'ChoosePartyMon':
                self.vars['VAR_0x8004'] = self.shown_slot
            elif command == 'msgbox':
                self.messages.append(args[0])
                if args[-1] == 'MSGBOX_YESNO':
                    self.vars['VAR_RESULT'] = next(self.answers)
            elif command == 'givemon':
                self.vars['VAR_RESULT'] = self.delivery
                if self.delivery != 2:
                    self.grants.append(self.value(args[0]))
            elif command.startswith(('goto', 'call')) and command != 'callnative':
                taken = True
                if '_if_' in command:
                    cond = command.split('_if_')[1]
                    if cond in ('set', 'unset'):
                        taken = (args[0] in self.flags) == (cond == 'set')
                    else:
                        a, b = self.value(args[0]), self.value(args[1])
                        taken = {'eq': lambda: a == b, 'ne': lambda: a != b, 'ge': lambda: a >= b,
                                 'lt': lambda: a < b, 'gt': lambda: a > b, 'le': lambda: a <= b}[cond]()
                if taken:
                    target = args[-1]
                    if target == 'Common_EventScript_NopReturn':
                        if command.startswith('goto'):
                            pc = stack.pop()
                        continue
                    if command.startswith('call'):
                        self.calls.append(target)
                    if target in stop:
                        self.stopped = target
                        return
                    if target in self.labels:
                        if command.startswith('call'):
                            stack.append(pc)
                        pc = self.labels[target]
                    elif not command.startswith('call'):
                        self.stopped = target
                        return
            elif command.startswith(('applymovement', 'setobject', 'setrespawn', 'trainerbattle')):
                self.effects.append(raw)
        raise AssertionError('script did not terminate')


LAB = 'NewBarkTown_Lab_hns'
PREFIX = 'NewBarkTown_Lab_EventScript_'
CHOSEN = 'FLAG_JOHTO_STARTER_CHOICE_COMMITTED'
RECEIVED = 'FLAG_JOHTO_STARTER_RECEIVED'


class JohtoOriginScripts(unittest.TestCase):
    def test_declined_ball_never_writes_committed_choice(self):
        for name in ('Chikorita', 'Cyndaquil', 'Totodile'):
            with self.subTest(name=name):
                script = Script(LAB, answers=[0])
                script.vars['VAR_STARTER_MON'] = 99
                script.run(PREFIX + name + 'Ball_Choice')
                self.assertEqual(script.vars['VAR_STARTER_MON'], 99)
                self.assertNotIn(CHOSEN, script.flags)

    def test_native_receipt_requires_successful_delivery(self):
        for delivery in (0, 2):
            script = Script(LAB, native=True, answers=[0], delivery=delivery)
            script.vars.update(PLAYER_STARTER_CANDIDATE=2, PLAYER_STARTER_SPECIES='species')
            script.run(PREFIX + 'ChoseStarter')
            self.assertEqual(RECEIVED in script.flags, delivery != 2)
            self.assertEqual(CHOSEN in script.flags, delivery != 2)

    def test_visitor_can_leave_while_choosing(self):
        data = json.loads((GAME / 'data/maps' / LAB / 'map.json').read_text())
        exits = [event['script'] for event in data['coord_events']
                 if event['var_value'] == '1' and event['script'] != 'NULL']
        self.assertTrue(exits)
        for label in exits:
            script = Script(LAB)
            script.run(label)
            self.assertEqual(script.effects, [])

    def test_household_intercepts_before_movement_or_quest_writes(self):
        for floor in ('1F', '2F'):
            map_name = f'NewBarkTown_PlayersHouse_{floor}_hns'
            labels = ([f'NewBarkTown_PlayersHouse_1F_EventScript_MomsIntroTrigger{i}' for i in (1, 2)]
                      if floor == '1F' else
                      [f'NewBarkTown_PlayersHouse_2F_Script_ClockSetupTrigger{i}' for i in (1, 2)])
            for policy in (0, 2):
                for label in labels:
                    script = Script(map_name, policy=policy)
                    script.vars['VAR_NEWBARKTOWN_LABSTATE'] = 8
                    script.run(label)
                    self.assertEqual(script.vars['VAR_NEWBARKTOWN_LABSTATE'], 8)
                    self.assertEqual(script.effects, [])
                    self.assertEqual(script.flags, set())

    def test_visitor_healing_does_not_open_family_savings(self):
        script = Script('NewBarkTown_PlayersHouse_1F_hns')
        script.run('NewBarkTown_PlayersHouse_1F_EventScript_Mom')
        self.assertIn('Common_EventScript_OutOfCenterPartyHeal', script.calls)
        self.assertFalse(any('Savings' in call for call in script.calls))
        self.assertEqual(script.flags, set())

    def test_upstairs_clock_interaction_is_read_only_for_visitors(self):
        map_name = 'NewBarkTown_PlayersHouse_2F_hns'
        data = json.loads((GAME / 'data/maps' / map_name / 'map.json').read_text())
        clocks = [event['script'] for event in data['bg_events'] if 'Clock' in event['script']]
        self.assertEqual(len(clocks), 1)
        script = Script(map_name)
        script.run(clocks[0])
        self.assertEqual(script.stopped, 'PlayersHouse_2F_EventScript_CheckWallClock')
        self.assertEqual(script.flags, set())
        self.assertFalse(any('SetWallClock' in call for call in script.calls))

    def test_town_dialogue_keeps_family_framing_native(self):
        entries = {
            'Lass': ('NewBarkTown_Text_VisitorLass', 'NewBarkTown_Text_LassState4'),
            'FatMan': ('NewBarkTown_Text_VisitorFatMan', 'NewBarkTown_Text_FatManState2'),
            'PlayersHouseMailbox': ('NewBarkTown_Text_VisitorHouse', 'NewBarkTown_Text_PlayersHouse'),
        }
        for name, (visitor_text, native_text) in entries.items():
            for policy in (0, 1, 2):
                with self.subTest(entry=name, policy=policy):
                    script = Script('NewBarkTown_hns', policy=policy)
                    script.vars['VAR_NEWBARK_TOWN_STATE'] = 4 if name == 'Lass' else 2
                    script.run('NewBarkTown_EventScript_' + name)
                    expected = [visitor_text] if policy == 0 else [native_text] if policy == 1 else []
                    self.assertEqual(script.messages, expected)

    def test_native_mom_retains_local_rival_contact(self):
        text = source('NewBarkTown_PlayersHouse_1F_hns')
        handoff = text.split('NewBarkTown_PlayersHouse_1F_EventScript_GivePokeGear::', 1)[1].split('return', 1)[0]
        self.assertIn('special WayfarerGrantSharedEquipment', handoff)
        self.assertIn('setflag FLAG_REGISTER_RIVAL_POKENAV', handoff)

    def test_authored_professor_does_not_fall_into_visitor(self):
        for label in ('Elm', 'ElmIntro'):
            script = Script(LAB, policy=2)
            script.run(PREFIX + label)
            self.assertEqual(script.grants, [])
            self.assertEqual(script.flags, set())

    def test_authored_initial_elm_triggers_precede_native_movement(self):
        for entry in ('TriggerStartLabLeft', 'TriggerStartLabRight', 'TriggerStartLab'):
            script = Script(LAB, policy=2)
            script.run(PREFIX + entry)
            self.assertEqual(script.effects, [])
            self.assertEqual(script.messages, [])
            self.assertEqual(script.grants, [])

    def test_johto_operands_do_not_write_hoenn_bank(self):
        lab = source(LAB)
        self.assertNotRegex(lab, r'(?:setvar|copyvar) VAR_HOENN_STARTER_CHOICE')
        self.assertNotRegex(lab, r'(?:setflag|clearflag) FLAG_HOENN_STARTER_RECEIVED')
        flags = (GAME / 'include/constants/flags.h').read_text()
        values = [int(re.search(rf'#define {flag}\s+(0x[0-9A-Fa-f]+)', flags)[1], 16)
                  for flag in (CHOSEN, RECEIVED)]
        self.assertEqual(len(set(values)), 2)
        self.assertTrue(all(0x91A < value < 0x960 for value in values))


class VisitorScripts(unittest.TestCase):
    """Elm, Mr. Pokemon and Jessica for every origin but New Bark's: nothing is offered or written."""

    @staticmethod
    def untouched(test, script, preset=()):
        test.assertEqual(script.flags, set())
        test.assertEqual(script.grants, [])
        test.assertEqual(script.effects, [])
        test.assertLessEqual(set(script.vars), {'VAR_RESULT', 'VAR_0x8004', 'VAR_TEMP_1'} | set(preset))

    def test_elm_is_an_ordinary_professor_with_a_release(self):
        script = Script(LAB, policy=0)
        script.run(PREFIX + 'Elm')
        self.assertEqual(script.messages, ['NewBarkTown_Lab_Text_VisitorElm'])
        self.untouched(self, script)
        # lock; faceplayer is followed by a release, so the player is never left frozen.
        block = source(LAB).split('NewBarkTown_Lab_EventScript_VisitorElm::', 1)[1].split('\n\n', 1)[0]
        self.assertIn('NewBarkTown_Lab_EventScript_ReleaseEnd', block)
        self.assertRegex(source(LAB).split('NewBarkTown_Lab_EventScript_ReleaseEnd::', 1)[1], r'^\s*closemessage\s+releaseall\s+end')

    def test_elm_never_resets_lab_state_for_visitors(self):
        for state in range(0, 11):
            script = Script(LAB, policy=0)
            script.vars['VAR_NEWBARKTOWN_LABSTATE'] = state
            script.run(PREFIX + 'Elm')
            # The Master Ball and S.S. ticket follow their own flags, so no lab state moves at all.
            self.assertEqual(script.vars['VAR_NEWBARKTOWN_LABSTATE'], state)
            self.assertNotIn(CHOSEN, script.flags)
            self.assertNotIn(RECEIVED, script.flags)
            self.assertNotIn('VAR_NEWBARK_TOWN_STATE', script.vars)
            self.assertEqual(script.grants, [])

    def test_elm_upgrades_a_hoenn_visitors_pokedex_once(self):
        script = Script(LAB, policy=0)
        script.hoenn = True
        script.flags.add('FLAG_SYS_POKEDEX_GET')
        script.vars['VAR_NEWBARKTOWN_LABSTATE'] = 1
        script.run(PREFIX + 'Elm')
        self.assertIn('NewBarkTown_Lab_Text_ElmUpgradePokedex', script.messages)
        self.assertIn('FLAG_SYS_NATIONAL_DEX', script.flags)
        again = Script(LAB, policy=0)
        again.hoenn = True
        again.flags |= {'FLAG_SYS_POKEDEX_GET', 'FLAG_SYS_NATIONAL_DEX'}
        again.vars['VAR_NEWBARKTOWN_LABSTATE'] = 1
        again.run(PREFIX + 'Elm')
        self.assertNotIn('NewBarkTown_Lab_Text_ElmUpgradePokedex', again.messages)

    def test_elm_mentions_a_colleague_once_his_gift_is_taken(self):
        # .product/specs/regional-starter-gifts.md#mentions: taken (status none), Elm points to a
        # colleague and the talk carries on; with his gift still open, he only asks for a hatch.
        taken = Script(LAB, policy=0)
        taken.hoenn = True
        taken.flags.add('FLAG_SYS_POKEDEX_GET')
        taken.run(PREFIX + 'Elm')
        self.assertIn('StarterGift_EventScript_TryMention', taken.calls)
        self.assertIn('NewBarkTown_Lab_Text_ElmUpgradePokedex', taken.messages)

        open_gift = Script(LAB, policy=0)
        open_gift.starter_gift_status = 1
        open_gift.shown_slot = 'PARTY_NOTHING_CHOSEN'
        open_gift.run(PREFIX + 'Elm')
        self.assertNotIn('StarterGift_EventScript_TryMention', open_gift.calls)

    def test_elm_asks_for_a_hatched_pokemon_until_his_gift_is_taken(self):
        # .product/specs/regional-starter-gifts.md: a hatched Pokémon shown opens the shared offer;
        # any other answer leaves the gift open, and nothing is saved by the asking.
        hatched = Script(LAB, policy=0)
        hatched.starter_gift_status = 1
        hatched.shown_hatched = True
        hatched.run(PREFIX + 'Elm')
        self.assertIn('NewBarkTown_Lab_Text_ElmShowHatchedMon', hatched.messages)
        self.assertEqual(hatched.stopped, 'StarterGift_EventScript_Offer')
        self.assertEqual(hatched.vars['VAR_0x8004'], 'STARTER_GIFT_ELM')
        self.assertEqual(hatched.flags, set())

        caught = Script(LAB, policy=0)
        caught.starter_gift_status = 1
        caught.run(PREFIX + 'Elm')
        self.assertEqual(caught.messages, ['NewBarkTown_Lab_Text_VisitorElm',
                                           'NewBarkTown_Lab_Text_ElmShowHatchedMon',
                                           'NewBarkTown_Lab_Text_ElmNotHatched'])
        self.assertIsNone(caught.stopped)
        self.untouched(self, caught)

        cancelled = Script(LAB, policy=0)
        cancelled.starter_gift_status = 1
        cancelled.shown_slot = 255
        cancelled.run(PREFIX + 'Elm')
        self.assertEqual(cancelled.messages, ['NewBarkTown_Lab_Text_VisitorElm',
                                              'NewBarkTown_Lab_Text_ElmShowHatchedMon'])
        self.untouched(self, cancelled)

        # Taken, or never offered to this origin: Elm does not ask.
        for status in (0, 2):
            script = Script(LAB, policy=0)
            script.starter_gift_status = status
            script.run(PREFIX + 'Elm')
            self.assertNotIn('NewBarkTown_Lab_Text_ElmShowHatchedMon', script.messages)

    def test_lab_entry_triggers_end_cleanly(self):
        for entry in ('TriggerStartLabLeft', 'TriggerStartLabRight', 'TriggerStartLab', 'ElmIntro'):
            script = Script(LAB, policy=0)
            script.run(PREFIX + entry)
            self.assertEqual(script.messages, [])
            self.untouched(self, script)

    def test_visitor_flow_is_gone_from_the_lab(self):
        lab = source(LAB)
        for gone in ('VisitorIntro', 'VisitorOfferGift', 'VisitorCommitChoice', 'VisitorChikorita',
                     'VisitorAfterTheft', 'Text_VisitorGift', 'WayfarerGetJohtoStarterSpecies'):
            self.assertNotIn(gone, lab)

    def test_mr_pokemon_gives_visitors_no_egg_and_does_not_hold_them(self):
        house = 'Route30_MrPokemonsHouse_hns'
        for entry in ('MrPokemonHouse_OriginOnTransition', 'MrPokemonHouse_EventScript_GiveEgg'):
            for lab_state in range(0, 6):
                script = Script(house)
                script.johto = False
                script.vars.update(VAR_NEWBARKTOWN_LABSTATE=lab_state, VAR_CHERRYGROVE_CITY_STATE=1)
                script.run(entry)
                self.assertEqual(script.vars.get('VAR_TEMP_1', 0), 0)
                self.assertEqual(script.vars['VAR_NEWBARKTOWN_LABSTATE'], lab_state)
                self.untouched(self, script, preset=('VAR_NEWBARKTOWN_LABSTATE', 'VAR_CHERRYGROVE_CITY_STATE'))

    def test_mr_pokemon_egg_still_follows_the_johto_errand(self):
        house = 'Route30_MrPokemonsHouse_hns'
        # Later lab states (Blackthorn's call, the ceremony, the League) never close the errand;
        # Cherrygrove 1 -> 2, written by the Egg scene, is what stops a repeat.
        expected = {0: 0, 1: 1, 2: 1, 3: 1, 4: 1, 5: 1, 7: 1, 9: 1, 10: 1}
        for lab_state, wanted in expected.items():
            script = Script(house)
            script.johto = True
            script.vars.update(VAR_NEWBARKTOWN_LABSTATE=lab_state, VAR_CHERRYGROVE_CITY_STATE=1)
            script.run('MrPokemonHouse_OriginOnTransition')
            self.assertEqual(script.vars['VAR_TEMP_1'], wanted, lab_state)
        script = Script(house)
        script.johto = True
        script.vars.update(VAR_NEWBARKTOWN_LABSTATE=1, VAR_CHERRYGROVE_CITY_STATE=0)
        script.run('MrPokemonHouse_OriginOnTransition')
        self.assertEqual(script.vars['VAR_TEMP_1'], 0)

    def test_jessica_trades_for_every_origin_starter_slot(self):
        trades = {0: 'INGAME_TRADE_TAUROS_WATER', 1: 'INGAME_TRADE_TAUROS_FIRE', 2: 'INGAME_TRADE_TAUROS_FIGHT'}
        for slot, trade in trades.items():
            script = Script('Melemele_House_hns', answers=[0])
            script.starter_slot = slot
            script.run('Alola_Melemele_Pokecenter_Jessica')
            self.assertEqual(script.vars['VAR_0x8005'], trade)
        script = Script('Melemele_House_hns', answers=[0])
        script.run('Alola_Melemele_Pokecenter_Jessica')
        self.assertIn('Alola_Melemele_Pokecenter_Jessica_Text_Deferred', script.messages)
        jessica = source('Melemele_House_hns')
        self.assertNotIn('FLAG_JOHTO_STARTER_CHOICE_COMMITTED', jessica)
        self.assertNotIn('VAR_STARTER_MON', jessica)
        self.assertIn('WayfarerGetOriginStarterSlot', jessica)

    def test_no_wayfarer_script_reads_the_johto_starter_flag_outside_the_lab(self):
        for path in sorted((GAME / 'data/maps').glob('*_hns/scripts.inc')):
            if path.parent.name == LAB:
                continue
            self.assertNotIn(CHOSEN, path.read_text(), path.parent.name)


class HoennVisitorBirchScripts(unittest.TestCase):
    lab = 'LittlerootTown_ProfessorBirchsLab'
    prefix = 'LittlerootTown_ProfessorBirchsLab_EventScript_'

    def test_authored_birch_never_enters_stock_pending_gift(self):
        for entry in ('Birch', 'GiveStarterEvent'):
            script = Script(self.lab, policy=2)
            script.vars.update(VAR_HOENN_STARTER_CHOICE=1, VAR_BIRCH_LAB_STATE=5)
            script.flags.add('FLAG_RESCUED_BIRCH')
            script.run(self.prefix + entry)
            self.assertEqual(script.messages, [])
            self.assertEqual(script.grants, [])
            self.assertEqual(script.vars['VAR_BIRCH_LAB_STATE'], 5)


if __name__ == '__main__':
    unittest.main()
