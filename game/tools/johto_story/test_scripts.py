"""Execute Wayfarer's Johto story scripts and check that adventures stay independent.

The scripts are preprocessed with -DIS_WAYFARER=1 and run through a small
interpreter. It checks state transactions (who writes which variable, in which
direction), not presentation. Message boxes answer yes, battles are won, and
engine specials are deterministic inputs.

It reuses the constant table of the origin script tests.
"""
from functools import lru_cache
from itertools import permutations
from pathlib import Path
import importlib.util
import json
import re
import subprocess
import unittest
import zlib

GAME = Path(__file__).resolve().parents[2]
MAPS = GAME / 'data/maps'

_spec = importlib.util.spec_from_file_location(
    'wayfarer_origin_test_scripts', GAME / 'tools/wayfarer_origin/test_scripts.py')
_origin = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(_origin)

AZ = 'VAR_AZALEA_TOWN_STATE'
WELL = 'VAR_WAYFARER_JOHTO_SLOWPOKE_WELL_STATE'
GOLD = 'VAR_GOLDENROD_CITY_STATE'
WHITNEY = 'VAR_WAYFARER_JOHTO_WHITNEY_STATE'
MAH = 'VAR_MAHOGANY_TOWN_STATE'
THEATER = 'VAR_ECRUTEAK_CITY_THEATER'
CEREMONY = 'VAR_WAYFARER_JOHTO_KIMONO_CEREMONY_STATE'
ECR = 'VAR_ECRUTEAK_CITY_STATE'
RESOLVED = 'FLAG_WAYFARER_JOHTO_RADIO_TOWER_RESOLVED'
CHAPTER = 'VAR_WAYFARER_JOHTO_SILVER_CHAPTER'
WON_ANY = 'FLAG_WAYFARER_JOHTO_SILVER_WON_ANY'
INDIGO_ENTERED = 'FLAG_WAYFARER_JOHTO_INDIGO_ENTERED'
SEED = 'FLAG_WAYFARER_JOHTO_MIRACLE_SEED_RECEIVED'
LAB = 'VAR_NEWBARKTOWN_LABSTATE'
BALL_OWED = 'FLAG_WAYFARER_JOHTO_ELM_MASTER_BALL_OWED'
BALL_GOT = 'FLAG_WAYFARER_JOHTO_ELM_MASTER_BALL_RECEIVED'
PEWTER_GIVEN = 'FLAG_WAYFARER_JOHTO_PEWTER_WING_GIVEN'
LUGIA_P = 'VAR_COMPLETED_LUGIA'
HOOH_P = 'VAR_COMPLETED_HO_OH'
BRANCH = 'VAR_LUGIA_OR_HOOH'
# The shared legendary threshold, read from its single source (the v0 scale is the Wayfarer build's).
_tr = re.search(r'#if WAYFARER_V0_TRAINERS\n#define WAYFARER_LEGENDARY_TR (\d+)',
                (GAME / 'include/wayfarer_sevii_story.h').read_text())
LEGENDARY_TR = int(_tr.group(1))
WINGS = {1: 'ITEM_SILVER_WING', 2: 'ITEM_RAINBOW_WING'}
# Ceremony values (include/constants/wayfarer_johto_story.h).
STARTED, DONE, RESOLVED_CEREMONY = 1, 2, 3


def won(chapter):
    return 'FLAG_WAYFARER_JOHTO_SILVER_WON_%d' % chapter


def played(chapter):
    return 'FLAG_WAYFARER_JOHTO_SILVER_PLAYED_%d' % chapter


def silver_playable(chapter, johto, started, flags, lab=5):
    """The spec's Silver table, restated: whether a chapter's scene can play. From chapter 3 on it needs the
    lab theft (lab state 5), which most scenes' tests take as done."""
    if not johto or chapter not in range(1, 13):
        return False
    if chapter >= 3 and lab < 5:
        return False
    return {
        1: started == 0,
        2: started <= 2 and won(2) not in flags,
        3: started < 4,
        4: started <= 4 and won(4) not in flags,
        5: started <= 5 and won(5) not in flags,
        6: started < 8 and played(6) not in flags,
        7: started < 8 and played(7) not in flags,
        8: started <= 8 and won(8) not in flags,
        9: RESOLVED in flags and started < 10 and played(9) not in flags,
        10: started <= 10 and won(10) not in flags,
        11: started in (10, 11) and won(11) not in flags,
        12: won(11) in flags,
    }[chapter]

SETUP_MAPS = {
    'violet': 'VioletCity_hns',
    'azalea': 'AzaleaTown_hns',
    'goldenrod': 'GoldenrodCity_hns',
    'ecruteak': 'EcruteakCity_hns',
    'olivine': 'OlivineCity_hns',
    'mahogany': 'Mahoganytown_hns',
    'blackthorn': 'BlackthornCity_hns',
}
SETUP_FLAGS = {name: 'FLAG_WAYFARER_JOHTO_SETUP_' + name.upper() for name in SETUP_MAPS}
SETUP_LABELS = {
    'violet': 'VioletCity_EventScript_Setup',
    'azalea': 'AzaleaTown_EventScript_Setup',
    'goldenrod': 'GoldenrodCity_EventScript_Setup',
    'ecruteak': 'EcruteakCity_EventScript_Setup',
    'olivine': 'OlivineCity_EventScript_Setup',
    'mahogany': 'MahoganyTown_EventScript_Setup',
    'blackthorn': 'BlackthornCity_EventScript_Setup',
}
TRANSITION_LABELS = {
    'violet': 'VioletCity_OnTransition',
    'azalea': 'AzaleaTown_OnTransition',
    'goldenrod': 'GoldenrodCity_OnTransition',
    'ecruteak': 'EcruteakCity_OnTransition',
    'olivine': 'OlivineCity_MapScript_OnTransition',
    'mahogany': 'Mahoganytown_OnTransition',
    'blackthorn': 'BlackthornCity_EventScript_CityEnter',
}

# Ilex Forest's errand and Celebi objects: hidden by the new game, revealed by their own steps.
ILEX_ERRAND_FLAGS = {
    'FLAG_HIDE_ILEX_FOREST_APPRENTICE', 'FLAG_HIDE_ILEX_FOREST_MASTER', 'FLAG_HIDE_ILEX_FOREST_FARFETCHD_1',
    'FLAG_HIDE_ILEX_FOREST_FARFETCHD_2', 'FLAG_HIDE_ILEX_FOREST_FARFETCHD_3', 'FLAG_HIDE_ILEX_FOREST_FARFETCHD_4',
    'FLAG_HIDE_CELEBI', 'FLAG_HIDE_ILEX_FOREST_KURT', 'FLAG_HIDE_ILEX_FOREST_KIMONO',
}

# State and rewards each town's setup must never write.
PROTECTED = {
    'violet': {'FLAG_RECEIVED_TOGEPI_EGG', 'VAR_SPROUT_TOWER', 'FLAG_HIDE_SPROUT_TOWER_SILVER',
               'VAR_RUINSOFALPH_STATE', 'FLAG_VIOLET_NPC_TRADE_COMPLETED',
               # Ruins puzzle rewards revealed by puzzles solved before the first visit.
               'FLAG_ITEM_GS_BALL', 'FLAG_ITEM_DOME_FOSSIL', 'FLAG_ITEM_HELIX_FOSSIL',
               'FLAG_ITEM_OLD_AMBER'},
    'azalea': {'FLAG_GOT_CHARCOAL', 'FLAG_HIDE_AZALEA_TOWN_ROCKETS', 'FLAG_HIDE_KURT_1',
               'FLAG_HIDE_AZALEA_TOWN_FARFETCHD', 'FLAG_HIDE_AZALEA_TOWN_CUT_MASTER'} | ILEX_ERRAND_FLAGS,
    'goldenrod': {'VAR_LUGIA_OR_HOOH', 'FLAG_RECEIVED_BIKE', 'FLAG_GOT_EEVEE', 'FLAG_RECEIVED_SQUIRTBOTTLE',
                  'FLAG_GOT_RETURN', 'FLAG_GOT_FRUSTRATION', 'FLAG_GOT_SUNNY_DAY', 'VAR_KENYA',
                  'VAR_BUG_CONTEST_STATE', 'FLAG_HIDE_GOLDENROD_ROCKET_SCOUT', 'FLAG_HIDE_GOLDENROD_NPCS',
                  'FLAG_SYS_PC_BILL'},
    'ecruteak': {THEATER, CEREMONY, 'VAR_COMPLETED_HO_OH', 'VAR_COMPLETED_LUGIA', 'FLAG_RELEASED_BEASTS',
                 'FLAG_AMPHAROS_HEALED', 'FLAG_HIDE_ROUTE42_SUICUNE', 'FLAG_HIDE_TINTOWER_GUARD',
                 'FLAG_CAUGHT_HO_OH', 'FLAG_CAUGHT_LUGIA', 'FLAG_CAUGHT_ENTEI', 'FLAG_CAUGHT_RAIKOU',
                 'FLAG_DEFEATED_HO_OH', 'FLAG_DEFEATED_LUGIA', 'FLAG_HIDE_ECRUTEAK_CITY_THEATER_NPCS'},
    'olivine': set(),
    'mahogany': {'FLAG_GOT_DRATINI', 'VAR_BLACKTHORN_CITY_STATE', 'VAR_BLACKTHORN_GYM_STATE',
                 'VAR_DRAGONS_DEN_QUIZ', 'FLAG_HIDE_DRAGONS_DEN_CAVERN_CLAIR',
                 'FLAG_HIDE_DRAGONS_DEN_CAVERN_LANCE', 'FLAG_HIDE_DRAGONS_DEN_CAVERN_SILVER',
                 'FLAG_HIDE_DRAGONS_DEN_SHRINE_CLAIR', 'FLAG_GOT_SPELL_TAG'},
    'blackthorn': {'FLAG_GOT_DRATINI', 'VAR_DRAGONS_DEN_QUIZ', 'VAR_BLACKTHORN_GYM_STATE',
                   'FLAG_GOT_SPELL_TAG'},
}
# The state variable each town's setup moves from 0 to 1.
TOWN_STATE = {
    'violet': 'VAR_VIOLET_CITY_STATE', 'azalea': AZ, 'goldenrod': GOLD, 'ecruteak': ECR,
    'olivine': 'VAR_OLIVINE_CITY_STATE', 'mahogany': MAH, 'blackthorn': 'VAR_BLACKTHORN_CITY_STATE',
}


@lru_cache(maxsize=None)
def source(map_name):
    return subprocess.check_output([
        'cpp', '-P', '-x', 'assembler-with-cpp', '-I%s' % (GAME / 'include'),
        '-DIS_WAYFARER=1', '-DWAYFARER_LEAGUE_CIRCUIT_ENABLED=1', '-DWAYFARER_TR_MARTS_ENABLED=1',
        str(GAME / map_name if map_name.endswith('.inc') else MAPS / map_name / 'scripts.inc'),
    ], text=True)


def raw_text(map_name):
    return (MAPS / map_name / 'scripts.inc').read_text()


def all_script_files():
    return sorted(MAPS.glob('*/scripts.inc'))


class Interp:
    """Runs labels from one or more maps against shared variable and flag state."""

    def __init__(self, *maps, vars=None, flags=(), johto=True, answers=1, bag_full=False, introduced=None, pallet=False):
        self.lines = []
        self.labels = {}
        self.symbols = {}       # script-local `.set` / `.equ` constants
        for name in maps:
            for line in source(name).splitlines():
                self.lines.append(line)
                stripped = line.split('@')[0].strip()
                if re.fullmatch(r'\w+:+', stripped):
                    self.labels.setdefault(stripped.rstrip(':'), len(self.lines))
                symbol = re.fullmatch(r'\.(?:set|equ)\s+(\w+)\s*,\s*(\w+)', stripped)
                if symbol:
                    self.symbols[symbol.group(1)] = symbol.group(2)
        self.vars = dict(vars or {})
        self.flags = set(flags)
        self.johto = johto
        self.answer = answers
        self.bag_full = bag_full
        self.items = None       # None: every checked item is held; otherwise the held items
        self.tr = 0
        self.outcome = 'WON'    # what GetBattleOutcome reports
        self.answers = list(answers) if isinstance(answers, list) else None
        if self.answers:
            self.answer = self.answers[-1]
        self.battle = 'win'     # 'win' resumes after a trainerbattle; 'lose' never does
        self.starter_slot = 3
        self.writes = []      # (name, value, kind) in order
        self.messages = []
        self.battles = []     # (command, stored Silver chapter at that moment)
        self.intros = []      # intro text label of each trainerbattle_single
        self.given = []
        self.pokenav = []
        self.locked = False
        # Notable trainers the player knows (share one set between runs to play scenes in sequence), and the
        # story beats paid: notable_introduce is the scene's own text once, the greeting after.
        self.introduced = set() if introduced is None else introduced
        self.beats_paid = []
        self.character = None   # the name last put in VAR_0x8004
        self.pallet = pallet    # the player is from PALLET TOWN
        self.gender = 'MALE'    # what checkplayergender reports
        self.money = None       # None: checkmoney always passes; otherwise the player's money
        self.mon_room = True    # givemon finds room in the party or a BOX
        self.mons = []          # species given by givemon
        self.party = set()      # hatched species in the party (an Egg is not its species)
        self.specials = {}      # specialvar results to force, by special name
        self.called = []        # plain `special` calls, in order
        self.defeated = set()   # trainers goto_if_defeated / goto_if_not_defeated see as beaten
        self.removed = []       # items taken by removeitem
        self.metatiles = []     # (x, y, metatile, impassable) set by setmetatile

    def get(self, name):
        if name in self.vars:
            return self.vars[name]
        if name in self.symbols:
            return self.get(self.symbols[name])
        if name in _origin.CONSTANTS:
            return _origin.CONSTANTS[name]
        try:
            return int(name, 0)
        except ValueError:
            # Unknown VAR_ names start at 0; other symbols are distinct constants.
            return 0 if name.startswith('VAR_') else 0x10000 + zlib.crc32(name.encode()) % 0xFFFF

    def set_var(self, name, value):
        self.vars[name] = value
        self.writes.append((name, value, 'var'))

    def set_flag(self, name, on):
        (self.flags.add if on else self.flags.discard)(name)
        self.writes.append((name, int(on), 'flag'))

    def cond(self, kind, args):
        if kind in ('set', 'unset'):
            return (args[0] in self.flags) == (kind == 'set')
        if kind in ('defeated', 'not_defeated'):
            return (args[0] in self.defeated) == (kind == 'defeated')
        a, b = self.get(args[0]), self.get(args[1])
        return {'eq': a == b, 'ne': a != b, 'ge': a >= b, 'gt': a > b, 'lt': a < b, 'le': a <= b}[kind]

    def run(self, label, depth=0):
        pc = self.labels[label]
        stack = []
        switch_value = None
        for _ in range(5000):
            raw = self.lines[pc].split('@')[0].strip()
            pc += 1
            if not raw or raw.startswith(('@', '.', '#')) or re.fullmatch(r'\w+:+', raw):
                continue
            parts = raw.split(None, 1)
            command = parts[0]
            args = [x.strip() for x in parts[1].split('@')[0].split(',')] if len(parts) > 1 else []
            if command in ('end', 'release', 'releaseall') and command == 'end':
                return
            if command == 'return':
                if not stack:
                    return
                pc = stack.pop()
            elif command in ('setvar', 'copyvar'):
                self.set_var(args[0], self.get(args[1]))
                if args[0] == 'VAR_0x8004':
                    self.character = args[1]  # the trainer a notable special reads, by name
            elif command == 'setvar_forward':
                if self.get(args[0]) < self.get(args[1]):
                    self.set_var(args[0], self.get(args[1]))
            elif command == 'addvar':
                self.set_var(args[0], self.get(args[0]) + self.get(args[1]))
            elif command in ('setflag', 'clearflag'):
                self.set_flag(args[0], command == 'setflag')
            elif command == 'switch':
                switch_value = self.get(args[0])
            elif command == 'case':
                if self.get(args[0]) == switch_value:
                    pc = self.labels[args[1]]
            elif command == 'legendaryresult':
                result = {'CAUGHT': 1, 'DRIVEN_OFF': 2}.get(self.outcome, 0)
                self.vars['VAR_RESULT'] = result
                if result:
                    self.set_flag(args[0], result == 2)
            elif command == 'specialvar':
                if args[1] in self.specials:
                    self.vars[args[0]] = self.specials[args[1]]
                elif args[1] == 'WayfarerJohtoSilverAvailable':
                    self.vars[args[0]] = int(self.silver_playable())
                elif args[1] == 'GetBattleOutcome':
                    self.vars[args[0]] = self.get('B_OUTCOME_' + self.outcome)
                elif args[1] == 'WayfarerJohtoKimonoMissing':
                    self.vars[args[0]] = self.kimono_missing()
                elif args[1] == 'WayfarerJohtoKimonoTrialAvailable':
                    self.vars[args[0]] = int(self.kimono_missing() == 0 and self.vars.get(CEREMONY, 0) < DONE)
                elif args[1] == 'WayfarerJohtoPewterWingMissing':
                    main = self.vars.get(LUGIA_P if self.vars.get(BRANCH, 0) == 1 else HOOH_P, 0)
                    self.vars[args[0]] = (main != 3) | (2 if self.tr < LEGENDARY_TR else 0)
                elif args[1] == 'NotableStory_IsIntroduced':
                    self.vars[args[0]] = int(self.character in self.introduced)
                elif args[1] == 'WayfarerKanto_IsPalletOrigin':
                    self.vars[args[0]] = int(self.pallet)
                else:
                    self.vars[args[0]] = {'WayfarerIsJohtoOrigin': int(self.johto),
                                          # ORIGIN_SCENE_NATIVE (1) for Johto, ORIGIN_SCENE_VISITOR (0) otherwise.
                                          'WayfarerDispatchOriginScene': int(self.johto),
                                          'WayfarerGetOriginStarterSlot': self.starter_slot}.get(args[1], 0)
            elif command == 'special':
                self.called.append(args[0])
                # Wild losses return through the whiteout callback, without resuming this script.
                if args[0] == 'BattleSetup_StartLegendaryBattle' and self.outcome == 'LOST':
                    return
            elif command == 'msgbox':
                self.messages.append(args[0])
                if args[-1] == 'MSGBOX_YESNO':
                    self.vars['VAR_RESULT'] = self.answers.pop(0) if self.answers else self.answer
            elif command == 'notable_introduce':
                if args[0] in self.introduced:
                    self.messages.append('greeting:' + args[0])
                else:
                    self.messages.append(args[1])
                    self.introduced.add(args[0])
            elif command == 'notable_beat':
                if args[0] not in self.beats_paid:
                    self.beats_paid.append(args[0])
            elif command in ('lock', 'lockall'):
                self.locked = True
            elif command in ('release', 'releaseall'):
                self.locked = False
            elif command == 'pokenavcall':
                self.pokenav.append(args[0])
            elif command == 'checkplayergender':
                self.vars['VAR_RESULT'] = self.get(self.gender)
            elif command == 'checkspecies':
                self.vars['VAR_RESULT'] = int(args[0] in self.party)
            elif command.startswith('trainerbattle'):
                self.battles.append((command, self.vars.get(CHAPTER, 0)))
                if command == 'trainerbattle_single':
                    self.intros.append(args[1])
                if self.battle == 'lose':
                    return
            elif command == 'giveitem':
                self.vars['VAR_RESULT'] = 0 if self.bag_full else 1
                if not self.bag_full:
                    self.given.append(args[0])
                    if self.items is not None:
                        self.items.add(args[0])
            elif command == 'additem':
                self.vars['VAR_RESULT'] = 0 if self.bag_full else 1
                if not self.bag_full:
                    self.given.append(args[0])
                    if self.items is not None:
                        self.items.add(args[0])
            elif command == 'removeitem':
                self.removed.append(args[0])
                if self.items is not None:
                    self.items.discard(args[0])
            elif command == 'msgreceiveditem':
                self.messages.append(args[0])
            elif command == 'setmetatile':
                self.metatiles.append((self.get(args[0]), self.get(args[1]), args[2], args[3]))
            elif command == 'checkitemspace':
                self.vars['VAR_RESULT'] = 0 if self.bag_full else 1
            elif command == 'checkitem':
                self.vars['VAR_RESULT'] = 1 if self.items is None else int(args[0] in self.items)
            elif command == 'checkmoney':
                self.vars['VAR_RESULT'] = int(self.money is None or self.money >= self.get(args[0]))
            elif command == 'removemoney':
                self.set_var('VAR_MONEY_SPENT', self.get('VAR_MONEY_SPENT') + self.get(args[0]))
                if self.money is not None:
                    self.money -= self.get(args[0])
            elif command == 'givemon':
                self.vars['VAR_RESULT'] = self.get('MON_GIVEN_TO_PARTY' if self.mon_room else 'MON_CANT_GIVE')
                if self.mon_room:
                    self.mons.append(args[0])
            elif command == 'goto':
                if args[0] not in self.labels:
                    return
                pc = self.labels[args[0]]
            elif command == 'call':
                if args[0] in self.labels:
                    stack.append(pc)
                    pc = self.labels[args[0]]
            elif command.startswith(('goto_if_', 'call_if_')):
                kind = command.split('_if_')[1]
                if self.cond(kind, args) and args[-1] == 'Common_EventScript_NopReturn' and command.startswith('goto'):
                    if not stack:
                        return
                    pc = stack.pop()
                elif self.cond(kind, args) and args[-1] in self.labels:
                    if command.startswith('call'):
                        stack.append(pc)
                    pc = self.labels[args[-1]]
                elif self.cond(kind, args) and command.startswith('goto'):
                    return
        raise AssertionError('script did not terminate: ' + label)

    def kimono_missing(self):
        wing = WINGS.get(self.vars.get(BRANCH, 0))
        held = wing is not None and (self.items is None or wing in self.items)
        return (0 if held and RESOLVED in self.flags else 1) | (2 if self.tr < LEGENDARY_TR else 0)

    def silver_playable(self):
        chapter = self.get('VAR_0x8004')
        return silver_playable(chapter, self.johto, self.vars.get(CHAPTER, 0), self.flags, self.vars.get(LAB, 5))

    def written(self, kind=None):
        return {name for name, _, k in self.writes if kind in (None, k)}


def run_setup(town, **kwargs):
    interp = Interp(SETUP_MAPS[town], 'GoldenrodCity_hns', **kwargs) if town == 'goldenrod' else Interp(
        SETUP_MAPS[town], **kwargs)
    interp.run(TRANSITION_LABELS[town])
    return interp


