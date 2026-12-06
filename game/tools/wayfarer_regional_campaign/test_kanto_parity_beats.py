"""Execute the Kanto beats restored under the origin-parity rule (#257): the FRLG bike (Fan Club BIKE VOUCHER, then
the CERULEAN BIKE SHOP) and PROF. OAK's Route 10 aide for Kanto-origin players, and the Saffron KARATE MASTER's
Hitmonlee/Hitmonchan choice for every origin.

The scripts run through the Johto story tests' interpreter, which checks state transactions and not presentation:
message boxes pass, battles are won, and `items` is what the Bag holds.
"""
from pathlib import Path
import importlib.util
import json
import unittest

GAME = Path(__file__).resolve().parents[2]
MAPS = GAME / 'data/maps'

_spec = importlib.util.spec_from_file_location('johto_story_test_scripts', GAME / 'tools/johto_story/test_scripts.py')
_johto = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(_johto)

ALREADY = 'gText_AlreadyHaveThatItem'
VOUCHER = 'ITEM_BIKE_VOUCHER'
BICYCLE = 'ITEM_BICYCLE'
GOT_VOUCHER = 'FLAG_RECEIVED_BIKE_VOUCHER'
GOT_CERULEAN_BIKE = 'FLAG_GOT_CERULEAN_BICYCLE'
ANY_BIKE = 'FLAG_RECEIVED_BIKE'
FAN_CLUB_DONE = 'VAR_FAN_CLUB_GUY'
KOICHI = 'TRAINER_SAFFRON_DOJO_KOICHI_HNS'
GOT_HITMON = 'FLAG_GOT_SAFFRON_DOJO_HITMON'
HIDE_BALLS = {'FLAG_HIDE_SAFFRON_DOJO_HITMONLEE_BALL', 'FLAG_HIDE_SAFFRON_DOJO_HITMONCHAN_BALL'}
GOT_EVERSTONE = 'FLAG_GOT_ROUTE10_EVERSTONE'
GOT_EXP_SHARE = 'FLAG_GOT_ROUTE15_EXP_SHARE'
EXP_SHARE = 'ITEM_EXP_SHARE'

CHAIRMAN = ('VermilionCity_FanClub_hns', 'VermilionCity_FanClub_EventScript_Chairman')
CLERK = ('CeruleanCity_BikeShop_hns', 'CeruleanCity_BikeShop_EventScript_Clerk')
AIDE = ('Route9_PokemonCenter_hns', 'Route9_PokemonCenter_EventScript_Aide')
ROUTE15_AIDE = ('FuchsiaCity_Route15_Gate_hns', 'Route15_Gate_EventScript_Aide')


def play(*maps, label, items=(), flags=(), vars=None, bag_full=False, kanto=False, answer=1, mon_room=True,
         defeated=()):
    interp = _johto.Interp(*maps, flags=set(flags), vars=vars, bag_full=bag_full, johto=False, pallet=kanto,
                           answers=answer)
    interp.items = set(items)
    interp.mon_room = mon_room
    interp.defeated = set(defeated)
    interp.run(label)
    return interp


def map_json(map_name):
    return json.loads((MAPS / map_name / 'map.json').read_text())


def script_text(map_name):
    return (MAPS / map_name / 'scripts.inc').read_text()


def block(map_name, label):
    return _johto._label_block(script_text(map_name), label)


def object_for(map_name, script):
    found = [event for event in map_json(map_name)['object_events'] if event.get('script') == script]
    assert len(found) == 1, (map_name, script, found)
    return found[0]


