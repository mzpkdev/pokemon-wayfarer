"""Audit every legendary start, including shared scripts outside map directories."""
import re
import unittest

from test_scripts import GAME, Interp, source

# Standalone source maps replaced by Wayfarer scripts, retired by mapjson,
# or cut off from the Wayfarer ferry network. New callers default to checked.
UNUSED = {
    'PowerPlant_Frlg', 'SeafoamIslands_B4F_Frlg', 'MtEmber_Summit_Frlg',
    'CeruleanCave_B1F_Frlg', 'BirthIsland_Exterior_Frlg', 'BirthIsland_Exterior',
    'Route19_Cave_hns', 'SeafoamIslands_SecretCave_hns', 'SeafoamIslands_B1F_hns',
    'NavelRock_Base_Frlg', 'NavelRock_Summit_Frlg', 'NavelRock_Bottom', 'NavelRock_Top',
}
START = re.compile(r'^\s*special\s+(?:BattleSetup_Start(?:Legendary|Lati)|StartGroudonKyogre|StartRegi)Battle\b', re.M)
STOP = re.compile(r'^\s*(?:end|return|goto|specialvar\s+VAR_RESULT,\s*GetBattleOutcome)\b', re.M)


class LegendaryResults(unittest.TestCase):
    def test_every_catchable_battle_handles_its_result(self):
        for path in (GAME / 'data').rglob('*.inc'):
            if path.parent.name in UNUSED or not START.search(path.read_text()):
                continue
            script = source(str(path.relative_to(GAME)))
            for start in START.finditer(script):
                # Only the first Arceus battle explicitly forbids catching.
                before = script[:start.start()].rsplit('::', 1)[-1]
                if path.parent.name == 'SinjohRuins_ArceusRoom_hns' and 'setflag FLAG_NO_WILD_CATCHING' in before:
                    continue
                block = STOP.split(script[start.end():], maxsplit=1)[0]
                with self.subTest(path=path, line=script.count('\n', 0, start.start()) + 1):
                    self.assertRegex(block, r'(?m)^\s*legendaryresult\s+FLAG_REST_\w+')

    def test_chambers_only_repeat_the_battle(self):
        for chamber, mon, flag in (('WhirlIslands_LugiaChamber', 'Lugia', 'LUGIA'),
                                   ('TinTower_RoofDay', 'HoOh', 'HO_OH')):
            progress = 'VAR_COMPLETED_' + flag
            hide = 'FLAG_HIDE_' + flag
            rest = 'FLAG_REST_' + mon.upper()
            battle = chamber + '_EventScript_' + mon
            for stage in (2, 4):
                interp = Interp(chamber + '_hns', vars={progress: stage})
                interp.outcome = 'DRIVEN_OFF'
                interp.run(battle)
                self.assertEqual(interp.vars[progress], 3 if stage == 2 else 4)
                self.assertIn(rest, interp.flags)
                interp.run(chamber + '_OnTransition')
                self.assertIn(hide, interp.flags)
                interp.flags.remove(rest)
                interp.run(chamber + '_OnTransition')
                self.assertNotIn(hide, interp.flags)
                interp.outcome = 'CAUGHT'
                interp.run(battle)
                self.assertIn('FLAG_CAUGHT_' + flag, interp.flags)
                self.assertEqual(interp.vars[progress], 3)
                interp.run(chamber + '_OnTransition')
                self.assertIn(hide, interp.flags)

    def test_kurt_leaves_once_and_second_celebi_is_catchable(self):
        hide = 'FLAG_HIDE_ILEX_FOREST_SECOND_CELEBI'
        for outcome in ('RAN', 'PLAYER_TELEPORTED', 'DRIVEN_OFF', 'CAUGHT'):
            interp = Interp('IlexForest_hns', vars={'VAR_AZALEA_TOWN_STATE': 9}, flags={hide})
            interp.outcome = outcome
            interp.run('IlexForest_EventScript_Shrine')
            self.assertEqual(interp.vars['VAR_AZALEA_TOWN_STATE'], 10)
            interp.run('IlexForest_OnTransition')
            self.assertEqual(hide in interp.flags, outcome in ('DRIVEN_OFF', 'CAUGHT'))
            if outcome != 'CAUGHT':
                interp.flags.discard('FLAG_REST_CELEBI')
                interp.run('IlexForest_OnTransition')
                self.assertNotIn(hide, interp.flags)
                interp.outcome = 'CAUGHT'
                interp.run('IlexForest_EventScript_SecondCelebi')
                interp.run('IlexForest_OnTransition')
            self.assertIn(hide, interp.flags)
            self.assertIn('FLAG_CAUGHT_CELEBI', interp.flags)
            self.assertEqual(interp.messages.count('IlexForest_Text_KurtCaughtCelebi'), 1)

    def test_white_rock_requires_a_new_summon_after_rest(self):
        interp = Interp('MtMoon_Outside_hns')
        rock = 'MtMoon_Outside_EventScript_WhiteRock'
        battle = 'MtMoon_Outside_EventScript_Jirachi'
        summoned = 'FLAG_SUMMONED_MTMOON_JIRACHI'
        interp.run(rock)
        self.assertIn(summoned, interp.flags)
        interp.outcome = 'DRIVEN_OFF'
        interp.run(battle)
        interp.run(rock)
        self.assertNotIn(summoned, interp.flags)
        interp.flags.remove('FLAG_REST_JIRACHI')
        interp.run(rock)
        self.assertIn(summoned, interp.flags)
        interp.outcome = 'CAUGHT'
        interp.run(battle)
        interp.run(rock)
        self.assertNotIn(summoned, interp.flags)
        self.assertIn('FLAG_CAUGHT_JIRACHI', interp.flags)