class TownSetup(unittest.TestCase):
    def test_old_road_triggers_are_gone(self):
        roads = {
            'Gate_Route31_VioletCity_hns': 'VioletCity_EventScript_Trigger',
            'Route33_hns': 'AzaleaTown_EventScript_Trigger',
            'Route34_hns': 'GoldenrodCity_EventScript_Trigger',
            'Route37_hns': 'EcruteakCity_EventScript_Trigger',
            'Route39_hns': 'OlivineCity_EventScript_CityTrigger',
            'Route42_hns': 'MahoganyTown_EventScript_TownTrigger',
        }
        setup_names = set(SETUP_LABELS.values())
        for map_name, label in roads.items():
            events = json.loads((MAPS / map_name / 'map.json').read_text())['coord_events']
            scripts = {event['script'] for event in events}
            with self.subTest(map=map_name):
                self.assertNotIn(label, scripts)
                self.assertFalse(scripts & setup_names)
        for path in MAPS.glob('*/map.json'):
            text = path.read_text()
            for label in list(roads.values()) + list(setup_names):
                self.assertNotIn('"%s"' % label, text, path.parent.name)

    def test_setup_runs_from_the_town_load_behind_its_own_flag(self):
        for town, map_name in SETUP_MAPS.items():
            with self.subTest(town=town):
                text = raw_text(map_name)
                self.assertIn('MAP_SCRIPT_ON_TRANSITION', text)
                transition = _label_block(text, TRANSITION_LABELS[town])
                self.assertIn('call_if_unset %s, %s' % (SETUP_FLAGS[town], SETUP_LABELS[town]), transition)
                setup = _label_block(text, SETUP_LABELS[town])
                self.assertIn('setflag ' + SETUP_FLAGS[town], setup)

    def test_setup_never_writes_protected_state(self):
        for town, map_name in SETUP_MAPS.items():
            with self.subTest(town=town):
                setup = _label_block(raw_text(map_name), SETUP_LABELS[town])
                for line in setup.splitlines():
                    parts = line.split('@')[0].split()
                    if len(parts) >= 2 and parts[0] in ('setflag', 'clearflag', 'setvar', 'setvar_forward'):
                        self.assertNotIn(parts[1].rstrip(','), PROTECTED[town], line)
                    # Defaults are not restated: no clears and no zero writes.
                    self.assertFalse(line.strip().startswith('clearflag'), line)
                    self.assertFalse(re.match(r'\s*setvar\s+\w+,\s*0\b', line), line)

    def test_setup_runs_once_from_every_entry_and_never_resets(self):
        for town in SETUP_MAPS:
            with self.subTest(town=town):
                state = TOWN_STATE[town]
                interp = run_setup(town)
                self.assertIn(SETUP_FLAGS[town], interp.flags)
                self.assertEqual(interp.vars.get(state), 1)
                # Progress made after the first visit survives every later entry.
                interp.vars[state] = 7
                before = (dict(interp.vars), set(interp.flags))
                interp.writes.clear()
                interp.run(TRANSITION_LABELS[town])
                self.assertEqual((interp.vars, interp.flags), before)
                self.assertEqual([w for w in interp.writes if w[0] not in ('VAR_0x8004', 'VAR_RESULT')]
                                 if town != 'blackthorn' else [], [])

    def test_setup_leaves_progress_made_before_the_first_visit(self):
        cases = {
            # (town, preset vars, preset flags): names that must be untouched
            'violet': ({'VAR_SPROUT_TOWER': 3, 'VAR_RUINSOFALPH_STATE': 4, 'VAR_VIOLET_CITY_STATE': 4},
                       {'FLAG_RECEIVED_TOGEPI_EGG', 'FLAG_HIDE_SPROUT_TOWER_SILVER'}),
            'azalea': ({AZ: 9, WELL: 4, 'VAR_ILEX_FOREST_FARFETCHD': 3}, {'FLAG_GOT_CHARCOAL'}),
            'goldenrod': ({GOLD: 9, 'VAR_LUGIA_OR_HOOH': 2, WHITNEY: 5},
                          {'FLAG_RECEIVED_BIKE', 'FLAG_GOT_EEVEE', 'FLAG_SYS_PC_BILL', 'FLAG_SHOWN_ELM_TOGEPI'}),
            'ecruteak': ({THEATER: 3, CEREMONY: 2, ECR: 4, 'VAR_COMPLETED_HO_OH': 3, 'VAR_SUICUNE_ENCOUNTERS': 3},
                         {'FLAG_RELEASED_BEASTS', 'FLAG_AMPHAROS_HEALED', 'FLAG_HIDE_ROUTE42_SUICUNE',
                          'FLAG_HIDE_TINTOWER_GUARD', 'FLAG_CAUGHT_HO_OH'}),
            'olivine': ({'VAR_OLIVINE_CITY_STATE': 4, 'VAR_SUICUNE_ENCOUNTERS': 2, 'VAR_CIANWOOD_CITY_STATE': 2},
                        set()),
            'mahogany': ({MAH: 9, 'VAR_BLACKTHORN_CITY_STATE': 4, 'VAR_DRAGONS_DEN_QUIZ': 2},
                         {'FLAG_GOT_DRATINI'}),
            'blackthorn': ({'VAR_BLACKTHORN_CITY_STATE': 3, 'VAR_DRAGONS_DEN_QUIZ': 2, 'VAR_BLACKTHORN_GYM_STATE': 2},
                           {'FLAG_GOT_DRATINI'}),
        }
        for town, (preset, flags) in cases.items():
            with self.subTest(town=town):
                interp = run_setup(town, vars=preset, flags=flags)
                for name, value in preset.items():
                    self.assertEqual(interp.vars[name], value, name)
                self.assertTrue(flags <= interp.flags)
                self.assertIn(SETUP_FLAGS[town], interp.flags)

    def test_goldenrod_takeover_started_before_the_first_visit_is_not_reset(self):
        interp = Interp('GoldenrodCity_hns')
        interp.run('GoldenrodCity_EventScript_StartTakeover')
        self.assertEqual(interp.vars[GOLD], 6)
        interp.writes.clear()
        interp.run('GoldenrodCity_OnTransition')
        self.assertEqual(interp.vars[GOLD], 6)
        hide = {'FLAG_HIDE_GOLDENROD_ROCKETS', 'FLAG_HIDE_ROCKET_GOLDENROD_RADIOTOWER_1'}
        self.assertFalse(hide & interp.flags)
        self.assertTrue({'FLAG_HIDE_GOLDENROD_ROCKET_SCOUT', 'FLAG_HIDE_GOLDENROD_NPCS'} <= interp.flags)
        # Later takeover scenes are still hidden: the takeover is only at its first step.
        later = {'FLAG_HIDE_GOLDENROD_UNDERGROUND_KIMONO', 'FLAG_HIDE_GOLDENROD_UNDERGROUND_SILVER',
                 'FLAG_HIDE_GOLDENROD_RADIOTOWER_PETREL', 'FLAG_HIDE_GOLDENROD_RADIOTOWER_DIRECTOR_2'}
        self.assertTrue(later <= interp.flags)

    def test_ruins_rewards_start_hidden_from_the_new_game(self):
        new_game = (GAME / 'data/scripts/new_game.inc').read_text()
        reset = new_game.split('EventScript_ResetAllMapFlagsHnS::', 1)[1].split('\n\n', 1)[0]
        for flag in ('FLAG_ITEM_GS_BALL', 'FLAG_ITEM_DOME_FOSSIL', 'FLAG_ITEM_HELIX_FOSSIL',
                     'FLAG_ITEM_OLD_AMBER'):
            self.assertIn('setflag %s\n' % flag, reset)
            self.assertNotIn(flag, raw_text('VioletCity_hns'))

    def test_kimono_and_shadow_objects_start_hidden_from_the_new_game_not_from_ecruteak(self):
        new_game = (GAME / 'data/scripts/new_game.inc').read_text()
        reset = new_game.split('EventScript_ResetAllMapFlagsHnS::', 1)[1].split('\n\n', 1)[0]
        for flag in ('FLAG_HIDE_ROUTE39_SHADOW', 'FLAG_HIDE_WHIRL_ISLANDS_KIMONO_GIRLS',
                     'FLAG_HIDE_TIN_TOWER_KIMONO_GIRLS', 'FLAG_HIDE_ECRUTEAK_CITY_THEATER_KIMONOS'):
            self.assertIn('setflag %s\n' % flag, reset)
            # Ecruteak's setup neither hides them nor un-hides them, whatever progress exists.
            interp = run_setup('ecruteak', vars={CEREMONY: 2})
            self.assertNotIn(flag, interp.written())
        # What reveals them clears the flag first.
        route39 = Interp('Route39_hns')
        route39.run('Route39_EventScript_LegendaryTrigger')
        self.assertEqual([n for n, v, k in route39.writes if n == 'FLAG_HIDE_ROUTE39_SHADOW'], ['FLAG_HIDE_ROUTE39_SHADOW'] * 2)
        self.assertEqual([v for n, v, k in route39.writes if n == 'FLAG_HIDE_ROUTE39_SHADOW'], [0, 1])
        for branch, flag in ((1, 'FLAG_HIDE_WHIRL_ISLANDS_KIMONO_GIRLS'), (2, 'FLAG_HIDE_TIN_TOWER_KIMONO_GIRLS')):
            ceremony = Interp('EcruteakCity_Theater_hns', vars={BRANCH: branch})
            ceremony.run('EcruteakCity_Theater_EventScript_BeatGauntlet')
            self.assertIn(flag, ceremony.written('flag'))
            self.assertNotIn(flag, ceremony.flags)

    def test_ilex_errand_objects_start_hidden_from_the_new_game(self):
        # Ilex is reachable from Route 34 before Azalea's first load.
        new_game = (GAME / 'data/scripts/new_game.inc').read_text()
        reset = new_game.split('EventScript_ResetAllMapFlagsHnS::', 1)[1].split('\n\n', 1)[0]
        for flag in sorted(ILEX_ERRAND_FLAGS):
            self.assertIn('setflag %s\n' % flag, reset)
        interp = run_setup('azalea')
        self.assertFalse(ILEX_ERRAND_FLAGS & interp.written())

    def test_ecruteak_from_route_38_keeps_eusine_burned_tower_reachable(self):
        interp = run_setup('ecruteak')
        self.assertEqual(interp.vars[ECR], 1)  # Burned Tower's Eusine OnFrame reads == 1

    def test_blackthorn_owns_den_state_and_mahogany_does_not_touch_it(self):
        mahogany = _label_block(raw_text('Mahoganytown_hns'), 'MahoganyTown_EventScript_Setup')
        self.assertNotRegex(mahogany, r'BLACKTHORN|DRAGONS_DEN|GOT_DRATINI|SPELL_TAG')
        interp = run_setup('blackthorn')
        self.assertTrue({'FLAG_HIDE_DRAGONS_DEN_CAVERN_CLAIR', 'FLAG_HIDE_DRAGONS_DEN_CAVERN_LANCE',
                         'FLAG_HIDE_DRAGONS_DEN_CAVERN_SILVER', 'FLAG_HIDE_DRAGONS_DEN_SHRINE_CLAIR'} <= interp.flags)
        self.assertNotIn('FLAG_GOT_DRATINI', interp.written())


def _label_block(text, label):
    match = re.search(r'(?m)^%s:+.*$' % re.escape(label), text)
    assert match, label
    end = re.search(r'(?m)^\w+::', text[match.end():])
    return text[match.start(): match.end() + (end.start() if end else len(text))]


class AzaleaAndSlowpokeWell(unittest.TestCase):
    MAPS = ('AzaleaTown_hns', 'AzaleaTown_KurtsHouse_hns', 'AzaleaTown_Gym_hns', 'IlexForest_hns',
            'SlowpokeWell_B1F_hns')
    # name -> (script label, variable, value it records)
    STEPS = {
        'W2': ('AzaleaTown_KurtsHouse_EventScript_KurtBefore', WELL, 2),
        'W3': ('SlowpokeWell_B1F_EventScript_Proton', WELL, 3),
        'W4': ('AzaleaTown_KurtsHouse_EventScript_ReturnFromWell', WELL, 4),
        'Bugsy': ('AzaleaTown_Gym_EventScript_Bugsy', AZ, 5),
        'Silver': ('AzaleaTown_EventScript_SilverTriggerTop', AZ, 6),
        'Ilex': ('IlexForest_EventScript_Trigger', AZ, 7),
        'G8': ('AzaleaTown_KurtsHouse_EventScript_KurtGsBall2', AZ, 8),
        'G9': ('AzaleaTown_EventScript_GSBall', AZ, 9),
    }

    def test_every_order_of_well_and_azalea_steps_is_monotonic_and_loses_nothing(self):
        names = list(self.STEPS)
        runs = 0
        for order in permutations(names):
            if not (order.index('W2') < order.index('W3') < order.index('W4') and order.index('G8') < order.index('G9')):
                continue
            interp = Interp(*self.MAPS)
            for name in order:
                label, var, value = self.STEPS[name]
                before = dict(interp.vars)
                interp.writes.clear()
                interp.run(label)
                for other in (AZ, WELL):
                    self.assertGreaterEqual(interp.vars.get(other, 0), before.get(other, 0), (order, name))
                # A step only ever writes its own adventure's variable.
                self.assertEqual(interp.written('var') - {'VAR_TEMP_0', 'VAR_TEMP_1', 'VAR_TEMP_2', 'VAR_RESULT',
                                                           'VAR_ILEX_FOREST_FARFETCHD', 'VAR_0x8008', 'VAR_NUM_BADGES',
                                                           'VAR_0x8004', CHAPTER} - {var}, set(),
                                 (order, name))
            self.assertEqual(interp.vars[WELL], 4, order)
            self.assertEqual(interp.vars[AZ], 9, order)
            runs += 1
        self.assertGreater(runs, 1000)

    def test_well_then_bugsy_then_silver_walks_the_azalea_steps_in_order(self):
        interp = Interp(*self.MAPS)
        for name in ('W2', 'W3', 'W4', 'Bugsy'):
            interp.run(self.STEPS[name][0])
        self.assertEqual((interp.vars[WELL], interp.vars[AZ]), (4, 5))
        # Silver's Azalea scene follows Bugsy's win whatever the Well or later Azalea steps wrote.
        interp.run('AzaleaTown_EventScript_SilverTriggerTop')
        self.assertEqual(interp.vars[AZ], 6)
        self.assertEqual(interp.vars[CHAPTER], 4)

    def test_kurt_gs_ball_never_downgrades_a_running_chain(self):
        for start in (8, 9):
            interp = Interp(*self.MAPS, vars={AZ: start})
            interp.run('AzaleaTown_KurtsHouse_EventScript_KurtGsBall2')
            self.assertEqual(interp.vars[AZ], start)
        for start in (1, 5, 6, 7):
            interp = Interp(*self.MAPS, vars={AZ: start})
            interp.run('AzaleaTown_KurtsHouse_EventScript_KurtGsBall2')
            self.assertEqual(interp.vars[AZ], 8)

    def test_kurt_never_restarts_the_completed_gs_ball_chain(self):
        interp = Interp(*self.MAPS, vars={AZ: 10})
        interp.items = {'ITEM_GS_BALL'}
        interp.run('AzaleaTown_KurtsHouse_EventScript_KurtGsBall2')
        interp.run('AzaleaTown_KurtsHouse_EventScript_KurtCheckGSBall')
        interp.run('AzaleaTown_EventScript_GSBall')
        self.assertEqual(interp.vars[AZ], 10)
        self.assertIn('ITEM_GS_BALL', interp.items)
        self.assertNotIn('ITEM_GS_BALL', interp.given)
        self.assertNotIn('KurtsHouse_Text_KurtWhatIsThat', interp.messages)

    def test_celebi_retry_never_replays_the_shrine_or_allows_a_second_catch(self):
        hide = 'FLAG_HIDE_ILEX_FOREST_SECOND_CELEBI'
        start = 'BattleSetup_StartLegendaryBattle'
        for outcome in ('RAN', 'PLAYER_TELEPORTED', 'DRIVEN_OFF', 'LOST', 'CAUGHT'):
            with self.subTest(outcome=outcome):
                interp = Interp(*self.MAPS, vars={AZ: 9}, flags={hide})
                interp.items = {'ITEM_GS_BALL'}
                interp.outcome = outcome
                interp.run('IlexForest_EventScript_Shrine')
                self.assertEqual(interp.vars[AZ], 10)
                self.assertNotIn('ITEM_GS_BALL', interp.items)
                self.assertEqual(interp.called.count(start), 1)
                # Visiting Kurt and Azalea cannot rewind the chain, even with another GS Ball.
                interp.items.add('ITEM_GS_BALL')
                interp.run('IlexForest_OnTransition')
                interp.run('AzaleaTown_KurtsHouse_EventScript_KurtCheckGSBall')
                interp.run('AzaleaTown_KurtsHouse_EventScript_KurtGsBallState')
                interp.run('AzaleaTown_EventScript_GSBall')
                interp.run('IlexForest_EventScript_Shrine')
                self.assertEqual(interp.vars[AZ], 10)
                self.assertEqual(interp.called.count(start), 1)
                self.assertIn('ITEM_GS_BALL', interp.items)
                if outcome == 'DRIVEN_OFF':
                    self.assertIn(hide, interp.flags)
                    interp.run('IlexForest_EventScript_SecondCelebi')
                    self.assertEqual(interp.called.count(start), 1)
                    interp.flags.remove('FLAG_REST_CELEBI')
                    interp.run('IlexForest_OnTransition')
                if outcome != 'CAUGHT':
                    self.assertNotIn(hide, interp.flags)
                    interp.outcome = 'CAUGHT'
                    interp.run('IlexForest_EventScript_SecondCelebi')
                    self.assertEqual(interp.called.count(start), 2)
                expected_battles = 1 if outcome == 'CAUGHT' else 2
                self.assertIn('FLAG_CAUGHT_CELEBI', interp.flags)
                self.assertIn(hide, interp.flags)
                # A stale object or shrine state cannot create another encounter after capture.
                interp.vars[AZ] = 9
                interp.run('IlexForest_EventScript_Shrine')
                interp.run('IlexForest_EventScript_Celebi_Event')
                interp.run('IlexForest_EventScript_SecondCelebi')
                interp.run('IlexForest_OnTransition')
                self.assertEqual(interp.called.count(start), expected_battles)
                self.assertIn(hide, interp.flags)
                self.assertEqual(interp.messages.count('IlexForest_Text_InsertGSBall'), 1)
                self.assertEqual(interp.messages.count('IlexForest_Text_KurtCaughtCelebi'),
                                 0 if outcome == 'LOST' else 1)

    def test_celebi_shrine_requires_the_gs_ball_and_rejects_resting_or_caught(self):
        for flags, items in ((set(), set()), ({'FLAG_REST_CELEBI'}, {'ITEM_GS_BALL'}),
                             ({'FLAG_CAUGHT_CELEBI'}, {'ITEM_GS_BALL'})):
            for label in ('IlexForest_EventScript_Shrine', 'IlexForest_EventScript_Celebi_Event'):
                with self.subTest(flags=flags, label=label):
                    interp = Interp(*self.MAPS, vars={AZ: 9}, flags=flags)
                    interp.items = set(items)
                    interp.run(label)
                    self.assertNotIn('BattleSetup_StartLegendaryBattle', interp.called)
                    self.assertEqual(interp.items, items)
                    self.assertEqual(interp.vars[AZ], 9)
                    self.assertFalse(interp.locked)

    def test_fast_ball_survives_a_full_bag_without_replaying_every_frame(self):
        interp = Interp(*self.MAPS, vars={WELL: 3}, bag_full=True)
        interp.run('AzaleaTown_KurtsHouse_OnTransition')
        self.assertEqual(interp.vars['VAR_TEMP_2'], 1)
        interp.run('AzaleaTown_KurtsHouse_EventScript_ReturnFromWell')
        self.assertEqual(interp.vars[WELL], 3)       # still owed
        self.assertEqual(interp.vars['VAR_TEMP_2'], 0)  # OnFrame disarmed for this visit
        retry = Interp(*self.MAPS, vars={WELL: 3})
        retry.run('AzaleaTown_KurtsHouse_OnTransition')
        retry.run('AzaleaTown_KurtsHouse_EventScript_ReturnFromWell')
        self.assertEqual(retry.vars[WELL], 4)

    def test_bugsy_reveals_the_ilex_errand(self):
        interp = Interp(*self.MAPS)
        interp.run('AzaleaTown_Gym_EventScript_Bugsy')
        self.assertIn('FLAG_HIDE_AZALEA_TOWN_FARFETCHD', interp.flags)
        self.assertNotIn('FLAG_HIDE_ILEX_FOREST_APPRENTICE', interp.flags)
        self.assertNotIn('FLAG_HIDE_ILEX_FOREST_FARFETCHD_1', interp.flags)
        self.assertNotIn('VAR_ILEX_FOREST_FARFETCHD', _label_block(raw_text('AzaleaTown_Gym_hns'),
                                                                  'AzaleaTown_Gym_EventScript_Bugsy'))

    def test_hm_cut_survives_a_full_bag_and_stays_retryable(self):
        for label in ('IlexForest_EventScript_Trigger', 'IlexForest_EventScript_TriggerBot'):
            full = Interp(*self.MAPS, vars={'VAR_ILEX_FOREST_FARFETCHD': 2}, bag_full=True)
            full.items = set()
            full.run(label)
            self.assertEqual(full.vars['VAR_ILEX_FOREST_FARFETCHD'], 2, label)  # the trigger tiles fire again
            self.assertNotIn('FLAG_RECEIVED_HM_CUT', full.flags)
            self.assertNotIn(AZ, full.vars)
            self.assertIn('IlexForest_EventScript_CutBagFull', raw_text('IlexForest_hns'))
            retry = Interp(*self.MAPS, vars=dict(full.vars))
            retry.items = set()
            retry.run(label)
            self.assertEqual(retry.vars['VAR_ILEX_FOREST_FARFETCHD'], 3, label)
            self.assertIn('FLAG_RECEIVED_HM_CUT', retry.flags)

    def test_gs_ball_survives_a_full_bag_without_replaying_every_frame(self):
        transition = _label_block(raw_text('AzaleaTown_hns'), 'AzaleaTown_OnTransition')
        self.assertNotIn('VAR_TEMP_1', _label_block(raw_text('AzaleaTown_hns'), 'AzaleaTown_OnFrame').replace(
            'map_script_2 VAR_TEMP_1, 1, AzaleaTown_EventScript_GSBall', ''))
        for state in (1, 7, 9, 10):
            interp = Interp(*self.MAPS, vars={AZ: state}, flags={SETUP_FLAGS['azalea']})
            interp.run('AzaleaTown_OnTransition')
            self.assertEqual(interp.vars.get('VAR_TEMP_1', 0), 0, state)
        full = Interp(*self.MAPS, vars={AZ: 8}, flags={SETUP_FLAGS['azalea']}, bag_full=True)
        full.run('AzaleaTown_OnTransition')
        self.assertEqual(full.vars['VAR_TEMP_1'], 1)
        full.run('AzaleaTown_EventScript_GSBall')
        self.assertEqual(full.vars[AZ], 8)             # still owed
        self.assertEqual(full.vars['VAR_TEMP_1'], 0)   # OnFrame disarmed for this visit
        self.assertIn('FLAG_HIDE_AZALEA_TOWN_KURT', full.flags)
        retry = Interp(*self.MAPS, vars=dict(full.vars), flags={SETUP_FLAGS['azalea']})
        retry.run('AzaleaTown_OnTransition')
        self.assertEqual(retry.vars['VAR_TEMP_1'], 1)
        retry.run('AzaleaTown_EventScript_GSBall')
        self.assertEqual(retry.vars[AZ], 9)

    def test_gs_ball_before_ilex_does_not_give_the_ilex_reward(self):
        maps = ('AzaleaTown_House1_hns',)
        for az in (5, 6, 7, 8, 9, 10):
            interp = Interp(*maps, vars={AZ: az, 'VAR_ILEX_FOREST_FARFETCHD': 0}, flags={'FLAG_HIDE_AZALEA_TOWN_ROCKETS'})
            interp.run('AzaleaTown_House1_EventScript_Apprentice')
            self.assertNotIn('FLAG_GOT_CHARCOAL', interp.flags, az)
            self.assertNotIn('CharcoalKiln_Text_Apprentice3', interp.messages, az)
        done = Interp(*maps, vars={AZ: 5, 'VAR_ILEX_FOREST_FARFETCHD': 3}, flags={'FLAG_HIDE_AZALEA_TOWN_ROCKETS'})
        done.run('AzaleaTown_House1_EventScript_Apprentice')
        self.assertIn('FLAG_GOT_CHARCOAL', done.flags)

    def test_boss_lines_follow_the_facts_not_the_azalea_step(self):
        rockets, bugsy = 'FLAG_HIDE_AZALEA_TOWN_ROCKETS', 'FLAG_DEFEATED_AZALEA_TOWN_GYM'
        cases = (
            # (flags, Ilex var) -> line
            (set(), 0, 'CharcoalKiln_Text_Boss1'),
            ({rockets}, 0, 'CharcoalKiln_Text_Boss2'),
            ({rockets, bugsy}, 0, 'CharcoalKiln_Text_Boss3'),
            ({rockets, bugsy}, 3, 'CharcoalKiln_Text_Boss4'),
            ({rockets}, 3, 'CharcoalKiln_Text_Boss4'),
        )
        for flags, ilex, line in cases:
            for az in (1, 5, 6, 7, 8, 9, 10):  # the GS Ball chain can put Azalea anywhere
                interp = Interp('AzaleaTown_House1_hns', vars={AZ: az, 'VAR_ILEX_FOREST_FARFETCHD': ilex},
                                flags=flags)
                interp.run('AzaleaTown_House1_EventScript_Boss')
                self.assertEqual(interp.messages[-1], line, (flags, ilex, az))
        self.assertNotIn(AZ, raw_text('AzaleaTown_House1_hns'))

    def test_kurts_house_reads_the_right_state(self):
        text = raw_text('AzaleaTown_KurtsHouse_hns')
        self.assertIn(WELL, _label_block(text, 'AzaleaTown_KurtsHouse_OnTransition'))
        self.assertIn('VAR_TEMP_2', _label_block(text, 'AzaleaTown_KurtsHouse_OnFrame'))
        for label in ('AzaleaTown_KurtsHouse_OnTransition', 'AzaleaTown_KurtsHouse_OnFrame'):
            self.assertNotIn(AZ, _label_block(text, label))
        # Well dialogue ignores Bugsy and Silver; GS Ball dialogue ignores the Well.
        interp = Interp('AzaleaTown_KurtsHouse_hns', vars={WELL: 4, AZ: 7}, flags=set())
        interp.run('AzaleaTown_KurtsHouse_EventScript_Girl2')
        self.assertEqual(interp.messages[-1], 'KurtsHouse_Text_GranddaughterSlowpokeBack')
        interp = Interp('AzaleaTown_KurtsHouse_hns', vars={WELL: 0, AZ: 5})
        interp.run('AzaleaTown_KurtsHouse_EventScript_Girl2')
        self.assertEqual(interp.messages[-1], 'KurtsHouse_Text_GranddaughterDad')
        interp = Interp('AzaleaTown_KurtsHouse_hns', vars={WELL: 4, AZ: 9})
        interp.run('AzaleaTown_KurtsHouse_EventScript_Girl2')
        self.assertEqual(interp.messages[-1], 'KurtsHouse_Text_GranddaughterSound')


class SuicuneChase(unittest.TestCase):
    MAPS = ('Route42_hns', 'CianwoodCity_hns', 'OlivineCity_hns')

    def test_route_42_sighting_waits_for_cianwood(self):
        events = json.loads((MAPS / 'Route42_hns/map.json').read_text())['coord_events']
        trigger = [e for e in events if e['script'] == 'Route42_EventScript_Suicune_Trigger']
        self.assertEqual([(e['var'], e['var_value']) for e in trigger], [('VAR_TEMP_0', '0')])
        for encounters in range(0, 10):
            with self.subTest(encounters=encounters):
                interp = Interp(*self.MAPS, vars={'VAR_SUICUNE_ENCOUNTERS': encounters})
                interp.run('Route42_MapScript_OnTransition')
                here = encounters == 2
                # Suicune is on the road, and its scene armed, only at its own step.
                self.assertEqual('FLAG_HIDE_ROUTE42_SUICUNE' in interp.flags, not here)
                self.assertEqual(interp.vars.get('VAR_TEMP_0', 0), 0 if here else 1)
                self.assertEqual(interp.vars['VAR_SUICUNE_ENCOUNTERS'], encounters)

    def test_visiting_route_42_early_does_not_stick_the_chase(self):
        interp = Interp(*self.MAPS)
        interp.run('OlivineCity_EventScript_Setup')
        self.assertEqual(interp.vars['VAR_SUICUNE_ENCOUNTERS'], 1)
        interp.run('Route42_MapScript_OnTransition')       # Mahogany side first
        self.assertEqual(interp.vars['VAR_TEMP_0'], 1)
        interp.vars.pop('VAR_TEMP_0')
        interp.run('CianwoodCity_EventScript_SuicuneTrigger')
        self.assertEqual(interp.vars['VAR_SUICUNE_ENCOUNTERS'], 2)
        interp.run('Route42_MapScript_OnTransition')       # now it is Route 42's turn
        self.assertNotIn('FLAG_HIDE_ROUTE42_SUICUNE', interp.flags)
        self.assertEqual(interp.vars.get('VAR_TEMP_0', 0), 0)
        interp.run('Route42_EventScript_Suicune_Trigger')
        self.assertEqual(interp.vars['VAR_SUICUNE_ENCOUNTERS'], 3)


