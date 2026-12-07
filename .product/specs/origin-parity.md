# Origin parity

PRD: [Wayfarer regional start choice](../prds/wayfarer-regional-start-choice.md)
Implemented: Partial

Not built yet: see [roadmap](../roadmap/specs/origin-parity.md).

## Scope

This spec states the rule that keeps the three origins (Kanto, Johto and Hoenn)
equally fair. It lists each origin's home beats and their counterparts in the
other origins. It owns the Kanto-origin bike from the Fan Club (the BIKE VOUCHER)
and the Cerulean Bike Shop, and PROF. OAK's Route 10 and Route 15 aides. It also owns the
Saffron Karate Master, a shared beat restored from FRLG.

Each listed beat's own scenes and recovery stay in the spec that owns it, which
the table links to. Item-giver rules that hold everywhere (hidden when owned,
guard and line, full Bag) are in [Item givers](item-givers.md).

## Behavior

### The rule

Wayfarer lets the player relive the original games as one open world:

- **The home region plays like the game the player started in.** Kanto plays
  like FireRed/LeafGreen, Johto like HeartGold/SoulSilver, and Hoenn like
  Emerald.
- **The rest of the world is shared.** It plays the same for every origin.
- **Each origin gets its own game's reward.** When a home beat gives
  something, every origin gets that beat from its own original game.

A beat outside the player's home plays in its shared form. Where the HGSS
Kanto maps differ from FRLG, a Kanto-origin player sees the FRLG beat and other
origins see the HGSS state.

### Home beats and their counterparts

