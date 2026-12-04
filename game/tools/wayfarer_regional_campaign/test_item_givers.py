"""Execute Hoenn's item givers and the Kanto gifts ported from FRLG (#257): give-only givers hide once their item is owned, story givers say
the player already has it and the story goes on, and no give sets its flag before the item is in the Bag.

The scripts run through the Johto story tests' interpreter, which checks state transactions and not
presentation: message boxes pass, battles are won, and `items` is what the Bag holds.
"""
from pathlib import Path
import importlib.util
import json
import re
import unittest

GAME = Path(__file__).resolve().parents[2]
MAPS = GAME / 'data/maps'

_spec = importlib.util.spec_from_file_location('johto_story_test_scripts', GAME / 'tools/johto_story/test_scripts.py')
_johto = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(_johto)

ALREADY = 'gText_AlreadyHaveThatItem'
ROUTE110 = 'VAR_ROUTE110_STATE'
OWES = 'FLAG_ROUTE110_RIVAL_OWES_DOWSING_MACHINE'
RIVAL_HIDDEN = 'FLAG_HIDE_ROUTE_110_RIVAL'


def play(*maps, label, items=(), flags=(), vars=None, bag_full=False, hoenn_origin=False):
    interp = _johto.Interp(*maps, flags=set(flags), vars=vars, bag_full=bag_full)
    interp.items = set(items)
    if hoenn_origin:
        interp.specials['WayfarerIsHoennOrigin'] = 1
    interp.run(label)
    return interp


def object_flag(map_name, script):
    events = json.loads((MAPS / map_name / 'map.json').read_text())['object_events']
    flags = [event['flag'] for event in events if event.get('script') == script]
    assert len(flags) == 1, (map_name, script, flags)
    return flags[0]


def script_text(map_name):
    return (MAPS / map_name / 'scripts.inc').read_text()