class MahoganyLakeAndRadioTower(unittest.TestCase):
    MAPS = ('Mahoganytown_hns', 'MahoganyTown_Gym_hns', 'LakeOfRage_hns', 'GoldenrodCity_RadioTower_5F_hns',
            'GoldenrodCity_RadioTower_1F_hns', 'GoldenrodCity_hns', 'MahoganyTown_Shop_hns',
            'RocketHideout_B2F_hns', 'RocketHideout_B3F_hns')

    def test_pryce_does_not_touch_the_lake_and_hideout_state(self):
        for state in (0, 2, 5, 14):
            with self.subTest(state=state):
                interp = Interp(*self.MAPS, vars={MAH: state})
                interp.run('MahoganyTown_Gym_EventScript_PryceVictory')
                self.assertEqual(interp.vars[MAH], state)
                self.assertNotIn(MAH, interp.written())

    def test_gyarados_win_never_rewinds_the_hideout(self):
        for state in (0, 1, 2, 5, 14):
            interp = Interp(*self.MAPS, vars={MAH: state})
            interp.run('LakeOfRage_EventScript_Defeated_Gyarados')
            self.assertEqual(interp.vars[MAH], max(state, 2))

    def test_radio_tower_finale_resolves_without_touching_mahogany(self):
        for state in (0, 3, 14):
            interp = Interp(*self.MAPS, vars={MAH: state, GOLD: 10})
            interp.run('GoldenrodCity_RadioTower_5F_Fakeout')
            self.assertIn(RESOLVED, interp.flags)
            self.assertEqual(interp.vars[MAH], state)
            self.assertNotIn(MAH, interp.written())

    def test_scout_start_from_zero_badges_declines_then_accepts(self):
        maps = ('GoldenrodCity_hns', 'GoldenrodCity_RadioTower_1F_hns')
        interp = Interp(*maps)
        interp.run('GoldenrodCity_OnTransition')
        # The scout is visible from the first visit; the quiz works before the takeover.
        self.assertNotIn('FLAG_HIDE_GOLDENROD_ROCKET_SCOUT', interp.flags)
        interp.run('RadioTower1F_EventScript_Reception')
        self.assertIn('RadioTower1F_Text_RadioCardWomanOfferQuiz', interp.messages)
        interp.run('RadioTower1F_EventScript_ReceptionGiveRadio')
        self.assertIn('FLAG_ENABLE_RADIO', interp.flags)
        # Declining changes nothing.
        interp.answers = [0]
        interp.messages.clear()
        interp.writes.clear()
        interp.run('GoldenrodCity_EventScript_RocketScout')
        self.assertEqual(interp.vars[GOLD], 1)
        self.assertFalse(interp.written('var') - {'VAR_RESULT'})
        self.assertNotIn('FLAG_HIDE_GOLDENROD_ROCKET_SCOUT', interp.flags)
        # The warning comes right before the choice.
        self.assertEqual(interp.messages, ['GoldenrodCity_Text_RocketScout1', 'GoldenrodCity_Text_RocketScout2',
                                           'GoldenrodCity_Text_RocketScoutWarning',
                                           'GoldenrodCity_Text_RocketScoutFollow'])
        # Accepting starts the occupation: Goldenrod only, no Mahogany state, no phone call.
        interp.answers = [1]
        interp.run('GoldenrodCity_EventScript_RocketScout')
        self.assertEqual(interp.vars[GOLD], 6)
        self.assertTrue({'FLAG_HIDE_GOLDENROD_ROCKET_SCOUT', 'FLAG_HIDE_GOLDENROD_NPCS'} <= interp.flags)
        self.assertFalse({'FLAG_HIDE_GOLDENROD_ROCKETS', 'FLAG_HIDE_ROCKET_GOLDENROD_RADIOTOWER_1'} & interp.flags)
        self.assertNotIn(MAH, interp.written())
        self.assertNotIn('VAR_TRIGGER_ELM_ROCKET_CALL', interp.written())
        self.assertEqual(interp.pokenav, [])

    def test_takeover_start_never_rewinds_goldenrod(self):
        for gold in (0, 1, 8, 11):
            interp = Interp('GoldenrodCity_hns', vars={MAH: 14, GOLD: gold})
            interp.run('GoldenrodCity_EventScript_StartTakeover')
            self.assertEqual(interp.vars[MAH], 14)
            self.assertEqual(interp.vars[GOLD], max(gold, 6))

    def test_policeman_hides_with_the_scout_and_the_scout_prompts_first(self):
        block = _label_block(raw_text('GoldenrodCity_hns'), 'GoldenrodCity_EventScript_RocketScout')
        self.assertLess(block.index('MSGBOX_YESNO'), block.index('GoldenrodCity_EventScript_StartTakeover'))
        policeman = [o for o in json.loads((MAPS / 'GoldenrodCity_RadioTower_2F_hns/map.json').read_text())
                     ['object_events'] if o['script'].endswith('Policeman')]
        self.assertEqual([o['flag'] for o in policeman], ['FLAG_HIDE_GOLDENROD_ROCKET_SCOUT'])

    def test_nothing_arms_the_takeover_anywhere(self):
        for path in all_script_files():
            if 'Route24' in path.parent.name:
                continue
            text = path.read_text()
            for gone in ('TryArmRocketTakeover', 'SetupElmRocketCall', 'VAR_TRIGGER_ELM_ROCKET_CALL',
                         'Mahoganytown_EventScript_RocketTrigger', 'ElmPhoneRadioTowerRocketTakeoverText'):
                self.assertNotIn(gone, text, (path.parent.name, gone))
        # Winning the three west-Johto gyms starts nothing.
        for label, name in (('CianwoodGym_EventScript_ChuckVictory', 'CianwoodGym_hns'),
                            ('OlivineCity_Gym_EventScript_JasmineVictory', 'OlivineCity_Gym_hns'),
                            ('MahoganyTown_Gym_EventScript_PryceVictory', 'MahoganyTown_Gym_hns')):
            interp = Interp(name, flags={'FLAG_BADGE05_GET', 'FLAG_BADGE06_GET', 'FLAG_BADGE07_GET',
                                         'FLAG_DEFEATED_MAHOGANY_TOWN_GYM'})
            interp.run(label)
            self.assertNotIn(GOLD, interp.written(), label)

    def test_radio_quiz_is_unavailable_during_the_occupation_and_never_regresses_it(self):
        maps = ('GoldenrodCity_RadioTower_1F_hns',)
        for gold in range(0, 13):
            interp = Interp(*maps, vars={GOLD: gold})
            interp.run('RadioTower1F_EventScript_Reception')
            offered = 'RadioTower1F_Text_RadioCardWomanOfferQuiz' in interp.messages
            self.assertEqual(offered, not 6 <= gold <= 10, gold)
            self.assertEqual(interp.vars.get(GOLD, 0), gold)
            self.assertNotIn(GOLD, interp.written())
        interp = Interp(*maps, vars={GOLD: 8})
        interp.run('RadioTower1F_EventScript_ReceptionGiveRadio')
        self.assertEqual(interp.vars[GOLD], 8)

    def test_wing_is_owed_at_archer_and_given_once_after_baoba(self):
        maps = ('GoldenrodCity_RadioTower_5F_hns',)
        owed = 'FLAG_WAYFARER_JOHTO_RADIO_TOWER_WING_OWED'
        given = 'FLAG_WAYFARER_JOHTO_RADIO_TOWER_WING_GIVEN'
        for branch, wing in ((1, 'ITEM_SILVER_WING'), (2, 'ITEM_RAINBOW_WING')):
            # Archer is beaten before Baoba's choice: the Wing is owed, nothing is given.
            interp = Interp(*maps, vars={GOLD: 9})
            interp.vars['VAR_FACING'] = interp.get('DIR_SOUTH')
            interp.run('GoldenrodCity_RadioTower_5F_EventScript_Archer')
            self.assertIn(owed, interp.flags)
            self.assertEqual(interp.vars[GOLD], 10)
            self.assertEqual(interp.given, [])
            self.assertIn(RESOLVED, interp.flags)
            self.assertNotIn('GoldenrodCity_RadioTower_5F_Text_DirectorThanks', interp.messages)
            # The office Director only points at Baoba.
            interp.messages.clear()
            interp.run('GoldenrodCity_RadioTower_5F_EventScript_Petrel')
            self.assertEqual(interp.messages, ['GoldenrodCity_RadioTower_5F_Text_DirectorHoldsWing'])
            self.assertEqual(interp.given, [])
            # After the branch is set: a full Bag leaves it owed, a retry gives it, never twice.
            interp.vars['VAR_LUGIA_OR_HOOH'] = branch
            interp.bag_full = True
            interp.run('GoldenrodCity_RadioTower_5F_EventScript_Petrel')
            self.assertEqual((interp.given, given in interp.flags, owed in interp.flags), ([], False, True))
            interp.bag_full = False
            interp.run('GoldenrodCity_RadioTower_5F_EventScript_Petrel')
            self.assertEqual(interp.given, [wing])
            self.assertIn(given, interp.flags)
            interp.messages.clear()
            interp.run('GoldenrodCity_RadioTower_5F_EventScript_Petrel')
            self.assertEqual(interp.given, [wing])
            self.assertEqual(interp.messages[-1], 'GoldenrodCity_RadioTower_5F_Text_DirectorIntro')

    def test_wing_with_the_branch_already_chosen_comes_from_the_cutscene_once(self):
        maps = ('GoldenrodCity_RadioTower_5F_hns',)
        interp = Interp(*maps, vars={GOLD: 9, 'VAR_LUGIA_OR_HOOH': 1, 'VAR_FACING': Interp('GoldenrodCity_hns').get('DIR_SOUTH')})
        interp.run('GoldenrodCity_RadioTower_5F_EventScript_Archer')
        self.assertEqual(interp.given, ['ITEM_SILVER_WING'])
        interp.run('GoldenrodCity_RadioTower_5F_EventScript_Petrel')
        self.assertEqual(interp.given, ['ITEM_SILVER_WING'])
        # A full Bag during the cutscene leaves the Wing with the office Director.
        full = Interp(*maps, vars={GOLD: 9, 'VAR_LUGIA_OR_HOOH': 2, 'VAR_FACING': Interp('GoldenrodCity_hns').get('DIR_WEST')},
                      bag_full=True)
        full.run('GoldenrodCity_RadioTower_5F_EventScript_Archer')
        self.assertEqual(full.given, [])
        self.assertIn(RESOLVED, full.flags)
        full.bag_full = False
        full.run('GoldenrodCity_RadioTower_5F_EventScript_Petrel')
        self.assertEqual(full.given, ['ITEM_RAINBOW_WING'])

    def test_resolution_unlocks_only_the_merchant_dialogue(self):
        interp = Interp('GoldenrodCity_RadioTower_5F_hns', vars={GOLD: 10, MAH: 3, WELL: 2})
        interp.run('GoldenrodCity_RadioTower_5F_Fakeout')
        self.assertEqual((interp.vars[MAH], interp.vars[WELL]), (3, 2))
        self.assertNotIn(MAH, interp.written())
        self.assertNotIn(WELL, interp.written())

    def test_petrel_never_rewinds_the_takeover(self):
        for gold in (7, 8, 9, 10):
            interp = Interp('GoldenrodCity_RadioTower_5F_hns', vars={GOLD: gold})
            interp.run('GoldenrodCity_RadioTower_5F_EventScript_Petrel')
            self.assertGreaterEqual(interp.vars[GOLD], gold)

    def test_merchant_has_no_road_block_and_reads_the_resolved_flag(self):
        events = json.loads((MAPS / 'Mahoganytown_hns/map.json').read_text())['coord_events']
        self.assertEqual(events, [])
        text = raw_text('Mahoganytown_hns')
        self.assertNotIn('MerchantTrigger', text)
        self.assertNotIn('PushPlayer', text)
        self.assertNotIn('%s, 17' % MAH, text)
        for flags, expected in (((), False), ((RESOLVED,), True)):
            interp = Interp('Mahoganytown_hns', vars={MAH: 5}, flags=flags)
            interp.run('MahoganyTown_EventScript_MerchantRageCandyBar')
            self.assertEqual('MahoganyTown_Text_RageCandyBarMerchantSoldOut' in interp.messages, expected)

    def test_rage_candy_bar_checks_room_before_taking_money(self):
        label = 'MahoganyTown_EventScript_MerchantRageCandyBar'
        full = Interp('Mahoganytown_hns', bag_full=True)
        full.run(label)
        self.assertEqual(full.vars.get('VAR_MONEY_SPENT', 0), 0)
        roomy = Interp('Mahoganytown_hns')
        roomy.run(label)
        self.assertEqual(roomy.vars['VAR_MONEY_SPENT'], 300)
        for branch in raw_text('Mahoganytown_hns').split('removemoney 300')[:-1]:
            self.assertIn('checkitemspace ITEM_RAGE_CANDY_BAR', branch.rsplit('showmoneybox', 1)[1])

    def test_takeover_music_reads_goldenrod_not_mahogany(self):
        code = (GAME / 'src/overworld.c').read_text()
        body = code[code.index('static bool16 IsRocketTakeover'):]
        body = body[:body.index('u16 GetLocationMusic')]
        self.assertIn('VAR_GOLDENROD_CITY_STATE', body)
        self.assertIn('FLAG_WAYFARER_JOHTO_RADIO_TOWER_RESOLVED', body)
        self.assertNotIn('VAR_MAHOGANY_TOWN_STATE', body)

    def test_gate_toll_keeps_reading_lake_values(self):
        text = raw_text('Gate_Route43_hns')
        for value in range(1, 6):
            self.assertIn('goto_if_eq %s, %d,' % (MAH, value), text)


class EcruteakAndMorty(unittest.TestCase):
    def test_morty_before_the_burned_tower_leaves_its_state(self):
        for state in (0, 1, 2, 3, 4):
            interp = Interp('EcruteakCity_Gym_hns', vars={ECR: state})
            interp.run('EcruteakCity_Gym_EventScript_Morty')
            self.assertEqual(interp.vars[ECR], state)
            self.assertNotIn(ECR, interp.written())
            self.assertIn('FLAG_BADGE04_GET', interp.flags)

    def test_surf_giver_only_advances_from_a_beaten_rocket(self):
        maps = ('EcruteakCity_Theater_hns',)
        for label in ('EcruteakCity_Theater_EventScript_SurfGuy',
                      'EcruteakCity_Theater_EventScript_TriggerSurfGuy'):
            for state in range(0, 4):
                for ceremony in (0, 1, 2, 3):
                    interp = Interp(*maps, vars={THEATER: state, CEREMONY: ceremony})
                    interp.run(label)
                    self.assertEqual(interp.vars[THEATER], 3 if state == 2 else state, (label, state))
                    self.assertEqual(interp.vars[CEREMONY], ceremony)
                    # His conversation gives Surf only once the Rocket is beaten; the
                    # trigger itself only fires at theater state 2.
                    gives = state >= 2 or label.endswith('TriggerSurfGuy')
                    self.assertEqual('FLAG_RECEIVED_HM_SURF' in interp.flags, gives, (label, state))

    def test_surf_handoff_survives_a_full_bag_and_is_given_once(self):
        maps = ('EcruteakCity_Theater_hns',)
        for label in ('EcruteakCity_Theater_EventScript_SurfGuy',
                      'EcruteakCity_Theater_EventScript_TriggerSurfGuy'):
            full = Interp(*maps, vars={THEATER: 2}, bag_full=True)
            full.items = set()
            full.run(label)
            self.assertNotIn('FLAG_RECEIVED_HM_SURF', full.flags, label)
            self.assertEqual(full.vars[THEATER], 2, label)
            retry = Interp(*maps, vars={THEATER: 2})
            retry.items = set()
            retry.run('EcruteakCity_Theater_EventScript_SurfGuy')
            self.assertIn('FLAG_RECEIVED_HM_SURF', retry.flags)
            again = Interp(*maps, vars=dict(retry.vars), flags=retry.flags)
            again.run('EcruteakCity_Theater_EventScript_SurfGuy')
            self.assertNotIn('ITEM_HM_SURF', again.messages)
            self.assertEqual(again.written(), set(), label)

    def test_ceremony_gives_back_the_theater_npcs_it_removes(self):
        # removeobject hides through the NPCs' shared flag; each ending that removes
        # them must clear it again before it finishes.
        text = raw_text('EcruteakCity_Theater_hns')
        removals = [m.start() for m in re.finditer(r'removeobject LOCALID_ECRUTEAK_SISTER\b', text)]
        self.assertEqual(len(removals), 2)
        for start in removals:
            ending = text[start:].split('\trelease\n', 1)[0]
            self.assertIn('clearflag FLAG_HIDE_ECRUTEAK_CITY_THEATER_NPCS', ending)

    def test_surf_trigger_with_a_full_bag_walks_him_back(self):
        text = raw_text('EcruteakCity_Theater_hns')
        block = _label_block(text, 'EcruteakCity_Theater_EventScript_TriggerSurfGuyBagFull')
        self.assertIn('EcruteakCity_Theater_Movement_SurfGuy2', block)
        self.assertIn('EcruteakCity_Theater_EventScript_TriggerSurfGuyBagFull',
                      _label_block(text, 'EcruteakCity_Theater_EventScript_TriggerSurfGuy'))

    def test_elm_handoff_leaves_the_theater_npcs_and_surf_giver_visible(self):
        handoff = raw_text('NewBarkTown_Lab_hns')
        self.assertNotIn('setflag FLAG_HIDE_ECRUTEAK_CITY_THEATER_NPCS', handoff)
        for name in ('EcruteakCity_Theater_hns', 'EcruteakCity_hns'):
            self.assertNotIn('setflag FLAG_HIDE_ECRUTEAK_CITY_THEATER_NPCS', raw_text(name), name)

    def test_ceremony_scenes_move_the_ceremony_variable_forward_only(self):
        interp = Interp('EcruteakCity_Theater_hns', vars={CEREMONY: 3, THEATER: 3})
        interp.run('EcruteakCity_Theater_EventScript_LegendaryCutscene')
        self.assertEqual(interp.vars[CEREMONY], 3)
        self.assertEqual(interp.vars[THEATER], 3)
        for name in ('TinTower_RoofDay_hns', 'WhirlIslands_LugiaChamber_hns'):
            self.assertIn('setvar_forward %s, KIMONO_CEREMONY_RESOLVED' % CEREMONY, raw_text(name))
        # Nothing but the ceremony and the chambers writes the ceremony, and Elm no longer starts it.
        for path in all_script_files():
            if CEREMONY in path.read_text():
                self.assertIn(path.parent.name, ('EcruteakCity_Theater_hns', 'TinTower_RoofDay_hns',
                                                 'WhirlIslands_LugiaChamber_hns', 'ReceptionGate_hns',
                                                 'NewBarkTown_Lab_hns', 'EcruteakCity_hns'))
        self.assertNotRegex(raw_text('NewBarkTown_Lab_hns'), r'setvar\w*\s+%s' % CEREMONY)

    def test_the_old_theater_entry_triggers_are_gone(self):
        events = json.loads((MAPS / 'EcruteakCity_Theater_hns/map.json').read_text())['coord_events']
        for event in events:
            self.assertEqual(event['var'], THEATER, event)
            self.assertNotIn('PreBattle', event['script'])
        self.assertNotIn('PreBattle', raw_text('EcruteakCity_Theater_hns'))
        # Ecruteak's Silver tile reads neither ceremony nor theater state.
        city = json.loads((MAPS / 'EcruteakCity_hns/map.json').read_text())['coord_events']
        silver = [e for e in city if e['script'] == 'EcruteakCity_Trigger_Silver']
        self.assertEqual([(e['var'], e['var_value']) for e in silver], [('VAR_TEMP_0', '0')])
        interp = Interp('EcruteakCity_hns', vars={THEATER: 3, CEREMONY: 2}, flags={RESOLVED})
        interp.run('EcruteakCity_Trigger_Silver')
        self.assertEqual((interp.vars[THEATER], interp.vars[CEREMONY]), (3, 2))

    def test_whitney_owns_her_state(self):
        for path in ('GoldenrodCity_Gym_hns/scripts.inc', 'GoldenrodCity_Gym_hns/map.json'):
            text = (MAPS / path).read_text()
            self.assertNotIn(GOLD, text)
            self.assertIn(WHITNEY, text)


class BagFullEndings(unittest.TestCase):
    """The interpreter treats a goto to an unknown label as the script ending, so check
    textually that every bag-full path ends the script and releases the player."""
    MAPS = ('AzaleaTown_hns', 'AzaleaTown_KurtsHouse_hns', 'AzaleaTown_House1_hns', 'IlexForest_hns',
            'Mahoganytown_hns', 'EcruteakCity_Theater_hns', 'EcruteakCity_House2_hns', 'OlivineCity_Cafe_hns',
            'GoldenrodCity_BikeShop_hns', 'GoldenrodCity_FlowerShop_hns', 'SproutTower_3F_hns',
            'CianwoodCity_hns', 'RocketHideout_B2F_hns')

    def test_bag_full_branches_jump_to_an_ending_label(self):
        checked = 0
        for map_name in self.MAPS:
            text = raw_text(map_name)
            lines = text.splitlines()
            for number, line in enumerate(lines):
                match = re.match(r'\s*goto_if_eq VAR_RESULT, FALSE, (\w+)', line)
                if not match or not re.search(r'giveitem|checkitemspace', ' '.join(lines[max(0, number - 3):number])):
                    continue
                label = match.group(1)
                checked += 1
                self.assertNotEqual(label, 'Common_EventScript_BagIsFull', map_name)  # returns without releasing
                if label == 'Common_EventScript_ShowBagIsFull':
                    continue
                block = _label_block(text, label)
                self.assertRegex(block, r'(?m)^\s*release\n\s*end\b', (map_name, label))
        self.assertGreaterEqual(checked, 8)

    def test_charcoal_survives_a_full_bag(self):
        full = Interp('AzaleaTown_House1_hns', vars={'VAR_ILEX_FOREST_FARFETCHD': 3}, bag_full=True)
        full.run('AzaleaTown_House1_EventScript_Apprentice3')
        self.assertNotIn('FLAG_GOT_CHARCOAL', full.flags)
        ok = Interp('AzaleaTown_House1_hns', vars={'VAR_ILEX_FOREST_FARFETCHD': 3})
        ok.run('AzaleaTown_House1_EventScript_Apprentice3')
        self.assertIn('FLAG_GOT_CHARCOAL', ok.flags)

    def test_route42_eusine_starts_hidden_from_the_new_game(self):
        new_game = (GAME / 'data/scripts/new_game.inc').read_text()
        reset = new_game.split('EventScript_ResetAllMapFlagsHnS::', 1)[1].split('\n\n', 1)[0]
        self.assertIn('setflag FLAG_HIDE_ROUTE42_EUSINE\n', reset)


class SharedStateWrites(unittest.TestCase):
    """Static guard: shared story variables only ever move forward."""

    # The Burned Tower's own steps (ECR 2-4) are gated by their triggers' values.
    FORWARD_ONLY = (AZ, WELL, MAH, GOLD, CEREMONY)

    def test_no_plain_setvar_on_forward_only_variables(self):
        offenders = []
        for path in all_script_files():
            for number, line in enumerate(path.read_text().splitlines(), 1):
                parts = line.split('@')[0].split()
                if len(parts) >= 2 and parts[0] == 'setvar' and parts[1].rstrip(',') in self.FORWARD_ONLY:
                    # The GS Ball chain's own restart from 10 after Celebi escapes.
                    if (path.parent.name, line.strip()) == ('AzaleaTown_KurtsHouse_hns',
                                                             'setvar VAR_AZALEA_TOWN_STATE, 8'):
                        continue
                    offenders.append('%s:%d %s' % (path.parent.name, number, line.strip()))
        self.assertEqual(offenders, [])

    def test_theater_variable_is_rocket_and_surf_only(self):
        values = set()
        for path in all_script_files():
            for line in path.read_text().splitlines():
                parts = line.split('@')[0].replace(',', ' ').split()
                if len(parts) >= 3 and parts[0] in ('setvar', 'setvar_forward') and parts[1] == THEATER:
                    values.add(int(parts[2]))
        self.assertEqual(values, {0, 1, 2, 3} - {0})

    def test_other_adventures_do_not_write_foreign_state(self):
        def writes(map_name, var):
            return re.search(r'(?m)^\s*setvar(_forward)?\s+%s\b' % var, raw_text(map_name)) is not None
        self.assertFalse(writes('MahoganyTown_Gym_hns', MAH))
        self.assertFalse(writes('EcruteakCity_Gym_hns', ECR))
        self.assertFalse(writes('GoldenrodCity_RadioTower_1F_hns', GOLD))
        self.assertFalse(writes('GoldenrodCity_RadioTower_5F_hns', MAH))
        self.assertFalse(writes('Mahoganytown_hns', MAH) and 'RocketTrigger' in raw_text('Mahoganytown_hns')
                         and re.search(r'setvar\w*\s+%s,\s*16' % MAH, raw_text('Mahoganytown_hns')))
        for path in all_script_files():
            self.assertNotRegex(path.read_text(), r'(?m)^\s*setvar\w*\s+%s,\s*(15|16|17)\b' % MAH)