class FanClubChairman(unittest.TestCase):
    def test_other_origins_keep_the_hgss_rare_candy(self):
        other = play(CHAIRMAN[0], label=CHAIRMAN[1])
        self.assertEqual(other.given, ['ITEM_RARE_CANDY'])
        self.assertEqual(other.vars.get(FAN_CLUB_DONE), 1)
        self.assertNotIn(GOT_VOUCHER, other.flags)

    def test_a_kanto_player_hears_the_story_and_gets_the_voucher(self):
        kanto = play(CHAIRMAN[0], label=CHAIRMAN[1], kanto=True)
        self.assertEqual(kanto.given, [VOUCHER])
        self.assertIn(GOT_VOUCHER, kanto.flags)
        self.assertIn('VermilionCity_FanClub_Text_ChairmansStory', kanto.messages)
        self.assertFalse(kanto.locked)
        again = play(CHAIRMAN[0], label=CHAIRMAN[1], kanto=True, items={VOUCHER}, flags={GOT_VOUCHER})
        self.assertEqual(again.given, [])
        self.assertIn('VermilionCity_FanClub_Text_DidntComeToSeeAboutMonsAgain', again.messages)

    def test_saying_no_costs_nothing(self):
        refused = play(CHAIRMAN[0], label=CHAIRMAN[1], kanto=True, answer=0)
        self.assertEqual(refused.given, [])
        self.assertEqual(refused.written(), set())

    def test_a_full_bag_keeps_the_voucher_on_offer(self):
        full = play(CHAIRMAN[0], label=CHAIRMAN[1], kanto=True, bag_full=True)
        self.assertEqual(full.given, [])
        self.assertNotIn(GOT_VOUCHER, full.flags)
        self.assertIn('VermilionCity_FanClub_Text_MakeRoomForThis', full.messages)
        text = block(*CHAIRMAN[:1], 'VermilionCity_FanClub_EventScript_KantoChairman')
        self.assertLess(text.index('goto_if_eq VAR_RESULT, FALSE, VermilionCity_FanClub_EventScript_KantoNoRoom'),
                        text.index('setflag ' + GOT_VOUCHER))

    def test_a_bicycle_already_owned_earns_the_rare_candy_instead(self):
        for owned in ({'items': {BICYCLE}}, {'flags': {ANY_BIKE}}):
            with self.subTest(owned=owned):
                chairman = play(CHAIRMAN[0], label=CHAIRMAN[1], kanto=True, **owned)
                self.assertEqual(chairman.given, ['ITEM_RARE_CANDY'])
                self.assertIn(ALREADY, chairman.messages)
                self.assertNotIn(GOT_VOUCHER, chairman.flags)
                self.assertEqual(chairman.vars.get(FAN_CLUB_DONE), 1)
        # He is done: no voucher afterwards, even once the bike is gone from the Bag.
        later = play(CHAIRMAN[0], label=CHAIRMAN[1], kanto=True, vars={FAN_CLUB_DONE: 1})
        self.assertEqual(later.given, [])
        # A full Bag leaves the Rare Candy on offer.
        full = play(CHAIRMAN[0], label=CHAIRMAN[1], kanto=True, items={BICYCLE}, bag_full=True)
        self.assertEqual(full.given, [])
        self.assertNotIn(FAN_CLUB_DONE, full.vars)