class GiveOnlyGiversHide(unittest.TestCase):
    # map, transition, item, the giver's own received flag, the giver's script
    GIVERS = (
        ('MauvilleCity_House2', 'MauvilleCity_House2_OnTransition', 'ITEM_COIN_CASE',
         'FLAG_RECEIVED_COIN_CASE', 'MauvilleCity_House2_EventScript_Woman'),
        ('GraniteCave_1F', 'GraniteCave_1F_OnTransition', 'ITEM_HM_FLASH',
         'FLAG_RECEIVED_HM_FLASH', 'GraniteCave_1F_EventScript_Hiker'),
        ('MauvilleCity_House1', 'MauvilleCity_House1_OnTransition', 'ITEM_HM_ROCK_SMASH',
         'FLAG_RECEIVED_HM_ROCK_SMASH', 'MauvilleCity_House1_EventScript_RockSmashDude'),
        ('RustboroCity_CuttersHouse', 'RustboroCity_CuttersHouse_OnTransition', 'ITEM_HM_CUT',
         'FLAG_RECEIVED_HM_CUT', 'RustboroCity_CuttersHouse_EventScript_Cutter'),
    )

    def test_a_giver_hides_when_the_item_came_from_elsewhere(self):
        for map_name, label, item, received, script in self.GIVERS:
            with self.subTest(map=map_name):
                self.assertEqual(object_flag(map_name, script), 'FLAG_TEMP_1')
                self.assertIn('MAP_SCRIPT_ON_TRANSITION, ' + label, script_text(map_name))
                self.assertIn('FLAG_TEMP_1', play(map_name, label=label, items={item}).flags)
                self.assertNotIn('FLAG_TEMP_1', play(map_name, label=label).flags)
                # The giver who handed it over stays, with his after-lines.
                self.assertNotIn('FLAG_TEMP_1', play(map_name, label=label, items={item}, flags={received}).flags)

    def test_a_giver_keeps_his_flag_clear_with_a_full_bag(self):
        for map_name, _, item, received, script in self.GIVERS[1:]:
            with self.subTest(map=map_name):
                full = play(map_name, label=script, bag_full=True)
                self.assertEqual(full.given, [])
                self.assertNotIn(received, full.flags)
                ok = play(map_name, label=script)
                self.assertEqual(ok.given, [item])
                self.assertIn(received, ok.flags)
        # The Coin Case is a trade: the Harbor Mail stays, and so does the offer.
        full = play('MauvilleCity_House2', label='MauvilleCity_House2_EventScript_Woman',
                    items={'ITEM_HARBOR_MAIL'}, bag_full=True)
        self.assertNotIn('FLAG_RECEIVED_COIN_CASE', full.flags)

    def test_the_route_111_tip_points_nowhere_once_rock_smash_is_held(self):
        label = 'Route111_EventScript_HideRockSmashTipGuyIfOwned'
        self.assertIn('call ' + label, _johto._label_block(script_text('Route111'), 'Route111_OnTransition'))
        self.assertIn('FLAG_HIDE_ROUTE_111_ROCK_SMASH_TIP_GUY',
                      play('Route111', label=label, items={'ITEM_HM_ROCK_SMASH'}).flags)
        self.assertNotIn('FLAG_HIDE_ROUTE_111_ROCK_SMASH_TIP_GUY', play('Route111', label=label).flags)

    def test_holding_secret_power_hides_its_giver_and_opens_slateport(self):
        label = 'Route111_EventScript_TakeSecretPowerFromElsewhere'
        for map_name, transition in (('Route111', 'Route111_OnTransition'),
                                     ('SlateportCity', 'SlateportCity_OnTransition')):
            self.assertIn('call ' + label, _johto._label_block(script_text(map_name), transition))
        held = play('Route111', label=label, items={'ITEM_TM_SECRET_POWER'},
                    flags={'FLAG_HIDE_SLATEPORT_CITY_TM_SALESMAN'})
        self.assertIn('FLAG_HIDE_ROUTE_111_SECRET_POWER_MAN', held.flags)
        self.assertIn('FLAG_RECEIVED_SECRET_POWER', held.flags)
        self.assertNotIn('FLAG_HIDE_SLATEPORT_CITY_TM_SALESMAN', held.flags)
        # A base founded with a bought TM already set the flag: the man still goes.
        founded = play('Route111', label=label, items={'ITEM_TM_SECRET_POWER'},
                       flags={'FLAG_RECEIVED_SECRET_POWER', 'FLAG_HIDE_SLATEPORT_CITY_TM_SALESMAN'})
        self.assertIn('FLAG_HIDE_ROUTE_111_SECRET_POWER_MAN', founded.flags)
        self.assertEqual(play('Route111', label=label).written(), set())