def _scene(maps, label, texts, *, vars=None, flags=(), battle=False, host=()):
    return {'maps': maps, 'label': label, 'texts': set(texts), 'vars': vars or {}, 'flags': set(flags),
            'battle': battle, 'host': set(host)}


# Silver's scenes by chapter: the script that plays it, its Silver-only text, the host state it needs,
# and the host variables it may move even when Silver is not part of it.
SCENES = {
    2: _scene(('CherrygroveCity_hns',), 'CherryGroveCity_EventScript_TriggerSilver',
              ['CherrygroveCity_Text_RivalSeen'], vars={'VAR_CHERRYGROVE_CITY_STATE': 3}, battle=True,
              host=['VAR_CHERRYGROVE_CITY_STATE']),
    3: _scene(('SproutTower_3F_hns',), 'SproutTower_3F_EventScript_TriggerSceneLeft',
              ['SproutTower_Text_ElderLecturesRival']),
    4: _scene(('AzaleaTown_hns',), 'AzaleaTown_EventScript_SilverTriggerTop',
              ['AzaleaTown_Text_RivalBefore', 'AzaleaTown_Text_RivalBeforeNoWell'],
              flags=['FLAG_DEFEATED_AZALEA_TOWN_GYM'], battle=True),
    5: _scene(('BurnedTower_1F_hns',), 'BurnedTower_1F_EventScript_Silver', ['BurnedTowerSilver_BeforeText'],
              vars={ECR: 2}, battle=True, host=[ECR]),
    6: _scene(('OlivineCity_hns',), 'OlivineCity_EventScript_SilverTrigger', ['OlivineCity_Text_SilverEncounter'],
              vars={'VAR_OLIVINE_CITY_STATE': 1}),
    7: _scene(('RocketHideout_B3F_hns',), 'RocketHideout_B3F_Trigger_Silver',
              ['RocketHideout_B3F_Text_Rival', 'RocketHideout_B3F_Text_RivalNeutral'], vars={MAH: 7}, host=[MAH]),
    8: _scene(('GoldenrodCity_UndergroundSwitches_hns',), 'GoldenrodCity_UndergroundSwitches_EventScript_SilverTriggerTop',
              ['GoldenrodUnderground_Text_SilverBefore'], vars={GOLD: 8}, battle=True, host=[GOLD]),
    9: _scene(('EcruteakCity_hns',), 'EcruteakCity_Trigger_Silver', ['EcruteakCity_Text_Silver2'],
              flags=[RESOLVED]),
    10: _scene(('VictoryRoadKanto_1F_hns',), 'VictoryRoadKanto_1F_EventScript_Silver', ['VictoryRoad_Text_RivalBefore'],
               battle=True),
    11: _scene(('MtMoon_Cave_hns',), 'MtMoon_Cave_EventScript_Silver', ['MtMoon_Cave_Text_Rival_Before'], battle=True),
    12: _scene(('IndigoPlateau_PokemonCenter_hns',), 'IndigoPlateau_EventScript_Silver',
               ['IndigoPlateau_Text_RivalEntrance1'], flags=[won(11)], battle=True),
}
BATTLE_CHAPTERS = (2, 4, 5, 8, 10, 11)
NO_SILVER_WRITES = {'VAR_RESULT', 'VAR_0x8004', 'VAR_0x8005', 'VAR_0x8006', 'VAR_0x8007', 'VAR_TEMP_0', 'VAR_TEMP_1'}


def play(chapter, *, johto=True, started=None, flags=(), vars=None, battle='win', answers=1, extra_maps=()):
    scene = SCENES[chapter]
    if started is None:
        started = 10 if chapter == 11 else 0  # Mt. Moon only follows Victory Road
    interp = Interp(*scene['maps'], *extra_maps, johto=johto, answers=answers,
                    vars={**scene['vars'], CHAPTER: started, **(vars or {})}, flags=scene['flags'] | set(flags))
    interp.battle = battle
    interp.run(scene['label'])
    return interp


def silver_text(chapter, interp):
    return bool(SCENES[chapter]['texts'] & set(interp.messages))


def silver_writes(chapter, interp):
    """Everything a scene wrote beyond the engine scratch variables and its host's own progress."""
    return interp.written() - NO_SILVER_WRITES - SCENES[chapter]['host']


class SilverChapters(unittest.TestCase):
    def test_every_scene_follows_the_chapter_table(self):
        for started in (0, 2, 4, 5, 8, 10, 11):
            wins = [(), (started,) if started else (), tuple(c for c in BATTLE_CHAPTERS if c <= started)]
            for won_chapters in wins:
                for extra in ((), (played(6), played(7), played(9))):
                    flags = {won(c) for c in won_chapters} | set(extra)
                    for chapter in SCENES:
                        interp = play(chapter, started=started, flags=flags)
                        full = flags | SCENES[chapter]['flags']
                        expected = silver_playable(chapter, True, started, full)
                        with self.subTest(chapter=chapter, started=started, flags=sorted(flags)):
                            self.assertEqual(silver_text(chapter, interp), expected)
                            self.assertEqual(bool(interp.battles), expected and SCENES[chapter]['battle'])

    def test_starting_a_battle_stores_the_chapter_just_before_it(self):
        for chapter in BATTLE_CHAPTERS + (12,):
            interp = play(chapter)
            with self.subTest(chapter=chapter):
                self.assertEqual(len(interp.battles), 1)
                if chapter == 12:
                    continue  # the daily rematch never moves the saved chapter
                self.assertEqual(interp.battles[0][1], chapter)
                self.assertEqual(interp.vars[CHAPTER], chapter)
                self.assertTrue({won(chapter), WON_ANY} <= interp.flags)

    def test_a_loss_leaves_the_battle_offered_and_the_win_unrecorded(self):
        for chapter in BATTLE_CHAPTERS:
            lost = play(chapter, battle='lose')
            with self.subTest(chapter=chapter):
                self.assertEqual(lost.battles[0][1], chapter)
                self.assertEqual(lost.vars[CHAPTER], chapter)
                self.assertFalse({won(chapter), WON_ANY} & lost.flags)
                again = play(chapter, started=chapter, flags=lost.flags, vars={k: v for k, v in lost.vars.items()
                                                                               if k != CHAPTER})
                self.assertTrue(silver_text(chapter, again))
                self.assertEqual(len(again.battles), 1)
                self.assertIn(won(chapter), again.flags)

    def test_a_later_battle_retires_earlier_scenes_without_rewards(self):
        for later in BATTLE_CHAPTERS:
            for chapter in SCENES:
                if chapter >= later or chapter in (9, 12):
                    continue
                interp = play(chapter, started=later)
                with self.subTest(later=later, chapter=chapter):
                    retired = not silver_playable(chapter, True, later, set())
                    self.assertEqual(silver_text(chapter, interp), not retired)
                    if retired:
                        self.assertEqual(interp.battles, [])
                        self.assertEqual(silver_writes(chapter, interp), set())

    def test_non_battle_scenes_never_change_the_stored_chapter(self):
        for chapter in (3, 6, 7, 9):
            interp = play(chapter, started=0)
            with self.subTest(chapter=chapter):
                self.assertTrue(silver_text(chapter, interp))
                self.assertEqual(interp.vars[CHAPTER], 0)

    def test_olivine_before_azalea_leaves_both_battles(self):
        maps = [SCENES[c]['maps'][0] for c in (4, 5, 6)]
        interp = Interp(*maps, vars={ECR: 2, 'VAR_OLIVINE_CITY_STATE': 1},
                        flags={'FLAG_DEFEATED_AZALEA_TOWN_GYM'})
        interp.run(SCENES[6]['label'])
        self.assertIn(played(6), interp.flags)
        self.assertEqual(interp.vars.get(CHAPTER, 0), 0)
        interp.run(SCENES[4]['label'])
        interp.run(SCENES[5]['label'])
        self.assertEqual([chapter for _, chapter in interp.battles], [4, 5])
        self.assertTrue({won(4), won(5)} <= interp.flags)

    def test_chapter_state_is_only_written_forward_and_before_a_battle(self):
        for path in all_script_files():
            for number, line in enumerate(path.read_text().splitlines(), 1):
                parts = line.split('@')[0].split()
                if len(parts) >= 2 and parts[1].rstrip(',') == CHAPTER:
                    self.assertEqual(parts[0], 'setvar_forward', '%s:%d' % (path.parent.name, number))

    def test_scene_trigger_scripts_need_no_starter_flag(self):
        for chapter, scene in SCENES.items():
            for name in scene['maps']:
                self.assertNotIn('FLAG_JOHTO_STARTER_CHOICE_COMMITTED', raw_text(name), name)

    def test_azalea_scene_fires_after_later_azalea_steps_have_passed_state_5(self):
        # Ilex Forest and the GS Ball can finish before Bugsy; the old state-5 tile would never fire.
        for azalea in (1, 7, 9):
            interp = play(4, vars={AZ: azalea})
            self.assertTrue(silver_text(4, interp), azalea)
            self.assertEqual(interp.vars[AZ], max(azalea, 6))
        interp = Interp(*SCENES[4]['maps'], vars={AZ: 5}, flags=set())
        interp.run(SCENES[4]['label'])
        self.assertEqual((interp.messages, interp.battles), ([], []))  # Bugsy not beaten yet

    def test_indigo_daily_follows_the_mt_moon_win(self):
        interp = Interp(*SCENES[12]['maps'], johto=True, flags=set())
        interp.run(SCENES[12]['label'])
        self.assertEqual((interp.messages, interp.battles), ([], []))
        for johto in (True, False):
            interp = Interp(*SCENES[12]['maps'], johto=johto, flags={won(11)})
            interp.run(SCENES[12]['label'])
            self.assertEqual(bool(interp.battles), johto)


class SilverNeedsTheTheft(unittest.TestCase):
    def test_no_chapter_from_sprout_tower_on_plays_before_the_lab_theft(self):
        for chapter in SCENES:
            if chapter < 3:
                continue
            for lab in (0, 2, 3, 4):
                interp = play(chapter, vars={LAB: lab}, started=10 if chapter == 11 else 0)
                with self.subTest(chapter=chapter, lab=lab):
                    self.assertFalse(silver_text(chapter, interp))
                    self.assertEqual(interp.battles, [])
            ran = play(chapter, vars={LAB: 5}, started=10 if chapter == 11 else 0)
            with self.subTest(chapter=chapter, lab=5):
                self.assertTrue(silver_text(chapter, ran) or ran.battles)

    def test_the_c_special_checks_the_lab_state_for_chapter_three_on(self):
        c = (GAME / 'src/wayfarer_johto_story.c').read_text()
        self.assertRegex(c, r'gSpecialVar_0x8004 >= SILVER_CHAPTER_SPROUT_TOWER && VarGet\(VAR_NEWBARKTOWN_LABSTATE\) < 5')

    def test_earlier_chapters_still_play_without_the_errand(self):
        for chapter in (2,):
            interp = play(chapter, vars={LAB: 2})
            self.assertTrue(silver_text(chapter, interp))


class EggChainOrder(unittest.TestCase):
    def arm(self, *, lab, badge, state=1):
        interp = Interp('VioletCity_hns', vars={'VAR_VIOLET_CITY_STATE': state, LAB: lab},
                        flags={'FLAG_DEFEATED_VIOLET_GYM'} if badge else set())
        interp.run('VioletCity_EventScript_ArmElmCall')
        return interp

    def test_elms_violet_call_is_armed_only_once_falkner_fell_and_elm_has_the_egg(self):
        for lab in (2, 3, 4):
            self.assertEqual(self.arm(lab=lab, badge=True).vars['VAR_VIOLET_CITY_STATE'], 1)
        self.assertEqual(self.arm(lab=5, badge=False).vars['VAR_VIOLET_CITY_STATE'], 1)
        self.assertEqual(self.arm(lab=5, badge=True).vars['VAR_VIOLET_CITY_STATE'], 3)
        self.assertEqual(self.arm(lab=5, badge=True, state=4).vars['VAR_VIOLET_CITY_STATE'], 4)

    def test_every_frame_script_target_moves_its_own_variable_on_every_path(self):
        # An ON_FRAME map_script_2 target that ends without moving the variable it matches on restarts
        # every frame and freezes the player. Check the Violet Elm call, a coord trigger and frame target.
        for johto in (True, False):
            for lab in (0, 2, 4, 5):
                interp = Interp('VioletCity_hns', johto=johto, vars={'VAR_VIOLET_CITY_STATE': 3, LAB: lab},
                                flags={'FLAG_HIDE_VIOLET_CITY_AIDE'})
                interp.run('VioletCity_EventScript_ElmCall_Trigger')
                self.assertEqual(interp.vars['VAR_VIOLET_CITY_STATE'], 4, (johto, lab))
                self.assertFalse(interp.locked)
        text = raw_text('VioletCity_hns')
        self.assertNotIn('ElmCallWaiting', text)
        self.assertIn('call VioletCity_EventScript_ArmElmCall', text)
        self.assertIn('goto_if_lt VAR_NEWBARKTOWN_LABSTATE, 5', raw_text('VioletCity_Gym_hns'))

    def elm_talk(self, *, lab, goldenrod, egg):
        flags = {'FLAG_JOHTO_STARTER_CHOICE_COMMITTED'} | ({'FLAG_RECEIVED_TOGEPI_EGG', 'FLAG_SHOWN_ELM_TOGEPI'} if egg else set())
        interp = Interp('NewBarkTown_Lab_hns', vars={LAB: lab, GOLD: goldenrod}, flags=flags)
        interp.run('NewBarkTown_Lab_EventScript_ElmCampaignErrand')
        return interp

    def test_elm_asks_after_the_egg_only_when_the_player_has_it(self):
        waiting = 'NewBarkTown_Lab_Text_ElmWaitingEggHatch'
        # A player who visited Goldenrod without the Togepi Egg still gets the errand's own lines.
        for lab, text in ((2, 'NewBarkTown_Lab_Text_ElmDirections1'), (3, 'NewBarkTown_Lab_Text_ElmDirections1'),
                          (5, 'NewBarkTown_Lab_Text_ElmStudyingEgg')):
            interp = self.elm_talk(lab=lab, goldenrod=1, egg=False)
            self.assertNotIn(waiting, interp.messages)
            self.assertIn(text, interp.messages)
        # With the egg received and Togepi not yet shown, he asks.
        flags = {'FLAG_JOHTO_STARTER_CHOICE_COMMITTED', 'FLAG_RECEIVED_TOGEPI_EGG'}
        interp = Interp('NewBarkTown_Lab_hns', vars={LAB: 5, GOLD: 1}, flags=flags)
        interp.run('NewBarkTown_Lab_EventScript_ElmCampaignErrand')
        self.assertIn(waiting, interp.messages)

    def test_zuki_recalls_violet_only_after_the_violet_scene(self):
        for violet, recalls in ((0, False), (1, False), (2, True)):
            interp = zuki_talk(extra_vars={'VAR_VIOLET_CITY_KIMONO_GIRL': violet}, lab=5)
            self.assertEqual('EcruteakCity_Theater_Text_ZukiMetInVioletEgg' in interp.messages, recalls)


EGG_CALL_SCRIPTS = 'data/scripts/wayfarer_johto_elm_egg_call.inc'
EGG_CALL_OWED = 'FLAG_WAYFARER_JOHTO_ELM_EGG_CALL_OWED'
# Each town that can play Elm's egg call, with its load script and frame table.
EGG_CALL_TOWNS = {
    'CherrygroveCity_hns': ('CherryGroveCity_OnTransition', 'CherryGroveCity_OnFrame'),
    'AzaleaTown_hns': ('AzaleaTown_OnTransition', 'AzaleaTown_OnFrame'),
    'GoldenrodCity_hns': ('GoldenrodCity_OnTransition', 'GoldenrodCity_OnFrame'),
    'EcruteakCity_hns': ('EcruteakCity_OnTransition', 'EcruteakCity_OnFrame'),
    'OlivineCity_hns': ('OlivineCity_MapScript_OnTransition', 'OlivineCity_OnFrame'),
    'CianwoodCity_hns': ('CianwoodCity_EventScript_CityEnter', 'CianwoodCity_OnFrame'),
    'Mahoganytown_hns': ('Mahoganytown_OnTransition', 'Mahoganytown_OnFrame'),
    'BlackthornCity_hns': ('BlackthornCity_EventScript_CityEnter', 'BlackthornCity_OnFrame'),
}
EGG_CALL_FRAME = 'map_script_2 VAR_TEMP_C, 1, WayfarerJohto_EventScript_ElmEggCall'


class ElmEggCall(unittest.TestCase):
    """The Togepi Egg handoff owes Elm's call; the first Johto town loaded afterwards plays it."""

    def egg_handoff(self, johto):
        interp = Interp('VioletCity_PokemonCenter_hns', EGG_CALL_SCRIPTS, johto=johto)
        interp.run('VioletCity_PokemonCenter_EventScript_Aide_GiveEgg')
        return interp

    def load(self, town, flags, party=()):
        interp = Interp(town, EGG_CALL_SCRIPTS, flags=flags)
        interp.party = set(party)
        interp.run(EGG_CALL_TOWNS[town][0])
        return interp

    def test_the_egg_handoff_owes_the_call_to_the_johto_origin_only(self):
        for johto in (True, False):
            with self.subTest(johto=johto):
                interp = self.egg_handoff(johto)
                self.assertIn('FLAG_RECEIVED_TOGEPI_EGG', interp.flags)
                self.assertEqual(EGG_CALL_OWED in interp.flags, johto)
                # The rest of the handoff still runs for a visitor.
                self.assertIn('FLAG_HIDE_VIOLET_CITY_AIDE', interp.flags)

    def test_every_town_after_violet_arms_and_plays_the_owed_call(self):
        for town, (transition, frame) in EGG_CALL_TOWNS.items():
            with self.subTest(town=town):
                text = raw_text(town)
                self.assertIn('call WayfarerJohto_EventScript_ArmElmEggCall', _label_block(text, transition))
                table = _label_block(text, frame)
                # Last in the table, so a town's own arrival scene plays first.
                entries = [line.strip() for line in table.splitlines() if 'map_script_2' in line]
                self.assertEqual(entries[-1], EGG_CALL_FRAME)
                self.assertIn('MAP_SCRIPT_ON_FRAME_TABLE, %s' % frame, text)
                self.assertEqual(self.load(town, {EGG_CALL_OWED}).vars.get('VAR_TEMP_C', 0), 1)
                self.assertEqual(self.load(town, set()).vars.get('VAR_TEMP_C', 0), 0)
        # Violet just handed the Egg over and New Bark is Elm's own town.
        for town in ('VioletCity_hns', 'NewBarkTown_hns'):
            self.assertNotIn('WayfarerJohto_EventScript_ArmElmEggCall', raw_text(town))

    def test_an_egg_received_after_goldenrod_still_gets_the_call(self):
        # The open world: Goldenrod first, the Egg later. The call is not tied to Goldenrod's first visit.
        first = self.load('GoldenrodCity_hns', set())
        self.assertIn('FLAG_WAYFARER_JOHTO_SETUP_GOLDENROD', first.flags)
        self.assertEqual(first.vars.get('VAR_TEMP_C', 0), 0)
        flags = set(first.flags) | (self.egg_handoff(True).flags & {EGG_CALL_OWED})
        later = self.load('GoldenrodCity_hns', flags)
        self.assertEqual(later.vars.get('VAR_TEMP_C', 0), 1)

    def test_the_call_plays_once_and_never_waits(self):
        interp = Interp(EGG_CALL_SCRIPTS, flags={EGG_CALL_OWED}, vars={'VAR_TEMP_C': 1})
        interp.run('WayfarerJohto_EventScript_ElmEggCall')
        self.assertEqual(interp.pokenav, ['WayfarerJohto_Text_ElmEggCall'])
        self.assertEqual(interp.vars['VAR_TEMP_C'], 0)
        self.assertNotIn(EGG_CALL_OWED, interp.flags)
        self.assertFalse(interp.locked)
        self.assertEqual(self.load('AzaleaTown_hns', interp.flags).vars.get('VAR_TEMP_C', 0), 0)

    def test_elm_hears_the_egg_hatched_when_togepi_is_in_the_party(self):
        for species in ('SPECIES_TOGEPI', 'SPECIES_TOGETIC', 'SPECIES_TOGEKISS'):
            with self.subTest(species=species):
                interp = Interp(EGG_CALL_SCRIPTS, flags={EGG_CALL_OWED})
                interp.party = {species}
                interp.run('WayfarerJohto_EventScript_ElmEggCall')
                self.assertEqual(interp.pokenav, ['WayfarerJohto_Text_ElmEggCallHatched'])

    def test_showing_elm_the_togepi_first_settles_the_call(self):
        interp = self.load('EcruteakCity_hns', {EGG_CALL_OWED, 'FLAG_SHOWN_ELM_TOGEPI'})
        self.assertEqual(interp.vars.get('VAR_TEMP_C', 0), 0)
        self.assertNotIn(EGG_CALL_OWED, interp.flags)


BILL_MET = 'FLAG_WAYFARER_SEVII_BILL_MET'
ONE_ISLAND_BILL_HIDDEN = 'FLAG_WAYFARER_SEVII_HIDE_ONE_ISLAND_BILL'
SEVII_STORY = 'data/scripts/wayfarer_sevii/story/local_adventures.inc'
# Each BILL scene: its map or script file, its talk label, and its first-meeting and already-met openings.
BILL_SCENES = {
    'route25': ('Route25_BillsHouse_hns', 'Route25_BillsHouse_EventScript_Bill',
                'Route25_BillsHouse_Text_BillNeedsHelp', 'Route25_BillsHouse_Text_BillNeedsHelpKnown'),
    'ecruteak': ('EcruteakCity_PokemonCenter_hns', 'EcruteakCity_PokemonCenter_EventScript_Bill',
                 'EcruteakCity_PokemonCenter1F_Text_Bill1', 'EcruteakCity_PokemonCenter1F_Text_Bill1Known'),
    'one_island': (SEVII_STORY, 'WayfarerSevii_Story_EventScript_BillMeteorite',
                   'WayfarerSevii_Story_Text_BillMeteoriteOffer', 'WayfarerSevii_Story_Text_BillMeteoriteOfferKnown'),
}


class BillAcquaintance(unittest.TestCase):
    """BILL introduces himself once, in whichever of his scenes comes first, and leaves One Island after the errand."""

    def meet(self, scene, flags, answers=1, give_ok=1):
        source, label, _, _ = BILL_SCENES[scene]
        interp = Interp(source, flags=flags, answers=answers)
        interp.specials['WayfarerSevii_TryGiveItemThenSetFlag'] = give_ok
        interp.run(label)
        return interp

    def test_only_the_first_scene_introduces_bill_in_any_order(self):
        for order in permutations(BILL_SCENES):
            with self.subTest(order=order):
                flags = set()
                for index, scene in enumerate(order):
                    interp = self.meet(scene, flags)
                    _, _, intro, greeting = BILL_SCENES[scene]
                    self.assertEqual(intro in interp.messages, index == 0)
                    self.assertEqual(greeting in interp.messages, index > 0)
                    self.assertIn(BILL_MET, interp.flags)
                    flags = interp.flags

    def test_declining_still_counts_as_meeting(self):
        for scene in ('route25', 'one_island'):
            with self.subTest(scene=scene):
                interp = self.meet(scene, set(), answers=0)
                self.assertIn(BILL_MET, interp.flags)
                again = self.meet(scene, interp.flags)
                self.assertIn(BILL_SCENES[scene][3], again.messages)

    def test_ecruteak_still_tells_the_storage_story_either_way(self):
        for flags in (set(), {BILL_MET}):
            interp = self.meet('ecruteak', flags)
            self.assertIn('EcruteakCity_PokemonCenter1F_Text_Bill2', interp.messages)
            self.assertIn('FLAG_HIDE_ECRUTEAK_BILL', interp.flags)

    def test_one_island_bill_catches_his_boat_after_the_meteorite(self):
        interp = self.meet('one_island', set())
        self.assertIn('FLAG_WAYFARER_SEVII_METEORITE_RECEIVED', interp.flags)
        self.assertIn('WayfarerSevii_Story_Text_BillCatchingBoat', interp.messages)
        self.assertIn(ONE_ISLAND_BILL_HIDDEN, interp.flags)
        # Declining or a full Key Items pocket keeps him there with the offer open.
        for answers, give_ok in ((0, 1), (1, 0)):
            stays = self.meet('one_island', set(), answers=answers, give_ok=give_ok)
            self.assertNotIn(ONE_ISLAND_BILL_HIDDEN, stays.flags)
            self.assertNotIn('FLAG_WAYFARER_SEVII_METEORITE_RECEIVED', stays.flags)

    def test_one_island_bill_object_uses_the_departure_flag(self):
        manifest = json.loads((GAME / 'src/data/wayfarer_sevii_maps.json').read_text())
        center = next(m for m in manifest['maps'] if m['source_map'] == 'OneIsland_PokemonCenter_1F_Frlg')
        bill = next(e for e in center['retained_events']['object_events']
                    if e['source'].get('local_id') == 'LOCALID_ONE_ISLAND_POKEMON_CENTER_BILL')
        self.assertEqual(bill['overrides']['flag'], ONE_ISLAND_BILL_HIDDEN)
        self.assertEqual(bill['overrides']['script'], 'WayfarerSevii_Story_EventScript_BillMeteorite')