class CeruleanBikeShop(unittest.TestCase):
    def test_the_clerk_trades_the_voucher_for_a_bicycle(self):
        trade = play(CLERK[0], label=CLERK[1], items={VOUCHER})
        self.assertEqual(trade.given, [BICYCLE])
        self.assertEqual(trade.removed, [VOUCHER])
        self.assertEqual(trade.items, {BICYCLE})
        self.assertTrue({GOT_CERULEAN_BIKE, ANY_BIKE} <= trade.flags)
        after = play(CLERK[0], label=CLERK[1], items={BICYCLE}, flags=trade.flags)
        self.assertEqual(after.given, [])
        self.assertIn('CeruleanCity_BikeShop_Text_HowDoYouLikeNewBicycle', after.messages)

    def test_a_full_bag_keeps_the_voucher(self):
        full = play(CLERK[0], label=CLERK[1], items={VOUCHER}, bag_full=True)
        self.assertEqual(full.given, [])
        self.assertEqual(full.removed, [])
        self.assertEqual(full.items, {VOUCHER})
        self.assertEqual(full.written(), set())
        text = block(CLERK[0], 'CeruleanCity_BikeShop_EventScript_ExchangeBikeVoucher')
        add = text.index('additem ' + BICYCLE)
        for later in ('removeitem ' + VOUCHER, 'setflag ' + GOT_CERULEAN_BIKE, 'setflag ' + ANY_BIKE):
            self.assertLess(add, text.index(later))

    def test_no_second_bicycle_when_one_is_owned(self):
        for owned in ({'items': {VOUCHER, BICYCLE}}, {'items': {VOUCHER}, 'flags': {ANY_BIKE}}):
            with self.subTest(owned=owned):
                clerk = play(CLERK[0], label=CLERK[1], **owned)
                self.assertEqual(clerk.given, [])
                self.assertEqual(clerk.removed, [])
                self.assertIn(ALREADY, clerk.messages)
                self.assertEqual(clerk.written(), set())

    def test_without_a_voucher_the_bicycle_is_out_of_reach(self):
        shop = play(CLERK[0], label=CLERK[1], vars={'VAR_RESULT': 0})
        self.assertEqual(shop.given, [])
        self.assertIn('CeruleanCity_BikeShop_Text_SorryYouCantAffordIt', shop.messages)

    def test_the_cerulean_bicycle_is_the_one_bike_every_shop_checks(self):
        # Goldenrod's clerk and Rydel treat a Cerulean bike exactly as they treat a bike from the other shop:
        # both key on FLAG_RECEIVED_BIKE, which every bike giver sets.
        cerulean = play(CLERK[0], label=CLERK[1], items={VOUCHER})
        for bike_state in (cerulean.flags, {ANY_BIKE}):
            with self.subTest(bike_state=sorted(bike_state)):
                hide = play('GoldenrodCity_BikeShop_hns',
                            label='GoldenrodCity_BikeShop_EventScript_HideClerkIfBicycleOwned',
                            items={BICYCLE}, flags=bike_state)
                self.assertNotIn('FLAG_TEMP_1', hide.flags)
                goldenrod = play('GoldenrodCity_BikeShop_hns', label='GoldenrodCity_BikeShop_EventScript_Clerk',
                                 items={BICYCLE}, flags=bike_state)
                self.assertEqual(goldenrod.given, [])
                self.assertIn('GoldenrodCity_BikeShop_Text_Mainshop', goldenrod.messages)
                rydel = play('MauvilleCity_BikeShop', label='MauvilleCity_BikeShop_EventScript_Rydel',
                             items={BICYCLE}, flags=bike_state, answer=0)
                self.assertEqual(rydel.given, [])
                self.assertIn('MauvilleCity_BikeShop_Text_WantToSwitchBikes', rydel.messages)

    def test_the_youngster_notices_the_new_bike(self):
        before = play(CLERK[0], label='CeruleanCity_BikeShop_EventScript_Youngster')
        self.assertIn('CeruleanCity_BikeShop_Text_BikesCoolButExpensive', before.messages)
        after = play(CLERK[0], label='CeruleanCity_BikeShop_EventScript_Youngster', flags={GOT_CERULEAN_BIKE})
        self.assertIn('CeruleanCity_BikeShop_Text_WowYourBikeIsCool', after.messages)


class CeruleanDoor(unittest.TestCase):
    def test_only_kanto_origin_opens_the_middle_shutter(self):
        self.assertIn('map_script MAP_SCRIPT_ON_LOAD, CeruleanCity_OnLoad', script_text('CeruleanCity_hns'))
        kanto = play('CeruleanCity_hns', label='CeruleanCity_OnLoad', kanto=True)
        self.assertEqual(kanto.metatiles, [(14, 40, 'METATILE_CeruleanCity_Door_Hns', 'FALSE')])
        other = play('CeruleanCity_hns', label='CeruleanCity_OnLoad')
        self.assertEqual(other.metatiles, [])

    def test_the_shop_door_and_its_return_warp_meet_at_the_middle_tile(self):
        city = map_json('CeruleanCity_hns')['warp_events']
        shop = map_json('CeruleanCity_BikeShop_hns')['warp_events']
        self.assertEqual(len(shop), 1)
        back = city[int(shop[0]['dest_warp_id'])]
        self.assertEqual((back['x'], back['y'], back['dest_map']), (14, 40, 'MAP_CERULEAN_CITY_BIKE_SHOP_HNS'))

    def test_the_sign_matches_the_shop(self):
        open_sign = play('CeruleanCity_hns', label='CeruleanCity_EventScript_BikeShopSign', kanto=True)
        self.assertEqual(open_sign.messages, ['CeruleanCity_Text_BikeShopSignOpen'])
        moved = play('CeruleanCity_hns', label='CeruleanCity_EventScript_BikeShopSign')
        self.assertEqual(moved.messages, ['CeruleanCity_Text_BikeShopSign'])