| Beat | Kanto (FRLG) | Johto (HGSS) | Hoenn (Emerald) |
| --- | --- | --- | --- |
| Pokégear and Running Shoes | Mom, first trip downstairs | Mom, first trip downstairs | Pokégear from Birch; Running Shoes from Mom at Littleroot's exit ([regional start](wayfarer-regional-start-choice.md#shared-equipment-and-local-recovery)) |
| Mom's savings bank | Pallet Mom | New Bark Mom | Littleroot Mom (one shared bank: [regional start](wayfarer-regional-start-choice.md#moms-savings-bank)) |
| Professor on the phone | PROF. OAK | PROF. ELM | PROF. BIRCH ([home phone contacts](wayfarer-regional-start-choice.md#home-phone-contacts)) |
| Bike | Fan Club BIKE VOUCHER, traded at the Cerulean Bike Shop ([below](#kanto-bike-the-bike-voucher)) | Goldenrod Bike Shop loan (shared) | Rydel's Mach or Acro Bike in Mauville (shared) |
| Everstone | Oak's aide, Route 10 Pokémon Center, for 20 kinds caught ([below](#route-10-aide)) | Elm, after the Togepi Egg hatches | none in Emerald |
| Exp. Share | Oak's aide, Route 15 gate, for 50 kinds caught ([below](#route-15-aide)) | Elm's aide in Violet City, with the Togepi Egg | Mr. Stone at Devon, for delivering the Letter (shared) |
| Egg | none in FRLG | Mr. Pokémon's Mystery Egg (Togepi), Johto origin only | Lavaridge Wynaut Egg (shared) |
| Master Ball | Silph president, every origin ([Silph Master Ball](silph-president-master-ball.md)) | Elm after Dragon's Den, every origin | Aqua Hideout B1F ball, every origin ([world items](world-items.md)) |

The shared bike shops (Goldenrod and Mauville) and the Master Balls are open to
every origin, so a player can hold more than one of them.

### Kanto bike: the BIKE VOUCHER

For a Kanto-origin player, the Vermilion Fan Club chairman
(`VermilionCity_FanClub_hns`) is the FRLG chairman:

1. He asks whether the player came to hear about his Pokémon. "No" ends the
   talk with his FRLG come-back line, and nothing changes.
2. "Yes" plays his FRLG Rapidash story.
3. If the player already owns a BICYCLE (`FLAG_RECEIVED_BIKE` set, or
   `ITEM_BICYCLE` in the Bag), he says "Oh! You already have BICYCLE", gives the
   HGSS RARE CANDY instead, and sets `VAR_FAN_CLUB_GUY` to 1. A full Bag
   leaves the variable clear, and he offers again.
4. Otherwise he gives the BIKE VOUCHER with the FRLG receipt line and fanfare,
   sets `FLAG_RECEIVED_BIKE_VOUCHER`, and explains the Cerulean Bike Shop. He
   checks for room first. With a full Bag he says "Make room for this!", sets
   nothing, and offers again.
5. Once either gift is given, he greets the player with his FRLG after-line and
   gives nothing more.

Other origins keep the HGSS chairman, who gives a RARE CANDY.

### The Cerulean Bike Shop

The layout keeps HGSS's closed shop: three shutter tiles at (13..15, 40), each
with a warp into the shop. For a Kanto-origin player, Cerulean's ON_LOAD script
sets the middle tile (14,40) to `METATILE_CeruleanCity_Door_Hns`, Cerulean's
animated house door, with no collision. The player enters and leaves through
that door. The shop's exit warp returns to (14,40). The outer shutters stay
solid. For other origins all three stay shut.

The sign beside the shop follows the shop. Kanto origin reads FRLG's "Grass and
caves handled easily! BIKE SHOP". Other origins read the HGSS notice that the
shop has moved to Goldenrod.

Inside, FRLG's clerk stands behind the counter, with a youngster and a woman:

- **With the BIKE VOUCHER and no bike**, the clerk adds the BICYCLE first. Only
  then does he remove the voucher and set `FLAG_GOT_CERULEAN_BICYCLE` and
  `FLAG_RECEIVED_BIKE`. With a full Bag he says "You better make room for your
  BICYCLE!", and the voucher stays.
- **With the voucher and a bike already owned** (`FLAG_RECEIVED_BIKE` or
  `ITEM_BICYCLE`), he says "Oh! You already have BICYCLE." Nothing is given or
  taken, and the voucher stays in the Bag.
- **Without a voucher**, he offers FRLG's shop menu, and the BICYCLE is beyond
  any budget, as in FRLG.
- **After his trade**, he asks how the player likes the new BICYCLE.

`FLAG_RECEIVED_BIKE` is the one bike flag that every bike giver sets and
checks. After the Cerulean trade, Goldenrod's clerk shows his after-line and
Rydel offers to switch bikes. Both behave exactly as they do for a player whose
bike came from the other shop.

### Route 10 aide

One of PROF. OAK's aides stands in the Route 10 Pokémon Center
(`Route9_PokemonCenter_hns`) for Kanto-origin players only. For other origins,
ON_TRANSITION hides him with `FLAG_TEMP_1`. He runs FRLG's request:

- **The count** is FRLG's: kinds caught in the Kanto Pokédex
  (`GetFrlgPokedexCount` with `VAR_0x8004` = 0). He needs 20.
- **Too few kinds** gets his "caught only N kinds" line, and he gives nothing.
- **Saying no** gets his "come back for the EVERSTONE" line, and he gives
  nothing.
- **With 20 or more kinds**, he adds the EVERSTONE, then shows the FRLG receipt
  line, sets `FLAG_GOT_ROUTE10_EVERSTONE`, and explains the item. With a full
  Bag he says he sees there is no room, and sets nothing.
- **An EVERSTONE already in the Bag:** he says "Oh! You already have
  EVERSTONE", sets the flag, and explains the item.
- **After the gift**, he repeats the explanation.

### Route 15 aide

Another of PROF. OAK's aides waits in the Route 15 gate east of Fuchsia
(`FuchsiaCity_Route15_Gate_hns`, at 9,6) with FRLG's EXP. SHARE. The HGSS gate
has no upper floor, so he stands in the hall. Every new game starts with the
EXP. SHARE ([Item givers](item-givers.md#exp-share)), so he gives nothing today.
He is there so a Kanto player has a home giver if it ever stops being a
starting item.

- **Who meets him:** Kanto-origin players without an EXP. SHARE. For other
  origins, and for a Kanto player who already has one, ON_TRANSITION hides him
  with `FLAG_TEMP_1`. Once he has given it, he stays.
- **The count** is FRLG's: kinds caught in the Kanto Pokédex
  (`GetFrlgPokedexCount` with `VAR_0x8004` = 0). He needs 50.
- **Too few kinds** gets his "caught only N kinds" line, and he gives nothing.
  **Saying no** gets his "come back for the EXP. SHARE" line, and he gives
  nothing.
- **With 50 or more kinds**, he adds the EXP. SHARE, shows the receipt line,
  sets `FLAG_GOT_ROUTE15_EXP_SHARE`, and explains how to turn it on and off from
  the Bag. FRLG's line about a held item is replaced, since Wayfarer's EXP.
  SHARE is a key item. With a full Bag he says there is no room and sets
  nothing.
- **An EXP. SHARE already in the Bag:** he says "Oh! You already have EXP.
  SHARE", sets the flag, and explains the item.
- **After the gift**, he repeats the explanation.

FRLG's binoculars on the gate's upper floor are not ported.

### Saffron Karate Master

FRLG's Karate Master KOICHI is back in `SaffronCity_FightingDojo_hns` for every
origin. The dojo's existing EV-training Pokémon, staff and VIP lounge stay. FRLG's
four Black Belts on the mat (Hitoshi, Hideki, Aaron and Mike) are not ported: the
HGSS dojo uses that floor for its EV-training Pokémon, and the Karate Master is
reached directly. The
Mt. Mortar Karate King's Tyrogue is a separate beat and is unchanged.

- **The Karate Master** stands at the head of the mat (14,7), facing the
  entrance, with a sight line of two tiles. He is
  `TRAINER_SAFFRON_DOJO_KOICHI_HNS`, at the end of the Wayfarer Kanto trainer
  range, with his own defeat flag. His FRLG party (Hitmonlee and Hitmonchan,
  level 37) is an ordinary scaled trainer. He never takes a daily-slot
  absence.
- **After his defeat** he offers the choice. Once the choice is made, he
  repeats his FRLG "stay and train" line.
- **Two Poké Balls** stand in the alcove: Hitmonlee at (13,5) and Hitmonchan at
  (15,5). Before his defeat, a ball says that only someone who beats him may
  choose. After it, a ball shows its Pokémon and asks FRLG's question.
- **Taking one** gives that Pokémon at level 25 through the shared gift flow:
  party or PC, nickname prompt, gift randomizer and one-type challenge. That
  ball disappears (`FLAG_HIDE_SAFFRON_DOJO_HITMONLEE_BALL` or
  `FLAG_HIDE_SAFFRON_DOJO_HITMONCHAN_BALL`), and `FLAG_GOT_SAFFRON_DOJO_HITMON`
  is set. As in FRLG, the other ball stays and only says "Better not get
  greedy…".
- **Saying no, or having no room** in the party or PC, changes nothing.

## References

- [Item givers](item-givers.md)
- [World items](world-items.md)
- [Wayfarer regional start choice](wayfarer-regional-start-choice.md)
- [Kanto origin opening](wayfarer-kanto-origin-opening.md)
- Mechanics tests: `game/tools/wayfarer_regional_campaign/test_kanto_parity_beats.py`