class BaobaTalk(unittest.TestCase):
    def talk(self, branch, answers=0):
        interp = Interp('Route39_hns', vars={BRANCH: branch}, answers=answers)
        interp.run('Route39_EventScript_Baoba')
        return interp

    def test_talking_to_baoba_runs_the_same_legend_choice_as_the_strip(self):
        interp = self.talk(0)
        self.assertIn('Route39_Text_BaobaIntro', interp.messages)
        self.assertEqual(interp.vars[BRANCH], 2)  # the interpreter reads multichoice as 0: the GOLD (Ho-Oh) case
        self.assertIn('FLAG_ENABLE_BAOBA_MATCH_CALL', interp.flags)
        self.assertFalse(interp.locked)
        # The same branch values as the strip's trigger.
        text = raw_text('Route39_hns')
        self.assertIn('case 0, Route39_EventScript_LegendaryTriggerGold', text)
        self.assertIn('"script": "Route39_EventScript_Baoba"', (MAPS / 'Route39_hns/map.json').read_text())

    def test_a_chosen_branch_is_never_changed_by_talking(self):
        interp = self.talk(2)
        self.assertEqual(interp.vars[BRANCH], 2)
        self.assertEqual(interp.messages, ['Route39_Text_BaobaAfter'])
        self.assertNotIn(BRANCH, interp.written())

    def test_olivine_call_waits_on_having_met_baoba(self):
        for met in (False, True):
            interp = Interp('OlivineCity_hns', vars={'VAR_SAFARI_ZONE_GATE_STATE': 1},
                            flags={'FLAG_ENABLE_BAOBA_MATCH_CALL'} if met else set())
            interp.run('OlivineCity_EventScript_BaobaCall')
            self.assertEqual(len(interp.pokenav), int(met))
            self.assertEqual(interp.vars['VAR_SAFARI_ZONE_GATE_STATE'], 2)


class FullBagHandoffs(unittest.TestCase):
    def test_hm_whirlpool_waits_for_room_and_leaves_the_finale_pending(self):
        interp = Interp('RocketHideout_B2F_hns', vars={MAH: 13, 'VAR_ELECTRODES_FAINTED': 3}, bag_full=True)
        interp.items = set()
        interp.run('RocketHideout_B2F_Trigger_Electrode')
        self.assertEqual(interp.given, [])
        self.assertEqual(interp.vars[MAH], 13)
        self.assertEqual(interp.beats_paid, [])
        self.assertFalse(interp.locked)
        ok = Interp('RocketHideout_B2F_hns', vars={MAH: 13, 'VAR_ELECTRODES_FAINTED': 3})
        ok.items = set()
        ok.run('RocketHideout_B2F_Trigger_Electrode')
        self.assertEqual(ok.given, ['ITEM_HM_WHIRLPOOL'])
        self.assertEqual(ok.vars[MAH], 14)

    def test_the_bells_keep_the_trial_pending_with_a_full_bag(self):
        for branch, bell in ((1, 'ITEM_TIDAL_BELL'), (2, 'ITEM_CLEAR_BELL')):
            interp = Interp(*LEGENDARY_MAPS, vars={BRANCH: branch, THEATER: 3, CEREMONY: STARTED, LAB: 5},
                            flags={RESOLVED}, bag_full=True)
            interp.items = {WINGS[branch]}
            interp.tr = LEGENDARY_TR
            interp.run('EcruteakCity_Theater_EventScript_Zuki')
            self.assertEqual(interp.given, [], branch)
            self.assertEqual(interp.battles, [], branch)
            self.assertLess(interp.vars.get(CEREMONY, 0), DONE)
            self.assertFalse(interp.locked)
            ok = zuki_talk(branch=branch, theater=3, ceremony=STARTED)
            self.assertEqual(ok.given, [bell])
            self.assertEqual(ok.vars[CEREMONY], DONE)

    def test_basement_key_waits_for_room(self):
        interp = Interp('GoldenrodCity_RadioTower_5F_hns', vars={GOLD: 6}, bag_full=True)
        interp.run('GoldenrodCity_RadioTower_5F_EventScript_Petrel')
        self.assertEqual(interp.given, [])
        self.assertEqual(interp.vars[GOLD], 6)
        ok = Interp('GoldenrodCity_RadioTower_5F_hns', vars={GOLD: 6})
        ok.run('GoldenrodCity_RadioTower_5F_EventScript_Petrel')
        self.assertEqual(ok.given, ['ITEM_BASEMENT_KEY'])
        self.assertEqual(ok.vars[GOLD], 7)

    def test_dragon_pulse_waits_for_room_and_clair_stays(self):
        for label in ('DragonsDen_Cavern_Trigger_ClairLeft', 'DragonsDen_Cavern_Trigger_ClairMid',
                      'DragonsDen_Cavern_Trigger_ClairRight', 'DragonsDen_Cavern_EventScript_ClairTalk'):
            interp = Interp('DragonsDen_Cavern_hns', vars={'VAR_BLACKTHORN_CITY_STATE': 3}, bag_full=True)
            interp.run(label)
            with self.subTest(label=label):
                self.assertEqual(interp.given, [])
                self.assertEqual(interp.vars['VAR_BLACKTHORN_CITY_STATE'], 3)
                self.assertNotIn('FLAG_HIDE_DRAGONS_DEN_CAVERN_CLAIR', interp.flags)
                self.assertFalse(interp.locked)
        talk = Interp('DragonsDen_Cavern_hns', vars={'VAR_BLACKTHORN_CITY_STATE': 3})
        talk.run('DragonsDen_Cavern_EventScript_ClairTalk')
        self.assertEqual(talk.given, ['ITEM_TM_DRAGON_PULSE'])
        self.assertEqual(talk.vars['VAR_BLACKTHORN_CITY_STATE'], 4)
        self.assertIn(BALL_OWED, talk.flags)

    def test_red_scale_is_never_lost_to_a_full_bag(self):
        full = Interp('Route30_MrPokemonsHouse_hns', bag_full=True)
        full.run('MrPokemonHouse_EventScript_MrPokemon_RedScale_Accepted')
        text = raw_text('Route30_MrPokemonsHouse_hns')
        body = _label_block(text, 'MrPokemonHouse_EventScript_MrPokemon_RedScale_NoRoom')
        self.assertIn('giveitem ITEM_RED_SCALE', body)
        self.assertIn('giveitem ITEM_EXP_SHARE\n', _label_block(text, 'MrPokemonHouse_EventScript_MrPokemon_RedScale_Accepted'))


class SilverVisitors(unittest.TestCase):
    def test_no_scene_plays_or_writes_silver_state_for_a_visitor(self):
        for chapter in SCENES:
            for started in (0, 10):
                interp = play(chapter, johto=False, started=started)
                with self.subTest(chapter=chapter, started=started):
                    self.assertFalse(silver_text(chapter, interp))
                    self.assertEqual(interp.battles, [])
                    self.assertEqual(silver_writes(chapter, interp), set())
                    self.assertFalse([name for name, value, kind in interp.writes
                                      if kind == 'flag' and value == 0 and 'SILVER' in name])

    def test_visitor_scene_entries_do_not_freeze_the_player(self):
        for chapter in SCENES:
            interp = play(chapter, johto=False)
            with self.subTest(chapter=chapter):
                self.assertFalse(interp.locked)

    def test_every_silver_object_is_hidden_on_load_for_a_visitor(self):
        for name, (maps, label, flag, extra_vars, extra_flags) in LOAD_HIDES.items():
            for started in (0, 10):
                interp = Interp(*maps, johto=False, vars={CHAPTER: started, **extra_vars}, flags=extra_flags)
                interp.run(label)
                with self.subTest(map=name, started=started):
                    self.assertIn(flag, interp.flags)
                    self.assertFalse([w for w in interp.writes if w[0] == flag and w[1] == 0])

    def test_new_bark_silver_is_hidden_for_the_hoenn_origin_too(self):
        interp = Interp('NewBarkTown_hns', johto=False, vars={'VAR_NEWBARK_TOWN_STATE': 2})
        interp.run('NewBarkTown_OnTransition')
        self.assertIn('FLAG_HIDE_SILVER_NEWBARKTOWN', interp.flags)
        source_c = (GAME / 'src/wayfarer_origin.c').read_text()
        self.assertNotIn('FlagClear(FLAG_HIDE_SILVER_NEWBARKTOWN)', source_c)
        self.assertIn('FlagSet(FLAG_HIDE_SILVER_NEWBARKTOWN)', source_c)

    def test_new_bark_silver_shows_for_a_fresh_johto_origin_only(self):
        interp = Interp('NewBarkTown_hns', johto=True, flags={'FLAG_HIDE_SILVER_NEWBARKTOWN'},
                        vars={'VAR_NEWBARK_TOWN_STATE': 2})
        interp.run('NewBarkTown_OnTransition')
        self.assertNotIn('FLAG_HIDE_SILVER_NEWBARKTOWN', interp.flags)
        interp = Interp('NewBarkTown_hns', johto=True, vars={'VAR_NEWBARK_TOWN_STATE': 2, CHAPTER: 2})
        interp.run('NewBarkTown_OnTransition')
        self.assertIn('FLAG_HIDE_SILVER_NEWBARKTOWN', interp.flags)

    def test_burned_tower_release_and_morty_complete_without_silver(self):
        for johto, started, flags in ((False, 0, ()), (True, 8, ()), (True, 0, (won(5),))):
            interp = Interp('BurnedTower_1F_hns', 'BurnedTower_B1F_hns', johto=johto,
                            vars={ECR: 2, CHAPTER: started}, flags=flags)
            interp.run('BurnedTower_1F_EventScript_Silver')
            with self.subTest(johto=johto, started=started):
                self.assertEqual(interp.battles, [])
                self.assertEqual(interp.messages, ['BurnedTower_1F_Text_FloorGaveWay'])
                self.assertEqual(interp.vars[ECR], 3)
                interp.run('BurnedTower_B1F_EventScript_ReleaseBeasts')
                self.assertEqual(interp.vars[ECR], 4)
                self.assertIn('FLAG_RELEASED_BEASTS', interp.flags)
                self.assertIn('FLAG_HIDE_ECRUTEAK_CITY_SAGE', interp.flags)  # Morty's Gym door opens

    def test_burned_tower_silver_has_his_own_hide_flag(self):
        events = json.loads((MAPS / 'BurnedTower_1F_hns/map.json').read_text())['object_events']
        flags = {event['local_id']: event['flag'] for event in events if 'local_id' in event}
        self.assertEqual(flags['LOCALID_BURNED_TOWER_SILVER'], 'FLAG_WAYFARER_JOHTO_HIDE_BURNED_TOWER_SILVER')
        self.assertEqual(flags['LOCALID_BURNED_TOWER_EUSINE'], 'FLAG_HIDE_BURNED_TOWER_NPCS')

    def test_underground_step_happens_without_silver(self):
        for johto, started, flags in ((False, 0, ()), (True, 10, ()), (True, 0, (won(8),))):
            for label in ('SilverTriggerTop', 'SilverTriggerBot'):
                interp = Interp(*SCENES[8]['maps'], johto=johto, vars={GOLD: 8, CHAPTER: started}, flags=flags)
                interp.run('GoldenrodCity_UndergroundSwitches_EventScript_' + label)
                with self.subTest(johto=johto, started=started, label=label):
                    self.assertEqual(interp.vars[GOLD], 9)
                    self.assertEqual(interp.battles, [])
                    self.assertEqual(interp.messages, [])

    def test_underground_loss_waits_for_a_win_or_a_later_chapter(self):
        lost = play(8, battle='lose')
        self.assertEqual(lost.vars[GOLD], 8)
        self.assertTrue(silver_playable(8, True, lost.vars[CHAPTER], lost.flags))
        retired = play(8, started=10, vars={GOLD: 8})
        self.assertEqual(retired.vars[GOLD], 9)

    def test_hideout_progress_does_not_wait_on_silver(self):
        for johto, started in ((False, 0), (True, 8)):
            interp = Interp(*SCENES[7]['maps'], johto=johto, vars={MAH: 7, CHAPTER: started})
            interp.run('RocketHideout_B3F_Trigger_Silver')
            self.assertEqual(interp.vars[MAH], 8)
            self.assertNotIn(played(7), interp.flags)
        pattern = re.compile(r'(?:goto_if_\w+|call_if_\w+|map_script_2)\s+VAR_MAHOGANY_TOWN_STATE,\s*8\b')
        for path in all_script_files():
            self.assertIsNone(pattern.search(path.read_text()), path.parent.name)
        for path in MAPS.glob('*/map.json'):
            for kind in ('coord_events', 'bg_events', 'object_events'):
                for event in json.loads(path.read_text()).get(kind, []):
                    self.assertFalse(event.get('var') == MAH and event.get('var_value') == '8', path.parent.name)


# (maps, transition label, hide flag, vars, flags) for every Silver object that exists on load
LOAD_HIDES = {
    'New Bark': (('NewBarkTown_hns',), 'NewBarkTown_OnTransition', 'FLAG_HIDE_SILVER_NEWBARKTOWN',
                 {'VAR_NEWBARK_TOWN_STATE': 2}, set()),
    'Cherrygrove': (('CherrygroveCity_hns',), 'CherryGroveCity_OnTransition', 'FLAG_HIDE_SILVER_CHERRYGROVE', {}, set()),
    'Sprout Tower 3F': (('SproutTower_3F_hns',), 'SproutTower_3F_OnTransition', 'FLAG_HIDE_SPROUT_TOWER_SILVER', {}, set()),
    'Azalea': (('AzaleaTown_hns',), 'AzaleaTown_OnTransition', 'FLAG_HIDE_AZALEA_TOWN_SILVER', {},
               {'FLAG_WAYFARER_JOHTO_SETUP_AZALEA'}),
    'Burned Tower 1F': (('BurnedTower_1F_hns',), 'BurnedTower_1F_OnTransition',
                        'FLAG_WAYFARER_JOHTO_HIDE_BURNED_TOWER_SILVER', {ECR: 2}, set()),
    'Victory Road 1F': (('VictoryRoadKanto_1F_hns',), 'VictoryRoadKanto_1F_OnTransition',
                        'FLAG_HIDE_VICTORY_ROAD_SILVER', {}, set()),
    'Mt. Moon': (('MtMoon_Cave_hns',), 'MtMoon_Cave_OnTransition', 'FLAG_HIDE_MTMOON_SILVER', {}, set()),
    'Indigo Center': (('IndigoPlateau_PokemonCenter_hns',), 'IndigoPlateau_Pokecenter_OnTransition',
                      'FLAG_HIDE_INDIGO_PLATEAU_SILVER', {}, {won(11)}),
}
# The objects whose visibility is fully derived (shown as well as hidden) on every load.
DERIVED = {'Burned Tower 1F': 5, 'Victory Road 1F': 10, 'Mt. Moon': 11, 'Indigo Center': 12}


class SilverVisibility(unittest.TestCase):
    def test_derived_objects_follow_the_chapter_rules_on_every_load(self):
        for name, chapter in DERIVED.items():
            maps, label, flag, extra_vars, extra_flags = LOAD_HIDES[name]
            for started in (0, 2, 5, 8, 10, 11):
                for wins in ((), tuple(c for c in BATTLE_CHAPTERS if c <= started)):
                    flags = {won(c) for c in wins} | set(extra_flags)
                    for stale in (True, False):
                        interp = Interp(*maps, vars={CHAPTER: started, **extra_vars},
                                        flags=flags | ({flag} if stale else set()))
                        interp.run(label)
                        with self.subTest(map=name, started=started, wins=wins, stale=stale):
                            self.assertEqual(flag not in interp.flags,
                                             silver_playable(chapter, True, started, flags))

    def test_mt_moon_is_hidden_until_victory_road_has_started(self):
        maps, label, flag, _, _ = LOAD_HIDES['Mt. Moon']
        for started, shown in ((0, False), (8, False), (10, True), (11, True)):
            interp = Interp(*maps, vars={CHAPTER: started})
            interp.run(label)
            self.assertEqual(flag not in interp.flags, shown, started)
        interp = Interp(*maps, vars={CHAPTER: 11}, flags={won(11)})
        interp.run(label)
        self.assertIn(flag, interp.flags)
        self.assertNotIn('FLAG_HIDE_MTMOON_SILVER', (GAME / 'data/scripts/new_game.inc').read_text())

    def test_hide_only_objects_are_hidden_once_retired(self):
        for name in ('Cherrygrove', 'Sprout Tower 3F', 'Azalea'):
            maps, label, flag, extra_vars, extra_flags = LOAD_HIDES[name]
            chapter = {'Cherrygrove': 2, 'Sprout Tower 3F': 3, 'Azalea': 4}[name]
            for started in (0, 2, 4, 5, 8, 10):
                interp = Interp(*maps, vars={CHAPTER: started, **extra_vars}, flags=extra_flags)
                interp.run(label)
                with self.subTest(map=name, started=started):
                    if not silver_playable(chapter, True, started, set()):
                        self.assertIn(flag, interp.flags)
                    else:
                        self.assertNotIn(flag, interp.flags)


class SilverDialogue(unittest.TestCase):
    def test_azalea_drops_the_rocket_question_without_the_well(self):
        for well, text in ((0, 'AzaleaTown_Text_RivalBeforeNoWell'), (2, 'AzaleaTown_Text_RivalBeforeNoWell'),
                           (3, 'AzaleaTown_Text_RivalBefore'), (4, 'AzaleaTown_Text_RivalBefore')):
            interp = play(4, vars={WELL: well})
            self.assertIn(text, interp.messages, well)
            self.assertNotIn('AzaleaTown_Text_RivalBefore' if well < 3 else 'AzaleaTown_Text_RivalBeforeNoWell',
                             interp.messages, well)
        no_well = re.search(r'AzaleaTown_Text_RivalBeforeNoWell:\n(.*?)\$', raw_text('AzaleaTown_hns'), re.S)[1]
        self.assertNotIn('ROCKET', no_well)

    def test_underground_before_line_needs_an_earlier_win(self):
        for won_before, text in ((False, 'GoldenrodUnderground_Text_SilverFirstBattle'),
                                 (True, 'GoldenrodUnderground_Text_SilverBeatenBefore')):
            interp = play(8, flags=[WON_ANY] if won_before else [])
            self.assertIn(text, interp.messages)
            self.assertEqual(len([m for m in interp.messages if m.startswith('GoldenrodUnderground_Text_Silver')
                                  and ('Beaten' in m or 'First' in m)]), 1)
        self.assertNotIn('beat me', re.search(r'SilverFirstBattle:\n(.*?)\$', raw_text('GoldenrodCity_UndergroundSwitches_hns'), re.S)[1])

    def test_underground_after_line_needs_the_hideout(self):
        lance = 'GoldenrodUnderground_Text_SilverAfterLance'
        interp = play(8, flags=[played(7)])
        self.assertIn(lance, interp.messages)
        interp = play(8)
        self.assertNotIn(lance, interp.messages)
        self.assertEqual(interp.messages[-2:], ['GoldenrodUnderground_Text_SilverAfter',
                                                'GoldenrodUnderground_Text_SilverAfterEnd'])

    def test_hideout_line_is_neutral_without_olivine(self):
        self.assertIn('RocketHideout_B3F_Text_Rival', play(7, flags=[played(6)]).messages)
        interp = play(7)
        self.assertIn('RocketHideout_B3F_Text_RivalNeutral', interp.messages)
        neutral = re.search(r'RivalNeutral:\n(.*?)\$', raw_text('RocketHideout_B3F_hns'), re.S)[1]
        self.assertNotIn("Didn't I tell you", neutral)

    def test_victory_road_after_line_needs_the_hideout(self):
        dragon = 'VictoryRoad_Text_RivalDragonMaster'
        self.assertIn(dragon, play(10, flags=[played(7)]).messages)
        self.assertNotIn(dragon, play(10).messages)
        defeat = re.search(r'RivalDefeat:\n(.*?)\$', raw_text('VictoryRoadKanto_1F_hns'), re.S)[1]
        self.assertTrue(defeat.rstrip().endswith('What you possess, and what I lack…'.strip()), defeat)
        self.assertNotIn('dragon', defeat)

    def test_victory_road_opener_drops_the_league_question_after_indigo(self):
        question = 'VictoryRoad_Text_RivalLeagueQuestion'
        self.assertIn(question, play(10).messages)
        self.assertNotIn(question, play(10, flags=[INDIGO_ENTERED]).messages)
        body = play(10, flags=[INDIGO_ENTERED]).messages
        self.assertEqual(body[0], 'VictoryRoad_Text_RivalBefore')
        opener = re.search(r'RivalBefore:\n(.*?)\$', raw_text('VictoryRoadKanto_1F_hns'), re.S)[1]
        self.assertTrue(opener.lstrip().startswith('.string "…Don\'t make me laugh.'))

    def test_mt_moon_drops_since_i_lost_without_a_win(self):
        beaten = play(11, started=10, flags=[WON_ANY])
        self.assertIn('MtMoon_Cave_Text_Rival_BeforeBeaten', beaten.messages)
        first = play(11, started=10)
        self.assertIn('MtMoon_Cave_Text_Rival_BeforeFirst', first.messages)
        self.assertNotIn('MtMoon_Cave_Text_Rival_BeforeBeaten', first.messages)
        text = re.search(r'BeforeFirst:\n(.*?)\$', raw_text('MtMoon_Cave_hns'), re.S)[1]
        self.assertNotIn('Since I lost to you', text)


class VictoryRoadCorridor(unittest.TestCase):
    def test_declining_and_losing_leave_the_corridor_passable(self):
        declined = play(10, answers=0)
        self.assertEqual(declined.battles, [])
        self.assertEqual(declined.messages[-1], 'VictoryRoad_Text_RivalDeclined')
        self.assertEqual(silver_writes(10, declined), set())
        self.assertTrue(silver_playable(10, True, 0, declined.flags))  # the offer stays available
        lost = play(10, battle='lose')
        self.assertTrue(silver_playable(10, True, lost.vars[CHAPTER], lost.flags))
        # Neither touches Route 27 or the League corridor's state.
        for interp in (declined, lost):
            self.assertNotIn('VAR_ROUTE27_STATE', interp.written())

    def test_corridor_has_no_trigger_and_silver_stands_off_every_path(self):
        data = json.loads((MAPS / 'VictoryRoadKanto_1F_hns/map.json').read_text())
        self.assertEqual(data['coord_events'], [])
        silver = [e for e in data['object_events'] if e.get('local_id') == 'LOCALID_VICTORYROAD_SILVER'][0]
        self.assertEqual(silver['script'], 'VictoryRoadKanto_1F_EventScript_Silver')
        tile = (silver['x'], silver['y'])
        self.assertEqual(tile, (26, 6))
        walkable = victory_road_walkable()
        self.assertIn(tile, walkable)
        pocket = {(26, 5), (26, 6)}
        # The alcove is a dead end: nothing but the lane's side opens into it ...
        for x, y in pocket:
            for nx, ny in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                if (nx, ny) in walkable and (nx, ny) not in pocket:
                    self.assertEqual((nx, ny), (x + 1, y), (x, y))
        # ... and closing it changes no route between the corridor's two ends.
        without = walkable - pocket
        self.assertEqual(reachable(without, (28, 3)), reachable(walkable, (28, 3)) - pocket)
        lane = {(x, 7) for x in (27, 28, 29)}
        self.assertTrue(lane <= reachable(without, (28, 3)))
        self.assertIn((28, 10), reachable(without, (28, 3)))

    def test_league_corridor_story_state_is_independent_of_silver(self):
        text = raw_text('VictoryRoadKanto_1F_hns')
        self.assertNotIn('VAR_ROUTE27_STATE', text)
        self.assertNotIn('LeagueCircuit', text)


def victory_road_walkable():
    import struct
    data = (GAME / 'data/layouts/VictoryRoadKanto_1F_hns/map.bin').read_bytes()
    width, height = 50, 30
    tiles = struct.unpack('<%dH' % (width * height), data)
    return {(x, y) for y in range(height) for x in range(width) if not (tiles[y * width + x] >> 10) & 3}


def reachable(walkable, start):
    seen, todo = {start}, [start]
    while todo:
        x, y = todo.pop()
        for step in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if step in walkable and step not in seen:
                seen.add(step)
                todo.append(step)
    return seen