class KarateMaster(unittest.TestCase):
    DOJO = 'SaffronCity_FightingDojo_hns'
    BALLS = (('SaffronCity_FightingDojo_EventScript_HitmonleeBall', 'SPECIES_HITMONLEE'),
             ('SaffronCity_FightingDojo_EventScript_HitmonchanBall', 'SPECIES_HITMONCHAN'))

    def test_he_battles_every_origin_and_offers_the_choice(self):
        master = object_for(self.DOJO, 'SaffronCity_FightingDojo_EventScript_KarateMaster')
        self.assertEqual(master['flag'], '0')
        self.assertEqual(master['trainer_type'], 'TRAINER_TYPE_NORMAL')
        for kanto in (False, True):
            fight = play(self.DOJO, label='SaffronCity_FightingDojo_EventScript_KarateMaster', kanto=kanto)
            self.assertEqual(fight.intros, ['SaffronCity_FightingDojo_Text_MasterKoichiIntro'])
            self.assertIn('SaffronCity_FightingDojo_Text_ChoosePrizedFightingMon', fight.messages)
        after = play(self.DOJO, label='SaffronCity_FightingDojo_EventScript_KarateMaster', flags={GOT_HITMON})
        self.assertIn('SaffronCity_FightingDojo_Text_StayAndTrainWithUs', after.messages)

    def test_the_balls_wait_for_his_defeat(self):
        for label, _ in self.BALLS:
            early = play(self.DOJO, label=label)
            self.assertEqual(early.mons, [])
            self.assertIn('SaffronCity_FightingDojo_Text_MasterGuardsBalls', early.messages)
            self.assertEqual(early.written(), set())

    def test_the_ball_taken_goes_and_the_other_stays(self):
        hide = {'SPECIES_HITMONLEE': 'FLAG_HIDE_SAFFRON_DOJO_HITMONLEE_BALL',
                'SPECIES_HITMONCHAN': 'FLAG_HIDE_SAFFRON_DOJO_HITMONCHAN_BALL'}
        for (label, species), (other, _) in zip(self.BALLS, reversed(self.BALLS)):
            with self.subTest(species=species):
                took = play(self.DOJO, label=label, defeated={KOICHI})
                self.assertEqual(took.mons, [species])
                self.assertEqual(took.flags & HIDE_BALLS, {hide[species]})
                self.assertIn(GOT_HITMON, took.flags)
                self.assertFalse(took.locked)
                # The ball passed over stays, as in FRLG, and gives nothing.
                greedy = play(self.DOJO, label=other, defeated={KOICHI}, flags=took.flags)
                self.assertEqual(greedy.mons, [])
                self.assertIn('SaffronCity_FightingDojo_Text_BetterNotGetGreedy', greedy.messages)
                self.assertEqual(greedy.written(), set())

    def test_declining_or_no_room_leaves_both_balls(self):
        for label, _ in self.BALLS:
            declined = play(self.DOJO, label=label, defeated={KOICHI}, answer=0)
            self.assertEqual(declined.mons, [])
            self.assertEqual(declined.written(), set())
            full = play(self.DOJO, label=label, defeated={KOICHI}, mon_room=False)
            self.assertEqual(full.mons, [])
            self.assertFalse(full.flags & (HIDE_BALLS | {GOT_HITMON}))

    def test_the_balls_carry_their_hide_flags(self):
        for (label, _), flag in zip(self.BALLS, sorted(HIDE_BALLS, reverse=True)):
            self.assertEqual(object_for(self.DOJO, label)['flag'], flag)

    def test_he_is_a_scaled_story_trainer_who_never_rotates_away(self):
        party = (GAME / 'src/data/trainers_wayfarer_local.party').read_text()
        self.assertIn('=== %s ===' % KOICHI, party)
        records = json.loads((GAME / 'tools/trainer_scaling/classification.json').read_text())['records']
        self.assertEqual([r['policy'] for r in records if r['id'] == KOICHI], ['ORDINARY'])
        reviewed = json.loads((GAME / 'tools/wayfarer_trainer_slots/reviewed.json').read_text())
        local_ids = [i for i, event in enumerate(map_json(self.DOJO)['object_events'], 1)
                     if event.get('script') == 'SaffronCity_FightingDojo_EventScript_KarateMaster']
        pinned = [row for row in reviewed['not_daily_slots'] if row['map'] == self.DOJO]
        self.assertEqual([row['ids'] for row in pinned], [local_ids])


