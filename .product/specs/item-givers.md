# Item givers

Issue: #257
Implemented: Yes

## Scope

This spec covers the Wayfarer build's one-time item givers: NPCs and item balls that
hand over a key item, an HM or another single reward. Every origin can meet any
region's giver, so the player can arrive already holding the item. It also covers
two FRLG Kanto gifts ported to the HnS Kanto maps, and the FRLG extras that are
not in the build.

Out of scope: Moms, Running Shoes, the Pokégear and phone, fly and whiteout
(origin home parity); the Johto-only gifts. The Kanto-origin BIKE VOUCHER and
Cerulean Bike Shop, PROF. OAK's Route 10 aide and the Saffron Karate Master's
Hitmonlee/Hitmonchan are in [Origin parity](origin-parity.md). They follow the
rules below.

## Behavior

### The owner's rule

- A giver whose only role is the item is **hidden once the player owns it** from
  elsewhere. A giver who already gave it stays, with the after-lines.
- A giver with a story or role **stays**. He checks before giving, and if the
  item is owned, says "Oh! You already have {item}. Then you don't need another
  one." (`gText_AlreadyHaveThatItem`). He records the gift as received and the
  story goes on.
- **No give loses anything.** Each give checks `VAR_RESULT` before it sets its
  received flag. With a full Bag the flag stays clear and the giver offers
  again.

### Hidden when owned

NPCs use `FLAG_TEMP_1` as their object flag. ON_TRANSITION sets it when the item
is held and the giver's own received flag is clear. Item balls get their own item
flag set, which is permanent because key items and HMs can't be lost.

| Region | Giver | Item |
|---|---|---|
| Hoenn | Mauville House 1 (Rock Smash man) | HM Rock Smash |
| Hoenn | Mauville House 2 (Coin Case woman) | Coin Case |
| Hoenn | Granite Cave 1F hiker | HM Flash |
| Hoenn | Rustboro Cutter | HM Cut |
| Hoenn | Route 111 Rock Smash tip man | (points at the Mauville giver; hidden with HM Rock Smash) |
| Hoenn | Route 111 Secret Power man | TM Secret Power |
| Kanto | Route 15 gate, Oak's aide (Kanto origin only) | Exp. Share |
| Johto | Ecruteak House 2 | Dowsing Machine |
| Johto | Olivine Café sailor | HM Strength |
| Johto | Goldenrod Bike Shop clerk | Bicycle |
| Johto | Route 36 Rock Smash man | HM Rock Smash |
| Johto | Goldenrod Underground ball | Coin Case |
| Johto | Ice Path 1F ball | HM Waterfall |
| Sevii | Icefall Cave 1F ball | HM07 (Waterfall) |

The Goldenrod clerk hides only for a BICYCLE with `FLAG_RECEIVED_BIKE` clear.
Every bike giver sets that flag, including the Cerulean Bike Shop's voucher
trade, so a bike from any shop leaves him in place with his after-line.

Holding TM Secret Power also sets `FLAG_RECEIVED_SECRET_POWER` if it is clear, on
Route 111 and in Slateport. That flag gates the Slateport TM clerk, so a player
who got the TM elsewhere can still reach him.

The Lake of Rage ball is left alone. Its slot is a randomized prize, not Secret
Power.

### Guard and line

Devon's Exp. Share (Mr. Stone), Wally's father (Surf), the Rusturf reunion
(Strength), Wallace (Waterfall), the Hoenn rival on Routes 110 and 119 (Dowsing
Machine and Fly), Ilex Forest (Cut), the Ecruteak Theater (Surf), Chuck's wife
(Fly, at both give sites), Sprout Tower's Sage Li (Flash) and Lance (Whirlpool).

The Sevii Ember Spa man (Rock Smash) is a deliberate exception: he is give-only
but uses guard and line. The Sevii manifest has no Wayfarer-written map-script
handler for the spa, so he can't be hidden on load.