class ElmAndSeedForVisitors(unittest.TestCase):
    def test_no_elm_call_plays_for_a_visitor(self):
        cases = (
            ('VioletCity_hns', 'VioletCity_EventScript_ElmCall_Trigger', {'VAR_VIOLET_CITY_STATE': 3},
             'VAR_VIOLET_CITY_STATE', 4),
            ('BlackthornCity_hns', 'BlackthornCity_EventScript_Call', {'VAR_BLACKTHORN_CITY_STATE': 4},
             'VAR_BLACKTHORN_CITY_STATE', 5),
            ('NewBarkTown_hns', 'NewBarkTown_EventScript_ElmCallAfterLeague', {'VAR_NEWBARK_TOWN_STATE': 6},
             'VAR_NEWBARK_TOWN_STATE', 7),
        )
        for map_name, label, vars_, state, after in cases:
            for johto in (True, False):
                interp = Interp(map_name, johto=johto, vars={**vars_, LAB: 5}, flags={'FLAG_HIDE_VIOLET_CITY_AIDE'})
                interp.run(label)
                with self.subTest(map=map_name, johto=johto):
                    self.assertEqual(bool(interp.pokenav), johto)
                    # Every call moves its state on, so no frame script stays armed for a visitor.
                    self.assertEqual(interp.vars[state], after)
                    self.assertFalse(interp.locked)
                    if map_name == 'VioletCity_hns':
                        self.assertEqual('FLAG_HIDE_VIOLET_CITY_AIDE' in interp.flags, not johto)
                        self.assertEqual('FLAG_HIDE_NEWBARKTOWN_LAB_AIDE' in interp.flags, johto)

    def test_ceremony_scenes_and_calls_write_no_lab_state(self):
        for path in all_script_files():
            for number, line in enumerate(path.read_text().splitlines(), 1):
                parts = line.split('@')[0].replace(',', ' ').split()
                if len(parts) >= 3 and parts[0] in ('setvar', 'setvar_forward', 'addvar') \
                        and parts[1] == 'VAR_NEWBARKTOWN_LABSTATE':
                    # Only Elm's errand writes the lab state, and only its own values 0-6.
                    self.assertIn(path.parent.name, ('NewBarkTown_Lab_hns', 'Route30_MrPokemonsHouse_hns',
                                                     'NewBarkTown_PlayersHouse_1F_hns'), (path.parent.name, number))
                    self.assertLessEqual(int(parts[2]), 6, (path.parent.name, number))

    def test_den_trial_owes_the_master_ball_without_lab_state(self):
        for label in ('DragonsDen_Cavern_Trigger_ClairLeft', 'DragonsDen_Cavern_Trigger_ClairMid',
                      'DragonsDen_Cavern_Trigger_ClairRight'):
            interp = Interp('DragonsDen_Cavern_hns', vars={'VAR_BLACKTHORN_CITY_STATE': 3})
            interp.run(label)
            self.assertEqual(interp.vars['VAR_BLACKTHORN_CITY_STATE'], 4, label)
            self.assertIn(BALL_OWED, interp.flags, label)
            self.assertNotIn(LAB, interp.written(), label)

    def test_blackthorn_call_advances_for_the_johto_origin_and_never_touches_the_lab(self):
        for lab_state in (0, 3, 5, 6):
            interp = Interp('BlackthornCity_hns', vars={'VAR_BLACKTHORN_CITY_STATE': 4, LAB: lab_state})
            interp.run('BlackthornCity_EventScript_Call')
            self.assertEqual(interp.vars['VAR_BLACKTHORN_CITY_STATE'], 5)
            self.assertEqual(interp.vars[LAB], lab_state)
            self.assertEqual(len(interp.pokenav), 1)

    def test_visitor_elder_line_sends_them_to_elm_while_the_ball_is_owed(self):
        maps = ('DragonsDen_Shrine_hns',)
        line = 'DragonsDen_Shrine_Text_ElderElmAskedForYou'
        # Before or after Blackthorn's frame script moved the city on.
        for city in (4, 5):
            for got_dratini in (False, True):
                flags = {BALL_OWED} | ({'FLAG_GOT_DRATINI'} if got_dratini else set())
                interp = Interp(*maps, johto=False, vars={'VAR_BLACKTHORN_CITY_STATE': city}, flags=flags)
                interp.run('DragonsDen_Shrine_EventScript_Elder')
                self.assertIn(line, interp.messages, (city, got_dratini))
                self.assertNotIn(LAB, interp.written())
                # Quiet once the Ball is taken.
                interp.messages.clear()
                interp.flags.add(BALL_GOT)
                interp.run('DragonsDen_Shrine_EventScript_Elder')
                self.assertNotIn(line, interp.messages)
        # The Johto origin hears Elm's call instead; the Elder stays quiet.
        interp = Interp(*maps, johto=True, vars={'VAR_BLACKTHORN_CITY_STATE': 4}, flags={BALL_OWED})
        interp.run('DragonsDen_Shrine_EventScript_Elder')
        self.assertNotIn(line, interp.messages)
        # Before the trial completes he says nothing about Elm.
        interp = Interp(*maps, johto=False, vars={'VAR_BLACKTHORN_CITY_STATE': 3})
        interp.run('DragonsDen_Shrine_EventScript_Elder')
        self.assertNotIn(line, interp.messages)

    def test_visitor_blackthorn_frame_script_leaves_state_four_without_a_call(self):
        # BlackthornCity_OnFrame runs the call every frame while the city is at 4, holding the
        # player, so the visitor's skip must move it on too.
        self.assertIn('map_script_2 VAR_BLACKTHORN_CITY_STATE, 4, BlackthornCity_EventScript_Call',
                      raw_text('BlackthornCity_hns'))
        interp = Interp('BlackthornCity_hns', johto=False, vars={'VAR_BLACKTHORN_CITY_STATE': 4})
        interp.run('BlackthornCity_EventScript_Call')
        self.assertEqual((interp.vars['VAR_BLACKTHORN_CITY_STATE'], interp.pokenav), (5, []))

    def test_master_ball_at_tr_zero_once_for_both_origins_and_after_a_full_pocket(self):
        for johto in (True, False):
            interp = Interp('NewBarkTown_Lab_hns', johto=johto, flags={BALL_OWED}, bag_full=True)
            interp.run('NewBarkTown_Lab_EventScript_Elm')
            self.assertEqual((interp.given, BALL_GOT in interp.flags), ([], False), johto)
            interp.bag_full = False
            interp.run('NewBarkTown_Lab_EventScript_Elm')
            self.assertEqual(interp.given, ['ITEM_MASTER_BALL'], johto)
            self.assertIn(BALL_GOT, interp.flags)
            self.assertEqual('NewBarkTown_Lab_Text_VisitorElmIntroduces' in interp.messages, not johto)
            interp.run('NewBarkTown_Lab_EventScript_Elm')
            interp.run('NewBarkTown_Lab_EventScript_Elm')
            self.assertEqual(interp.given, ['ITEM_MASTER_BALL'], johto)
        block = _label_block(raw_text('NewBarkTown_Lab_hns'), 'NewBarkTown_Lab_EventScript_ElmMasterBall')
        self.assertNotRegex(block, 'TrainerRating|TRAINER_RATING')

    def test_master_ball_works_at_every_errand_stage_and_the_errand_still_completes(self):
        stages = {
            'before the egg return': ({LAB: 4}, set()),
            'before the Violet aide': ({LAB: 6}, {'FLAG_HIDE_NEWBARKTOWN_LAB_AIDE'}),
            'with the aide waiting and no starter yet': ({LAB: 1}, {'FLAG_HIDE_NEWBARKTOWN_LAB_AIDE'}),
            'after the ceremony': ({LAB: 6, CEREMONY: 3}, set()),
        }
        for name, (vars_, flags) in stages.items():
            interp = Interp('NewBarkTown_Lab_hns', vars=vars_, flags=set(flags) | {BALL_OWED})
            before = vars_[LAB]
            interp.run('NewBarkTown_Lab_EventScript_Elm')
            self.assertEqual(interp.given, ['ITEM_MASTER_BALL'], name)
            self.assertEqual(interp.vars[LAB], before, name)
            self.assertNotIn(LAB, interp.written(), name)
        # The errand still completes: the egg return runs after the ball was taken.
        interp = Interp('NewBarkTown_Lab_hns', vars={LAB: 4}, flags={BALL_OWED})
        interp.run('NewBarkTown_Lab_EventScript_Elm')
        interp.run('NewBarkTown_Lab_EventScript_PoliceEpisode')
        self.assertEqual(interp.vars[LAB], 5)
        # After the ceremony Elm's errand talk is not stuck on the ceremony lines.
        interp = Interp('NewBarkTown_Lab_hns', vars={LAB: 5, CEREMONY: 3},
                        flags={BALL_OWED, BALL_GOT, 'FLAG_WAYFARER_JOHTO_ELM_TICKET_RECEIVED'})
        interp.run('NewBarkTown_Lab_EventScript_Elm')
        self.assertIn('NewBarkTown_Lab_Text_ElmStudyingEgg', interp.messages)

    def test_master_ball_handoff_no_longer_starts_the_ceremony(self):
        for johto in (True, False):
            lab = Interp('NewBarkTown_Lab_hns', johto=johto, flags={BALL_OWED})
            lab.run('NewBarkTown_Lab_EventScript_Elm')
            self.assertEqual(lab.vars.get(CEREMONY, 0), 0)
            self.assertFalse(lab.written() & {THEATER, 'FLAG_HIDE_ECRUTEAK_SILVER', 'FLAG_HIDE_ECRUTEAK_CITY_THEATER_NPCS',
                                              'FLAG_HIDE_ECRUTEAK_CITY_THEATER_KIMONOS', CEREMONY, LAB})
            # The trial is not open (no Wing, TR 0), so Elm does not mention the Kimono Girls.
            self.assertNotIn('NewBarkTown_Lab_Text_KimonoGirls', lab.messages)
            self.assertNotIn('INTERIM', raw_text('NewBarkTown_Lab_hns'))

    def test_elm_mentions_the_kimono_girls_only_while_the_trial_is_open_and_unfinished(self):
        text = raw_text('NewBarkTown_Lab_hns')
        self.assertNotIn('since that EGG got you', text)
        # The hint does not wait for the Dragon's Den: no Master Ball owed or received.
        for branch in (1, 2):
            talk = Interp('NewBarkTown_Lab_hns', vars={LAB: 6, BRANCH: branch, 'VAR_GOLDENROD_CITY_STATE': 1},
                          flags={RESOLVED, 'FLAG_RECEIVED_TOGEPI_EGG', 'FLAG_SHOWN_ELM_TOGEPI'})
            talk.items = {WINGS[branch]}
            talk.tr = LEGENDARY_TR
            talk.run('NewBarkTown_Lab_EventScript_Elm')
            self.assertIn('NewBarkTown_Lab_Text_KimonoWaiting', talk.messages, branch)
        for johto in (True, False):
            for branch in (1, 2):
                cases = (  # (ceremony, wing held, radio tower resolved, tr, expected)
                    (0, True, True, LEGENDARY_TR, True),
                    (STARTED, True, True, LEGENDARY_TR, True),
                    (DONE, True, True, LEGENDARY_TR, False),
                    (RESOLVED_CEREMONY, True, True, LEGENDARY_TR, False),
                    (0, False, True, LEGENDARY_TR, False),
                    (0, True, False, LEGENDARY_TR, False),
                    (0, True, True, LEGENDARY_TR - 1, False),
                )
                for ceremony, wing, resolved, tr, expected in cases:
                    flags = {BALL_OWED} | ({RESOLVED} if resolved else set())
                    # The handoff.
                    handoff = Interp('NewBarkTown_Lab_hns', johto=johto, vars={BRANCH: branch, CEREMONY: ceremony},
                                     flags=flags)
                    handoff.items = {WINGS[branch]} if wing else set()
                    handoff.tr = tr
                    handoff.run('NewBarkTown_Lab_EventScript_Elm')
                    self.assertEqual('NewBarkTown_Lab_Text_KimonoGirls' in handoff.messages, expected,
                                     ('handoff', johto, branch, ceremony, wing, resolved, tr))
                    self.assertEqual(handoff.vars.get(CEREMONY, 0), ceremony)
                    # The later talk (the errand is done and the Ball taken), also in a real late
                    # save: egg hatched and shown, Goldenrod visited.
                    if johto:
                        for late in (set(), {'FLAG_RECEIVED_TOGEPI_EGG', 'FLAG_SHOWN_ELM_TOGEPI'}):
                            talk = Interp('NewBarkTown_Lab_hns',
                                          vars={LAB: 6, BRANCH: branch, CEREMONY: ceremony,
                                                'VAR_GOLDENROD_CITY_STATE': 1 if late else 0},
                                          flags=flags | {BALL_GOT} | late)
                            talk.items = {WINGS[branch]} if wing else set()
                            talk.tr = tr
                            talk.run('NewBarkTown_Lab_EventScript_Elm')
                            self.assertEqual('NewBarkTown_Lab_Text_KimonoWaiting' in talk.messages, expected,
                                             ('talk', branch, ceremony, wing, resolved, tr, bool(late)))
                            # Once the encounter is resolved, Elm sends the player to the League.
                            self.assertEqual('NewBarkTown_Lab_Text_League' in talk.messages,
                                             ceremony == RESOLVED_CEREMONY,
                                             ('league', branch, ceremony, bool(late)))

    def test_post_league_call_owes_the_ticket_without_touching_the_lab(self):
        for johto in (True, False):
            interp = Interp('NewBarkTown_hns', 'NewBarkTown_Lab_hns', johto=johto,
                            vars={'VAR_NEWBARK_TOWN_STATE': 6, LAB: 5})
            interp.run('NewBarkTown_EventScript_ElmCallAfterLeague')
            self.assertEqual(interp.vars[LAB], 5)
            self.assertIn('FLAG_WAYFARER_JOHTO_ELM_TICKET_OWED', interp.flags)
            interp.run('NewBarkTown_Lab_EventScript_Elm')
            self.assertIn('NewBarkTown_Lab_Text_ElmGiveTicket1', interp.messages, johto)
            self.assertIn('FLAG_WAYFARER_JOHTO_ELM_TICKET_RECEIVED', interp.flags)
            interp.messages.clear()
            interp.run('NewBarkTown_Lab_EventScript_Elm')
            self.assertNotIn('NewBarkTown_Lab_Text_ElmGiveTicket1', interp.messages)

    def test_gym_boy_never_blocks_and_clair_and_the_den_need_no_other_badges(self):
        text = raw_text('BlackthornCity_hns')
        self.assertNotIn('MAP_SCRIPT_ON_LOAD', text)
        self.assertNotIn('MoveGymBoy', text)
        self.assertNotRegex(text, 'FLAG_BADGE0[567]_GET')
        self.assertNotRegex(raw_text('BlackthornCity_Gym_hns'), 'FLAG_BADGE0[567]_GET')
        self.assertNotRegex(raw_text('DragonsDen_Shrine_hns'), 'FLAG_BADGE0[567]_GET')
        for state, line in ((1, 'BlackthornCity_Text_ClairIsIn'), (2, 'BlackthornCity_Text_ClairIsBeaten')):
            interp = Interp('BlackthornCity_hns', vars={'VAR_BLACKTHORN_CITY_STATE': state})
            interp.run('BlackthornCity_EventScript_GymBoy')
            self.assertEqual(interp.messages, [line])
        # Clair, then the Den, with no other badge.
        gym = Interp('BlackthornCity_Gym_hns', vars={'VAR_BLACKTHORN_CITY_STATE': 1})
        gym.run('BlackthornGym_EventScript_Clair')
        self.assertEqual(gym.vars['VAR_BLACKTHORN_CITY_STATE'], 2)
        self.assertEqual(len(gym.battles), 1)

    def test_miracle_seed_is_given_once_before_and_after_falkner(self):
        for falkner_first in (False, True):
            interp = Interp('Route32_hns', 'VioletCity_Gym_hns', 'VioletCity_hns', johto=False,
                            vars={'VAR_VIOLET_CITY_STATE': 1})
            order = ['falkner', 'seed', 'call'] if falkner_first else ['seed', 'falkner', 'call']
            for step in order:
                if step == 'seed':
                    interp.run('Route32_EventScript_BaldingMan')
                    interp.run('Route32_EventScript_BaldingMan')
                elif step == 'falkner':
                    interp.run('VioletCity_Gym_EventScript_Falkner')
                else:
                    interp.run('VioletCity_EventScript_ElmCall_Trigger')
            with self.subTest(falkner_first=falkner_first):
                self.assertEqual(interp.given.count('ITEM_MIRACLE_SEED'), 1)
                self.assertIn(SEED, interp.flags)
                self.assertEqual(interp.vars['VAR_VIOLET_CITY_STATE'], 4)

    def test_miracle_seed_needs_no_silver_togepi_or_gym_and_survives_a_full_bag(self):
        interp = Interp('Route32_hns', johto=True, bag_full=True)
        interp.run('Route32_EventScript_BaldingMan')
        self.assertNotIn(SEED, interp.flags)
        self.assertEqual(interp.given, [])
        interp.bag_full = False
        interp.run('Route32_EventScript_BaldingMan')
        self.assertIn(SEED, interp.flags)
        self.assertEqual(interp.given, ['ITEM_MIRACLE_SEED'])
        interp.run('Route32_EventScript_BaldingMan')
        self.assertEqual(interp.given, ['ITEM_MIRACLE_SEED'])
        text = raw_text('Route32_hns')
        block = _label_block(text, 'Route32_EventScript_BaldingMan')
        for gone in ('SILVER', 'TOGEPI', 'DEFEATED_VIOLET_GYM', 'VAR_VIOLET_CITY_STATE'):
            self.assertNotIn(gone, block)
        self.assertLess(block.index('giveitem'), block.index('setflag %s' % SEED))

    def test_violet_state_writes_are_forward_only(self):
        for path in all_script_files():
            for number, line in enumerate(path.read_text().splitlines(), 1):
                parts = line.split('@')[0].split()
                if len(parts) >= 2 and parts[0] == 'setvar' and parts[1].rstrip(',') == 'VAR_VIOLET_CITY_STATE':
                    self.fail('%s:%d %s' % (path.parent.name, number, line.strip()))

    def test_origin_starter_slot_replaces_the_johto_starter_in_content(self):
        for path in all_script_files():
            if path.parent.name == 'NewBarkTown_Lab_hns' or 'Silver' in path.parent.name:
                continue
            text = path.read_text()
            if 'Melemele' in path.parent.name or 'MrPokemon' in path.parent.name:
                self.assertNotIn('VAR_STARTER_MON', text)


LEGENDARY_MAPS = ('EcruteakCity_Theater_hns', 'NewBarkTown_Lab_hns')


def zuki_talk(*, branch=1, wing=True, resolved=True, tr=LEGENDARY_TR, theater=3, ceremony=0, johto=True,
              lab=5, extra_flags=(), answers=1, extra_vars=None):
    flags = set(extra_flags) | ({RESOLVED} if resolved else set())
    interp = Interp(*LEGENDARY_MAPS, johto=johto, answers=answers, flags=flags,
                    vars={BRANCH: branch, THEATER: theater, CEREMONY: ceremony, LAB: lab, **(extra_vars or {})})
    interp.items = {WINGS[branch]} if wing and branch else set()
    interp.tr = tr
    interp.run('EcruteakCity_Theater_EventScript_Zuki')
    return interp


class KimonoTrial(unittest.TestCase):
    def test_only_the_wing_the_radio_tower_and_tr_together_offer_the_trial(self):
        needs = {1: 'EcruteakCity_Theater_Text_ZukiNeedsWing', 2: 'EcruteakCity_Theater_Text_ZukiNeedsTr',
                 3: 'EcruteakCity_Theater_Text_ZukiNeedsBoth'}
        for johto in (True, False):
            for branch in (1, 2):
                cases = (  # (wing held, radio tower resolved, tr, missing bits)
                    (False, False, 0, 3),                       # neither requirement
                    (True, True, 0, 2),                         # only the Wing (and the resolved tower)
                    (False, False, LEGENDARY_TR, 1),            # only TR
                    (False, True, LEGENDARY_TR, 1),             # tower resolved but the Wing is not held
                    (True, False, LEGENDARY_TR, 1),             # a Wing but the tower is not resolved
                    (True, True, LEGENDARY_TR - 1, 2),
                    (True, True, LEGENDARY_TR, 0),
                )
                for wing, resolved, tr, missing in cases:
                    with self.subTest(johto=johto, branch=branch, wing=wing, resolved=resolved, tr=tr):
                        interp = zuki_talk(branch=branch, wing=wing, resolved=resolved, tr=tr, johto=johto)
                        offered = 'EcruteakCity_Theater_Text_ZukiSeenAgain' in interp.messages
                        self.assertEqual(offered, missing == 0)
                        self.assertEqual(interp.vars.get(CEREMONY, 0), DONE if missing == 0 else 0)
                        self.assertEqual(len(interp.battles), 5 if missing == 0 else 0)
                        if missing:
                            self.assertIn(needs[missing], interp.messages)
                            self.assertIn('EcruteakCity_Theater_Text_ZukiTests', interp.messages)
                            self.assertFalse(interp.locked)

    def test_no_branch_speaks_of_the_legendary_without_naming_one(self):
        interp = zuki_talk(branch=0, wing=False, resolved=False, tr=LEGENDARY_TR)
        self.assertIn('EcruteakCity_Theater_Text_ZukiTestsNoBranch', interp.messages)
        self.assertNotIn('EcruteakCity_Theater_Text_ZukiTests', interp.messages)
        self.assertEqual(interp.battles, [])
        text = raw_text('EcruteakCity_Theater_hns')
        block = text.split('EcruteakCity_Theater_Text_ZukiTestsNoBranch:', 1)[1].split('$"', 1)[0]
        self.assertIn('BAOBA', block)
        self.assertIn('ROUTE 39', block)
        for name in ('LUGIA', 'HO-OH', 'STR_VAR_1'):
            self.assertNotIn(name, block)

    def test_the_trial_waits_for_the_rocket_and_the_rocket_can_be_beaten_before_or_after(self):
        # The Rocket scene is active: Zuki does not offer, however ready the player is.
        scene = zuki_talk(theater=1)
        self.assertEqual((scene.battles, scene.vars[CEREMONY]), ([], 0))
        self.assertIn('EcruteakCity_Theater_Text_KimonoGirlBeaten', scene.messages)
        # Ready, then beat the Rocket: the offer follows; the ceremony is untouched by the Rocket.
        rocket = Interp(*LEGENDARY_MAPS, vars={BRANCH: 1, THEATER: 1, CEREMONY: 0}, flags={RESOLVED})
        rocket.items = {WINGS[1]}
        rocket.tr = LEGENDARY_TR
        rocket.run('EcruteakCity_Theater_EventScript_Rocket')
        self.assertEqual((rocket.vars[THEATER], rocket.vars[CEREMONY]), (2, 0))
        rocket.run('EcruteakCity_Theater_EventScript_Zuki')
        self.assertEqual((len(rocket.battles), rocket.vars[CEREMONY]), (6, DONE))
        # Beat the Rocket first, then become ready.
        early = Interp(*LEGENDARY_MAPS, vars={BRANCH: 2, THEATER: 1, CEREMONY: 0})
        early.run('EcruteakCity_Theater_EventScript_Rocket')
        self.assertEqual(early.vars[THEATER], 2)
        early.run('EcruteakCity_Theater_EventScript_Zuki')
        self.assertEqual(early.battles[1:], [])

    def test_the_kimono_girls_appear_with_the_trial_and_stay(self):
        text = raw_text('EcruteakCity_Theater_hns')
        events = json.loads((MAPS / 'EcruteakCity_Theater_hns/map.json').read_text())['object_events']
        girls = [e for e in events if e.get('local_id') in ('LOCALID_ECRUTEAK_SAYO', 'LOCALID_ECRUTEAK_NAOKO',
                                                        'LOCALID_ECRUTEAK_KUNI', 'LOCALID_ECRUTEAK_MIKI')]
        self.assertEqual({e['flag'] for e in girls}, {'FLAG_HIDE_ECRUTEAK_CITY_THEATER_KIMONOS'})
        decline = zuki_talk(answers=0, extra_flags={'FLAG_HIDE_ECRUTEAK_CITY_THEATER_KIMONOS'})
        self.assertNotIn('FLAG_HIDE_ECRUTEAK_CITY_THEATER_KIMONOS', decline.flags)
        self.assertEqual((decline.vars[CEREMONY], decline.battles), (STARTED, []))
        self.assertIn('EcruteakCity_Theater_Text_ZukiNo', decline.messages)
        # Talking again goes straight to the question, without repeating the introduction.
        decline.messages.clear()
        decline.answer = 1
        decline.answers = None
        decline.run('EcruteakCity_Theater_EventScript_Zuki')
        self.assertNotIn('EcruteakCity_Theater_Text_ZukiWelcome', decline.messages)
        self.assertEqual(len(decline.battles), 5)
        # A Wing tossed after the start is explained, not ignored.
        tossed = Interp(*LEGENDARY_MAPS, vars={BRANCH: 1, THEATER: 3, CEREMONY: STARTED}, flags={RESOLVED})
        tossed.items = set()
        tossed.tr = LEGENDARY_TR
        tossed.run('EcruteakCity_Theater_EventScript_Zuki')
        self.assertEqual(tossed.battles, [])
        self.assertIn('EcruteakCity_Theater_Text_ZukiNeedsWing', tossed.messages)
        # The girls' own talk: before the question they send the player to Zuki.
        girl = Interp(*LEGENDARY_MAPS, vars={CEREMONY: STARTED})
        girl.run('EcruteakCity_Theater_EventScript_KimonoGirl')
        self.assertIn('EcruteakCity_Theater_Text_KimonoGirlsBeforeBattle', girl.messages)

    def test_the_gauntlet_ends_with_the_ceremony_done_and_only_the_main_progress_set(self):
        for branch, main, other, bell in ((1, LUGIA_P, HOOH_P, 'ITEM_TIDAL_BELL'), (2, HOOH_P, LUGIA_P, 'ITEM_CLEAR_BELL')):
            for johto in (True, False):
                interp = zuki_talk(branch=branch, johto=johto)
                self.assertEqual(interp.given, [bell])
                self.assertEqual(interp.vars[CEREMONY], DONE)
                self.assertEqual(interp.vars[main], 2)
                self.assertNotIn(other, interp.written())
                self.assertEqual(interp.vars[THEATER], 3)
                # The Sister is given back to the theater: the shared NPC flag ends clear.
                self.assertNotIn('FLAG_HIDE_ECRUTEAK_CITY_THEATER_NPCS', interp.flags)
                self.assertTrue({'FLAG_HIDE_ECRUTEAK_CITY_THEATER_ZUKI', 'FLAG_HIDE_ECRUTEAK_CITY_THEATER_KIMONOS'}
                                <= interp.flags)
                # Done: nothing offers it again.
                interp.run('EcruteakCity_Theater_EventScript_Zuki')
                self.assertEqual(len(interp.battles), 5)

    def test_the_johto_hall_of_fame_before_or_after_the_ceremony_keeps_both_legendary_paths(self):
        maps = LEGENDARY_MAPS + ('PokemonLeague_HallOfFame_hns', 'WhirlIslands_LugiaChamber_hns',
                                 'TinTower_RoofDay_hns', 'PewterCity_hns')
        hall = 'PokemonLeague_HallOfFame_EventScript_SetFirstGameClearFlags'
        theater_hides = {'FLAG_HIDE_ECRUTEAK_CITY_THEATER_ZUKI', 'FLAG_HIDE_ECRUTEAK_CITY_THEATER_KIMONOS'}
        for branch, main, chamber, legendary, kimonos, other_wing in (
                (1, LUGIA_P, 'WhirlIslands_LugiaChamber', 'FLAG_HIDE_LUGIA', 'FLAG_HIDE_WHIRL_ISLANDS_KIMONO_GIRLS',
                 'ITEM_RAINBOW_WING'),
                (2, HOOH_P, 'TinTower_RoofDay', 'FLAG_HIDE_HO_OH', 'FLAG_HIDE_TIN_TOWER_KIMONO_GIRLS',
                 'ITEM_SILVER_WING')):
            battle = '%s_EventScript_%s' % (chamber, 'Lugia' if branch == 1 else 'HoOh')
            for league_first in (True, False):
                with self.subTest(branch=branch, league_first=league_first):
                    interp = Interp(*maps, answers=1, flags={RESOLVED},
                                    vars={BRANCH: branch, THEATER: 3, CEREMONY: 0, LAB: 5})
                    interp.items = {WINGS[branch]}
                    interp.tr = LEGENDARY_TR
                    if league_first:
                        interp.run(hall)
                        self.assertEqual(interp.vars.get(main, 0), 0)
                    # The ceremony arms the level 50 encounter whichever came first.
                    interp.run('EcruteakCity_Theater_EventScript_Zuki')
                    self.assertEqual((interp.vars[CEREMONY], interp.vars[main]), (DONE, 2))
                    interp.run('%s_OnTransition' % chamber)
                    self.assertNotIn(legendary, interp.flags)
                    self.assertNotIn(kimonos, interp.flags)
                    interp.outcome = 'DRIVEN_OFF'
                    interp.run(battle)
                    self.assertEqual((interp.vars[CEREMONY], interp.vars[main]), (RESOLVED_CEREMONY, 3))
                    # Zuki and the Kimono Girls are back in the theater.
                    self.assertFalse(theater_hides & interp.flags)
                    if not league_first:
                        interp.run(hall)
                        self.assertEqual(interp.vars[main], 3)
                    # Pewter's old man gives the other Wing either way.
                    interp.items = set()
                    interp.run('PewterCity_EventScript_Gramps')
                    self.assertIn(other_wing, interp.given)

    def test_only_the_ceremony_and_pewter_write_legendary_progress(self):
        # The Johto Hall of Fame used to set both to 4, which skipped the ceremony's encounter
        # (forward-only 2) and Pewter's resolved-at-3 check for anyone clearing the League first.
        writers = set()
        for path in all_script_files():
            for line in path.read_text().splitlines():
                parts = line.split('@')[0].replace(',', ' ').split()
                if len(parts) >= 2 and parts[0] in ('setvar', 'setvar_forward', 'addvar') \
                        and parts[1] in (LUGIA_P, HOOH_P):
                    writers.add(path.parent.name)
        # The Hall of Fame's remaining writes are in its non-Wayfarer (#else) arm, and Ecruteak's
        # are in the unreferenced EcruteakCity_Test_League debug label.
        self.assertEqual(writers, {'EcruteakCity_Theater_hns', 'PewterCity_hns', 'WhirlIslands_LugiaChamber_hns',
                                   'TinTower_RoofDay_hns', 'PokemonLeague_HallOfFame_hns', 'EcruteakCity_hns'})
        block = _label_block(raw_text('PokemonLeague_HallOfFame_hns'),
                             'PokemonLeague_HallOfFame_EventScript_SetFirstGameClearFlags')
        self.assertIn('SpawnJohtoRoamers', block)
        self.assertNotRegex(block, 'VAR_COMPLETED_(LUGIA|HO_OH)')
        self.assertNotIn('EcruteakCity_Test_League', ''.join(path.read_text() for path in all_script_files()
                                                             if path.parent.name != 'EcruteakCity_hns'))

    def test_encounter_resolution_completes_the_ceremony_for_every_outcome(self):
        for chamber, label, progress in (
                ('WhirlIslands_LugiaChamber_hns', 'WhirlIslands_LugiaChamber_EventScript_Lugia', LUGIA_P),
                ('TinTower_RoofDay_hns', 'TinTower_RoofDay_EventScript_HoOh', HOOH_P)):
            for outcome, resolves in (('DRIVEN_OFF', True), ('CAUGHT', True), ('MON_FLED', False),
                                      ('RAN', False), ('PLAYER_TELEPORTED', False)):
                interp = Interp(chamber, vars={progress: 2, CEREMONY: DONE})
                interp.outcome = outcome
                interp.run(label)
                self.assertEqual(interp.vars[progress], 3 if resolves else 2, (label, outcome))
                self.assertEqual(interp.vars[CEREMONY], RESOLVED_CEREMONY if resolves else DONE, (label, outcome))

    def test_chamber_legendaries_stay_hidden_before_their_progress(self):
        for chamber, label, progress, hide in (
                ('WhirlIslands_LugiaChamber_hns', 'WhirlIslands_LugiaChamber_OnTransition', LUGIA_P, 'FLAG_HIDE_LUGIA'),
                ('TinTower_RoofDay_hns', 'TinTower_RoofDay_OnTransition', HOOH_P, 'FLAG_HIDE_HO_OH')):
            for value, shown in ((0, False), (1, False), (2, True), (3, True), (4, True)):
                interp = Interp(chamber, vars={progress: value}, flags={'FLAG_DAY_POKEMON'})
                interp.run(label)
                self.assertEqual(hide not in interp.flags, shown, (chamber, value))
            caught = hide.replace('HIDE', 'CAUGHT')
            rest = 'FLAG_REST_LUGIA' if progress == LUGIA_P else 'FLAG_REST_HOOH'
            for value, flag in ((3, caught), (3, rest), (4, rest)):
                interp = Interp(chamber, vars={progress: value}, flags={flag})
                interp.run(label)
                self.assertIn(hide, interp.flags)
            # Navel Rock shares the flag; a visit there must not leave the Johto legendary standing.
            shared = Interp(chamber, vars={progress: 0})
            shared.run(label)
            self.assertIn(hide, shared.flags)

    def test_readers_of_the_ceremony_use_its_resolved_value(self):
        self.assertIn('goto_if_lt %s, KIMONO_CEREMONY_RESOLVED' % CEREMONY, raw_text('ReceptionGate_hns'))
        self.assertIn('%s, KIMONO_CEREMONY_RESOLVED, EcruteakCity_Theater_MapScript_SetKimonoMovement' % CEREMONY,
                      raw_text('EcruteakCity_Theater_hns'))