class Route10Aide(unittest.TestCase):
    PC = AIDE[0]

    def test_only_kanto_origin_meets_him(self):
        self.assertEqual(object_for(self.PC, AIDE[1])['flag'], 'FLAG_TEMP_1')
        transition = block(self.PC, 'Route9_PokemonCenter_OnTransition')
        self.assertIn('call Route9_PokemonCenter_EventScript_HideAideUnlessKanto', transition)
        label = 'Route9_PokemonCenter_EventScript_HideAideUnlessKanto'
        self.assertIn('FLAG_TEMP_1', play(self.PC, label=label).flags)
        self.assertNotIn('FLAG_TEMP_1', play(self.PC, label=label, kanto=True).flags)

    def test_twenty_kinds_caught_earn_the_everstone(self):
        few = play(self.PC, label=AIDE[1], kanto=True, vars={'VAR_0x8006': 19})
        self.assertEqual(few.given, [])
        self.assertIn('Route9_PokemonCenter_Text_AideHaventCaughtEnough', few.messages)
        self.assertNotIn(GOT_EVERSTONE, few.flags)
        enough = play(self.PC, label=AIDE[1], kanto=True, vars={'VAR_0x8006': 20})
        self.assertEqual(enough.given, ['ITEM_EVERSTONE'])
        self.assertIn(GOT_EVERSTONE, enough.flags)
        again = play(self.PC, label=AIDE[1], kanto=True, flags={GOT_EVERSTONE})
        self.assertEqual(again.given, [])
        self.assertEqual(again.messages, ['Route9_PokemonCenter_Text_ExplainEverstone'])

    def test_the_count_is_the_frlg_kanto_pokedex(self):
        text = block(self.PC, AIDE[1])
        self.assertLess(text.index('setvar VAR_0x8004, 0'), text.index('specialvar VAR_RESULT, GetFrlgPokedexCount'))
        self.assertIn('goto_if_lt VAR_0x8006, ROUTE10_AIDE_REQUIRED_OWNED_MONS', text)
        self.assertIn('.equ ROUTE10_AIDE_REQUIRED_OWNED_MONS, 20', script_text(self.PC))

    def test_declining_or_a_full_bag_costs_nothing(self):
        declined = play(self.PC, label=AIDE[1], kanto=True, answer=0, vars={'VAR_0x8006': 30})
        self.assertEqual(declined.given, [])
        self.assertNotIn(GOT_EVERSTONE, declined.flags)
        full = play(self.PC, label=AIDE[1], kanto=True, bag_full=True, vars={'VAR_0x8006': 30})
        self.assertEqual(full.given, [])
        self.assertNotIn(GOT_EVERSTONE, full.flags)
        self.assertIn('Route9_PokemonCenter_Text_AideNoRoomForEverstone', full.messages)

    def test_an_everstone_in_the_bag_ends_his_errand_with_a_line(self):
        held = play(self.PC, label=AIDE[1], kanto=True, items={'ITEM_EVERSTONE'}, vars={'VAR_0x8006': 30})
        self.assertEqual(held.given, [])
        self.assertIn(ALREADY, held.messages)
        self.assertIn(GOT_EVERSTONE, held.flags)