class StoryGiversSaySo(unittest.TestCase):
    def test_mr_stone_thanks_a_player_who_has_an_exp_share(self):
        stone = play('RustboroCity_DevonCorp_3F', label='RustboroCity_DevonCorp_3F_EventScript_MrStone',
                     items={'ITEM_EXP_SHARE'}, flags={'FLAG_DELIVERED_STEVEN_LETTER'})
        self.assertEqual(stone.given, [])
        self.assertIn(ALREADY, stone.messages)
        self.assertIn('FLAG_RECEIVED_EXP_SHARE', stone.flags)
        self.assertFalse(stone.locked)
        full = play('RustboroCity_DevonCorp_3F', label='RustboroCity_DevonCorp_3F_EventScript_MrStone',
                    flags={'FLAG_DELIVERED_STEVEN_LETTER'}, bag_full=True)
        self.assertNotIn('FLAG_RECEIVED_EXP_SHARE', full.flags)

    def test_wallys_father_ends_his_scene_with_surf_already_held(self):
        held = play('PetalburgCity_WallysHouse', label='PetalburgCity_WallysHouse_EventScript_GiveHMSurf',
                    items={'ITEM_HM_SURF'}, vars={'VAR_PETALBURG_CITY_STATE': 4})
        self.assertEqual(held.given, [])
        self.assertIn(ALREADY, held.messages)
        self.assertEqual(held.vars['VAR_PETALBURG_CITY_STATE'], 5)
        self.assertIn('FLAG_RECEIVED_HM_SURF', held.flags)
        self.assertFalse(held.locked)
        given = play('PetalburgCity_WallysHouse', label='PetalburgCity_WallysHouse_EventScript_GiveHMSurf',
                     vars={'VAR_PETALBURG_CITY_STATE': 4})
        self.assertEqual(given.given, ['ITEM_HM_SURF'])

    def test_the_rusturf_reunion_plays_with_strength_already_held(self):
        held = play('RusturfTunnel', label='RusturfTunnel_EventScript_ClearTunnelScene',
                    items={'ITEM_HM_STRENGTH'}, vars={'VAR_TEMP_1': 1})
        self.assertEqual(held.given, [])
        self.assertIn(ALREADY, held.messages)
        self.assertIn('RusturfTunnel_Text_WandaReunion', held.messages)
        self.assertNotIn('RusturfTunnel_Text_ExplainStrength', held.messages)
        self.assertIn('FLAG_RECEIVED_HM_STRENGTH', held.flags)

    def test_wallace_ends_his_beat_with_waterfall_already_held(self):
        held = play('SootopolisCity', label='SootopolisCity_EventScript_Wallace', items={'ITEM_HM_WATERFALL'},
                    flags={'FLAG_SOOTOPOLIS_ARCHIE_MAXIE_LEAVE'})
        self.assertEqual(held.given, [])
        self.assertIn(ALREADY, held.messages)
        self.assertIn('FLAG_RECEIVED_HM_WATERFALL', held.flags)
        self.assertEqual(held.beats_paid, ['NOTABLE_STORY_BEAT_WALLACE_SOOTOPOLIS'])

    def test_the_hoenn_rival_on_route_119_says_fly_is_already_held(self):
        rival = play('Route119', label='Route119_EventScript_DefeatedMay', items={'ITEM_HM_FLY'})
        self.assertEqual(rival.given, [])
        self.assertIn(ALREADY, rival.messages)
        self.assertNotIn('Route119_Text_MayExplainFly', rival.messages)
        self.assertIn('FLAG_RECEIVED_HM_FLY', rival.flags)
        given = play('Route119', label='Route119_EventScript_DefeatedMay')
        self.assertEqual(given.given, ['ITEM_HM_FLY'])
        self.assertIn('Route119_Text_MayExplainFly', given.messages)


class Route110OwedItemfinder(unittest.TestCase):
    """The Route 110 rival battles a HOENN-origin player once, then gives the DOWSING MACHINE. A full Bag
    leaves it owed: the rival waits on the road with it, and the meeting has no battle."""

    MAPS = ('Route110',)

    def scene(self, **kwargs):
        vars = {ROUTE110: 0, 'VAR_HOENN_STARTER_CHOICE': _johto.Interp('Route110').get('HOENN_STARTER_CHOICE_TREECKO')}
        vars.update(kwargs.pop('vars', {}))
        return play(*self.MAPS, label='Route110_EventScript_RivalTrigger1', vars=vars, **kwargs)

    def transition(self, interp, items=(), bag_full=False):
        after = _johto.Interp(*self.MAPS, vars=dict(interp.vars), flags=set(interp.flags), bag_full=bag_full)
        after.items = set(items)
        after.specials['WayfarerIsHoennOrigin'] = 1
        after.run('Route110_OnTransition')
        return after

    def test_a_full_bag_leaves_the_rival_owing_and_back_without_a_battle(self):
        full = self.scene(hoenn_origin=True, bag_full=True)
        self.assertEqual(len(full.battles), 1)
        self.assertEqual(full.given, [])
        self.assertIn(OWES, full.flags)
        self.assertEqual(full.vars[ROUTE110], 0)
        self.assertTrue(set(full.messages) & {'Route110_Text_MayKeepsItemfinder', 'Route110_Text_BrendanKeepsItemfinder'})

        still_full = self.transition(full, bag_full=True)
        self.assertIn(RIVAL_HIDDEN, still_full.flags)

        room = self.transition(full)
        self.assertNotIn(RIVAL_HIDDEN, room.flags)
        back = play(*self.MAPS, label='Route110_EventScript_RivalTrigger1', vars=dict(room.vars),
                    flags=room.flags, hoenn_origin=True)
        self.assertEqual(back.battles, [])
        self.assertEqual(back.given, ['ITEM_DOWSING_MACHINE'])
        self.assertNotIn(OWES, back.flags)
        self.assertEqual(back.vars[ROUTE110], 1)

    def test_the_owed_gift_is_settled_by_one_found_elsewhere(self):
        full = self.scene(hoenn_origin=True, bag_full=True)
        found = self.transition(full, items={'ITEM_DOWSING_MACHINE'})
        self.assertIn(RIVAL_HIDDEN, found.flags)

    def test_the_hoenn_rival_says_the_dowsing_machine_is_already_held(self):
        held = self.scene(hoenn_origin=True, items={'ITEM_DOWSING_MACHINE'})
        self.assertEqual(len(held.battles), 1)
        self.assertEqual(held.given, [])
        self.assertIn(ALREADY, held.messages)
        self.assertNotIn(OWES, held.flags)
        self.assertEqual(held.vars[ROUTE110], 1)

    def test_a_plain_meeting_battles_and_gives_once(self):
        ok = self.scene(hoenn_origin=True)
        self.assertEqual(len(ok.battles), 1)
        self.assertEqual(ok.given, ['ITEM_DOWSING_MACHINE'])
        self.assertEqual(ok.vars[ROUTE110], 1)
        self.assertNotIn(OWES, ok.flags)