class KimonoCallbacks(unittest.TestCase):
    """Each Kimono Girl's memory plays only when its event happened."""

    TEXTS = {
        'zuki': 'EcruteakCity_Theater_Text_ZukiMetInVioletEgg',
        'zuki egg': 'EcruteakCity_Theater_Text_ZukiEggPassed',
        'naoko ilex': 'EcruteakCity_Theater_Text_NaokoIlex',
        'naoko well': 'EcruteakCity_Theater_Text_NaokoWell',
        'miki': 'EcruteakCity_Theater_Text_MikiRocket',
        'sayo ice': 'EcruteakCity_Theater_Text_SayoIce',
        'sayo den': 'EcruteakCity_Theater_Text_SayoDen',
    }

    def play(self, *, johto=True, lab=5, violet=2, farfetchd=4, well=3, theater=3, ice=1, den=True, branch=1):
        flags = {BALL_OWED} if den else set()
        return zuki_talk(branch=branch, johto=johto, lab=lab, theater=theater, extra_flags=flags,
                         extra_vars={'VAR_ILEX_FOREST_FARFETCHD': farfetchd, WELL: well, 'VAR_ICE_PATH_STATE': ice,
                                     'VAR_VIOLET_CITY_KIMONO_GIRL': violet})

    def test_every_memory_plays_when_its_event_happened(self):
        for branch in (1, 2):
            interp = self.play(branch=branch)
            for name, text in self.TEXTS.items():
                self.assertIn(text, interp.messages, name)
            for text in ('EcruteakCity_Theater_Text_ZukiFirstMeeting',):
                self.assertNotIn(text, interp.messages)
            self.assertIn('EcruteakCity_Theater_Text_KuniSeen', interp.messages)
            self.assertEqual(len(interp.battles), 5)

    def test_every_memory_is_dropped_without_its_event_and_the_challenge_stays(self):
        cases = {
            'zuki': dict(violet=0), 'zuki egg': dict(violet=1), 'naoko ilex': dict(farfetchd=3),
            'naoko well': dict(well=2), 'sayo ice': dict(ice=0), 'sayo den': dict(den=False),
        }
        for name, kwargs in cases.items():
            interp = self.play(**kwargs)
            self.assertNotIn(self.TEXTS[name], interp.messages, name)
            # Every other memory is untouched, and every girl still gives her challenge.
            for other, text in self.TEXTS.items():
                if other != name and not (name in ('zuki', 'zuki egg') and other in ('zuki', 'zuki egg')):
                    self.assertIn(text, interp.messages, (name, other))
            for challenge in ('NaokoChallenge', 'MikiName', 'SayoChallenge', 'KuniSeen'):
                self.assertIn('EcruteakCity_Theater_Text_' + challenge, interp.messages, (name, challenge))
            self.assertEqual(len(interp.battles), 5, name)
        # The Mystery Egg memory is Johto-origin only.
        visitor = self.play(johto=False)
        self.assertNotIn(self.TEXTS['zuki'], visitor.messages)
        self.assertNotIn(self.TEXTS['zuki egg'], visitor.messages)
        self.assertIn('EcruteakCity_Theater_Text_ZukiFirstMeeting', visitor.messages)
        self.assertIn('EcruteakCity_Theater_Text_ZukiBringBack', visitor.messages)

    def test_miki_remembers_the_rocket_only_after_it_was_beaten(self):
        for theater, remembers in ((0, False), (1, False), (2, True), (3, True)):
            interp = Interp('EcruteakCity_Theater_hns', vars={THEATER: theater})
            interp.run('EcruteakCity_Theater_EventScript_MikiBattle')
            self.assertEqual('EcruteakCity_Theater_Text_MikiRocket' in interp.messages, remembers, theater)
            self.assertIn('EcruteakCity_Theater_Text_MikiName', interp.messages)

    def test_the_other_girls_memories_follow_their_own_facts(self):
        # Each fact is read from the adventure that records it, and only from that.
        text = raw_text('EcruteakCity_Theater_hns')
        for needle in ('VAR_ILEX_FOREST_FARFETCHD, 4', 'VAR_WAYFARER_JOHTO_SLOWPOKE_WELL_STATE, 3',
                       'VAR_ICE_PATH_STATE, 1', 'FLAG_WAYFARER_JOHTO_ELM_MASTER_BALL_OWED',
                       'VAR_VIOLET_CITY_KIMONO_GIRL, 2', 'WayfarerIsJohtoOrigin'):
            self.assertIn(needle, text)


class PewterWing(unittest.TestCase):
    def talk(self, *, branch=1, main=3, tr=LEGENDARY_TR, bag_full=False, flags=(), other=0, items=None):
        main_var, other_var = (LUGIA_P, HOOH_P) if branch == 1 else (HOOH_P, LUGIA_P)
        interp = Interp('PewterCity_hns', bag_full=bag_full, flags=flags,
                        vars={BRANCH: branch, main_var: main, other_var: other})
        interp.tr = tr
        interp.run('PewterCity_EventScript_Gramps')
        return interp

    def test_before_a_branch_is_chosen_he_chats_and_releases_the_player(self):
        interp = self.talk(branch=0, main=0)
        self.assertEqual(interp.messages, ['PewterCity_Text_Gramps_GotSilverWing'])
        self.assertFalse(interp.locked)
        self.assertEqual((interp.given, interp.written()), ([], set()))

    def test_he_explains_whichever_requirement_is_unmet(self):
        for branch in (1, 2):
            for main in (0, 2, 3, 4):
                for tr in (0, LEGENDARY_TR):
                    interp = self.talk(branch=branch, main=main, tr=tr)
                    unmet = (main != 3, tr < LEGENDARY_TR)
                    if unmet == (False, False):
                        continue
                    expected = {(True, False): 'PewterCity_Text_GrampsNeedsEncounter',
                                (False, True): 'PewterCity_Text_GrampsNeedsTr',
                                (True, True): 'PewterCity_Text_GrampsNeedsBoth'}[unmet]
                    self.assertEqual(interp.messages, [expected], (branch, main, tr))
                    self.assertEqual((interp.given, interp.written(), interp.locked), ([], set(), False))

    def test_the_gift_after_a_resolved_encounter_enables_the_level_70_one(self):
        for branch, wing, other_var, hide in ((1, 'ITEM_RAINBOW_WING', HOOH_P, 'FLAG_HIDE_TINTOWER_GUARD'),
                                              (2, 'ITEM_SILVER_WING', LUGIA_P, 'FLAG_HIDE_WHIRL_ISLANDS_TENTACRUEL')):
            interp = self.talk(branch=branch)
            self.assertEqual(interp.given, [wing])
            self.assertIn(PEWTER_GIVEN, interp.flags)
            self.assertIn(hide, interp.flags)
            self.assertEqual(interp.vars[other_var], 4)
            self.assertFalse(interp.locked)
            # Once given, never again, even if the Wing was tossed.
            again = Interp('PewterCity_hns', vars=dict(interp.vars), flags=interp.flags)
            again.tr = LEGENDARY_TR
            again.items = set()
            again.run('PewterCity_EventScript_Gramps')
            self.assertEqual((again.given, again.written()), ([], set()))

    def test_a_resolved_other_encounter_is_not_reopened(self):
        for branch, other_var in ((1, HOOH_P), (2, LUGIA_P)):
            interp = self.talk(branch=branch, other=3)
            self.assertEqual(len(interp.given), 1)
            self.assertEqual(interp.vars[other_var], 3)
            hall = self.talk(branch=branch, other=4)
            self.assertEqual(hall.vars[other_var], 4)

    def test_a_full_bag_keeps_the_gift_with_him(self):
        for branch, other_var in ((1, HOOH_P), (2, LUGIA_P)):
            full = self.talk(branch=branch, bag_full=True)
            self.assertEqual((full.given, full.written(), full.locked), ([], set(), False))
            self.assertNotIn(PEWTER_GIVEN, full.flags)
            retry = Interp('PewterCity_hns', vars=dict(full.vars), flags=full.flags)
            retry.tr = LEGENDARY_TR
            retry.run('PewterCity_EventScript_Gramps')
            self.assertEqual(len(retry.given), 1)
            self.assertEqual(retry.vars[other_var], 4)

    def test_the_receipt_follows_the_add(self):
        block = _label_block(raw_text('PewterCity_hns'), 'PewterCity_EventScript_GrampsRainbowWing')
        self.assertLess(block.index('giveitem'), block.index('setflag FLAG_WAYFARER_JOHTO_PEWTER_WING_GIVEN'))
        self.assertLess(block.index('giveitem'), block.index('setvar VAR_COMPLETED_HO_OH, 4'))
        block = _label_block(raw_text('PewterCity_hns'), 'PewterCity_EventScript_GrampsSilverWing')
        self.assertLess(block.index('giveitem'), block.index('setflag FLAG_WAYFARER_JOHTO_PEWTER_WING_GIVEN'))
        self.assertLess(block.index('giveitem'), block.index('setvar VAR_COMPLETED_LUGIA, 4'))

    def test_the_legendary_threshold_has_one_source(self):
        header = (GAME / 'include/wayfarer_sevii_story.h').read_text()
        self.assertIn('#define WAYFARER_BIRD_CAPTURE_TR WAYFARER_LEGENDARY_TR', header)
        self.assertEqual(len(re.findall(r'#define WAYFARER_LEGENDARY_TR ', header)), 2)  # v0 and today's scale
        c = (GAME / 'src/wayfarer_johto_story.c').read_text()
        self.assertEqual(c.count('GetTrainerRating() < WAYFARER_LEGENDARY_TR'), 2)


DONE_WELL, DONE_LAKE = 4, 14
ROCKET_MAPS = ('GoldenrodCity_RadioTower_3F_hns', 'GoldenrodCity_RadioTower_4F_hns',
               'GoldenrodCity_RadioTower_5F_hns', 'RocketHideout_B2F_hns', 'RocketHideout_B3F_hns')


def rocket_state(done):
    """Variables for the adventures finished so far: 'W' the Well, 'H' the Lake and hideout, 'T' the Tower."""
    vars_ = {WELL: DONE_WELL if 'W' in done else 0, MAH: DONE_LAKE if 'H' in done else 0, GOLD: 6}
    return vars_, ([RESOLVED] if 'T' in done else [])


class RocketDialogue(unittest.TestCase):
    """Every Rocket line that recalls another operation plays only when that operation happened."""
    FOREIGN = {WELL, MAH, GOLD, RESOLVED}

    def run_label(self, label, done, *, extra=None, own=()):
        vars_, flags = rocket_state(done)
        vars_.update(extra or {})
        interp = Interp(*ROCKET_MAPS, vars=vars_, flags=flags)
        interp.run(label)
        # No other adventure is completed, rewound or blocked: only this scene's own variables move.
        for name, value, kind in interp.writes:
            if name in self.FOREIGN and name not in own:
                self.fail('%s wrote %s' % (label, name))
        for name in own:
            self.assertGreaterEqual(interp.vars.get(name, 0), vars_.get(name, 0))
        return interp

    def test_every_order_of_the_three_operations(self):
        for order in permutations('WHT'):
            for i, adventure in enumerate(order):
                done = ''.join(order[:i])
                with self.subTest(order=''.join(order), at=adventure, done=done):
                    if adventure == 'T':
                        proton = self.run_label('GoldenrodRaidoTower4_EventScript_Proton', done)
                        self.assertEqual(proton.intros, ['GoldenrodCity_RadioTower_4F4_Text_Proton_Seen'
                                                         if 'W' in done else
                                                         'GoldenrodCity_RadioTower_4F4_Text_Proton_SeenFirst'])
                        ariana = self.run_label('GoldenrodRaidoTower4_EventScript_ARIANA', done)
                        self.assertEqual(ariana.intros, ['GoldenrodCity_RadioTower_5F_Text_ExecutiveF1Seen'
                                                         if 'H' in done else
                                                         'GoldenrodCity_RadioTower_5F_Text_ExecutiveF1SeenFirst'])
                        archer = self.run_label('GoldenrodCity_RadioTower_5F_EventScript_Archer', done,
                                                extra={GOLD: 9}, own=(GOLD,))
                        disband = 'W' in done and 'H' in done
                        self.assertIn('GoldenrodCity_RadioTower_5F_Text_RocketBossAfter' if disband
                                      else 'GoldenrodCity_RadioTower_5F_Text_RocketBossAfterWithdraw',
                                      archer.messages)
                        self.assertNotIn('GoldenrodCity_RadioTower_5F_Text_RocketBossAfterWithdraw' if disband
                                         else 'GoldenrodCity_RadioTower_5F_Text_RocketBossAfter', archer.messages)
                        self.assertEqual(archer.vars[GOLD], 10)
                    if adventure == 'H':
                        eto = self.run_label('RocketHideout_B3F_EventScript_Eto', done)
                        self.assertEqual(eto.intros, ['RocketHideout_B3F_Text_GruntM28Seen' if 'W' in done
                                                      else 'RocketHideout_B3F_Text_GruntM28SeenFirst'])
                        retreat = self.run_label('RocketHideout_B2F_EventScript_DefeatedAriana', done,
                                                 extra={MAH: 12}, own=(MAH,))
                        self.assertIn('RocketHideout_Text_ArianaRetreatTowerDone' if 'T' in done
                                      else 'RocketHideout_Text_ArianaRetreat', retreat.messages)
                        self.assertEqual(len([m for m in retreat.messages if 'ArianaRetreat' in m]), 1)
                        self.assertEqual(retreat.vars[MAH], 13)

    def test_the_underground_grunt_names_the_underground_only_once_it_is_done(self):
        for gold, text in ((6, 'GoldenrodCity_RadioTower_3F_Text_GruntM9AfterNeutral'),
                           (8, 'GoldenrodCity_RadioTower_3F_Text_GruntM9AfterNeutral'),
                           (9, 'GoldenrodCity_RadioTower_3F_Text_GruntM9After'),
                           (10, 'GoldenrodCity_RadioTower_3F_Text_GruntM9After')):
            interp = self.run_label('GoldenrodRaidoTower3_EventScript_Grunt8', '', extra={GOLD: gold})
            self.assertEqual(interp.messages, [text], gold)
        neutral = re.search(r'GruntM9AfterNeutral:\n(.*?)\$', raw_text('GoldenrodCity_RadioTower_3F_hns'), re.S)[1]
        self.assertNotIn('UNDERGROUND', neutral)

    def test_first_meeting_lines_recall_nothing(self):
        for map_name, label, forbidden in (
                ('GoldenrodCity_RadioTower_4F_hns', 'Proton_SeenFirst', r'WELL|got in our way'),
                ('RocketHideout_B3F_hns', 'GruntM28SeenFirst', r'well|again|better'),
                ('GoldenrodCity_RadioTower_5F_hns', 'ExecutiveF1SeenFirst', r'HIDEOUT|MAHOGANY|Remember'),
                ('GoldenrodCity_RadioTower_5F_hns', 'RocketBossAfterWithdraw', r'disband|GIOVANNI')):
            text = re.search(r'\w*%s:\n(.*?)\$' % label, raw_text(map_name), re.S)[1]
            self.assertNotRegex(text, forbidden, label)
        withdraw = re.search(r'RocketBossAfterWithdraw:\n(.*?)\$', raw_text('GoldenrodCity_RadioTower_5F_hns'), re.S)[1]
        self.assertIn('This operation is over.', withdraw)
        self.assertTrue(withdraw.rstrip().endswith('Farewell.'))

    def test_trainer_battle_comes_first_in_each_sight_script_branch(self):
        # Trainers with sight run their script until the battle, so each branch must reach it unaided.
        for map_name, label in (('GoldenrodCity_RadioTower_4F_hns', 'GoldenrodRaidoTower4_EventScript_ProtonFirstMeeting'),
                                ('RocketHideout_B3F_hns', 'RocketHideout_B3F_EventScript_EtoFirstMeeting'),
                                ('GoldenrodCity_RadioTower_5F_hns', 'GoldenrodRaidoTower4_EventScript_ARIANAFirstMeeting')):
            block = _label_block(raw_text(map_name), label)
            self.assertRegex(block, r'::\n\s*trainerbattle_single')


GIOVANNI_GONE = 'FLAG_VIRIDIAN_GIOVANNI_DEPARTED_HNS'


class RocketAcrossRegions(unittest.TestCase):
    """Rocket lines hold for every player; a few recognise what the player did in the other land."""

    def test_archer_knows_the_player_only_after_the_viridian_finale(self):
        for gone in (False, True):
            for done in ('', 'WH'):
                vars_, flags = rocket_state(done)
                vars_[GOLD] = 9
                interp = Interp(*ROCKET_MAPS, vars=vars_, flags=set(flags) | ({GIOVANNI_GONE} if gone else set()))
                interp.run('GoldenrodCity_RadioTower_5F_EventScript_Archer')
                seen = [m for m in interp.messages if 'RocketBossSeen' in m]
                self.assertEqual(seen, ['GoldenrodCity_RadioTower_5F_Text_RocketBossSeenKnowsPlayer' if gone
                                        else 'GoldenrodCity_RadioTower_5F_Text_RocketBossSeen'], (gone, done))
                self.assertNotIn(GIOVANNI_GONE, interp.written())

    def test_giovanni_farewell_looks_to_johto(self):
        for tower in (False, True):
            interp = Interp('ViridianCity_Gym_Frlg', flags={RESOLVED} if tower else set())
            interp.run('ViridianCity_Gym_EventScript_GiveEarthquake')
            farewell = [m for m in interp.messages if 'GiovanniDeparture' in m]
            self.assertEqual(farewell, ['ViridianCity_Gym_Text_GiovanniDepartureJohtoDone' if tower
                                        else 'ViridianCity_Gym_Text_GiovanniDeparture'], tower)
            self.assertIn(GIOVANNI_GONE, interp.flags)
            self.assertNotIn(RESOLVED, interp.written())

    def test_tohjo_falls_waits_for_both_stories_and_plays_once(self):
        state = 'VAR_TOHJO_FALLS_GIOVANNI_STATE'
        for flags in (set(), {GIOVANNI_GONE}, {RESOLVED}, {GIOVANNI_GONE, RESOLVED}):
            for celebi in (0, 1):
                interp = Interp('TohjoFalls_GiovanniRoom_hns', flags=flags)
                interp.specials['CheckCelebi'] = celebi
                interp.run('TohjoFalls_GiovanniRoom_OnTransition')
                ready = celebi and flags == {GIOVANNI_GONE, RESOLVED}
                self.assertEqual(interp.vars.get(state, 0), 1 if ready else 0, (flags, celebi))
        played = Interp('TohjoFalls_GiovanniRoom_hns', vars={state: 2}, flags={GIOVANNI_GONE, RESOLVED})
        played.specials['CheckCelebi'] = 1
        played.run('TohjoFalls_GiovanniRoom_OnTransition')
        self.assertEqual(played.vars[state], 2)

    def test_silver_names_his_father_only_after_the_viridian_finale(self):
        for gone in (False, True):
            interp = play(10, flags={GIOVANNI_GONE} if gone else set())
            self.assertEqual('VictoryRoad_Text_RivalFather' in interp.messages, gone)

    def test_no_rocket_line_dates_their_breakup_or_says_giovanni_disbanded(self):
        files = [MAPS / m / 'scripts.inc' for m in (
            'SlowpokeWell_B1F_hns', 'RocketHideout_B3F_hns', 'GoldenrodCity_RadioTower_2F_hns',
            'GoldenrodCity_RadioTower_5F_hns', 'AzaleaTown_KurtsHouse_hns', 'VioletCity_PokemonCenter_hns',
            'TohjoFalls_GiovanniRoom_hns')]
        files.append(GAME / 'src/data/text/radio_strings.h')
        for path in files:
            text = re.sub(r'"\s*\n\s*\.string\s*"|\\[npl]', ' ', path.read_text())
            self.assertNotRegex(text, r'(?i)three\s+years', path.name)
            self.assertNotRegex(text, r'Like GIOVANNI did before me', path.name)


