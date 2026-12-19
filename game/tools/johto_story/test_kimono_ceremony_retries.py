"""A completed legendary ceremony survives every pending battle outcome."""
import unittest

import test_scripts as story


CASES = (
    ('TinTower_RoofDay', 'VAR_COMPLETED_HO_OH', 'HoOh',
     'FLAG_HIDE_TIN_TOWER_KIMONO_GIRLS', 'FLAG_HIDE_HO_OH', 'FLAG_REST_HOOH', 'FLAG_CAUGHT_HO_OH'),
    ('WhirlIslands_LugiaChamber', 'VAR_COMPLETED_LUGIA', 'Lugia',
     'FLAG_HIDE_WHIRL_ISLANDS_KIMONO_GIRLS', 'FLAG_HIDE_LUGIA', 'FLAG_REST_LUGIA', 'FLAG_CAUGHT_LUGIA'),
)


class KimonoCeremonyRetries(unittest.TestCase):
    def enter(self, stem, progress, flags=()):
        interp = story.Interp(stem + '_hns', vars={progress: 2, story.CEREMONY: story.DONE}, flags=flags)
        interp.run(stem + '_OnTransition')
        return interp

    def revisit(self, stem, previous):
        # Loading a map or save preserves flags and story vars, but clears temp vars.
        saved = {k: v for k, v in previous.vars.items() if not k.startswith('VAR_TEMP_')}
        interp = story.Interp(stem + '_hns', vars=saved, flags=previous.flags)
        interp.run(stem + '_OnTransition')
        return interp

    def test_completed_dance_is_saved_before_any_battle(self):
        for stem, progress, species, hide_girls, hide_mon, rest, caught in CASES:
            with self.subTest(map=stem):
                scene = self.enter(stem, progress)
                self.assertNotIn(hide_girls, scene.flags)
                scene.run(stem + '_EventScript_TalkToKimono')
                self.assertIn(stem + '_Text_Kimono_Opening', scene.messages)
                self.assertIn(hide_girls, scene.flags)
                self.assertEqual(scene.vars[progress], 2)
                self.assertEqual(scene.vars[story.CEREMONY], story.DONE)
                self.assertNotIn(rest, scene.flags)
                self.assertNotIn(caught, scene.flags)
                # Leaving immediately, before speaking to the legendary, also remembers the dance.
                revisit = self.revisit(stem, scene)
                self.assertIn(hide_girls, revisit.flags)
                self.assertNotIn(hide_mon, revisit.flags)
                revisit.run(stem + '_EventScript_TalkToKimono')
                self.assertEqual(revisit.messages, [])
                self.assertFalse(revisit.locked)

    def test_run_teleport_and_blackout_return_to_the_legendary(self):
        for stem, progress, species, hide_girls, hide_mon, rest, caught in CASES:
            for outcome in ('RAN', 'PLAYER_TELEPORTED', 'LOST'):
                with self.subTest(map=stem, outcome=outcome):
                    scene = self.enter(stem, progress)
                    scene.run(stem + '_EventScript_TalkToKimono')
                    scene.outcome = outcome
                    scene.run(stem + '_EventScript_' + species)
                    self.assertEqual(scene.vars[progress], 2)
                    self.assertEqual(scene.vars[story.CEREMONY], story.DONE)
                    self.assertNotIn(rest, scene.flags)
                    self.assertNotIn(caught, scene.flags)
                    revisit = self.revisit(stem, scene)
                    self.assertNotIn(hide_mon, revisit.flags)
                    self.assertIn(hide_girls, revisit.flags)
                    # Even a coordinate trigger still armed by progress 2 has no scene to replay.
                    revisit.run(stem + '_EventScript_TalkToKimono')
                    self.assertEqual(revisit.messages, [])
                    self.assertFalse(revisit.locked)
                    # The pending level-50 battle still resolves the story on a later catch.
                    revisit.outcome = 'CAUGHT'
                    revisit.run(stem + '_EventScript_' + species)
                    self.assertEqual(revisit.vars[progress], 3)
                    self.assertEqual(revisit.vars[story.CEREMONY], story.RESOLVED_CEREMONY)
                    self.assertIn(caught, revisit.flags)

    def test_retry_skips_absent_dancers_and_closes_the_rest_message(self):
        for stem, progress, species, hide_girls, hide_mon, rest, caught in CASES:
            with self.subTest(map=stem):
                scene = self.enter(stem, progress)
                scene.run(stem + '_EventScript_TalkToKimono')
                self.assertEqual(scene.vars['VAR_TEMP_1'], 1)
                revisit = self.revisit(stem, scene)
                self.assertEqual(revisit.vars.get('VAR_TEMP_1', 0), 0)
                battle = story._label_block(story.source(stem + '_hns'), stem + '_EventScript_' + species)
                self.assertIn('call_if_eq VAR_TEMP_1, 1, ' + stem + '_KimonoStepAside', battle)
                self.assertNotIn('applymovement LOCALID_KIMONO_MID', battle)
                source = story.source(stem + '_hns')
                self.assertIn('msgbox Text_LegendaryResting, MSGBOX_DEFAULT\n closemessage', source.replace('\t', ' '))

    def test_driven_off_and_caught_still_resolve_after_the_dance(self):
        for stem, progress, species, hide_girls, hide_mon, rest, caught in CASES:
            for outcome in ('CAUGHT', 'DRIVEN_OFF'):
                with self.subTest(map=stem, outcome=outcome):
                    scene = self.enter(stem, progress)
                    scene.run(stem + '_EventScript_TalkToKimono')
                    scene.outcome = outcome
                    scene.run(stem + '_EventScript_' + species)
                    self.assertEqual(scene.vars[progress], 3)
                    self.assertEqual(scene.vars[story.CEREMONY], story.RESOLVED_CEREMONY)
                    revisit = self.revisit(stem, scene)
                    self.assertIn(hide_mon, revisit.flags)
                    self.assertIn(hide_girls, revisit.flags)
                    revisit.run(stem + '_EventScript_TalkToKimono')
                    self.assertEqual(revisit.messages, [])


if __name__ == '__main__':
    unittest.main()