class FullBagRewards(unittest.TestCase):
    def test_rydel_records_the_bike_only_once_it_is_given(self):
        text = script_text('MauvilleCity_BikeShop')
        yes = _johto._label_block(text, 'MauvilleCity_BikeShop_EventScript_YesFar')
        self.assertNotIn('setflag FLAG_RECEIVED_BIKE', yes)
        for bike in ('Mach', 'Acro'):
            block = _johto._label_block(text, 'MauvilleCity_BikeShop_EventScript_Get%sBike' % bike)
            self.assertLess(block.index('goto_if_eq VAR_RESULT, FALSE'), block.index('setflag FLAG_RECEIVED_BIKE'))
        full = play('MauvilleCity_BikeShop', label='MauvilleCity_BikeShop_EventScript_GetMachBike', bag_full=True)
        self.assertNotIn('FLAG_RECEIVED_BIKE', full.flags)
        ok = play('MauvilleCity_BikeShop', label='MauvilleCity_BikeShop_EventScript_GetMachBike')
        self.assertIn('FLAG_RECEIVED_BIKE', ok.flags)

    def test_the_tm_hm_pocket_holds_every_machine(self):
        # Cutscene HM gives set their flag only on success and have no re-offer: the pocket must never be full.
        # src/item.c asserts the same against NUM_ALL_MACHINES at build time.
        machines = (GAME / 'src/data/items.h').read_text().count('.pocket = POCKET_TM_HM,')
        counts = re.findall(r'#define BAG_TMHM_COUNT (\d+)', (GAME / 'include/constants/global.h').read_text())
        self.assertTrue(counts)
        for count in counts:
            self.assertGreaterEqual(int(count), machines)
        self.assertIn('STATIC_ASSERT(BAG_TMHM_COUNT >= NUM_ALL_MACHINES', (GAME / 'src/item.c').read_text())

    def test_every_hoenn_item_giver_checks_the_give_before_its_flag(self):
        # Every giveitem of a giver touched by #257 is followed by a VAR_RESULT check before any setflag.
        sites = ('MauvilleCity_House1', 'GraniteCave_1F', 'RustboroCity_CuttersHouse', 'PetalburgCity_WallysHouse',
                 'RusturfTunnel', 'SootopolisCity', 'Route119', 'Route110', 'RustboroCity_DevonCorp_3F',
                 'MauvilleCity_BikeShop')
        for map_name in sites:
            lines = [line.strip() for line in script_text(map_name).splitlines()]
            for number, line in enumerate(lines):
                if not re.match(r'giveitem ITEM_(HM_|EXP_SHARE|DOWSING|MACH_BIKE|ACRO_BIKE)', line):
                    continue
                following = lines[number + 1]
                if lines[number - 1].startswith('removeitem'):
                    continue  # a bike swap frees the slot it fills
                with self.subTest(map=map_name, line=number + 1):
                    self.assertRegex(following, r'goto_if_(eq|ne) VAR_RESULT, FALSE, ')