class Route15Aide(unittest.TestCase):
    GATE = ROUTE15_AIDE[0]
    HIDE = 'Route15_Gate_EventScript_HideAide'

    def test_he_waits_only_for_a_kanto_player_without_an_exp_share(self):
        self.assertEqual(object_for(self.GATE, ROUTE15_AIDE[1])['flag'], 'FLAG_TEMP_1')
        self.assertIn('call ' + self.HIDE, block(self.GATE, 'Route15_Gate_OnTransition'))
        self.assertIn('FLAG_TEMP_1', play(self.GATE, label=self.HIDE).flags)
        self.assertIn('FLAG_TEMP_1', play(self.GATE, label=self.HIDE, kanto=True, items={EXP_SHARE}).flags)
        self.assertNotIn('FLAG_TEMP_1', play(self.GATE, label=self.HIDE, kanto=True).flags)
        # The aide who gave it stays, with his explanation.
        self.assertNotIn('FLAG_TEMP_1', play(self.GATE, label=self.HIDE, kanto=True, items={EXP_SHARE},
                                             flags={GOT_EXP_SHARE}).flags)

    def test_fifty_kinds_caught_earn_the_exp_share(self):
        few = play(self.GATE, label=ROUTE15_AIDE[1], kanto=True, vars={'VAR_0x8006': 49})
        self.assertEqual(few.given, [])
        self.assertIn('Route15_Gate_Text_AideHaventCaughtEnough', few.messages)
        self.assertNotIn(GOT_EXP_SHARE, few.flags)
        enough = play(self.GATE, label=ROUTE15_AIDE[1], kanto=True, vars={'VAR_0x8006': 50})
        self.assertEqual(enough.given, [EXP_SHARE])
        self.assertIn(GOT_EXP_SHARE, enough.flags)
        again = play(self.GATE, label=ROUTE15_AIDE[1], kanto=True, flags={GOT_EXP_SHARE})
        self.assertEqual(again.given, [])
        self.assertEqual(again.messages, ['Route15_Gate_Text_ExplainExpShare'])

    def test_the_count_is_the_frlg_kanto_pokedex(self):
        text = block(self.GATE, ROUTE15_AIDE[1])
        self.assertLess(text.index('setvar VAR_0x8004, 0'), text.index('specialvar VAR_RESULT, GetFrlgPokedexCount'))
        self.assertIn('goto_if_lt VAR_0x8006, ROUTE15_AIDE_REQUIRED_OWNED_MONS', text)
        self.assertIn('.equ ROUTE15_AIDE_REQUIRED_OWNED_MONS, 50', script_text(self.GATE))

    def test_declining_or_a_full_bag_costs_nothing(self):
        declined = play(self.GATE, label=ROUTE15_AIDE[1], kanto=True, answer=0, vars={'VAR_0x8006': 60})
        self.assertEqual(declined.given, [])
        self.assertNotIn(GOT_EXP_SHARE, declined.flags)
        full = play(self.GATE, label=ROUTE15_AIDE[1], kanto=True, bag_full=True, vars={'VAR_0x8006': 60})
        self.assertEqual(full.given, [])
        self.assertNotIn(GOT_EXP_SHARE, full.flags)
        self.assertIn('Route15_Gate_Text_AideNoRoomForExpShare', full.messages)

    def test_an_exp_share_in_the_bag_ends_his_errand_with_a_line(self):
        held = play(self.GATE, label=ROUTE15_AIDE[1], kanto=True, items={EXP_SHARE}, vars={'VAR_0x8006': 60})
        self.assertEqual(held.given, [])
        self.assertIn(ALREADY, held.messages)
        self.assertIn(GOT_EXP_SHARE, held.flags)


if __name__ == '__main__':
    unittest.main()