class LighthouseMedicine(unittest.TestCase):
    MAPS = ('OlivineCity_Lighthouse_hns', 'CianwoodShop_hns')
    FIRST = 'CianwoodCity_Text_PharmacistGivePotionFirst'
    ASKED = 'CianwoodCity_Text_PharmacistGivePotion'
    ILL = 'OlivineLighthouse_Text_JasmineAmphyIll'
    CURE = 'OlivineLighthouse_Text_JasmineCureAmphy'
    MEDICINE_FIRST = 'FLAG_WAYFARER_JOHTO_LIGHTHOUSE_MEDICINE_FIRST'

    def test_jasmine_first_keeps_the_order_and_the_delivery_question(self):
        interp = Interp(*self.MAPS, vars={'VAR_OLIVINE_CITY_STATE': 1})
        interp.items = set()
        interp.run('OlivineLighthouse_EventScript_Jasmine')
        self.assertEqual(interp.vars['VAR_OLIVINE_CITY_STATE'], 3)
        interp.run('CianwoodCity_EventScript_Pharmacist')
        self.assertIn(self.ASKED, interp.messages)
        self.assertNotIn(self.FIRST, interp.messages)
        self.assertEqual(interp.vars['VAR_OLIVINE_CITY_STATE'], 4)
        self.assertNotIn(self.MEDICINE_FIRST, interp.flags)
        interp.messages.clear()
        interp.run('OlivineLighthouse_EventScript_Jasmine')
        self.assertIn(self.CURE, interp.messages)
        self.assertNotIn(self.ILL, interp.messages)
        self.assertEqual(interp.vars['VAR_OLIVINE_CITY_STATE'], 5)

    def test_medicine_first_explains_the_potion_and_amphy_and_still_completes_the_errand(self):
        for state in (0, 1, 2):
            with self.subTest(state=state):
                interp = Interp(*self.MAPS, vars={'VAR_OLIVINE_CITY_STATE': state}, flags={'FLAG_HIDE_OLIVINE_CITY_GYM_JASMINE'})
                interp.items = set()
                interp.run('CianwoodCity_EventScript_Pharmacist')
                self.assertIn(self.FIRST, interp.messages)
                self.assertNotIn(self.ASKED, interp.messages)
                self.assertEqual(interp.given, ['ITEM_SECRET_POTION'])
                self.assertEqual(interp.vars['VAR_OLIVINE_CITY_STATE'], 4)
                self.assertIn(self.MEDICINE_FIRST, interp.flags)
                text = re.search(r'PharmacistGivePotionFirst:\n(.*?)\$', raw_text('CianwoodShop_hns'), re.S)[1]
                self.assertIn('LIGHTHOUSE', text)
                self.assertNotIn('JASMINE', text)
                interp.messages.clear()
                interp.run('OlivineLighthouse_EventScript_Jasmine')
                self.assertLess(interp.messages.index(self.ILL), interp.messages.index(self.CURE))
                self.assertEqual(interp.vars['VAR_OLIVINE_CITY_STATE'], 5)
                self.assertNotIn('FLAG_HIDE_OLIVINE_CITY_GYM_JASMINE', interp.flags)
                self.assertIn('FLAG_HIDE_LIGHTHOUSE_JASMINE', interp.flags)
                self.assertIn('FLAG_AMPHAROS_HEALED', interp.flags)

    def test_the_potion_survives_a_full_bag_and_is_given_once(self):
        for state, variant in ((1, self.FIRST), (3, self.ASKED)):
            with self.subTest(state=state):
                full = Interp(*self.MAPS, vars={'VAR_OLIVINE_CITY_STATE': state}, bag_full=True)
                full.items = set()
                full.run('CianwoodCity_EventScript_Pharmacist')
                self.assertEqual(full.vars['VAR_OLIVINE_CITY_STATE'], state)
                self.assertNotIn(self.MEDICINE_FIRST, full.flags)
                self.assertEqual(full.given, [])
                full.bag_full = False
                full.run('CianwoodCity_EventScript_Pharmacist')
                self.assertEqual(full.given, ['ITEM_SECRET_POTION'])
                self.assertEqual(full.vars['VAR_OLIVINE_CITY_STATE'], 4)
                self.assertEqual(full.messages.count(variant), 2)
                full.run('CianwoodCity_EventScript_Pharmacist')   # holding it: a repeat only describes it
                self.assertEqual(full.given, ['ITEM_SECRET_POTION'])
                self.assertEqual(full.messages[-1], 'CianwoodCity_Text_PharmacistDescribePotion')

    def test_the_receipt_follows_the_add(self):
        block = _label_block(raw_text('CianwoodShop_hns'), 'CianwoodCity_EventScript_PharmacistGive')
        self.assertLess(block.index('giveitem'), block.index('setvar VAR_OLIVINE_CITY_STATE, 4'))
        self.assertRegex(_label_block(raw_text('CianwoodShop_hns'), 'CianwoodCity_EventScript_PharmacistBagFull'),
                         r'(?m)^\s*release\n\s*end\b')


class SuicuneAndEusine(unittest.TestCase):
    def test_the_olivine_load_starts_the_chase_for_every_arrival(self):
        # The port connects north to the town, so a ship arrival reaches the same map load as Route 39.
        port = json.loads((MAPS / 'OlivineCity_PortOutside_hns/map.json').read_text())
        self.assertEqual([(c['map'], c['direction']) for c in port['connections']], [('MAP_OLIVINE_CITY_HNS', 'up')])
        interp = Interp('OlivineCity_hns', 'CianwoodCity_hns')
        interp.run('OlivineCity_MapScript_OnTransition')
        self.assertEqual(interp.vars['VAR_SUICUNE_ENCOUNTERS'], 1)
        self.assertEqual(interp.vars['VAR_CIANWOOD_CITY_STATE'], 1)
        self.assertIn('FLAG_HIDE_CIANWOOD_EUSINE', interp.flags)
        # The Route 42 and Olivine sightings never read the Burned Tower's state.
        for map_name in ('Route42_hns', 'OlivineCity_hns'):
            self.assertNotIn('VAR_ECRUTEAK_CITY_STATE', raw_text(map_name))

    def test_eusine_greets_a_stranger_until_the_burned_tower_introduced_him(self):
        for ecruteak, expected, other in (
                (0, 'CianwoodCity_Text_EusineSuicuneFirst', 'CianwoodCity_Text_EusineSuicune'),
                (1, 'CianwoodCity_Text_EusineSuicuneFirst', 'CianwoodCity_Text_EusineSuicune'),
                (2, 'CianwoodCity_Text_EusineSuicune', 'CianwoodCity_Text_EusineSuicuneFirst'),
                (4, 'CianwoodCity_Text_EusineSuicune', 'CianwoodCity_Text_EusineSuicuneFirst')):
            with self.subTest(ecruteak=ecruteak):
                interp = Interp('CianwoodCity_hns', vars={ECR: ecruteak, 'VAR_SUICUNE_ENCOUNTERS': 1})
                interp.run('CianwoodCity_EventScript_SuicuneTrigger')
                self.assertEqual(interp.messages.count(expected), 1)
                self.assertNotIn(other, interp.messages)
                self.assertEqual(interp.vars['VAR_SUICUNE_ENCOUNTERS'], 2)
                self.assertEqual(interp.vars[ECR], ecruteak)
        text = re.search(r'EusineSuicuneFirst:\n(.*?)\$', raw_text('CianwoodCity_hns'), re.S)[1]
        self.assertIn("My name's EUSINE", text)
        self.assertNotIn('Yo,', text)

    def test_eusine_introduces_himself_once_whichever_he_meets_first(self):
        # Cianwood first (by ship or skipping the tower), then the Burned Tower: one introduction.
        both = ('CianwoodCity_hns', 'BurnedTower_1F_hns')
        cianwood_first = Interp(*both, vars={ECR: 1, 'VAR_SUICUNE_ENCOUNTERS': 1})
        cianwood_first.run('CianwoodCity_EventScript_SuicuneTrigger')
        cianwood_first.run('BurnedTower_1F_EventScript_MeetEusine')
        # The Burned Tower first, then Cianwood.
        tower_first = Interp(*both, vars={ECR: 1, 'VAR_SUICUNE_ENCOUNTERS': 1})
        tower_first.run('BurnedTower_1F_EventScript_MeetEusine')
        tower_first.run('CianwoodCity_EventScript_SuicuneTrigger')
        intros = ('CianwoodCity_Text_EusineSuicuneFirst', 'BurnedTower_1FEusineIntroText')
        for name, interp in (('cianwood first', cianwood_first), ('tower first', tower_first)):
            with self.subTest(name):
                self.assertEqual(sum(interp.messages.count(m) for m in intros), 1, interp.messages)
                self.assertEqual(interp.vars[ECR], 2)
        self.assertIn('BurnedTower_1FEusineMetText', cianwood_first.messages)
        self.assertEqual(tower_first.messages.count('BurnedTower_1FEusineIntroText'), 1)


ALREADY = 'gText_AlreadyHaveThatItem'


def _object_flag(map_name, script):
    events = json.loads((MAPS / map_name / 'map.json').read_text())['object_events']
    flags = [event['flag'] for event in events if event.get('script') == script]
    assert len(flags) == 1, (map_name, script, flags)
    return flags[0]


class ItemGiverParity(unittest.TestCase):
    """#257: givers whose only role is the item hide once it is owned, story givers say so instead
    of giving a second one, and no give sets its flag before the item is in the Bag."""

    # map, transition label, item, the giver's own received flag (None: hides whenever owned),
    # the hide flag set, and the giver's script whose object that flag hides (None: an item ball)
    HIDES = (
        ('EcruteakCity_House2_hns', 'EcruteakCity_House2_OnTransition', 'ITEM_DOWSING_MACHINE',
         'FLAG_RECEIVED_DOWSING_MACHINE_ECRUTEAK', 'FLAG_TEMP_1', 'EcruteakCity_House2_EventScript_ItemFinderMan'),
        ('OlivineCity_Cafe_hns', 'OlivineCity_Cafe_hns_OnTransition', 'ITEM_HM_STRENGTH',
         'FLAG_RECEIVED_HM_STRENGTH', 'FLAG_TEMP_1', 'OlivineCity_EventScript_SailorA'),
        ('GoldenrodCity_BikeShop_hns', 'GoldenrodCity_BikeShop_OnTransition', 'ITEM_BICYCLE',
         'FLAG_RECEIVED_BIKE', 'FLAG_TEMP_1', 'GoldenrodCity_BikeShop_EventScript_Clerk'),
        ('Route36_hns', 'Route36_OnTransition', 'ITEM_HM_ROCK_SMASH',
         'FLAG_RECEIVED_HM_ROCK_SMASH', 'FLAG_TEMP_1', 'Route36_EventScript_RockSmashGuy'),
        ('GoldenrodCity_UndergroundTunnel_hns', 'GoldenrodCity_UndergroundTunnel_OnTransition', 'ITEM_COIN_CASE',
         None, 'FLAG_ITEM_GOLDENROD_UNDERGROUND_COIN_CASE', None),
        ('IcePath_1F_hns', 'IcePath_1F_OnTransition', 'ITEM_HM_WATERFALL',
         None, 'FLAG_ITEM_ICEPATH1_HM_WATERFALL', None),
    )

    def transition(self, map_name, label, items, flags=()):
        interp = Interp(map_name, flags=set(flags))
        interp.items = set(items)
        interp.run(label)
        return interp

    def test_give_only_givers_hide_once_the_item_is_owned_elsewhere(self):
        for map_name, label, item, received, hide, script in self.HIDES:
            with self.subTest(map=map_name):
                self.assertIn(hide, self.transition(map_name, label, {item}).flags)
                self.assertNotIn(hide, self.transition(map_name, label, set()).flags)
                if received:
                    # The giver who handed it over stays, with his after-lines.
                    self.assertNotIn(hide, self.transition(map_name, label, {item}, {received}).flags)
                if script:
                    self.assertEqual(_object_flag(map_name, script), hide)
                    self.assertNotIn(hide, raw_text(map_name).split(label + ':', 1)[0])

    def test_exp_share_givers_give_the_key_item_only_to_a_player_without_one(self):
        # EXP. SHARE S is not in Wayfarer: Mr. Pokémon's Red Scale trade and Elm's aide give the EXP. SHARE key
        # item, and only to a player who lacks it. A player who has one keeps the Red Scale.
        for owned in (False, True):
            with self.subTest(giver='Mr. Pokémon', owned=owned):
                interp = Interp('Route30_MrPokemonsHouse_hns')
                interp.items = {'ITEM_RED_SCALE'} | ({'ITEM_EXP_SHARE'} if owned else set())
                interp.run('MrPokemonHouse_EventScript_MrPokemon')
                self.assertEqual(interp.given, [] if owned else ['ITEM_EXP_SHARE'])
                self.assertEqual('ITEM_RED_SCALE' in interp.items, owned)
            with self.subTest(giver='Elm\'s aide', owned=owned):
                interp = Interp('VioletCity_PokemonCenter_hns', EGG_CALL_SCRIPTS)
                interp.items = {'ITEM_EXP_SHARE'} if owned else set()
                interp.run('VioletCity_PokemonCenter_EventScript_Aide_GiveEgg')
                self.assertEqual([item for item in interp.given if 'EXP_SHARE' in item], [] if owned else ['ITEM_EXP_SHARE'])
        for map_name in ('Route30_MrPokemonsHouse_hns', 'VioletCity_PokemonCenter_hns', 'GoldenrodCity_DepartmentStoreBasement_hns'):
            self.assertNotIn('ITEM_EXP_SHARE_SMALL', raw_text(map_name))

    def test_give_only_givers_keep_their_flag_clear_with_a_full_bag(self):
        cases = (
            ('EcruteakCity_House2_hns', 'EcruteakCity_House2_EventScript_ItemFinderMan', (),
             'FLAG_RECEIVED_DOWSING_MACHINE_ECRUTEAK'),
            ('OlivineCity_Cafe_hns', 'OlivineCity_EventScript_SailorA', (), 'FLAG_RECEIVED_HM_STRENGTH'),
            ('GoldenrodCity_BikeShop_hns', 'GoldenrodCity_BikeShop_EventScript_Clerk', (), 'FLAG_RECEIVED_BIKE'),
            ('Route36_hns', 'Route36_EventScript_RockSmashGuy', ('FLAG_HIDE_SUDOWOODO',),
             'FLAG_RECEIVED_HM_ROCK_SMASH'),
        )
        for map_name, label, flags, received in cases:
            with self.subTest(map=map_name):
                full = Interp(map_name, flags=set(flags), bag_full=True)
                full.items = set()
                full.run(label)
                self.assertEqual(full.given, [])
                self.assertNotIn(received, full.flags)
                # Common_EventScript_ShowBagIsFull says so and releases (BagFullEndings).
                self.assertIn('goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull', raw_text(map_name))
                ok = Interp(map_name, flags=set(flags))
                ok.items = set()
                ok.run(label)
                self.assertEqual(len(ok.given), 1)
                self.assertIn(received, ok.flags)

    def test_story_givers_say_the_item_is_owned_and_the_story_goes_on(self):
        ilex = Interp('IlexForest_hns', vars={'VAR_ILEX_FOREST_FARFETCHD': 2})
        ilex.items = {'ITEM_HM_CUT'}
        ilex.run('IlexForest_EventScript_Trigger')
        self.assertEqual(ilex.given, [])
        self.assertIn(ALREADY, ilex.messages)
        self.assertNotIn('IlexForest_Text_CharcoalMasterOutro', ilex.messages)
        self.assertEqual(ilex.vars['VAR_ILEX_FOREST_FARFETCHD'], 3)
        self.assertEqual(ilex.vars[AZ], 7)
        self.assertIn('FLAG_RECEIVED_HM_CUT', ilex.flags)

        for label in ('EcruteakCity_Theater_EventScript_SurfGuy', 'EcruteakCity_Theater_EventScript_TriggerSurfGuy'):
            theater = Interp('EcruteakCity_Theater_hns', vars={THEATER: 2})
            theater.items = {'ITEM_HM_SURF'}
            theater.run(label)
            self.assertEqual(theater.given, [], label)
            self.assertIn(ALREADY, theater.messages, label)
            self.assertIn('FLAG_RECEIVED_HM_SURF', theater.flags, label)
            self.assertEqual(theater.vars[THEATER], 3, label)

        for label, vars, flags in (('CianwoodCity_EventScript_Flytrigger', {'VAR_GETFLY': 1}, set()),
                                   ('CianwoodCity_EventScript_ChucksWifeGiveFly', {}, {'FLAG_BADGE05_GET'})):
            cianwood = Interp('CianwoodCity_hns', vars=vars, flags=flags)
            cianwood.items = {'ITEM_HM_FLY'}
            cianwood.run(label)
            self.assertEqual(cianwood.given, [], label)
            self.assertIn(ALREADY, cianwood.messages, label)
            self.assertNotIn('CianwoodCity_Text_ChucksWifeFlySpeech', cianwood.messages, label)
        trigger = Interp('CianwoodCity_hns', vars={'VAR_GETFLY': 1})
        trigger.items = {'ITEM_HM_FLY'}
        trigger.run('CianwoodCity_EventScript_Flytrigger')
        self.assertEqual(trigger.vars['VAR_GETFLY'], 2)

        sage = Interp('SproutTower_3F_hns')
        sage.items = {'ITEM_HM_FLASH'}
        sage.run('SproutTower_3F_EventScript_SageLi')
        self.assertEqual(sage.given, [])
        self.assertIn(ALREADY, sage.messages)
        self.assertIn('FLAG_RECEIVED_HM_FLASH', sage.flags)
        self.assertFalse(sage.locked)

        lance = Interp('RocketHideout_B2F_hns', vars={MAH: 13, 'VAR_ELECTRODES_FAINTED': 3})
        lance.items = {'ITEM_HM_WHIRLPOOL'}
        lance.run('RocketHideout_B2F_Trigger_Electrode')
        self.assertEqual(lance.given, [])
        self.assertIn('RocketHideout_B2F_Text_LanceAlreadyHaveWhirlpool', lance.messages)
        self.assertNotIn('RocketHideout_B2F_Text_LanceWhirlpool', lance.messages)
        self.assertEqual(lance.vars[MAH], 14)
        self.assertEqual(lance.beats_paid, ['NOTABLE_STORY_BEAT_LANCE_MAHOGANY_HIDEOUT'])

    def test_the_squirtbottle_stays_hers_to_give_after_sudowoodo(self):
        for flags, text in ((set(), 'GoldenrodCity_FlowerShop_Text_Owner2'),
                            ({'FLAG_HIDE_SUDOWOODO'}, 'GoldenrodCity_FlowerShop_Text_OwnerKeepsake')):
            flags = flags | {'FLAG_BADGE03_GET'}
            full = Interp('GoldenrodCity_FlowerShop_hns', flags=flags, bag_full=True)
            full.run('GoldenrodCity_FlowerShop_EventScript_Owner')
            self.assertNotIn('FLAG_RECEIVED_SQUIRTBOTTLE', full.flags)
            ok = Interp('GoldenrodCity_FlowerShop_hns', flags=flags)
            ok.run('GoldenrodCity_FlowerShop_EventScript_Owner')
            self.assertEqual(ok.given, ['ITEM_SQUIRT_BOTTLE'])
            self.assertIn(text, ok.messages)
            again = Interp('GoldenrodCity_FlowerShop_hns', flags=ok.flags)
            again.run('GoldenrodCity_FlowerShop_EventScript_Owner')
            self.assertEqual(again.given, [])
        before_badge = Interp('GoldenrodCity_FlowerShop_hns', flags={'FLAG_HIDE_SUDOWOODO'})
        before_badge.run('GoldenrodCity_FlowerShop_EventScript_Owner')
        self.assertEqual(before_badge.given, [])


class BerryTreeIds(unittest.TestCase):
    """Every berry tree keeps a state of its own (spec: regional tree looks)."""

    def test_no_berry_tree_id_is_shared(self):
        seen = {}
        for path in sorted(MAPS.glob('*/map.json')):
            data = json.loads(path.read_text())
            for obj in data.get('object_events', []):
                if obj.get('script') == 'BerryTreeScript':
                    seen.setdefault(obj['trainer_sight_or_berry_tree_id'], []).append(data['name'])
        self.assertEqual({tree: maps for tree, maps in seen.items() if len(maps) > 1}, {})


class JohtoApricorns(unittest.TestCase):
    """Apricorns grow only in Johto, and Kurt makes his seven balls from them."""

    KURT = {
        'ITEM_LEVEL_BALL': 'ITEM_RED_APRICORN', 'ITEM_MOON_BALL': 'ITEM_YELLOW_APRICORN',
        'ITEM_LURE_BALL': 'ITEM_BLUE_APRICORN', 'ITEM_FRIEND_BALL': 'ITEM_GREEN_APRICORN',
        'ITEM_LOVE_BALL': 'ITEM_PINK_APRICORN', 'ITEM_FAST_BALL': 'ITEM_WHITE_APRICORN',
        'ITEM_HEAVY_BALL': 'ITEM_BLACK_APRICORN',
    }

    @staticmethod
    def trees(region, graphics):
        found = []
        for path in sorted(MAPS.glob('*_hns/map.json')):
            data = json.loads(path.read_text())
            if data.get('region') != region:
                continue
            for obj in data.get('object_events', []):
                if obj.get('graphics_id') == graphics:
                    found.append((data['name'], obj))
        return found

    def test_johto_grows_apricorns_and_kanto_keeps_berries(self):
        self.assertEqual(self.trees('REGION_JOHTO', 'OBJ_EVENT_GFX_BERRY_TREE'), [])
        self.assertEqual(len(self.trees('REGION_KANTO', 'OBJ_EVENT_GFX_BERRY_TREE')), 15)
        self.assertEqual(self.trees('REGION_KANTO', 'OBJ_EVENT_GFX_APRICORN_TREE'), [])

    def test_every_apricorn_tree_has_its_own_id_and_one_apricorn_a_day(self):
        trees = self.trees('REGION_JOHTO', 'OBJ_EVENT_GFX_APRICORN_TREE')
        self.assertEqual(len(trees), 20)
        ids = [obj['trainer_sight_or_berry_tree_id'] for _, obj in trees]
        self.assertEqual(len(set(ids)), len(ids))
        self.assertTrue(all(obj['script'] == 'ApricornTreeScript' for _, obj in trees))
        constants = (GAME / 'include/constants/apricorn_tree.h').read_text()
        numbers = {name: int(n) for name, n in re.findall(r'#define (APRICORN_TREE_\w+)\s+(\d+)', constants)}
        self.assertEqual(sorted(numbers[i] for i in ids), list(range(1, 21)))
        self.assertEqual(numbers['APRICORN_TREE_COUNT'], 21)
        data = (GAME / 'src/data/apricorns.h').read_text()
        entries = dict(re.findall(r'\[(APRICORN_TREE_\w+)\] =\s*\{([^}]*)\}', data))
        colours = []
        for tree in ids:
            self.assertIn('.minimum = 1,', entries[tree])
            self.assertIn('.maximum = 1,', entries[tree])
            colours.append(re.search(r'\.apricornType = APRICORN_(\w+)', entries[tree]).group(1))
        # Every colour grows somewhere, so every ball can be made.
        self.assertEqual(sorted(set(colours)), sorted(k[5:-9] for k in self.KURT.values()))

    def test_kurt_makes_each_ball_from_its_apricorn(self):
        shop = (GAME / 'src/shop.c').read_text()
        table = re.search(r'sKurtBallMappings\[\] =\s*\{(.*?)\};', shop, re.S).group(1)
        pairs = dict((ball, apricorn) for apricorn, ball in re.findall(r'\{(ITEM_\w+),\s*(ITEM_\w+)\}', table))
        self.assertEqual(pairs, self.KURT)

    def test_bug_contest_third_prize_is_an_apricorn(self):
        contest = (GAME / 'src/bug_contest.c').read_text()
        third = re.search(r'sThirdPlaceRewards\[\]\s*=\s*\{(.*?)\};', contest, re.S).group(1)
        self.assertEqual(sorted(re.findall(r'ITEM_\w+', third)), sorted(self.KURT.values()))

    def test_johto_says_kurt_uses_apricorns(self):
        kurt = raw_text('AzaleaTown_KurtsHouse_hns')
        for label in ('KurtsHouse_Text_KurtBallsFromApricorns', 'KurtsHouse_Text_KurtAskYouHaveAnApricorn'):
            block = _label_block(kurt, label)
            self.assertIn('APRICORNS', block)
            self.assertNotIn('BERRIES', block)
        self.assertIn('WHITE APRICORN', _label_block(raw_text('Route35_hns'), 'Route35_Text_BirdKeeperBryanAfter'))

    def test_radio_quiz_answers_yes_to_kurts_apricorns(self):
        start = 'RadioTower1F_EventScript_ReceptionOfferQuiz'
        right = Interp('GoldenrodCity_RadioTower_1F_hns', answers=[1, 1, 1, 1, 1, 0])
        right.run(start)
        self.assertIn('RadioTower1F_Text_QuizWin', right.messages)
        wrong = Interp('GoldenrodCity_RadioTower_1F_hns', answers=[1, 1, 1, 0, 1, 0])
        wrong.run(start)
        self.assertNotIn('RadioTower1F_Text_QuizWin', wrong.messages)
        self.assertEqual(wrong.messages[-1], 'RadioTower1F_Text_WrongAnswer')


if __name__ == '__main__':
    unittest.main()