class KantoGiftsFromFrlg(unittest.TestCase):
    """The Celadon rooftop EEVEE and the Route 4 MAGIKARP salesman, for every origin. Plain givemon applies
    the gift randomizer and the one-type challenge like every other gift."""

    def test_the_rooftop_eevee_is_a_ball_on_the_table_given_once(self):
        events = json.loads((MAPS / 'CeladonCity_Apartments_RoofHouse_hns/map.json').read_text())['object_events']
        ball = [event for event in events if event['script'] == 'CeladonCity_Apartments_RoofHouse_EventScript_EeveeBall']
        self.assertEqual(len(ball), 1)
        self.assertEqual(ball[0]['flag'], 'FLAG_GOT_CELADON_ROOF_EEVEE')
        label = 'CeladonCity_Apartments_RoofHouse_EventScript_EeveeBall'
        ok = play('CeladonCity_Apartments_RoofHouse_hns', label=label)
        self.assertEqual(ok.mons, ['SPECIES_EEVEE'])
        self.assertIn('FLAG_GOT_CELADON_ROOF_EEVEE', ok.flags)
        block = _johto._label_block(script_text('CeladonCity_Apartments_RoofHouse_hns'), label)
        self.assertNotIn('WayfarerIs', block)  # every origin
        self.assertIn('call Common_EventScript_GiftMon', block)

    def test_no_room_keeps_the_eevee_on_the_table(self):
        full = _johto.Interp('CeladonCity_Apartments_RoofHouse_hns')
        full.mon_room = False
        full.run('CeladonCity_Apartments_RoofHouse_EventScript_EeveeBall')
        self.assertEqual(full.mons, [])
        self.assertNotIn('FLAG_GOT_CELADON_ROOF_EEVEE', full.flags)

    def salesman(self, *, money=None, room=True, answer=1, flags=()):
        interp = _johto.Interp('Route4_PokemonCenter_hns', flags=set(flags), answers=answer)
        interp.money = money
        interp.mon_room = room
        interp.run('Route4_PokemonCenter_EventScript_MagikarpSalesman')
        return interp

    def test_the_magikarp_costs_500_once(self):
        ok = self.salesman(money=500)
        self.assertEqual(ok.mons, ['SPECIES_MAGIKARP'])
        self.assertEqual(ok.money, 0)
        self.assertIn('FLAG_BOUGHT_ROUTE4_MAGIKARP', ok.flags)
        again = self.salesman(money=1000, flags=ok.flags)
        self.assertEqual(again.mons, [])
        self.assertEqual(again.money, 1000)
        self.assertIn('Route4_PokemonCenter_Text_IDontGiveRefunds', again.messages)

    def test_no_sale_takes_no_money(self):
        for kwargs, text in (({'money': 499}, 'Route4_PokemonCenter_Text_YoullNeedMoreMoney'),
                             ({'money': 500, 'answer': 0}, 'Route4_PokemonCenter_Text_OnlyDoingThisAsFavorToYou'),
                             ({'money': 500, 'room': False}, 'Route4_PokemonCenter_Text_NoRoomForMorePokemon')):
            with self.subTest(**kwargs):
                interp = self.salesman(**kwargs)
                self.assertEqual(interp.mons, [])
                self.assertEqual(interp.money, kwargs['money'])
                self.assertNotIn('FLAG_BOUGHT_ROUTE4_MAGIKARP', interp.flags)
                self.assertIn(text, interp.messages)

    def test_the_salesman_stands_in_the_route_4_center(self):
        events = json.loads((MAPS / 'Route4_PokemonCenter_hns/map.json').read_text())['object_events']
        scripts = [event['script'] for event in events]
        self.assertIn('Route4_PokemonCenter_EventScript_MagikarpSalesman', scripts)


if __name__ == '__main__':
    unittest.main()
