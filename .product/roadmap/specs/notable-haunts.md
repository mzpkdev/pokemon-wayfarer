# Notable haunts (roadmap)

PRD: [Notable haunts](../prds/notable-haunts.md)
Implemented: No

Live doc: [Notable haunts](../../specs/notable-haunts.md). What follows is not in the ROM yet.

## Tuning

Placement's weights, the elite gates, the momentum values, the Handicap
margin, and the [reward pools](../../specs/notable-haunt-reward-pools.md) and
their gates are placeholders. They are tuned in playtesting, with the
[balance report](#balance-report) once it exists.

## Masters partner

Placement's [qualifier 1](../../specs/notable-haunts.md#candidates) leaves out
the resolved Masters partner. No partner is resolved yet, so the qualifier
excludes nobody until [Sevii Masters](../../specs/sevii-masters.md) resolves one.

## Other regions

The catalog in ROM holds the Kanto haunts, numbered 1 to 22
([Kanto haunts](../../specs/notable-haunts.md#kanto-haunts)), the Johto
haunts, 23 to 41 ([Johto haunts](../../specs/notable-haunts.md#johto-haunts)),
and the Hoenn haunts, 42 to 59
([Hoenn haunts](../../specs/notable-haunts.md#hoenn-haunts)). The Sevii and
Alola lists below are drafts: none has standing tiles, lost spots or walk
exits worked out yet. Their numbers follow the Battle Frontier, Hoenn's
haunt 59.

### Open haunts in the drafts

With the drafts in the catalog, the islands would open one in six of their
active haunts as one group ([open haunts](../../specs/notable-haunts.md#open-haunts)):
2 of their 8.

### Sevii and Alola haunts

The islands' list, in catalog order after Hoenn's: six Sevii haunts, then
two in Alola. It is a draft. Every map exists
under `game/data/maps/`; Sevii uses the FRLG port's maps. Every haunt has
capacity 1.

Nobody's home region is Sevii or Alola. Sevii's haunts draw Kanto's
trainers as well as travellers, since the islands are Kanto's
([qualifier 2](../../specs/notable-haunts.md#candidates)); Alola's draw travellers only, on holiday at
the S.S. Anne's secret stop ([S.S. ferries](../../prds/ss-ferries.md)).
Both are reached by ship, and they open as one group
([open haunts](../../specs/notable-haunts.md#open-haunts)).

| # | Haunt | Maps | Themes | Elite | Hometown | Activities | Setting | Quest |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 60 | Ember Spa | `OneIsland_KindleRoad_EmberSpa_Frlg` | Fire, Rock | – | – | relax, sightsee | public | Egg sitting |
| 61 | Treasure Beach | `OneIsland_TreasureBeach_Frlg` | Water, Ground | – | – | sightsee, relax | remote | Lost something |
| 62 | Cape Brink | `TwoIsland_CapeBrink_Frlg` | Normal, Grass, Electric | – | – | sightsee, relax | remote | Catch me one: Wooloo |
| 63 | Resort Gorgeous | `FiveIsland_ResortGorgeous_Frlg` | Water | – | – | gamble, sightsee | public | Trade |
| 64 | Trainer Tower | `SevenIsland_TrainerTower_Frlg` | – | – | – | train | public | Courier |
| 65 | Tanoby Ruins | `SevenIsland_TanobyRuins_Frlg` | Rock, Psychic | – | – | study | remote | Quiz |
| 66 | Melemele beach | `MelemeleIsle_hns` | Water, Normal | – | – | relax, train | public | Bring me: a drink |
| 67 | Akala Forest | `Akala_Forest_hns` | Grass, Bug | – | – | sightsee, train | remote | Catch me one: Fomantis |

**Who's likely.** On its open days, from a simulator run that fills every
region, with a Kanto-start badge order.

| Haunt | Open | Before 8 badges | From 8 badges |
| --- | ---: | --- | --- |
| Ember Spa | 25% | Blaine 0–75%, Blue 10–45%, Giovanni 7–21% | Blaine 48–57%, Giovanni 14–21%, Blue 11–16% |
| Treasure Beach | 24% | Giovanni 15–28%, Lorelei 0–53%, Brock 5–16% | Lorelei 36–50%, Drake 7–18%, Giovanni 9–17% |
| Cape Brink | 26% | Erika 37–49%, Lt. Surge 39–47%, Giovanni 5–11% | Lt. Surge 43–51%, Erika 27–35%, Giovanni 6–11% |
| Resort Gorgeous | 23% | Lt. Surge 9–68%, Blaine 0–54%, Lorelei 0–45% | Lorelei 41–52%, Blaine 11–26%, Lt. Surge 11–21% |
| Trainer Tower | 26% | Brawly 12–29%, Bugsy 16–24%, Bruno 0–34% | Lorelei 18–28%, Brawly 14–24%, Bruno 12–25% |
| Tanoby Ruins | 26% | Blue 32–52%, Brawly 12–22%, Giovanni 9–20% | Blue 36–44%, Giovanni 9–19%, Brawly 9–14% |
| Melemele beach | 24% | Brawly 17–26%, Bugsy 13–22%, Giovanni 11–25% | Bruno 16–25%, Giovanni 13–20%, Brawly 11–20% |
| Akala Forest | 25% | Bugsy 16–31%, Brawly 14–24%, Bruno 0–21% | Bugsy 28–34%, Bruno 12–19%, Brawly 12–20% |

- **Names.** All fit in 20 characters: "EMBER SPA", "TREASURE BEACH",
  "CAPE BRINK", "RESORT GORGEOUS", "TRAINER TOWER", "TANOBY RUINS",
  "MELEMELE BEACH", and "AKALA FOREST".
- **Open more often.** The islands open 2 of their 8 haunts a day, so each
  is open on about a quarter of days, more than a mainland haunt; a ship
  ride away, they are still seldom where the player is.
- **Regulars.** Blaine holds the Ember Spa on 48% to 75% of its open days
  once he is in reach, Lorelei Treasure Beach and Resort Gorgeous on 36% to
  53%, and Lt. Surge and Erika share Cape Brink; each is still a draw
  ([design rule 4](../../specs/notable-haunts.md#design-rules)). The first draft, with Fire alone at the
  spa, Grass and Normal at the cape, and relax at the resort, had Blaine,
  Erika, and Lorelei on 70% to 85%.
- **Alola early.** Before 4 badges the two Alola haunts are empty on 37%
  to 49% of their open days, since only travellers can be drawn there and
  few are in reach; at 4 badges on 12% to 14%, and from 5 on 5% or less.
- **Catch species.** Cape Brink's Wooloo is slot 1 by day and 2 by night
  in its [Sevii table](../../specs/sevii-encounter-tables.md#cape-brink),
  which holds Galar species, and Akala Forest's Fomantis slot 2 by day
  and night in the
  [Alola tables](../../specs/alola-encounter-tables.md#akala-forest).
  Tanoby Ruins has only Surf and fishing tables, so its quest is a Quiz
  ([design rule 5](../../specs/notable-haunts.md#design-rules)).
- **Story.** No haunt stands on Four or Six Island, where Blue's rival
  scene plays; in Icefall Cave, Lorelei's rescue; on Mt. Ember, Moltres's;
  in Berry Forest, where Lostelle is lost; in Lost Cave, Selphy's; or on
  Five Isle Meadow, where Rockets stand outside the Warehouse until it is
  cleared. Resort Gorgeous's Trade is the
  trainer's own; Selphy's requests stay hers. Trainer Tower's haunt is the
  island outside it, not the Masters club under the battle house, where
  partners never appear at a haunt.
- **Reach.** Vermilion's sailor sails to the Sevii Islands with no
  ticket, and Alola is reached on the S.S. Anne, with the Ticket, or by
  the Route 13 boat. Resort Gorgeous is past the Water Labyrinth and needs
  Surf; Treasure Beach, Cape Brink, and Tanoby Ruins are reached on foot
  from their islands' docks.
- **Courier at Trainer Tower.** Sevii counts as Kanto, so a Kanto trainer
  at a Sevii haunt is at home for [Courier](../../specs/notable-haunts.md#courier) and sends the parcel
  to a Kanto trainer placed right now. The tower draws Brawly, Bugsy,
  Drake, and Will, travellers from Johto and Hoenn, on 43% to 53% of its
  open days at every badge count, and they are away from home: with the
  S.S. Ticket, the parcel can go to a Gym Leader in their region, so the
  islands send the player abroad too. Sevii needs no Ticket, so without it
  the parcel stays in Kanto. The Ember Spa drew Johto and Hoenn
  travellers on 5% or less, so it holds Egg sitting instead: a hot spring
  is a fair place to be handed an egg to keep warm, though the proposal,
  as everywhere, names no place.

## Balance report

Informational. The
[explorer](../../../devtools/ui/README.md#trainer-balance-explorer) is to show,
for a chosen world progress, day, accepted lineup, and partner: each
trainer's momentum and candidate haunts (with the reach band), each haunt's
score table and draw weights, the open haunts and fill order, and the
placement, plus a sweep over world progress 0-160 and days 1-3000 showing
how often each haunt is open and, on its open days, how often each trainer
holds it. For each
Wanted haunt it also shows every candidate's wanted species and offer, and
flags pairs with [no fair offer](../../specs/notable-haunts.md#no-fair-offer). It asserts no target.
It is not built yet ([Later](#later)).

**Handicap margin.** For each world progress the report shows which
trainers pass the Handicap [gate](../../specs/notable-haunts.md#the-gate), and for each the ace's level
against the player's level cap, so the margin is tuned with numbers toward
"humbling but fair and beatable". The ace's level is `teamLevel` at the
trainer's TR, and the cap is the
[v0 level cap curve](../../specs/trainer-rating-party-progression.md#level-cap-curve)
at the player's. At the gate itself (trainer TR exactly the player's plus
the margin), the placeholder anchors give:

| Player TR | Level cap | Margin 30 | Margin 40 | Margin 50 |
| ---: | ---: | ---: | ---: | ---: |
| 0 | 15 | Lv 19 (+4) | Lv 25 (+10) | Lv 28 (+13) |
| 20 | 20 | Lv 28 (+8) | Lv 30 (+10) | Lv 33 (+13) |
| 40 | 25 | Lv 33 (+8) | Lv 35 (+10) | Lv 39 (+14) |
| 60 | 30 | Lv 39 (+9) | Lv 43 (+13) | Lv 46 (+16) |
| 80 | 35 | Lv 46 (+11) | Lv 50 (+15) | Lv 56 (+21) |
| 100 | 43 | Lv 56 (+13) | Lv 63 (+20) | Lv 69 (+26) |
| 120 | 50 | Lv 69 (+19) | Lv 75 (+25) | Lv 75 (+25) |
| 140 | 63 | Lv 75 (+12) | Lv 75 (+12) | Lv 75 (+12) |
| 160 | 75 | Lv 75 (0) | Lv 75 (0) | Lv 75 (0) |

The anchors are the code's: the level cap
(`sTrainerRatingSoftLevelCapsV0` in
[trainer_rating.c](../../../game/src/trainer_rating.c)) and `teamLevel`
(`sTeamLevel` in [notable_trainers.c](../../../game/src/notable_trainers.c)),
which tops out at Lv 75 from TR 160. At margin 40 the ace sits 10 to 25
levels above the cap through most of the journey, before its +1 aura;
past TR 120 the Lv 75 ceiling shrinks the gap, so the aura and the smartest AI carry the handicap at the end.
The gate is only a floor, and the Handicap haunt's widened
[reach band](../../specs/notable-haunts.md#candidates) is the ceiling: a placed trainer is at most 70 TR
ahead. Agatha (TR 95) can't be placed at one before world progress 30, nor
Lance (TR 200) before 130, so neither faces a new save.

## Open questions

- Whether a trainer whose received filler the player no longer has should
  ever offer something else: today every Trade or Wanted haunt they stand
  at answers `NOT_READY` ([trade-back](../../specs/notable-haunts.md#trade-back)).
- Whether placement should steer a trainer with
  [no fair offer](../../specs/notable-haunts.md#no-fair-offer) away from a Wanted haunt, as Drake on
  Route 1 would be, instead of leaving its quest unavailable.
- Whether a later stage of the wanted species' line should count at a
  Wanted haunt: Misty at the Cerulean Cape wants HORSEA, so a fished
  SEADRA doesn't ([Wanted examples](../../specs/notable-haunts.md#wanted-examples)).
- Whether sixteen traded-slot records are enough, or the pool should hold
  one per placeable trainer ([saved state](../../specs/notable-haunts.md#saved-state)).
- Whether a follower NPC turns regular trainer battles on the way into
  partner battles; the design assumes it doesn't.

## Later

- **Situations:** "The coach" (a trainer training the player's POKéMON),
  two trainers in one haunt, "Show me" (the player shows a POKéMON rather
  than handing it over), services, and challenge battles with conditions.
- **Item swaps** at haunts.
- **Trade value overrides**, only if playtest shows abuse: per-species line
  values for outliers such as Shuckle, whose base stat total outruns its
  use.
- **Access:** haunts gated by a key item, an HM, or a story beat, beyond
  the elite gate.
- **Gifts from the roster:** a friend giving the player a POKéMON of their
  own line.
- **More friendship sources:** gifts, tag battles beside a trainer, and
  partnering ([friendship](../../specs/notable-trainers.md#friendship)).
- **Gym Leader rematches at their own Gym.** Retiring the Dojo rematch room
  leaves Kanto and Johto leaders with no rematch. The planned home is the
  leader's own Gym: after the badge, once a day, the leader offers a
  rematch on the spot at their rematch encounter, resolved from their TR,
  and pays prize money, not Battle Points. Most HNS Gym scripts already
  carry an unused rematch line. A leader far above the player answers
  `NOT_YET`, or is gated on the reach band. Giovanni's Gym is shut after his
  finale and Blaine's is FRLG Cinnabar's, so both need their own handling.
  That handling would bring Blue's post-Indigo battle back as Viridian's
  rematch, which changes the Viridian finale's rules: today Blue is absent
  from the Viridian Gym, and no Blue successor or Gym rematch follows
  Giovanni ([Viridian finale](../../specs/frlg-kanto-viridian-finale.md)).
  Rematches at haunts or at other rematch spots stay open too, where
  `NOT_YET` could gate a trainer whose first fight is still ahead.
- **Gossip at haunts:** a friend telling the player where another trainer
  is, led in by `NEWS`.
- **Other regions:** worked Sevii and Alola haunts, and
  Tate &
  Liza at haunts.
- **Explorer support** for the [balance report](#balance-report).
- **Favourite species for Wanted:** a per-trainer override of the derived
  wanted species for canon moments, such as Brock's existing Rhyhorn trade.
- **A Kanto Wanted haunt**: the
  [Kanto list](../../specs/notable-haunts.md#kanto-haunts) has none. Johto's
  is the [National Park](../../specs/notable-haunts.md#worked-example-national-park),
  and Hoenn's the [Hoenn Safari Zone](../../specs/notable-haunts.md#worked-example-hoenn-safari-zone). Wanted needs an outdoor haunt with
  wild tables. Kanto's Handicap haunt is the
  [League plaza](../../specs/notable-haunts.md#worked-example-league-plaza).
- **Lesson learnability through every predecessor:** a lesson follows the
  move pool's predecessor table, which leaves out some baby links (Pichu
  before Pikachu) and some forms, so a move only a missing predecessor
  learns doesn't count yet.
- **"Show me a hatchling":** a cheap variant of
  [Egg sitting](../../specs/notable-haunts.md#egg-sitting) with no egg handed over: the player shows any
  POKéMON of the trainer's type that they hatched (met level 0, the
  player's OT ID), as Catch me one's showing works.
- **Eggs as reward-pool entries:** a third entry type beside items and
  lessons, such as a Close friend's egg of their buddy's line: a Dratini
  egg from Lance, after HGSS's Dratini gift.
- **More Courier hint sources:** phone calls to the sender, gossip at
  haunts, a Gym guide's "out at {PLACE}", and routines the player can
  learn. Once real travel exists, `{PLACE}` can become "heading toward
  {PLACE}" while the recipient is on the move ([Courier](../../specs/notable-haunts.md#courier)).
- **Travel between haunts:** trainers walking to their haunts instead of
  being placed, following routines with a per-place cap of two or three,
  built on the world simulation's two-layer model.
- **More item kinds** for Bring me, and a Bag screen that lists only the
  kind's items instead of refusing the rest in place.
- **Two-on-one Handicap:** a variant format in which two of the player's
  POKéMON battle the lone ace at once, as a double battle against a
  one-POKéMON team. The engine appears to support it but it is untested
  ([Handicap engine](../../specs/notable-haunts.md#handicap-engine)).
- **Last stand:** the reverse of [Handicap](../../specs/notable-haunts.md#handicap): one of the
  player's POKéMON against the trainer's full team.
- **Gossip about handicap wins:** other trainers, phone calls, and the
  trainer card reading the [handicap beaten](../../specs/notable-haunts.md#saved-state) bit.
- **Short OT names:** an optional per-trainer OT name for the few names
  longer than the OT field's seven characters (GIOVANNI, LT.SURGE,
  FLANNERY), which a [Trade](../../specs/notable-haunts.md#trade)'s POKéMON
  keeps for good and a [Swap battle](../../specs/notable-haunts.md#swap-battle-engine)'s
  ace, living only in battle, barely shows. Today the name is cut.