### Full Bag

- **Talk-triggered key items** keep the flag clear and offer again: Rydel's
  bikes, the Goldenrod Bicycle, the Coin Case, the Dowsing Machine, the
  SquirtBottle and the Exp. Share.
- **HMs in cutscenes** set their flag only after a successful give and have no
  re-offer. The TM/HM pocket holds every machine at once, so an HM give can't
  fail for want of room. `src/item.c` asserts this at build time.
- **Route 110, Hoenn origin:** after the battle, a full Bag leaves the Dowsing
  Machine owed (`FLAG_ROUTE110_RIVAL_OWES_DOWSING_MACHINE`). The route's state
  stays unadvanced, and the rival comes back through the existing gift scene,
  with no battle, once the player has room. Giving the item, or the player
  getting one elsewhere, clears the owed flag.

### Exp. Share

Every new game starts with the EXP. SHARE key item. EXP. SHARE S, the held
version, is not in the Wayfarer build. The givers who handed out EXP. SHARE S
give the EXP. SHARE instead, and only to a player who doesn't have one. Every
player has one today, so they give nothing; if the EXP. SHARE ever stops being a
starting item, they become its givers.

- **Devon (Mr. Stone)** uses guard and line, as above.
- **Oak's aide** in the Route 15 gate is hidden when owned, as above, and is
  for Kanto-origin players
  ([Origin parity](origin-parity.md#route-15-aide)).
- **Mr. Pokémon** on Route 30 trades an EXP. SHARE for the Red Scale. He offers
  the trade only to a player without one. Anyone else keeps the Red Scale and
  hears his usual line.
- **Elm's aide** in the Violet City Pokémon Center gives an EXP. SHARE with the
  Togepi Egg only to a player without one. Anyone else gets only the Egg, with
  no mention of the item.
- **The Pokémon Lottery** gives a PP Max for three matching digits, where it gave
  EXP. SHARE S.
- **The Goldenrod Department Store basement ball** that held EXP. SHARE S is a
  daily spot and never gave its authored item. Its authored item is now a Burn
  Heal.

### SquirtBottle

The Goldenrod Flower Shop owner gives the SquirtBottle after the third badge,
whether or not Sudowoodo is gone. After Sudowoodo she gives it as a keepsake.

### Ported FRLG gifts

Both are for every origin. Plain `givemon` applies the gift randomizer and the
one-type challenge, as every other gift does.

- **Celadon rooftop Eevee:** a Poké Ball on the table in
  `CeladonCity_Apartments_RoofHouse_hns`, Eevee level 25,
  `FLAG_GOT_CELADON_ROOF_EEVEE`. With no room in the party or the PC, the ball
  stays.
- **Magikarp salesman:** a man in `Route4_PokemonCenter_hns` sells a level 5
  Magikarp for ₽500, once (`FLAG_BOUGHT_ROUTE4_MAGIKARP`). The money is taken
  only after the Magikarp is given. Saying no, being short of money, or having
  no room costs nothing.

### Removed FRLG extras

These FRLG Kanto items and gifts are not in the Wayfarer build's Kanto, which
uses the HnS maps:

- Teachy TV
- Tea
- VS Seeker
- the Net Ball gift
- the Celadon Dept. Store rooftop TMs
- Oak's aides' Itemfinder and Amulet Coin (the Route 10 aide's Everstone and
  the Route 15 aide's Exp. Share are ported:
  [Origin parity](origin-parity.md))

## Validation

- `tools/johto_story/test_scripts.py` (`ItemGiverParity`) and
  `tools/wayfarer_regional_campaign/test_item_givers.py` run the givers'
  scripts. They pin hide when owned, guard and line, full Bag, the Route 110
  owed gift, the SquirtBottle, the Eevee, the Magikarp and the Exp. Share
  givers.
- The E2E journeys play representative givers in the built ROM.
