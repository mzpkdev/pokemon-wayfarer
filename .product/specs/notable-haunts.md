# Notable haunts

PRD: [Notable haunts](../prds/notable-haunts.md)
Implemented: Yes

Built: the haunt catalog, Kanto's 22 haunts, Johto's 19, Hoenn's 18, and
the islands' 8, and its validator; the
haunts' saved state in SaveBlock3 with all four load validation steps; and
placement, which pins each placed world trainer and tells the phone where
they are ([haunt data and saved state](#haunt-data-and-saved-state),
[haunt placement](#haunt-placement)). A placed trainer and their buddy
stand at the haunt, and talking runs the greeting, then a follow-up or the
proposal or `QUIRK`, then the farewell ([on the map](#on-the-map)). All
twelve quests run through to the reward, paid from the trainer's reward
pool with the claim bit, the reward counter, the lesson and the
prize-money fallback ([quests and rewards](#quests-and-rewards)): Walk with
me by sea as well as on foot, Trade with its trade-back and the
[traded slot](#the-trainers-team-after-a-trade) on the trainer's team, and
Courier with delivery at a haunt or at the recipient's Gym. Wanted is built,
but no catalog haunt uses it yet. The HNS Gym Leader cameos and the Saffron
Dojo rematch room are [retired](#cameos-and-the-dojo). Haunts reuse pieces
built under other specs: the friendship greetings, farewell and first six
voice bits ([talk flow](notable-spots.md#talk-flow)),
`NotableFriendship_AddQuestPoints`, and the follower, partner battles and
spar of [Notable interactions](notable-interactions.md).

Not built yet: see [roadmap](../roadmap/specs/notable-haunts.md).

A shared pool of **haunts**, each tagged by region, theme types, elite gate,
hometown, up to two activities, setting, capacity, and one **quest**, and
naming no trainer. Only about one haunt in six is **open** on a given day,
drawn afresh each in-game day, so a meeting is something the player stumbles
on now and then. **Placement** is a pure function of world progress, the
day, and a few saved facts: hard qualifiers (region or traveller, aloof only
at remote elite haunts, a trainer no more than 30 TR ahead of the player,
and none the story contradicts there) pick candidates, a placeholder score
(theme from aces, activity from play style and **momentum**, hometown)
weights them, and each open haunt draws one who fits it, so a haunt's best
fit is its regular but not its only visitor. A haunt offers only its own
quest: no battle offers, no rematches, and no menu. Every talk runs a
greeting by the trainer's **friendship stage** (Stranger, Met, Friend,
Close), then a follow-up (a Courier delivery, an Egg sitting follow-up while
the trainer's egg is outstanding, or a Courier sender's news of the
recipient), or else the quest proposal while the quest is open or the
trainer's quirk once it is done, then a farewell; a quest pays once per
placement.
The reward comes from the trainer's own **reward pool**, never from the quest
type. Dialogue splices favour-free haunt lines with each trainer's
**voice bits**. Weights, gates, momentum values, and reward pools are
placeholders; balance is informational.

## Scope

Own, in `IS_WAYFARER`: the haunt catalog and its tags, the meaning of the
**buddy** and **reward pool** trainer values, placement and
momentum, the talk flow, the twelve quest types (with the traded slots of
Trade and Wanted, Egg sitting's outstanding eggs, Courier's parcel, and
Handicap's one attempt per trainer),
rewards and claims, dialogue assembly, the Kanto haunt list, retiring the
HNS cameos and the Saffron Dojo rematch room, the haunts' saved state and
load validation, presentation, the balance report, and acceptance.

- [Notable trainers](notable-trainers.md) owns the trainers: inventory,
  home region, the traveller and aloof traits, TR and its growth, rosters,
  the downward rule's use, move pools, and the battle snapshot. It also holds
  the buddy and reward pool data in the catalog; this spec owns
  what they mean, and the rules of a [traded slot](#trade).
- [Trainer roster influence](../roadmap/specs/trainer-roster-influence.md) is the parked
  design that Trade starts; it stays parked beyond this v0 slice.
- [Notable spots](notable-spots.md) is the everyday layer of the future
  routine and travel design: places found from map data, with no quests,
  where trainers spend most of their time; it switches on with routines and
  travel and leaves v0 placement unchanged.
- [Notable trainers](notable-trainers.md#phone-contacts) owns phone
  contacts (a trainer at Friend or above) and their calls;
  [Sevii Masters](sevii-masters.md) owns asking a partner by phone (later)
  and the partner choice;
  [Notable interactions](notable-interactions.md) owns the walk's
  follower and its battle partner, `PARTNER_NOTABLE`.
- [Leagues](leagues.md) owns invitations and the accepted event lineup.
- [Trainer AI](trainer-ai.md) owns the AI flags of every battle here.
- [Gym Leader scaling](gym-leader-scaling.md) owns battle construction for
  every notable battle, including a walk's partner and One on one's lead
  ace.
- The voice bits themselves are content in
  [notable trainer voice bits](notable-haunt-voice-bits.md), and
  the v0 reward pools in
  [notable trainer reward pools](notable-haunt-reward-pools.md).

## Design rules

Every new haunt, tag change, quest, and worked example is checked against
these rules before it is proposed, and each risky choice names the rule it
passes. Each rule comes from a draft that broke it.

1. **The ask fits the asker, the place, and the player.** A quest is
   something every trainer the haunt can draw would plausibly want from a
   player who may be far weaker than them: a small favour, a show-me, a
   test, a bet, or an invitation. Never a plea for help that a strong
   trainer wouldn't need. Read the quest line in the voice of the strongest
   and the weakest trainer the haunt can draw. *From:* Route 1's draft Walk
   with me had an Elite Four member asking a beginner to walk him up the
   easiest road in Kanto; it became [Bring me](#worked-example-route-1), a
   healing item for a trainer out training.
2. **No contradiction with the story at that place.** A haunt never says
   or shows something the story contradicts at that place and moment: a
   trainer outside a Gym the story says is shut because they are away, a
   trainer next to their own story copy, or a line that gives away
   something the player hasn't learned yet. Meeting a trainer elsewhere,
   on their own journey, is fine, even one the player will later learn
   is the villain. Read the trainer's story specs, and those of the
   haunt's map, before pairing them. Distance matters: a trainer met in
   one town while their story copy or Gym stands a short walk away is in
   two places at once, but one met across the region isn't.
   [Placement](#candidates) enforces the known cases. *From:* Giovanni suggested in front of the Viridian
   Gym, which the story keeps shut because he is away; after his departure
   he stays out of sight at home there. And Brock at the Pewter Museum
   before his badge, a few streets from the Gym where he also stands.
3. **Matched to progress.** The trainer, their team, and their reward fit
   the player's progress: the [reach band](#candidates) keeps trainers
   far ahead out, and a reward is an early pool entry when the meeting is
   early. *From:* Drake, Hoenn's Elite Four, waiting on Route 1 for every new
   save, with a Lv 26 team carrying a trivial walk and a late-game item as
   pay.
4. **Occasional and varied, not fixtures.** A haunt is a side quest the
   player happens on now and then, so no haunt is guaranteed on a path
   every player takes, and no haunt has one fixed host. Judge a draft with
   the simulator's open rate and draw shares
   ([days](#days-badges-and-placement)), not with one hand-picked
   placement. Day 1 is shared by every save and spent on the same first
   steps, so nothing opens then. *From:* the old fill, which seated the
   same trainer at the same haunt for every player with the same badges,
   with every haunt filled at once; and day 1 opening Viridian City with
   Brock for every new save.
5. **Doable whenever it is open.** The quest can be finished with what a
   player can have at every world progress where the haunt can open: no
   ask that needs Surf, a rod, or another field move at a haunt that opens
   early. *From:* Pallet Town's Catch me one: Krabby, which needed Surf or
   a rod on a new save, so the haunt was dropped.
6. **Lines read true for everyone.** Haunt lines describe only the place
   and the activity ([dialogue](#dialogue)), and stay true for every
   trainer the haunt can draw, at every friendship stage, and on every
   day it opens.
7. **Numbers come from the data.** Species come from the
   [v2 encounter tables](../prds/wild-encounters-v2.md), levels and TRs
   from the current curves, and placements from the simulator over the
   live catalog, never from memory or an older table. *From:* Wanted read
   the legacy encounter file, which no longer describes Wayfarer's maps.

**Known breaks to fix.**

- The Handicap [balance report](../roadmap/specs/notable-haunts.md#balance-report) table uses an older level
  cap curve (rule 7).

## Haunts

A **haunt** is one authored entry in the haunt catalog: a standing tile on
one map, plus the maps its quest uses. The catalog is an ordered list (the
**catalog order**) across all regions; the ROM holds
[Kanto](#kanto-haunts), [Johto](#johto-haunts), [Hoenn](#hoenn-haunts),
and the islands, [Sevii and Alola](#sevii-and-alola-haunts).
No haunt names or prefers a specific trainer. Each haunt authors:

| Tag | Values | Meaning |
| --- | --- | --- |
| Region | `kanto`, `johto`, `hoenn`, `sevii`, `alola` | The haunt's region. |
| Theme types | zero to three types | Draws trainers whose aces share a type. |
| Elite | none, or a gate TR | An elite haunt is active only while world progress is at least its gate. |
| Hometown | none, or a Gym city | Draws the Gym Leader of that city. |
| Activities | one or two [activities](#activities) | What trainers do there. |
| Setting | `public`, `remote` | Public places are busy; remote ones are out of the way. |
| Capacity | a whole number, 1 by default | How many trainers the haunt holds at once. |
| Name | display text, at most 20 characters | What `{PLACE}` says for the haunt, such as "CERULEAN CAPE" ([Courier](#courier)). |
| Quest | one [quest type](#quests) and its details | The quest a trainer gives there. |
| Standing tile | map and tile | Where the placed trainer stands. |

### Activities

A haunt carries one or two activities from one shared list: **train**,
**care**, **study**, **home**, **relax**, **gamble**, **shop**, **lie low**,
and **sightsee**. The list is closed; a haunt never invents its own. Play
styles and momentum point at the same words ([score](#score)).

### Capacity

Capacity is 1 unless a haunt authors more. Every v0 haunt keeps 1, so
placement holds at most one trainer per haunt and the talk flow assumes one.
What a capacity above 1 does waits for the routine design.

### Active haunts

A non-elite haunt is always active. Elite gates are placeholders; every
Kanto elite haunt uses TR 80, the league qualification TR. An inactive haunt
takes part in nothing: no placement, no meeting, no quest. An active haunt
is also **open** only on some days ([open haunts](#open-haunts)); a closed
haunt is empty that day. A haunt is not a
[location](notable-trainers.md#home-region-and-travel): it reads no
willingness, travel cost, or fatigue.

## Trainer values

Each notable trainer entry authors two values for haunts, alongside its
other catalog content
([Notable trainers](notable-trainers.md#haunt-and-routine-values)):

- **Buddy:** one roster slot number (1-6), the trainer's companion: their
  anime companion where there is one, otherwise a later-game companion or
  their iconic ace. `{BUDDY}` resolves to that slot's species after the
  [downward rule](player-trainer-rating.md#evolution-stages) at the slot's
  member level (`teamLevel(tr) + levelOffset`, clamped to 1-100) at the
  current world progress. It resolves the same way whether or not the slot
  has joined the trainer's team yet: the buddy travels with the trainer even
  when it doesn't battle.
- **Reward pool:** the ordered list of what the trainer gives for finished
  quests ([rewards and claims](#rewards-and-claims)).

The v0 buddies are in the
[voice bits](notable-haunt-voice-bits.md) (the `Buddy:` lines), and
the v0 pools are in
[notable trainer reward pools](notable-haunt-reward-pools.md); both
are to be copied into the catalog. Tate & Liza author both like
everyone else, though the duo is never placed in v0.

A trainer's **hometown** is not authored: it is the city of their badge
encounter ([coverage](gym-leader-scaling.md#coverage-and-identity)), so only
Gym Leaders have one. Kanto: Brock Pewter, Misty Cerulean, Lt. Surge
Vermilion, Erika Celadon, Janine Fuchsia, Sabrina Saffron, Blaine Cinnabar,
Giovanni Viridian. Johto: Falkner Violet, Bugsy Azalea, Whitney Goldenrod,
Morty Ecruteak, Chuck Cianwood, Jasmine Olivine, Pryce Mahogany, Clair
Blackthorn. Hoenn: Roxanne Rustboro, Brawly Dewford, Wattson Mauville,
Flannery Lavaridge, Norman Petalburg, Winona Fortree, Tate & Liza
Mossdeep, Juan Sootopolis.

## Placement

A **placement** maps each open haunt to at most one trainer (its
[capacity](#capacity), 1 in v0), and each trainer to at most one haunt. It
is a pure function of:

- world progress (`GetTrainerRating()`);
- the **day**: the [daily world slots'](daily-world-slots.md#the-day)
  stamped day (`stampDay`, set at each map load by `DailySlots_OnMapLoad`
  from `DailySlots_GetDay()`), which is the
  [in-game clock's](in-game-clock.md) day number, except aboard a
  ship, where it stays the voyage's boarding day, and in tests, where the
  debug day sets it;
- the accepted league event, if any, and its
  [event lineup](leagues.md#event-lineup);
- the resolved [partner](../roadmap/specs/sevii-masters.md#partner), once the player is a
  [Master](sevii-masters.md#master): the partner choice, or Lorelei without
  one; and
- content (the haunt catalog and the trainer catalog).

Friendship, claims, and history play no part. The day's draws use the daily
world slots' [`Hash32`](daily-world-slots.md#deterministic-draws)
with seed 0 and a new kind, `DAILY_ROLL_HAUNT`: no save input, so the same
day and world progress give every save the same placement, and players
differ by how far and how long they have played. Placement is recomputed
whenever any input changes (world progress rises, a new day starts, an event
is accepted or ends, a partner is asked, the player becomes a Master) and on
load. As for the daily world slots, a new day takes effect on the next map
load, so the current map keeps its trainer until then. While a quest is in
progress (a [walk](#walk-with-me), or a battle that parks the quest across
its return to the field), the recompute waits until it ends, so the trainer
keeps their haunt.

### Candidates

A trainer is a **candidate** for an active haunt when every hard qualifier
holds:

1. **Placeable.** The trainer is not Tate & Liza (the duo gives no number,
   so it could never be a friend), is not in the accepted event lineup, and
   is not the resolved partner.
2. **Region.** The trainer's home region is the haunt's region, or the
   trainer is a traveller. Sevii counts as Kanto: a Sevii haunt takes
   Kanto's trainers. Alola is nobody's home, so an Alola haunt takes
   travellers only.
3. **Aloof.** An aloof trainer is a candidate only at an elite haunt whose
   setting is remote.
4. **Not contradicted by the story.** The story doesn't show or describe
   the trainer as elsewhere at the haunt's own map
   ([design rule 2](#design-rules)): Giovanni is never placed in Viridian
   City, and Misty is not placed on Route 25 while her date there is
   showing (`FLAG_HIDE_CERULEAN_GYM_TRAINERS` set). Whitney is not placed
   in or next door to Goldenrod City (as qualifier 5 counts it) until the Radio
   Tower quiz is solved (`FLAG_ENABLE_RADIO`): until then her morning
   outing to the Tower stands a short walk away. Wattson is not placed in
   or next door to Mauville City from TM Shock Wave
   until TM Thunderbolt is claimed: he stands outside then, with the New
   Mauville request. Jasmine is not placed in or next door to Olivine City
   while she tends AMPHY at the Lighthouse
   (`FLAG_HIDE_OLIVINE_CITY_GYM_JASMINE` set), since her Gym object is
   hidden then and qualifier 5 doesn't apply. Norman is not placed when the player grew up in his
   household (`WayfarerUsesNativeHoennHousehold`): he is their father, and
   a haunt meets him as someone the player has yet to know. Giovanni is
   never placed at Tohjo Falls, beside the room where his last scene
   stands. Bugsy is not placed in Ilex Forest until his badge: the gate
   building keeps the forest from being next door to Azalea, but his Gym
   is a few steps past it. A trainer whose
   story copy stands on another map may still be placed.
5. **Not next door to their own Gym.** A Gym Leader whose badge the player
   doesn't hold, and whose Gym's leader object is shown, isn't placed at a
   haunt in their Gym's town (the town's map or a building in it), on a
   map connected to it by an edge, or in a building or cave entered from
   such a map, or a forest off such a map: that is **next door**. A forest
   is a route-type map of another map section, with no edges of its own,
   whose every warp leads back to the map it is entered from. Petalburg
   Woods, off Route 104, is next door to Rustboro and Petalburg both. A route
   beyond a strip of seam warps (Route 40 to Route 41) has edges, and a pass
   that leads on (Jagged Pass, to Mt. Chimney) warps elsewhere: neither is a
   forest. The
   [world simulation](notable-world-simulation.md) keeps an
   unbeaten leader's Gym object shown wherever they are, so the badge is
   never blocked; distance keeps that from showing. In Kanto: Brock is
   kept from the Pewter Museum and Diglett's Cave (off Route 2), Lt. Surge
   from the Vermilion harbour and Diglett's Cave, Erika
   from the Game Corner and the Celadon rooftop, Sabrina from the Dojo and
   its back room, Janine from the Safari Zone, Blaine from the Cinnabar
   shore and Seafoam Islands (entered from Route 20, which meets Cinnabar),
   and Misty from Cerulean Cave, each until their badge. Giovanni's
   Gym object is hidden until his finale, so this keeps him off Route 1
   and Diglett's Cave (off Route 2) only between his finale's prerequisites
   and his departure (Viridian City he never gets, by qualifier 4). In
   Johto: Falkner is kept from the Trainer School, Sprout Tower, and Union
   Cave (off Route 32), Bugsy from Union Cave (off Route 33), Whitney from
   the Route 34 Day-Care and the Game Corner, Morty from the Burned Tower
   and Mt. Mortar (off Route 42), Pryce from Mt. Mortar, Chuck from the
   Cianwood shore, and Jasmine from Moomoo Farm, the Olivine harbour, and
   the Olivine Café, each until their badge. The Ruins of Alph and the
   Lake of Rage are two edges from Violet and Mahogany, so they are not
   next door. In Hoenn: Roxanne is kept from the Pokémon School and
   Petalburg Woods (off Route 104, which meets both Rustboro and
   Petalburg), Norman from Petalburg Woods, Brawly from Granite Cave (off
   Route 106), Wattson from the Game Corner, the Route 117 Day-Care, and
   Trainer Hill (off Route 111), Flannery from the hot springs and Fiery
   Path (off Route 112), and Winona from Fortree City, each until their
   badge. Oldale Town is two edges from Petalburg, so it is not next door;
   Shoal Cave, off Route 125, is next door to Mossdeep, whose Tate & Liza
   are never placed.
6. **Within reach.** The trainer's TR is at most 30 above world progress:
   `TR(wp) <= wp + 30` ([growth](notable-trainers.md#growth-with-world-progress)).
   A trainer far ahead of the player isn't out yet: on a new save Blue and
   every Gym Leader but Chuck, Wattson, Blaine, and Pryce qualify; Chuck
   and Wattson from world progress 10, Blaine from 20, Pryce from 30, Bruno
   and Phoebe from 40, Lorelei, Koga, Sidney, and Drake from 50, and Will
   from 60.
   The band (30) is a placeholder. It keeps an early meeting's walk partner
   and reward pool in step with the player: a trainer at the band's edge
   has a team level about four above the player's
   [level cap](trainer-rating-party-progression.md#level-cap-curve)
   on a new save. At a [Handicap](#handicap) haunt, whose quest is for a
   trainer far ahead, the band widens by the handicap margin, to
   `TR(wp) <= wp + 70`. Lance, at TR 200 throughout, is within reach only
   there, from world progress 130; at every other haunt v0 never places
   him.

### Score

Each candidate gets a whole-number **score** for the haunt, the sum of these
parts. The weights are placeholders to tune:

| Part | Points | Condition |
| --- | ---: | --- |
| Theme (signature) | 4 | A type of the signature POKéMON's authored species is one of the haunt's theme types. |
| Theme (other ace) | 2 | Otherwise, a type of another ace's authored species is a theme type. |
| Activity (play style) | 2 | One of the haunt's activities is one of the play style's activities (table below). |
| Activity (momentum) | 1 | One of the haunt's activities is one of the momentum's activities. |
| Hometown | 3 | The haunt's hometown is the trainer's hometown. |

Types come from the authored (final-stage) species of the roster's ace
slots, so a trainer's themes never change with world progress: Brock's
aces are Steelix (Steel, Ground) and Aerodactyl (Rock, Flying).

| Play style | Activities |
| --- | --- |
| Gambler | gamble |
| Bomber | study |
| Sweeper | train |
| Field marshal | study, sightsee |
| Hexer | lie low |
| Turtle | relax |
| Brawler | train |
| Tactician | study |

| Momentum | Activities |
| --- | --- |
| Rising | train |
| Settled | relax, sightsee |

Each part counts once, however many of the haunt's activities match.

### Momentum

**Momentum** is `rising` or `settled`, derived only from the trainer's TR
at two points of world progress
([growth](notable-trainers.md#growth-with-world-progress)):

```text
recent   = TR(wp) - TR(max(0, wp - 20))
momentum = rising if recent >= 5, otherwise settled
```

The window (20) and threshold (5) are placeholders. Archetype names are
never read: momentum comes from the TR curve alone, so a Legend is always
settled, a Veteran settles at peak, and a Burst is rising for a while after
each jump. At world progress 0 everyone is settled.

### Open haunts

Each day only some active haunts are **open**, chosen region by region: in
each region, `k = ceil(n / 6)` of its `n` active haunts, one in six rounded
up (3 of Kanto's 17 below TR 80, 4 of 22 from 80; 3 of Johto's 18 below
TR 120, 4 of 19 from 120; 3 of Hoenn's 16 below TR 80, 3 of 18 from 80;
2 of the islands' 8). Sevii and Alola, both reached by ship, open as one
group, with no elite haunt. With `i` a haunt's catalog position, a region's
open haunts are its `k` active haunts with the lowest

```text
Hash32(0, day, DAILY_ROLL_HAUNT, i, 0)
```

ties to the lower position. The **fill order** takes the regions in
catalog order, Kanto first and the islands last, and each region's open haunts in that
ascending order. Choosing by region keeps one region's days unchanged when
another region's haunts are added, and a traveller placed in Kanto isn't
also placed in Johto that day.
A closed haunt is empty that day: its standing tile shows no one. The share
(one in six) is a placeholder.

**A quiet first day.** No haunt opens on day 1. Every new save shares day
1, and every player spends it on the same first steps out of their
starting town, so any haunt open then would be a meeting every player gets
([design rule 4](#design-rules)). From day 2 players are spread out, and
what they come across differs.

### Fill

1. In fill order, each open haunt draws its trainer from its **pool**: its
   candidates not yet placed whose score is at least 2, each weighted by
   its score squared. At a [Handicap](#handicap) haunt the pool holds only
   candidates who pass [the gate](#the-gate) at placement, so a Handicap
   haunt is empty on the days nobody within reach is far enough ahead. Listing the pool in trainer catalog order (the order
   of the [inventory](notable-trainers.md#notable-trainer-inventory)),
   with `W` the total weight and

   ```text
   r = Hash32(0, day, DAILY_ROLL_HAUNT, i, 1) mod W
   ```

   the trainer is the first whose running total of weights exceeds `r`.
2. A haunt with an empty pool stays empty.

Squaring keeps a haunt's best fit its regular while every fitting trainer
turns up there now and then: Brock, with 8 at the Pewter Museum against
Giovanni's 5, holds it on about half its open days. A trainer needs a real
fit to be drawn: a theme, a play style, or a hometown (2 or more), since
momentum alone (1) would let almost anyone into a sightseeing haunt. The
weighting and the minimum are placeholders.

When the new placement differs from the saved one at a haunt (another
trainer, or empty), that haunt's claim bit is cleared
([rewards and claims](#rewards-and-claims)), and so is its
[lost-something](#lost-something) search state,
[Catch me one](#catch-me-one) asked bit, or [Trade](#accepted) or
[Wanted](#wanted) owed bit, and its Egg sitting
[follow-up bit](#the-follow-up). When the trainer changes at a haunt that
held or now holds an active parcel's sender or recipient, the parcel's
[trail bit](#refreshing-the-trail) clears too. Then the new placement is
saved.

### Days, badges, and placement

The open haunts change with the day, every 2 hours of play
([in-game clock](in-game-clock.md#rate)), and who can be drawn
changes with world progress, which in v0 comes only from badges: +10 for
each of the first eight, then +5 for each up to 24
([formula](player-trainer-rating.md#formula-v0)), so 25 values
from 0 to 160. In Kanto, below TR 80 the 17 non-elite haunts are active;
from 80, all 22. In Johto, below TR 120 the 18 non-elite haunts are
active; from 120, all 19. In Hoenn, below TR 80 the 16 non-elite haunts
are active; from 80, all 18. The islands' 8 are always active. Each
region's elite haunts follow their own gate.

A haunt that stays open into the next day with the same trainer keeps its
claim; one that closes and reopens, or changes trainer, starts fresh
([rewards and claims](#rewards-and-claims)). So a quest pays at most once a
day at a haunt, and a day opens about one haunt in six in each region, most
of them a long trip from each other: the
[fallback](#rewards-and-claims) can't be farmed faster than a few wins a
day, in step with what the
[daily world slots'](daily-world-slots.md#which-trainers-are-daily)
trainers already pay.

With no save input, every new save shares the same sequence of days; day 1
opens nothing ([open haunts](#open-haunts)). The worked examples quote,
per badge count, how often the haunt is open (over days 2 to 3000) and who
holds it on its open days, with no league event accepted and no partner. A
Kanto example's badges are Kanto's, won in story order. A Johto, Hoenn,
Sevii, or Alola example's "N badges" are N in each region's order at once
(Kanto's: Brock, Misty, Lt. Surge, Erika, Janine, Sabrina, Blaine,
Giovanni; Johto's: Falkner, Bugsy, Whitney, Morty, Chuck, Jasmine, Pryce,
Clair; Hoenn's: Roxanne, Brawly, Wattson, Flannery, Norman, Winona, Tate &
Liza, Juan), a player who has travelled, with the Radio Tower quiz solved,
as a Kanto example's Misty is past her Route 25 date. The player didn't
grow up in Norman's household, and Wattson's New Mauville request isn't
standing. A test holds every such percentage to the host mirror
([test_spec_quotes.py](../../game/tools/notable_haunts/test_spec_quotes.py)):
a catalog or rule change that moves one fails it, naming the quote, and a
new percentage in a worked example must be registered there, in its
region's registry, or set aside with its reason. The test also checks the
claims around the numbers that it registers: who holds a haunt most often,
who joins at which badge count, and who is never there. It can't see a new
claim of that kind, so one added to a worked example is registered with
it; any other prose about the draw goes unchecked.

## Talk flow

A haunt offers only its own quest. There are no battle offers, no rematches, no
team-up, and no menu at haunts. Talking to the placed trainer runs the talk
flow, written once for all haunts. It reads the trainer's [friendship
stage](notable-trainers.md#friendship) (Stranger, Met, Friend, or Close) when
the talk starts, and never the score or the events behind it.

Every talk runs three steps:

1. **Greeting**, picked by the friendship stage exactly as the
   [spots talk flow](notable-spots.md#talk-flow) picks it
   (`MEET` or `HEARD`, `AGAIN`, `HELLO`, `CLOSE`), with the same fame rule.
2. **Follow-up, proposal, or quirk.** A **follow-up** comes first: a
   quest from an earlier meeting, settled or recalled at this one. At most
   one plays per talk, it takes this step's place in that talk, and the
   next talk returns to the haunt's own quest. In order, the first that
   applies:
   1. **Courier delivery**, while the trainer is the recipient of the
      player's active parcel and their reward can be given now, at every
      such talk until it is delivered ([delivery](#delivery)).
   2. **Egg sitting follow-up**, while the trainer has an outstanding egg
      from [Egg sitting](#egg-sitting): once per meeting, or whenever the
      hatchling is found and its reward can be given now
      ([follow-up](#the-follow-up)).
   3. **Courier trail**, while the trainer is the sender of the active
      parcel and its trail bit is clear
      ([refreshing the trail](#refreshing-the-trail)).

   A delivery comes first because it settles the one parcel and pays; an
   egg follow-up before the trail because it may pay, while the trail only
   informs. Each keeps its own state, so one never uses up another: the
   one that waits plays at a later talk. One whose reward can't be given
   now (a delivery's or a hatchling's) doesn't take the step at all, so it
   never blocks the haunt: the next in order, or the haunt's own talk,
   plays instead, and it waits for a talk where its reward can be given.
   Otherwise, while the haunt's
   claim bit is clear (the quest is still open during this placement), the
   [quest](#quests) proposal: `ASK`,
   the haunt's proposal line, and [YES / NO]. `YES` gives the trainer's
   `YES` and runs the quest as its section says; `NO` gives the trainer's
   `NO`, costs nothing, and the next talk proposes again. At a Lost
   something haunt whose keepsake the player has found, the completion
   takes the proposal's place ([Lost something](#lost-something)), and at
   a Catch me one haunt whose quest the player has accepted, the showing
   or `NOT_READY` does ([Catch me one](#catch-me-one)), and at a Trade
   or Wanted haunt whose reward is owed, the completion does
   ([Trade](#accepted)), and at a Wanted haunt with no fair offer, its
   no-offer line and `NOT_READY` do ([Wanted](#no-fair-offer)). At an
   Egg sitting haunt while the trainer's egg is outstanding or their eggs
   are used up, `QUIRK` does ([Egg sitting](#giving-the-egg)), and so it
   does at a Courier haunt while a parcel is active or no recipient
   exists ([Courier](#giving-the-parcel)). At a Handicap haunt, an owed
   reward's completion, the callback, or the gate's line and `QUIRK` does
   ([Handicap](#the-gate)).
   Once the
   claim bit is set (the quest was completed during this placement), the
   trainer's `QUIRK` instead.
3. **Farewell:** `BYE`. A talk that starts a walk ends at `YES` instead;
   the walk's own `BYE` comes at the exit ([walk](#walk-with-me)).

Talking adds no friendship, so a trainer stays a Stranger until the player
beats them, completes a quest, or sees a story beat through with them.
Strangers get the quest proposal like anyone else, so a first meeting
introduces the trainer **and** proposes the quest in the same talk. After the
quest is completed during this placement, every talk is the greeting, `QUIRK`,
and `BYE`, until the placement changes and the claim bit clears, except a talk
a follow-up takes.

**Points.** A haunt adds [friendship](notable-trainers.md#friendship)
through one event only: a completed quest (+10).
An Egg sitting quest completes at its hatched follow-up, not when the egg
is given, and a Courier quest at its delivery, which adds +10 with both
the sender and the recipient.
Talks, declining, and quirks add nothing. Haunts offer no battles
of their own, so no battle win happens here: One on one, Swap battle, and
Handicap are quests, and their wins count as the completed quest, not as a
battle won. A Handicap loss counts as the completed quest too.
A trade or a trade-back counts as a completed quest too.

**Teaming up.** Asking a trainer to be the Masters partner happens only by
phone ([partner](../roadmap/specs/sevii-masters.md#partner)), never at a haunt. A trainer who
becomes the partner stops being placed, so they leave their haunt.

## Quests

Each haunt has one quest type. Every trainer gives their haunt's quest at
any friendship stage, Strangers included ([talk flow](#talk-flow)); every
trainer can give every quest type. Each type has one proposal
line, written so it never implies the trainer needs help or is asking a
favour ([dialogue](#dialogue)), except Egg sitting's and Courier's, which
ask one by design:

| Quest | Proposal line |
| --- | --- |
| Walk with me | "Walk it with me, out to the VERMILION side?" (the haunt names its own destination; a walk [by sea](#by-sea) has its own line) |
| Lost something | "Something valuable went missing around here, {HINT}. Find it?" |
| Catch me one | "A wild {LOCAL} lives around here. Catch one and show me?" |
| Quiz | "Three questions on type matchups. Think you can answer them?" |
| One on one | "Your best POKéMON against {ACE}. Up for it?" |
| Bring me | "Got a {KIND} on you? Bring me one." |
| Swap battle | "One POKéMON each. Pick your best?" (the swap is revealed only after the pick) |
| Trade | "I'd trade {FILLER} for one of yours. Interested?" (a [trade-back](#trade-back) has its own line) |
| Wanted | "I'm looking for {WANTED}. Got one to trade?" (a [trade-back](#trade-back) takes its place, as at Trade) |
| Egg sitting | "Could you hold on to this egg for a while?" (a favour by design; its [follow-up](#the-follow-up) comes at a later meeting) |
| Courier | "Could you take this to {OTHER}? Last I heard, they were around {PLACE}." (a favour by design; the [delivery](#delivery) comes at a meeting with {OTHER}) |
| Handicap | "Your whole team against my {ACE}. Think that's enough?" (only while the trainer's TR is far above the player's, and one attempt per trainer, ever; [the gate](#the-gate)) |

A haunt may author its own proposal line for its quest type, under the same
writing rules; the [Celadon Game Corner](#worked-example-celadon-game-corner)
frames One on one as a bet. The quest type decides only the proposal. Every
quest pays the same way, from the trainer's
[reward pool](#rewards-and-claims).

Every quest runs `ASK` (an attention-getter), then the haunt's own quest
line (the proposal), then a yes or no:
`YES` starts it, `NO` ends it ([talk flow](#talk-flow)). A requirement the
player doesn't meet, or a failed attempt, uses `NOT_READY`, unless there is
a loss line (One on one's, if the haunt authors one, the Quiz's, and Swap
battle's). A trade the value check refuses plays "That's not a fair
trade." and the trainer's `NO` ([Trade](#the-value-check)), and a Wanted
haunt with no fair offer plays its no-offer line and `NOT_READY` in place
of the proposal ([Wanted](#no-fair-offer)). A Handicap whose gate isn't
met plays its own line and `QUIRK` instead of the proposal, and its loss
line is no failure: a Handicap pays on a loss too
([Handicap](#the-handicap-outcome)).
Completing it runs the haunt's done line if it has one, then `PRAISE`, then
the [reward](#rewards-and-claims), then `BYE`; a Handicap loss skips
`PRAISE`.

### Walk with me

The haunt authors a **start** (its standing tile), an **exit** (one warp
or map edge of its quest maps), and its **wrong-exit triggers** (every
other warp or map edge that leaves the quest maps).

- **Offered.** Only where a follower can start: no NPC follower already
  (the engine holds one), neither a standard Nuzlocke nor a One-Type run, as for
  the [Notable interactions walk](notable-interactions.md#walk-with-me), and a trainer with
  walking frames ([follower NPCs](#follower-npcs)). Otherwise the haunt
  behaves as if its quest were completed for that talk: the greeting,
  `QUIRK`, and `BYE`, with the claim bit clear, so the walk is never
  proposed when it can't be done ([design rule 5](#design-rules)). A
  face-only trainer placed at a Walk with me haunt offers no walk until
  their walking sheet is drawn; placement and the shares in this spec
  don't change.
- **Start.** `YES` starts the follower the
  [Notable interactions walk](notable-interactions.md#walk-with-me) starts: the trainer
  follows the player as the engine's NPC follower and battle partner
  (`PARTNER_NOTABLE`), and the player's following POKéMON is hidden. The
  follower flags differ ([follower NPCs](#follower-npcs)): a whiteout
  clears the follower, and Fly, Teleport, and an Escape Rope are blocked.
  The player needs at least one able POKéMON; otherwise `NOT_READY`.
- **Battles.** While the walk is in progress, the trainer fights beside
  the player as in
  [battles beside the partner](notable-interactions.md#battles-beside-the-partner): every wild
  encounter is a double battle against two wild POKéMON; the player brings
  their first three able POKéMON, and the trainer the members of their
  battle snapshot whose roster slot is 1, 2, or 3, in battle order
  ([partner team](#partner-team)). Trainers met on the way fight two on
  one, or a multi battle when two approach, and the partner sits out
  notable and league battles.
- **Talking to the follower** asks "Giving up on the walk?", as a wrong
  exit does, in place of the Notable interactions walk's farewell.
- **Complete.** Reaching the exit with the trainer following ends the walk:
  on the exit tile, before the player passes through, the haunt's done line,
  `PRAISE`, the reward, and `BYE`. The follower leaves, the player goes on,
  and the trainer is back at their haunt.
- **Wrong exit.** While the walk is in progress, a trigger at each
  wrong-exit warp or map edge stops the player and shows the haunt line
  "Giving up on the walk?" with [YES / NO].
  - **YES:** the trainer's `NO` line. The walk ends with no reward and the
    claim bit still clear, the trainer returns to their standing tile, and the
    player leaves.
  - **NO:** the player is stepped back one tile and the walk continues.
- **Unfinished.** A whiteout or a reload ends the walk silently, and giving
  up at a wrong exit ends it as above: no reward and the claim bit still
  clear; the trainer is back at their haunt and the walk can be started
  again. Fly, Teleport, and an Escape Rope stay blocked by the follower
  flags. Each Walk with me haunt authors its wrong-exit triggers (Diglett's
  Cave: the north entrance's warp to Route 2).

#### By sea

A Walk with me haunt at a ferry port walks the player onto a ship instead
of through a cave or a forest: the trainer sails with them, and the walk
ends at the ship's next port, in another region. It is the one quest that
takes the player abroad, and it is an invitation, not a plea
([design rule 1](#design-rules)). The
[Vermilion harbour](#worked-example-vermilion-harbour) is Kanto's. The
rules above hold, with these changes:

- **Quest maps.** The haunt's own map, the port's berth map, and the
  ships' maps.
- **Offered.** Only while a ship in service is at the port's berth and the
  player holds the S.S. Ticket ([boarding](ss-ferries.md#at-a-dock-port),
  [service](ss-ferries.md#service)). Otherwise the haunt behaves as
  if its quest were completed for that talk: the greeting, `QUIRK`, and
  `BYE`. The claim bit stays clear, so the walk is offered once a ship is
  in and the Ticket is in hand. So the quest is never proposed when it
  can't be done ([design rule 5](#design-rules)). The ship must be in
  service, not only at the berth (`NotableHaunt_CanBoardBySea`): while a
  Johto start's maiden voyage is pending, Olivine's berth shows the Aqua,
  but her sailor runs the story voyage, where the walk's exit never comes,
  so the harbour gives `QUIRK` until the voyage is over. At Lilycove the
  Aqua isn't at the berth then at all.
- **Proposal.** The haunt authors its own: "I'm catching the next boat
  out. Come along?" It names no port: the ship at the berth changes at
  8:00 and 20:00, so the destination is whichever ship the player boards.
- **Boarding.** The player boards at the berth's sailor as usual, and the
  trainer follows them aboard. While the walk is in progress, the sailor's
  menu leaves out the Seagallop row and, at Lilycove, the charters to the
  event islands and the Battle Frontier, which would leave the quest maps
  or stay in Hoenn.
- **Aboard.** Passenger battles are unchanged, and the sea has no wild
  battles. The trainer has a cabin: at sea, talking to them asks the bed's
  question, "Sleep until we reach {the next stop}?", as a
  [host](ss-ferries.md#sleeping) whose room has no bed does, so
  the player needn't earn a cabin for this leg.
- **Exit.** Stepping off at the ship's next port (by the exit sailor, or
  the S.S. Anne's gangway) completes the walk aboard, before the player goes
  ashore:
  the done line "Here we are! Thanks for the company. Go on, have a look
  around.", `PRAISE`, the reward, and `BYE`. The follower leaves, and the
  trainer is back at their haunt.
- **Wrong exits.** The haunt map's edges, and stepping off the ship at the
  port the walk started from, before it casts off ("Giving up on the
  walk?"). Staying aboard when the ship casts off again from the next port
  ends the walk silently, as an unfinished one.
- **Midnight at sea.** A leg takes 6 in-game hours, so a walk can cross
  midnight. Aboard, the day stays the boarding day ([placement](#placement)),
  and the saved placement holds the walking trainer until the walk ends
  ([saved state](#saved-state)), so the new day's draw for the haunt waits
  until then.
- **The follower aboard.** The ferries carry the follower unchanged: the
  boarding walk, a cabin's sleep, the arrival, going ashore, and a save at
  sea ([follower NPCs](#follower-npcs)). The walk adds only its own hooks
  ([haunt walks and Lost something](#haunt-walks-and-lost-something)).

### Lost something

The haunt authors two or three **lost spots** on its quest maps, in order.
Each spot is one tile, walkable or faced from a walkable tile, with a
**hint**: a short neutral phrase of a few words that follows "around here,"
("near the fence", "by the rocks"). Hints name only the place, so they read
true for every trainer.

**The active spot.** One spot per placement is active, picked from the
placed trainer: spot `i mod k` in authored order (counting from 0), where
`i` is the trainer's position in the trainer catalog order (the order that
breaks [fill](#fill) ties) and `k` is the haunt's spot count. It is a pure
function of the placement, with no seed and no saved data, and it holds for
the whole placement; world progress is not used because it rises while the
same trainer stays, and the spot would move mid-search. A trainer placed at
the same haunt again uses the same spot. `{HINT}` in the proposal resolves
to the active spot's hint.

- **Proposal.** "Something valuable went missing around here, {HINT}. Find
  it?" (the quest line after `ASK`).
- **YES:** the trainer's `YES`, then `BYE`. The active spot becomes
  searchable: an invisible scripted background event, found by facing its
  tile and pressing A, like a hidden item. It stays searchable while the
  claim bit is clear and nothing has been found during this placement,
  through leaving the map, whiteouts, and reloads, so the player can leave
  and come back. Unlike a hidden item, whose flag is set once for good, it
  is **re-armable per placement**: the next placement arms a spot again
  after its own `YES`. A talk while the search is open and nothing is found
  proposes again as usual; `YES` changes nothing, and `NO` doesn't close
  the search.
- **Finding it** plays the haunt system line "{PLAYER} found the lost
  keepsake!" and sets the haunt's **found** state. The keepsake is flavour,
  not a Bag item: it takes no room and cannot be used or lost.
- **Completing.** The next talk with the placed trainer is the greeting,
  then, in place of the proposal, the haunt's done line, `PRAISE`, the
  [reward](#rewards-and-claims) (an item through `GIFT`), and `BYE`: +10
  friendship as a completed quest. Giving the reward sets the claim bit and
  returns the search state to none; a reward that waits (a full Bag, a
  cancelled lesson) leaves the found state set, so the next talk completes
  it again.
- **NO:** the trainer's `NO`, then `BYE`; nothing is armed, and the next
  talk proposes again.
- **Expiry.** When the haunt's placement changes, its search and found
  state clear with its claim bit ([fill](#fill)), so an unfinished search
  expires at the next reshuffle.

**Item finder.** The build has one: `ITEM_DOWSING_MACHINE` (alias
`ITEM_ITEMFINDER`), a key item given in Ecruteak City (HNS), on Route 110
(Emerald), and in the Route 11 gate (FRLG). Its scan,
`ItemfinderCheckForHiddenItems` in
[item_use.c](../../game/src/item_use.c), only counts `BG_EVENT_HIDDEN_ITEM`
events whose flag is clear, so today it ignores a scripted background
event. Haunts extend that scan to also count the active lost spot while its
search is open and nothing is found, so the Dowsing Machine beeps near it
as it does near a hidden item.

### Catch me one

The haunt authors one species from its own wild table, the `{LOCAL}` of its
quest line. The player catches one and shows it; nothing is handed over or
traded, and the player keeps the POKéMON. The haunt keeps a saved **asked
bit** for this placement.

- **Proposal.** "A wild {LOCAL} lives around here. Catch one and show me?"
  (the quest line after `ASK`).
- **YES:** the trainer's `YES`, then `BYE`, and the asked bit is set.
- **NO:** the trainer's `NO`, then `BYE`; the next talk proposes again.
- **Showing.** Once the asked bit is set, a talk is the greeting and then,
  in place of the proposal, the storage selection screen over the party and
  the boxes ([storage-screen modes](#storage-screen-modes)), with every
  POKéMON that isn't that species dimmed. Any form of the species counts
  (they share its National Dex number); a regional form is its own species
  and doesn't, as it follows its own line at [the value check](#the-value-check).
  An Egg never counts. Picking a match shows it: the haunt's done line "That's
  a fine one. Thanks for showing me.", `PRAISE`, the
  [reward](#rewards-and-claims) (an item through `GIFT`), and `BYE`, +10
  friendship as a completed quest. The POKéMON stays where it was.
  Cancelling, or picking a dimmed one, ends the talk with `BYE` and changes
  nothing.
- **None to show.** With the asked bit set and no match in the party or the
  boxes, the talk is the greeting, `NOT_READY`, and `BYE`, and the storage
  screen doesn't open.
- **Expiry.** The quest stays open for the whole placement. The asked bit
  clears when the reward is given, as the claim bit is set, and when the
  haunt's placement changes, with the claim bit ([fill](#fill)).

### Quiz

Three multiple-choice type-matchup questions about the trainer's aces at
their current stage, generated from the engine's type chart
(`gTypeEffectivenessTable` in
[types_info.h](../../game/src/data/types_info.h)) without randomness.

- **Proposal.** "Three questions on type matchups. Think you can answer
  them?" (the quest line after `ASK`).
- **YES:** the trainer's `YES`, then the questions, one at a time.
- **All three right:** the done line "All correct. You really know your
  stuff.", `PRAISE`, the [reward](#rewards-and-claims) (an item through
  `GIFT`), and `BYE`: +10 friendship as a completed quest.
- **A wrong answer** ends the attempt at once: the loss line "Not quite.
  Brush up and try again.", then `BYE`. There is no penalty; the claim bit
  stays clear, so the quiz stays open this placement, and the next attempt
  asks the same questions while the aces' stages are unchanged.
- **NO:** the trainer's `NO`, then `BYE`.

**Templates.** Three haunt-line question templates, neutral like every
haunt line; `{ACE}` names the question's ace:

| # | Template | Correct answer: an attacking type whose multiplier against the ace is |
| ---: | --- | --- |
| 1 | "What type hits {ACE} super effectively?" (weakness) | 2 or more |
| 2 | "What does {ACE}'s type resist?" (resistance) | above 0 and below 1 |
| 3 | "Which move type can't touch {ACE}?" (immunity) | 0 |

**Generating the questions:**

1. **Aces.** List the aces on the trainer's current team at their current
   species, in battle order, each with the ability the battle gives it
   (the roster's authored ability when the species can have it, else its
   first); with no ace on the team, use the signature POKéMON. Repeat the list until it has three entries:
   question `i` asks about entry `i`.
2. **Multiplier.** An attacking type's multiplier against a species is the
   product of the chart's entries for each of the species' types, so a
   dual type counts both (Water against Rock/Ground is 2 × 2 = 4, Electric
   against it 1 × 0 = 0). Types are the eighteen battle types in the
   chart's order (Normal, Fighting, Flying, Poison, Ground, Rock, Bug,
   Ghost, Steel, Fire, Water, Grass, Electric, Psychic, Ice, Dragon, Dark,
   Fairy); `TYPE_NONE`, `TYPE_MYSTERY`, and `TYPE_STELLAR` never appear.
   Questions must be true in battle, so the ace's ability counts where it
   makes the ace immune to a type: Levitate and Earth Eater (Ground),
   Flash Fire and Well-Baked Body (Fire), Volt Absorb, Motor Drive and
   Lightning Rod (Electric), Water Absorb, Dry Skin and Storm Drain
   (Water), and Sap Sipper (Grass) make that type's multiplier 0, and
   Wonder Guard makes 0 every type below 2. Such a type is then never a
   weakness or resistance answer, and is an immunity answer: a Levitate
   HAUNTER's weakness is Ghost, not Ground, and Ground is one of its
   immunities. Abilities that only weaken a type (Thick Fat), held items,
   and moves with special matchups play no part.
   The species' types are its in-game ones: with the Fairy type turned off
   in the challenge settings, the pre-Fairy typings apply (GARDEVOIR is
   pure Psychic) and Fairy is never an answer or an option.
3. **Template.** Question `i` prefers template `i`. It takes the first
   template, trying the preferred one and then the others in the order 1,
   2, 3, that has a correct answer for its ace and hasn't been asked about
   that species in this quiz yet. So an ace with no immunity (or no
   resistance) is asked another template instead. If every template with a
   correct answer was already asked about that species (one ace for all
   three questions), the question takes the first template in the same
   order that still has an unused correct answer, and uses that. If nothing
   is left, which only a lone pure Normal-type ace reaches (one weakness,
   one immunity, no resistance), the question repeats question 1.
4. **Correct answer.** The first qualifying type in chart order (or the
   first not used yet, in the case above).
5. **Wrong options.** Three types that are clearly wrong under the chart:
   - weakness: types with a multiplier below 1 (resisted or immune) in
     chart order, then neutral ones (exactly 1) if fewer than three;
   - resistance and immunity: types with a multiplier of 2 or more in
     chart order, then neutral ones if fewer than three. Immune types are
     never offered on a resistance question, nor resisted ones on an
     immunity question, so no option is arguable.
6. **Options.** The correct answer and the three wrong options, four in
   all, shown in chart order, so the correct one's place varies.

Every ace has a weakness, a resistance, or an immunity (Levitate leaves
EELEKTROSS no weakness, but it resists three types), so every question has
an answer.

### One on one

The player chooses one able party POKéMON on the existing choose-party
screen limited to one (the choose-half-party screen of
[party_menu.c](../../game/src/party_menu.c) in a Wayfarer facility mode
of its own, `FACILITY_HAUNT_ONE_ON_ONE`, which takes exactly one POKéMON
with HP at any level; [quests and rewards](#quests-and-rewards)), and it
fights the trainer's **lead ace**: their signature POKéMON (roster slot 1)
exactly as their battle snapshot resolves it at their haunt TR
([the gate](#the-gate)), alone, so
`{ACE}` names the stage it fights at. It is a singles battle with no prize
money and no blackout: the chosen POKéMON keeps its damage, experience, and
level-ups, and the party is restored around it, as
`RestorePartyAfterFollowerNPCBattle` restores a partner battle's
([follower NPCs](#follower-npcs)).
Cancelling the choice starts nothing.

- **Win:** the haunt's done line, if it authors one, then `PRAISE`, the
  reward, and `BYE`. The win counts as the completed quest (+10), never as
  a battle won ([talk flow](#talk-flow)).
- **Loss:** the haunt's loss line, or `NOT_READY` if it authors none, then
  `BYE`. There is no penalty; the claim bit stays clear, so the quest stays
  open this placement and the next talk proposes it again.
- **After it,** won or lost, a chosen POKéMON that fainted comes back with
  1 HP, as the spar's do: recoil or a Life Orb can faint it on a win.
- **Nuzlocke.** One on one is a spar, so a Nuzlocke run, either mode, isn't
  offered it ([challenge modes](#challenge-modes)).

### Bring me

The haunt authors one **item kind** that fits the place, the `{KIND}` of
its quest line: a berry for a garden or a forest, a healing item for a
POKéMON Center area or a training ground, a fossil or a stone for a cave or
the museum, a pearl or shell for the seaside. The player hands over one
item of that kind from the Bag. It is one talk, with no saved state.

**Kinds.** A kind is one row of a closed kind table, resolved from the
item data (`gItemsInfo` in [items.h](../../game/src/data/items.h), whose
`struct ItemInfo` is in [item.h](../../game/include/item.h)). Each row
names one Bag **pocket** and a **match**: the whole pocket, a set of
`sortType` values (`enum ItemSortType` in
[item.h](../../game/include/item.h)), or an authored list of `ITEM_*`
constants when no field isolates the kind. An item belongs to a kind when
it sits in the row's pocket, passes the match, and is not important
(`importance` 0), so key items never count. Every row keeps to one
pocket, since the Bag screen below can't switch pockets. With
`I_COMBINE_BAG_POCKETS` `TRUE`
([config/item.h](../../game/include/config/item.h)), the treasures fold
into the Items pocket (`POCKET_TREASURES` is `POCKET_ITEMS` in
[constants/item.h](../../game/include/constants/item.h)).

| Kind | `{KIND}` | Pocket | Match | Items today |
| --- | --- | --- | --- | --- |
| berry | "BERRY" | `POCKET_BERRIES` | the whole pocket | the berries, `FIRST_BERRY_INDEX` to `LAST_BERRY_INDEX` |
| healing | "healing item" | `POCKET_MEDICINE` | `ITEM_TYPE_HEALTH_RECOVERY` | 21, from POTION and FRESH WATER to REVIVE and SACRED ASH |
| fossil | "fossil" | `POCKET_ITEMS` | `ITEM_TYPE_FOSSIL` | 12, HELIX FOSSIL, DOME FOSSIL, and ARMOR FOSSIL to FOSSILIZED DINO |
| stone | "stone" | `POCKET_ITEMS` | `ITEM_TYPE_EVOLUTION_STONE`, `ITEM_TYPE_SHARD` | the ten evolution stones and the four shards |
| pearl | "pearl or shell" | `POCKET_ITEMS` | list: `ITEM_PEARL`, `ITEM_BIG_PEARL`, `ITEM_PEARL_STRING`, `ITEM_SHOAL_SHELL` | those four |
| drink | "drink" | `POCKET_MEDICINE` | list: `ITEM_FRESH_WATER`, `ITEM_SODA_POP`, `ITEM_LEMONADE`, `ITEM_MOOMOO_MILK`, `ITEM_BERRY_JUICE` | those five |

The pearl kind is a list because its items share `ITEM_TYPE_SELLABLE`
with nuggets, mushrooms, and stardust, and the drink kind is a list
because drinks share `ITEM_TYPE_HEALTH_RECOVERY` with the potions. HELIX
FOSSIL and DOME FOSSIL are ordinary items in Wayfarer, for the Mt. Moon
adventure (`I_KEY_FOSSILS >= GEN_4 || IS_WAYFARER` in
[items.h](../../game/src/data/items.h)), and so are the fossils from ARMOR
FOSSIL on; OLD AMBER, ROOT FOSSIL, and CLAW FOSSIL are still key items, so
the kind leaves them out. Each
`{KIND}` text starts with a consonant, so "a {KIND}" reads right. A new
kind is a new row, under the same rules.

- **Proposal.** "Got a {KIND} on you? Bring me one." (the quest line after
  `ASK`).
- **YES:** the trainer's `YES`. With no item of the kind in the Bag, then
  `NOT_READY` and `BYE`, and the Bag doesn't open. Otherwise the Bag opens
  on the kind's pocket with pocket switching off, in a new "choose an item
  of kind K" mode ([Bag kind screen](#bag-kind-screen)).
  - **A matching item:** one is removed from the Bag, then the haunt's
    done line (default "That's the one. Just what this place calls
    for."), `PRAISE`, the [reward](#rewards-and-claims) (the next
    reward-pool entry through `GIFT`), and `BYE`: +10 friendship as a
    completed quest. The removal goes with the reward: a reward that
    waits (a full Bag, a cancelled lesson) leaves the item in the Bag, and
    the next talk proposes again.
  - **A wrong pick** (an item of the pocket outside the kind) is refused
    on the Bag screen with a system line, "That's not a {KIND}.", and the
    screen stays open. **Cancelling** closes it, then `BYE`. Nothing is
    lost, and the quest stays open this placement.
- **NO:** the trainer's `NO`, then `BYE`; the next talk proposes again.

**Cost.** The only real cost is the item: one cheap, thematic item of the
player's choosing, so they can give the cheapest they hold (an ORAN BERRY,
a POTION, a shard). The fossil kind is the dearest, since a fossil given
away is a revival forgone, so it suits a haunt where fossils are no
rarity.

### Swap battle

A sibling of [One on one](#one-on-one): the player and the trainer trade
places for a singles battle. The player fights with the trainer's
**signature ace**, their signature POKéMON (roster slot 1) exactly as
their battle snapshot resolves it at their haunt TR
([the gate](#the-gate)), so `{ACE}` names the
stage it fights at; the trainer fights with a copy of the POKéMON the
**player picks**.

**The twist stays hidden until the pick.** The proposal reads exactly like
a [One on one](#one-on-one), so the player chooses their best, expecting
to fight with it; only then does the trainer reveal the swap, and the
player faces their own pick.

- **Proposal.** "One POKéMON each. Pick your best?" (the quest line after
  `ASK`; it never mentions a swap).
- **YES:** the trainer's `YES`, then the pick: the player chooses one able,
  non-Egg POKéMON from the party on the same choose-one screen One on one
  uses. Cancelling the pick ends the talk with nothing lost, as `NO` does.
  With no able POKéMON, `NOT_READY` and `BYE` instead.
- **Reveal.** After the pick, the haunt's reveal line: "Here's the twist:
  you take {ACE}, and I'll take yours!" (default; a haunt may author its
  own, though none does yet and the catalog has no field for it). The battle follows at once, with no further choice, since nothing
  can be lost. Then the swap, the battle, and the restore run in one script
  with no save point ([save and reset](#save-and-reset-during-a-swap)).
  1. **Park.** The whole party is saved as it is (`SavePlayerParty`), as
     tag battles do (`PrepareForFollowerNPCBattle` in
     [follower_npc.c](../../game/src/follower_npc.c)) and as the Battle
     Factory does for its rentals ([engine](#swap-battle-engine)).
  2. **Build.** The party becomes the ace alone: slot 0, a party of one,
     built from the battle snapshot as a One on one lead ace is, with the
     trainer's name as OT and the trainer's fixed trainer ID, never the
     player's. The trainer's party is a copy of the picked POKéMON, fully
     healed
     (HP, PP, and status), with its species, form, level, moves, ability,
     nature, IVs, EVs, held item, and nickname as they are. The trainer
     controls it with their own AI flags
     ([Trainer AI](trainer-ai.md)).
  3. **Battle.** A singles trainer battle against the placed trainer, with
     no prize money and no blackout, like One on one, and without the
     Frontier battle type, which would make the ace always obey.
  4. **Restore.** Won or lost, the parked party is reloaded
     (`LoadPlayerParty`), untouched, and the overworld follower is
     refreshed. The ace and the copy leave with the battle.
- **Win:** the haunt's done line (default "You made it listen. Not bad at
  all."), `PRAISE`, the [reward](#rewards-and-claims) (an item through
  `GIFT`), and `BYE`. The win counts as the completed quest (+10), never as
  a first win ([talk flow](#talk-flow)).
- **Loss:** the haunt's loss line (default "It had a mind of its own. Try
  again?"), then `BYE`. There is no penalty; the claim bit stays clear, so
  the quest stays open this placement and the next talk proposes it again.
- **NO:** the trainer's `NO`, then `BYE`.

**Obedience.** The ace may ignore orders, and that is intended: it is the
point of the quest. Nothing new is needed; the existing Wayfarer rule does
it ([Swap battle engine](#swap-battle-engine)). For a POKéMON whose OT is
someone else, the rule compares its current level with the player's soft
level cap from their TR, so an ace above the cap may loaf, use another
move, or nap, more often the further it stands above the cap. An ace at or
below the cap always obeys, so the quest is easiest early in a trainer's
growth, or once the player's TR catches up.

**Borrowed POKéMON.** Neither side gains experience (the battle runs with
`FLAG_DISABLE_EXP_GAIN` set), so the ace never levels up, learns a move, or
evolves. Catching is impossible, as in every trainer battle. Held items are
consumed only on the copies: the pick's copy may eat its berry, and the
real POKéMON still holds it afterwards. Items the player uses from the Bag
during the battle are spent, as in any battle.

**Restored untouched.** The real party comes back exactly as it was parked:
no damage, no status, no fainting, no friendship loss, and no held item
used. The Pokédex changes only harmlessly: the battle marks the enemy's
sent-out POKéMON as seen, which here is the player's own species, already
registered, and the player's side is never marked
([Swap battle engine](#swap-battle-engine)).

#### Save and reset during a swap

No save may happen while the party is swapped. The swap, the battle, and
the restore run in one script, as the planned
[Masters tag match](../roadmap/specs/sevii-masters.md#reset) does, so a reset at any moment
reloads the last save, where the party is whole: the quest is simply
unfought and stays open. The parked party lives in the save block's party
(`gSaveBlock1Ptr->playerParty`), which every save overwrites with the live
party (`CopyPartyAndObjectsToSave` in
[load_save.c](../../game/src/load_save.c)). So a save routine that ever
runs in that window (such as a future autosave) must write the parked
party, never the swapped one, as the Frontier's own save does
(`SaveGameFrontier` in [frontier_util.c](../../game/src/frontier_util.c)
reloads the real party, saves, then puts the rentals back). The quest in
progress records the swap while it lasts ([saved state](#saved-state));
[load validation](#load-validation) recovers a save that holds it.

### Trade

The trainer offers one of their filler POKéMON for one of the player's, and
the player's POKéMON then joins the trainer's team in that filler's place.
It is the v0 slice of
[trainer roster influence](../roadmap/specs/trainer-roster-influence.md#trades): one generic
offer per trainer, decided by a fixed value check, with no authored offers. The
[Cinnabar shore](#worked-example-cinnabar-shore) works it through.

#### The offer

The **offered filler** is the trainer's filler slot that comes earliest in
their [battle order](notable-trainers.md#rosters) when all six roster slots
are counted: the highest-numbered slot that isn't an ace. It is never an ace.
Like the [buddy](#trainer-values), it resolves whether or not the slot has
joined the team yet: its species is the slot's authored species after the
[downward rule](player-trainer-rating.md#evolution-stages) at the slot's
member level at the current world progress. Every roster has at least three
filler slots, so every trainer has an offer. Brock's is slot 5, so at world
progress 0 he offers OMANYTE (slot 5 is Omastar, stepped down).

`{FILLER}` names the offered filler at that stage. While the trainer holds a
[traded slot](#the-trainers-team-after-a-trade), the quest is a
[trade-back](#trade-back) instead.

- **Proposal.** "I'd trade {FILLER} for one of yours. Interested?" (the
  quest line after `ASK`).
- **NO:** the trainer's `NO`, then `BYE`; the next talk proposes again.
- **YES:** the trainer's `YES`, then the pick.

#### The pick

The storage selection screen opens over the **party only**, since a trade
is a commitment ([storage-screen modes](#storage-screen-modes)). Boxed
POKéMON never count. A party POKéMON is eligible when it is:

1. **of the trainer's type:** one of its current species' types is a type
   of one of the trainer's aces, read from the ace slots' authored species
   as the [score](#score) reads them (Brock: Steel, Ground, Rock, Flying).
   A form that its held item sets is read as it will be once the item is
   taken ([accepted](#accepted)): a Rock Arceus holding the Stone Plate is
   Normal to Brock, and the value check reads the same species;
2. **not an Egg;** and
3. **not the player's last able POKéMON:** not the only party member that
   is neither fainted nor an Egg.

Every other POKéMON is dimmed and can't be picked. Cancelling ends the talk
with `BYE` and changes nothing. With no eligible POKéMON in the party, the
talk is `NOT_READY` and `BYE`, and the screen doesn't open.

#### The value check

A picked POKéMON is accepted when, exactly:

```text
lineValue(picked species) >= lineValue(offered filler's species)
```

A species' **line value** is the highest base stat total
(`GetTotalBaseStat`) among the final forms it can reach through its
evolutions (`GetSpeciesEvolutions`), every branch included. A final form is
a species with no evolution, so a species with none uses its own total.
Mega Evolutions, Gigantamax forms, and other battle-only forms never count;
they aren't evolution targets, and the generator skips any that is. A
regional form follows its own line: Alolan Geodude counts Alolan Golem.
Values are read from the built species data, so they follow the build's
stat configuration ([trade engine](#trade-engine)).

There is no tolerance, no band, and no exception list. Buffing the trainer
with a stronger POKéMON is always allowed, legendaries included. For Brock's
OMANYTE (line value 495, Omastar's), a Geodude (Golem's 495) is accepted,
and a Pidgey (Pidgeot's 479; Mega Pidgeot doesn't count) is refused.
Outliers such as Shuckle, whose own 505 sits far above its use, pass as
their totals say; overrides wait for playtest ([Later](../roadmap/specs/notable-haunts.md#later)).

**Refused:** the haunt line "That's not a fair trade.", then the trainer's
`NO` and `BYE`. Nothing is lost, and the quest stays open this placement.

#### Accepted

1. **Held item.** The picked POKéMON's held item goes to the Bag. With no
   room for it, the system line "There's no room in the BAG for its held
   item." ends the talk with `BYE`: nothing is traded, and the quest stays
   open. Mail goes to the PC mailbox instead, message and all, as the party
   menu's "send to PC" does; with the mailbox full, the system line
   "There's no room in the PC's MAILBOX for its MAIL." ends the talk the
   same way. A form its item set reverts once the item is taken
   (`FORM_CHANGE_ITEM_HOLD`, as the party menu does): an Origin Giratina
   leaves as the Altered Forme.
2. **The scene.** The in-game trade scene plays (`DoInGameTradeScene`), and
   the player receives the offered filler in the picked POKéMON's party
   slot.
3. **The received filler.** It is built at **the level of the POKéMON the
   player gave**, as in-game trades already do, at the offered stage
   stepped down by the downward rule if that level is below the stage's
   evolution level; it is never built above the offered stage. It carries:
   - OT: the trainer, with the fixed trainer ID per trainer that
     [Swap battle](#swap-battle-engine) uses and the trainer's name, cut to
     the OT name's seven characters (Giovanni's is "GIOVANN");
   - personality: a fixed function of the trainer's `characterId` and the
     slot, never shiny, so the same trainer and slot always give the same
     individual ([trade-back](#trade-back) relies on it);
   - from the roster slot: its resolved ability and its nature; no EVs and
     no held item;
   - IVs: fixed per trainer and slot, from the same seed as its
     personality, each from 10 to 31 as vanilla in-game trades give, and
     never all 31. The roster's own IVs are its battle IVs, often zero, and a
     trade shouldn't feel like a loss. The
     [Max party IVs](#challenge-modes) challenge sets them as it does for
     gifts (all 31, or 30 to 31 in its Hidden Power setting);
   - its level-up moveset at its level, as `CreateInGameTradePokemon` gives,
     a POKé BALL, no nickname, and the in-game trade met location.

   The scene's own trade evolution then runs as in any in-game trade, so a
   received Kadabra becomes Alakazam.
4. **Completion.** The haunt's done line (default "A fair trade. Look after
   that one."), `PRAISE`, the [reward](#rewards-and-claims) (the next
   reward-pool entry through `GIFT`), and `BYE`: +10 friendship as a
   completed quest. The trade has happened by then, so a reward that waits
   (a full Bag, a cancelled lesson) sets the haunt's **owed bit**: the next
   talk is the greeting, then, in place of the proposal, the done line,
   `PRAISE`, the reward, and `BYE`, as a found keepsake does at
   [Lost something](#lost-something). The owed bit clears when the reward is
   given and, with the claim bit, when the haunt's placement changes
   ([fill](#fill)); the trade stands either way.

The pick, the scene, and the record run in one script with no save point,
so a reset reloads a save that holds neither the trade nor the record. The
next save writes the party and the record together.

#### The trainer's team after a trade

The player's POKéMON **takes the offered filler's roster slot**, its
**traded slot**. A trainer holds at most one traded slot at a time.

- **Identity.** It keeps its species and form as traded, its nickname,
  shininess, gender (its personality), nature, IVs, and ability.
- **Level and moves.** In the trainer's battles it is a member like any
  other: it joins when the team reaches the slot, takes the trainer's team
  level and the slot's level offset, takes its moves from the trainer's
  [move pool](notable-trainers.md#move-pools), visited as a filler in list
  order, and keeps the slot's held item and EVs.
- **Evolution.** Unlike every other member, it **evolves forward** and
  never steps down. Its stage starts from the species it was traded as and
  follows each next evolution whose
  [evolution level](player-trainer-rating.md#evolution-stages) (the game's
  level, or the shared table's entry) is at most its member level. At a
  branch it takes the first evolution in the game's evolution data whose
  gender condition its gender meets, ignoring every other condition. An
  evolution with no level, such as one out of a baby form, never happens.
  It **never steps down below the stage it was traded at**, at any member
  level: a Golem traded to Brock is a Golem even at Lv 20.
- **Place.** It is always a filler, never an ace, and the slot's battle
  order position applies.
- **Buddy and ace.** The signature POKéMON, slot 1, is always an ace, so
  `{ACE}` and the Quiz never read a traded slot. When the traded slot is the
  trainer's buddy slot, the traded POKéMON is the buddy: `{BUDDY}` names its
  current species on the trainer's team, and it stands beside the trainer
  as itself, shiny if it is, and with the female look where its species
  has one.
  It stays the buddy after a trade-back, as the slot's own filler again.
- **League events.** Accepting a [league event](leagues.md#event-lineup)
  freezes the trainer's team, the traded POKéMON included, as it is at
  that moment: a trade or trade-back after acceptance changes nothing in
  that event. The saved team holds no nickname, so in the event's battles
  the traded POKéMON goes by its species name.

[Notable trainers](notable-trainers.md#battle-snapshot) reads the traded slot
when it resolves the team; this section owns the rules.

#### Trade-back

A later Trade or Wanted quest with the same trainer, at any Trade or
[Wanted](#wanted) haunt and in another placement, offers the player's
POKéMON back for the exact filler they received.

- **Proposal.** "I'd trade {TRADED} back for the one you got from me.
  Interested?" `{TRADED}` is the traded POKéMON's nickname.
- **YES:** the trainer's `YES`, then the party-only selection screen, where
  only the received filler counts: the party POKéMON with the personality
  that trainer and slot give and the trainer as OT (ID and name), whatever it
  has become, and not the player's last able POKéMON. Everything else is dimmed.
  With no match in the party, `NOT_READY` and `BYE`. Cancelling changes nothing.
- **No value check:** a trade-back is a reversal, so nothing is weighed.
- **Accepted.** The held item rule and the scene run as above. The player
  receives their POKéMON at the level of the filler handed back, which is
  never below its trade level, at the stage it reaches from its traded
  species by the forward rule above. It keeps everything the record holds:
  species and form as traded (or later), personality, OT ID, OT name and
  gender, nickname, nature, IVs, ability, shininess, and ball. It returns
  with its level-up moveset at that level and no held item; its old moves,
  EVs, friendship, and ribbons are not kept. Then the done line, `PRAISE`,
  the reward, and `BYE`, +10 as a completed quest, with the owed bit as
  above. The traded slot clears, and the slot is its own filler again.

Nothing is duplicated: the received filler goes back, and the player's
POKéMON leaves the trainer's team. A player who no longer has the filler,
released or traded away, gets `NOT_READY` from every Trade or
[Wanted](#wanted) haunt that trainer stands at, while the trainer keeps
the POKéMON.

#### Limits

- One traded slot per trainer.
- No fused POKéMON (Kyurem-Black or White, Necrozma's Dusk Mane or Dawn
  Wings, a Calyrex rider): its partner waits in storage to be unfused. It
  isn't dimmed on the selection screen; picking one plays the system line
  "A fused POKéMON can't be traded. Its partner is waiting in the PC." and
  `BYE`, and nothing changes. No trainer's filler is a fused form.
- One trade, or one trade-back, per placement: the claim bit.
- At most sixteen traded slots across all trainers, the size of the saved
  record pool ([saved state](#saved-state)). With every record in use, a
  trade with a trainer who holds none plays the proposal as usual, and its
  `YES` is followed by `NOT_READY` and `BYE` before the screen opens. A
  trade-back frees a record.

### Wanted

The trainer asks for one wild species that lives at the haunt and offers
one of their fillers for it. It is a [Trade](#trade) with a fixed ask: the
held item rule, the trade scene, the received filler, the traded slot, the
trade-back, and the limits are Trade's, and this section gives only what
differs. Its worked haunt is the
[National Park](#worked-example-national-park).

#### The wanted species

The **wanted species** is derived, never authored: the strongest wild
species that lives at the haunt and shares a type with the trainer's aces.

1. **Lives at the haunt.** A species lives at the haunt when it can fill
   a slot of a wild table on one of the haunt's maps. The tables are the
   region's [wild encounters v2](../prds/wild-encounters-v2.md) tables
   (`game/src/data/wild_encounters_v2/`, listed in each region's
   encounter-table spec, such as the
   [Kanto tables](kanto-encounter-tables.md)), day and night,
   and every method counts: land, surfing, fishing, and trees and rocks.
   A slot names its stage cap, so the cap and every stage it steps down
   to live there (the
   [downward rule](player-trainer-rating.md#evolution-stages),
   which never enters a baby form): a Zubat–Golbat slot counts ZUBAT and
   GOLBAT. No slot is gated by an item, a rod, or a flag here, so every
   slot counts as catchable: fishing with any rod, and surfing and trees
   and rocks too, since the quest stays open the whole placement. A map
   with no v2 entry has no tables. Only the map's own tables count, never a
   map's other wild headers: the National Park's Bug-Catching Contest
   tables, one per weekday, are the contest's, not the park's, so a haunt at
   the park reads its normal map's tables alone.
2. **Shares a type.** One of its types is a type of one of the trainer's
   aces, read from the ace slots' authored species, as
   [Trade's pick](#the-pick) reads them.
3. **Strongest.** The highest [line value](#the-value-check), as the value
   check reads it. Ties go to the lowest species number. Every stage of a
   line shares its value unless the line branches, so a tie inside a line
   names its earliest local stage.
4. **Fallback.** With no local species sharing a type, the strongest local
   species of any type, by the same order.

The wanted species reads only the haunt's tables, the line values, and the
aces' authored species. A traded slot is never an ace, so no trade changes
it, and day and night tables are pooled, so the time of day doesn't either.
It is stable for the whole placement, and the same for that trainer at that
haunt in every placement. `{WANTED}` names it.

A Wanted haunt needs local species: one whose maps have no table with a
species, such as an indoor haunt, fails the build
([trade engine](#trade-engine)).

#### Wanted's offer

The **offered filler** is the trainer's best filler worth no more than the
wanted species: of their filler slots (never an ace), the one with the
highest line value that is at most the wanted species' line value. A
filler's line value is read at its current stage, as Trade's
[offer](#the-offer) reads it. Ties go to the slot earliest in battle order,
the highest-numbered, as Trade's offer does. `{FILLER}` names it.

A filler of the wanted species' **family** is never offered, so the trade
always swaps one line for another. Two species are one family when they
share a **family root**, the earliest stage their pre-evolutions reach,
baby forms included: ZUBAT, GOLBAT, and CROBAT are one family, and so are
branches such as VILEPLUME and BELLOSSOM. A regional line is one family
with its region-less line, though it is a line of its own at the pick: an
Alolan Sandshrew ask never gets a Sandslash-line filler. Such a filler is skipped, and
the offer is the best of the rest. Brock at Diglett's Cave would want
ZUBAT, and his best filler worth no more is his Crobat slot, at ZUBAT
itself; it is skipped, so he offers OMANYTE (slot 5, Omastar 495, the
highest-numbered of three fillers at 495).

The player's POKéMON is worth at least the filler by construction, so there
is no value check.

#### No fair offer

When every filler's line value is above the wanted species', the trainer
has nothing fair to offer. In place of the proposal, the talk plays the
shared haunt line "I'm looking for {WANTED}, but I've nothing fair to
trade for one.", then the trainer's `NOT_READY` and `BYE`, with no
[YES / NO]. The claim bit stays clear, and since the case depends only on
the haunt and the trainer, it lasts the placement.

Offering the lowest filler anyway was rejected: the player would get more
than they give, and the trainer's team would lose value in that slot, so
the trade would be unfair the other way.

#### Giving one

The talk checks, in order:

1. **Trade-back.** While the trainer holds a
   [traded slot](#the-trainers-team-after-a-trade), from a Trade or a
   Wanted haunt, the quest is the [trade-back](#trade-back), exactly as at
   a Trade haunt; the wanted species plays no part.
2. **No fair offer**, as above.
3. **Proposal.** "I'm looking for {WANTED}. Got one to trade?"
   (the quest line after `ASK`). It is neutral, so any trainer can say it.

- **NO:** the trainer's `NO`, then `BYE`; the next talk proposes again.
- **YES:** the trainer's `YES`. With every traded-slot record in use,
  `NOT_READY` and `BYE` follow, as at Trade ([limits](#limits)). With no
  eligible POKéMON in the party, `NOT_READY` and `BYE`, the screen doesn't
  open, and the quest stays open this placement. Otherwise the shared haunt
  line "My {FILLER} for your {WANTED}, then." names the offer, and the
  party-only selection screen opens, as at [Trade's pick](#the-pick). A
  party POKéMON is eligible when it is of the wanted species (any form, as
  at [Catch me one](#catch-me-one), except that a regional form is its own
  line: a wanted Galarian Corsola is never paid with a Corsola, nor a
  wanted Corsola with a Galarian one), not an Egg, and not the player's
  last able POKéMON. Every other POKéMON is dimmed and can't be picked.
  Cancelling ends the talk with `BYE` and changes nothing.
- **Accepted:** exactly as at Trade ([accepted](#accepted)): the held item,
  the scene, the received filler at the given POKéMON's level and stepped
  down, the done line (a Wanted haunt may author its own), `PRAISE`, the
  reward, and `BYE`, +10 as a completed quest, with the owed bit. The given
  POKéMON takes the offered filler's slot under
  [the trainer's team after a trade](#the-trainers-team-after-a-trade).

Trade's [limits](#limits) cover both quest types together: one traded slot
per trainer, one trade or trade-back per placement (the claim bit), and
sixteen records across all trainers.

#### Wanted examples

Illustrative, from the v2 tables and catalog rosters, with each trainer at
a badge count where they can be drawn there
([days](#days-badges-and-placement)); line values come from the species data
(the best final form's base stat total). None of these haunts is a Wanted
haunt in the [Kanto list](#kanto-haunts).

| Haunt | Local species (line value) | Trainer (ace types) | Wanted | Offer |
| --- | --- | --- | --- | --- |
| Diglett's Cave | Tunnel only; the entrances have no tables: ZUBAT and GOLBAT (535, Crobat; night only), DUNSPARCE (520, Dudunsparce), ONIX (510, Steelix), GEODUDE and GRAVELER (495), SANDSHREW and SANDSLASH (450), DIGLETT and DUGTRIO (425) | Giovanni (Ground, Rock, Normal, Poison) | ZUBAT, Poison | Slot 3, NIDORAN♀ at 1 badge (Nidoqueen 505), over Dugtrio and Marowak (425) |
| Diglett's Cave | As above | Drake (Dragon, Flying, Ground) | ZUBAT, Flying | Slot 2, SWABLU at 5 badges (Altaria 490); Kingdra and Gyarados (540) are above |
| Cerulean Cape | Route 25's land, surfing, fishing, and rocks; the strongest are HORSEA and SEADRA (540, Kingdra; fishing, day), MAGIKARP and GYARADOS (540), EXEGGCUTE (530), SHELLDER (525), BULBASAUR and IVYSAUR (525), STARYU (520), TENTACOOL and TENTACRUEL (515), then ABRA, GASTLY, SCYTHER, and PINSIR (500) | Misty (Water, Psychic, Flying, Dragon) | HORSEA (ties MAGIKARP at 540, lower number) | Slot 5, LAPRAS at 2 badges (535), over the Poliwag line (510, Poliwrath) and Golduck (500) |
| Viridian Forest | BULBASAUR and IVYSAUR (525), ODDISH and GLOOM (490, night), PIKACHU and PICHU (485), PIDGEY and PIDGEOTTO (479, day), HOOTHOOT (452, night), VENONAT (450, night), PARAS and PARASECT (405), SPINARAK (400, night), CATERPIE, METAPOD, WEEDLE, and KAKUNA (395), LEDYBA (390, day) | Bugsy (Bug, Steel, Fighting) | VENONAT, Bug | Slot 6, SPINARAK at 1 badge (Ariados 400), over Beedrill and Butterfree (395); Yanmega (515) is above |
| Viridian Forest | As above | Erika (Grass, Poison) | BULBASAUR, Grass | Slot 6, GLOOM at 5 badges (Bellossom 490), over Jumpluff (460) and Parasect (405); Tangrowth (535) is above |
| Route 1 | Land, day and night: EEVEE (525), NIDORAN♀ and NIDORAN♂ lines (505), ODDISH and GLOOM (490), PIDGEY to PIDGEOT (479), and weaker Normal and Bug lines | Drake (Dragon, Flying, Ground) | PIDGEY, Flying | None: Altaria 490, Kingdra 540, and Gyarados 540 are all above 479, so [no fair offer](#no-fair-offer) |

Neither Diglett's Cave trainer wants DIGLETT: ZUBAT, at night, outranks it
through Crobat, and both share a type with it. Misty wants HORSEA, so a
fished SEADRA doesn't count ([open questions](../roadmap/specs/notable-haunts.md#open-questions)). Drake is Route 1's likeliest host from 5 badges
([worked example](#worked-example-route-1)), so a Wanted quest there would
often sit unavailable.

### Egg sitting

The trainer asks the player to hold on to an egg for a while. It is the
first quest that spans **two meetings**: the haunt quest hands the egg
over, and a [follow-up](#the-follow-up) at a later meeting with the same
trainer, at any haunt, settles it. A **meeting** here is one placement of
the trainer at a haunt. The player keeps the hatchling, and only the
hatched follow-up says so: no line before it mentions hatching or hints
that the player keeps anything. The
[Lavender Soul House](#worked-example-lavender-soul-house) works it
through.

Its proposal asks a favour by design, as [Courier](#courier)'s does
([dialogue](#dialogue)); it names no place, person, or need, so every
trainer can voice it.

#### Giving the egg

The talk checks, in order:

1. **Follow-up.** While the trainer has an outstanding egg, the
   [follow-up](#the-follow-up) may take the talk, as the
   [talk flow](#talk-flow) says.
2. **No egg to give.** While the trainer has an outstanding egg, or has
   given fifteen ([egg limits](#egg-limits)), the haunt behaves as if its
   quest were completed for that trainer: the greeting, `QUIRK`, and `BYE`.
   The claim bit stays clear, so the quest opens again in this placement
   once the trainer's egg is settled.
3. **Proposal.** "Could you hold on to this egg for a while?" (the quest
   line after `ASK`). It mentions no hatching and no keeping.

- **NO:** the trainer's `NO`, then `BYE`; the next talk proposes again.
- **YES:** the trainer's `YES`, then the [egg](#the-egg) is given with the
  system line "{PLAYER} received an EGG.", and `BYE`. With a full party
  the egg goes to the PC, as the `giveegg` command already does, and the
  system line "There's no room in the party. The EGG was sent to the PC."
  follows. With the PC full too, nothing is given: the trainer's
  `NOT_READY` and `BYE`, and the quest stays open.

Giving the egg sets the haunt's claim bit, with no reward and no
friendship: the quest's reward and its +10 wait for the hatched
follow-up. It also sets the trainer's **outstanding bit**, raises their
**eggs-given count** by one, and sets the haunt's
[follow-up bit](#the-follow-up), all in one script with the gift and no
save point, as at a trade.

#### The egg

- **Species.** The **egg species** comes from the filler slot that
  Trade's [offer](#the-offer) names: the highest-numbered slot that isn't an
  ace. It is never an ace's slot, though it can share an ace's line: Erika's
  filler Bellossom gives an ODDISH egg, the line of her ace Vileplume. It is
  the slot's authored species with its pre-evolutions walked all the way
  back, by the Day Care's own walk (`GetEggSpecies`,
  [daycare.c](../../game/src/daycare.c)), then, by choice, an incense baby
  turned back into its regular offspring (`sIncenseBabyTable` in the same
  file), so the egg is the filler's own line rather than a baby it doesn't
  show. This build's Day Care breeds incense babies without the incense
  (`P_INCENSE_BREEDING` at `GEN_LATEST`); the egg deliberately doesn't.
  Babies that need no incense do hatch: a Raichu filler gives a PICHU egg,
  a Clefable filler a CLEFFA. Incense babies don't: a Snorlax filler gives
  SNORLAX, an Azumarill filler MARILL. A filler that can't breed
  (Undiscovered) still gives the egg its line walks back to: Phoebe's
  Shedinja gives a NINCADA egg. Brock's slot 5 (Omastar) gives an OMANYTE
  egg. The
  [downward rule](player-trainer-rating.md#evolution-stages)'s "never into a
  baby" is about trainers' teams and doesn't apply to eggs. The authored
  species is read, never a
  [traded slot](#the-trainers-team-after-a-trade)'s POKéMON, and world
  progress plays no part, so the species is fixed per trainer. It is read
  as the battle snapshot reads the slot, with no randomization of its own:
  the randomizer's trainer option doesn't change the snapshot (it rebuilds
  the battle party instead), so it doesn't change the egg either.
- **The trainer's touch.** The egg knows the egg species' level-up moveset
  at the hatch level, plus the first move in the trainer's
  [move pool](notable-trainers.md#move-pools), in pool order and whatever
  its from level, that is an egg move of the egg species and that the egg
  doesn't already know. It is added as the Day Care adds an inherited egg
  move: into a free slot, or pushing out the first move when four are
  known. With no such move in the pool, the egg has its moveset only. The
  moves carry over at hatching.
- **Identity.** The egg's personality is a fixed function of the
  trainer's `characterId` and their eggs-given count once this egg is
  counted (1-15), salted apart from Trade's
  [received filler](#accepted), so nothing per egg needs storing: the
  outstanding egg is the one at the trainer's current count. Gender,
  nature, and every other trait the game derives from personality follow.
  It is never shiny. Like every given egg it has the player as OT, random
  IVs, a POKé BALL, and met level 0.
- **Hatching.** The normal egg steps, with `P_EGG_CYCLE_LENGTH` at
  `GEN_3`: the egg starts with its species' egg cycles, one cycle passes
  per 256 steps while it is in the party (a boxed egg doesn't progress),
  and it hatches at the first 256-step tick after the cycles reach 0. That
  is up to (cycles + 1) × 256 steps: about 4,100 for the 15-cycle fillers
  (Geodude, Zubat, Pidgey, Rattata), 5,400 for 20 (Horsea, Psyduck,
  Oddish), 6,700 for 25 (Onix), and 7,900 for 30 (Omanyte). Flame Body,
  Magma Armor, or Steam Engine in the party nearly halves it. It hatches at
  Lv 1.

**Recognition.** The trainer's **egg** is a POKéMON with the outstanding
egg's personality and the player's OT ID that is still an Egg. Their
**hatchling** has the same personality and OT ID, is no longer an Egg,
and has met level 0, which hatching sets: so the player hatched it. The
egg is looked for in the party and every box; the hatchling in the party,
every box, and the Day Care, so a hatchling left there still counts. A
chance match on personality and OT ID, 1 in 2^32, is ignored. A
randomizer that changes the species at hatching changes nothing here,
since the species is never checked.

#### The follow-up

At a talk with a trainer who has an outstanding egg, the follow-up takes
the place of the proposal or `QUIRK` when the hatchling is found and its
reward can be given now, or, while no hatchling is found, when the haunt's
**follow-up bit** is clear. The bit is set when the egg is
given or an Egg sitting follow-up plays at the haunt (a Courier follow-up
never sets it), and clears with the claim bit when
the haunt's placement changes. So the meeting that gave the egg never asks
after it unhatched, the other follow-ups play once per meeting and the next
talk returns to the haunt's own quest, and a hatched follow-up plays as
soon as the hatchling exists and its reward can be given. While it can't
(no room for the item, nobody able to learn the lesson), the hatched
follow-up doesn't take the talk: the haunt's own talk plays, and the
hatchling waits, as a Courier [delivery](#delivery) does.

The trainer asks "Still holding on to my egg?", and then:

- **Hatched:** the hatchling is found. The trainer is surprised: "It
  hatched?! …It's already attached to you. Keep it. It belongs with you
  now." Then `PRAISE`, the [reward](#rewards-and-claims) (the next
  reward-pool entry through `GIFT`), and `BYE`, +10 friendship as a
  completed quest. This is the first line to say the player keeps it. The
  egg is settled when the reward is given; a cancelled lesson leaves it
  outstanding, and the next talk follows up again.
- **Still an egg:** the egg is found unhatched. "Thanks for keeping it
  safe. Could you hold on to it a little longer?" and [YES / NO].
  - **YES:** the trainer's `YES`, then `BYE`. It stays outstanding.
  - **NO:** the player gives the egg back: it is removed from the party or
    its box. "Of course. Thanks for looking after it.", then `BYE`. The egg
    is settled with no reward and no friendship.
- **Gone:** neither is found, since the egg or hatchling was traded or
  released. The player answers silently, as the games' protagonist does:
  the system line "{PLAYER} explained what happened…", then the trainer's
  "…You WHAT?!" and, calmer, "…Well. I hope it's in good hands, wherever
  it is.", then `BYE`. The egg is settled silently, with no reward, no
  friendship change, and no penalty, so the follow-up can't loop forever
  on an egg that won't come back.

A settled egg clears the outstanding bit; the eggs-given count stays, so a
later Egg sitting quest, below the cap, gives the next egg.

**The follow-up and the claim.** The follow-up is separate from the haunt
claim: it never reads or sets the claim bit, so the haunt's own quest is
still open on the next talk if it was before. A hatched follow-up moves the
reward counter like any completed quest. The follow-up comes before every
other replacement of the proposal (a found keepsake, an owed reward, a
Catch me one showing, a Courier trail), which waits for the next talk; only
a Courier [delivery](#delivery) comes before it
([talk flow](#talk-flow)).

#### Egg limits

- One outstanding egg per trainer.
- At most fifteen eggs per trainer, the most the 4-bit count records; after
  that, an Egg sitting haunt gives that trainer's `QUIRK`.
- One egg per placement at a haunt: the claim bit.
- **Abuse.** The prize is a Lv 1 hatchling of a filler line, after a walk
  of 4,000 to 8,000 steps, with one egg outstanding per trainer. Its worth
  is capped by the filler tier, as Trade's received filler is, and its one
  egg move is a move the trainer already uses. The hatched follow-up pays
  from the same ordered reward pool as every quest, so it reaches the pool's
  entries sooner but never adds to them; past the pool, it pays the
  fallback.

### Courier

The trainer, the **sender**, asks the player to take a parcel to another
notable trainer, the **recipient**. Like [Egg sitting](#egg-sitting), it
spans **two meetings**: the haunt quest hands the parcel over, and a
follow-up at a meeting with the recipient, at any haunt, settles it. It
reuses Egg sitting's follow-up rules (a follow-up takes the place of the
proposal or `QUIRK` for one talk, never touches the claim bit, and the next
talk returns to the haunt's own quest) and its place in the
[talk flow](#talk-flow)'s follow-up step, where the order between the two
quests is set. [Viridian City](#worked-example-viridian-city) works it
through.

Its proposal asks a favour by design, as Egg sitting's does
([dialogue](#dialogue)). It names a person and a place, but both are
derived, never authored, so every trainer can voice it.

#### The recipient

The recipient is derived when the sender would propose, from the current
placement only:

1. **Region list.** Every trainer placed at a haunt right now who shares
   the sender's home region
   ([home region](notable-trainers.md#home-region-and-travel)), since they
   would plausibly know each other. Never the sender; Tate & Liza are never
   placed, so they join only through the home Gyms below.

   **Home Gyms.** When the sender is away from home (the haunt's region
   isn't theirs; a Sevii haunt counts as Kanto, as it does for the
   [candidates](#candidates), and Alola is nobody's home) and the player
   holds the S.S. Ticket, which every ship
   takes to every region ([ferries](ss-ferries.md#service)), the
   region list also takes in their home region's Gym Leaders who aren't
   placed and are really at home in their Gym: Home-locked, or dwelling at
   home there
   ([own Gym](notable-world-simulation.md#who-is-simulated)). An
   unbeaten leader who is away or pinned still has their Gym object shown,
   but isn't home, so doesn't count. A face-only leader, with no world
   record (Roxanne, Brawly, Wattson, Flannery, Winona, Tate & Liza), never
   travels, so is at home whenever their Gym object is shown: Wattson isn't
   while he waits outside with his New Mauville request. A home Gym counts
   only once the player has met its leader, since the Gym delivers only to
   a leader already introduced. A Hoenn traveller's parcel can go home to
   any Hoenn Gym whose leader the player has met. So a traveller can
   send a parcel home, and the player has a reason to go abroad. Without
   the Ticket the abroad part could not be done, so it isn't offered
   ([design rule 5](#design-rules)).
   **Reach.** A Courier never names a recipient the player can't reach
   yet. Without the S.S. Ticket, a trainer placed in another region is
   left out, so only those placed in the haunt's own region count (a Sevii
   haunt counts as Kanto, since the Seagallop needs no Ticket). This is the
   same Ticket gate the home Gyms use. With the Ticket, every placed
   trainer counts. The rule holds for the fallback list below too.
2. **Fallback list.** If the region list is empty, every trainer placed
   at a haunt right now, of any region, other than the sender, within the
   same reach.
3. **Pick.** Order the list by trainer catalog order (the order that breaks
   [fill](#fill) ties), starting with the first trainer after the sender
   and wrapping around. The recipient is entry `wp mod m` (counting from
   0), where `wp` is world progress and `m` the list's length. At offset 0
   it is the next qualifying trainer after the sender; the offset rotates
   with world progress, as the [fill](#fill) order does, so the same
   sender at the same haunt names someone else as the journey goes on.
4. **No one.** With both lists empty, there is no recipient, and the haunt
   offers no parcel ([giving the parcel](#giving-the-parcel)).

The recipient is saved at `YES`, so a rising world progress never changes
it afterwards. Lost something's active spot avoids world progress because it is
derived for the whole placement and never saved; the recipient is derived
once, in the talk that names them, so world progress is safe here.

**No pin.** The parcel never holds the recipient in place: placement
ignores it, as it ignores friendship and claims, and the recipient keeps
moving with every reshuffle (and, later, with travel). `{PLACE}` is true
only at the moment the sender says it. Once routines run, a recipient can
also be out at a spot, and `{PLACE}` then says that map's location name
([spots](../roadmap/specs/notable-spots.md#courier-recipients-at-spots)).

#### Giving the parcel

The talk checks, in order:

1. **Follow-up.** A follow-up may take the talk, as the
   [talk flow](#talk-flow) says; the sender's own trail plays here.
2. **No parcel to give.** While a parcel is active (one at a time across
   the whole game, [limits](#courier-limits)), or with no recipient, the
   haunt behaves as if its quest were completed for that talk: the
   greeting, `QUIRK`, and `BYE`. The claim bit stays clear, so the quest
   opens again in this placement once the parcel is delivered or a
   recipient exists.
3. **Proposal.** "Could you take this to {OTHER}? Last I heard, they were
   around {PLACE}." (the quest line after `ASK`). `{OTHER}` is the
   recipient's name and `{PLACE}` the name of the recipient's current
   haunt, or, for a recipient at home in their Gym, the location name of
   the Gym's town: a hint, not a pin. The recipient is always placed or at
   home at this moment, so the proposal never needs an
   [away line](#away-lines).

- **NO:** the trainer's `NO`, then `BYE`; the next talk proposes again,
  naming whoever the placement gives then.
- **YES:** the trainer's `YES`, then the key-item fanfare and the system
  line "{PLAYER} received the PARCEL.", and `BYE`. With no room in the Key
  Items pocket, nothing is given: the trainer's `NOT_READY` and `BYE`, and
  the quest stays open.

Giving the parcel sets the haunt's claim bit, with no reward and no
friendship: both wait for the [delivery](#delivery). It also saves the
**courier state** (the sender, the recipient, the active flag, and the
[trail bit](#refreshing-the-trail), set) and adds the
[PARCEL](#courier-engine) to the Bag, all in one script with no save point,
as at a trade.

#### Away lines

Wherever the sender names the recipient, an unplaced recipient is named by
why they are away instead of by `{PLACE}`. The lines are shared and
neutral, and each replaces the whole "Last I heard…" sentence:

| Recipient | Line |
| --- | --- |
| The resolved [partner](../roadmap/specs/sevii-masters.md#partner) | "Last I heard, {OTHER} was travelling with you!" |
| In the accepted event lineup | "{OTHER}'s off at the {LEAGUE} right now." |
| Not placed for any other reason | "Nobody's seen {OTHER} around lately." |

`{LEAGUE}` names the accepted event's league: "INDIGO LEAGUE", "HOENN
LEAGUE", or, since the Masters stays off the record
([identity](sevii-masters.md#identity)), "SEVII ISLANDS". The checks go in
the table's order, and before the recipient's Gym town or haunt, so a Gym
leader walking with the player or in the lineup is never named by their
town. In v0 only the [trail](#refreshing-the-trail) uses them,
since the proposal always names a placed recipient. Until the Masters
partner exists, the trainer walking with the player on a
[Notable interactions walk](notable-interactions.md) counts as
the partner here, as placement already leaves them out.

#### Refreshing the trail

At a talk with the sender while the parcel is active and its **trail
bit** is clear, the trail follow-up takes the place of the proposal or
`QUIRK`: "Still got my parcel?" and where the recipient is, checked in
this order: travelling with the player or in the accepted lineup (the
[away line](#away-lines)); their Gym's town while their Gym object is
shown (Blue's is Viridian City once he
[holds its Gym](frlg-kanto-viridian-finale.md#blue-succeeds-giovanni)),
or their current haunt ("Last I heard, {OTHER} was around
{PLACE}."); else "Nobody's seen {OTHER} around lately." Then `BYE`. It sets the trail bit, so it plays
once and the next talk returns to the haunt's own quest.

The trail bit is set when the parcel is given or the trail plays, and
clears when a recompute changes the trainer at a haunt that held or now
holds the sender or the recipient ([fill](#fill)): the sender is at a new
meeting, or the recipient may have moved. So the sender retells the trail
only when it can have changed.

#### Delivery

At any talk with the recipient, at any haunt or at their own Gym object,
while the parcel is active and their reward can be given now, the delivery
takes the place of the proposal or `QUIRK`. At a haunt, while the reward
can't be given now (no room for the item, nobody able to learn the
lesson), the haunt's own talk plays instead and the parcel waits, so a
reward that would wait never makes the recipient repeat the delivery at
every talk. At a Gym it comes before the Gym's own script, which the next
talk runs, but only once the Gym has introduced the leader and while their
reward can be given now; otherwise the Gym's own script runs and the
parcel waits for a later talk, so a delivery never blocks the Gym. At a haunt it
works at a first meeting too: the greeting (`MEET` or `HEARD`), then the delivery. The recipient says "A parcel from {SENDER}? For me?
Thank you!", where `{SENDER}` is the sender's name; then the recipient's
`PRAISE`, the recipient's [reward](#rewards-and-claims) (their next
reward-pool entry through `GIFT`, or their fallback), and `BYE`.

When the reward is given, in one script: the PARCEL is removed, the
courier state is cleared, and friendship rises by +10 with the sender and
+10 with the recipient, each as a completed quest; the recipient's reward
counter moves, the sender's doesn't. The courier is then settled. A reward
that waits (a cancelled lesson) leaves the parcel active, and the next talk
with the recipient delivers again; at a Gym, the next talk runs the Gym's
own script once first ([Courier engine](#courier-engine)). The delivery never reads or sets any haunt's
claim bit: the recipient's own haunt quest is still open on the next talk
if it was before.

The sender needn't be met again: their +10 counts wherever they are,
placed or not, as the quest completed at the placement that gave the
parcel. A sender or recipient who crosses Friend this way hands over their
number at once, with the one system line
[Notable trainers](notable-trainers.md#friendship) gives any route.

#### Courier limits

- **One parcel at a time**, across all trainers: one PARCEL key item and
  one saved courier state.
- **No expiry and no penalty.** A parcel stays active through reshuffles,
  league events, partnering, and reloads until it is delivered; the
  player loses nothing by holding it.
- One parcel per placement at a haunt: the claim bit.
- **Abuse.** Each parcel pays one reward-pool entry, from the recipient's
  ordered pool, and +10 twice; one parcel at a time and the claim bit cap
  it at one per placement, so it pays no faster than two ordinary quests.

### Handicap

A trainer far ahead of the player offers to fight the player's whole team
with their signature ace alone. It reuses [One on one](#one-on-one)'s ace
and its no-blackout route, but the player brings everything: the full party
and the Bag. Its worked haunt is the
[League plaza](#worked-example-league-plaza); the
[test hook](#test-hooks-and-budgets) also gives the quest to other haunts.

**Not retryable.** Handicap is the only quest type that isn't retryable:
each trainer gives **one attempt, ever**, at any of their Handicap haunts,
and it pays the reward whether the player wins or loses. Every other quest
stays open after a failure; this one is a humbling one-shot moment with a
trainer far ahead, not a wall to grind against, so a loss still pays and
the trainer never offers it again.

#### The gate

The trainer offers a Handicap only while their **haunt TR** is at least
world progress (the player's TR, `GetTrainerRating()`) plus the **handicap
margin**, a placeholder **40**. The haunt TR is the trainer's
[growth](notable-trainers.md#growth-with-world-progress) TR at
world progress, `TR(wp)`: the TR placement's [reach band](#candidates)
reads, and the TR the handicap battle resolves its ace at. It is the same
for every character. A league-scaled trainer (Blue, the Elite Four, Lance)
isn't in a circuit at a haunt, so the circuit's battle rating, which their
League battles use, plays no part, and Bruno or Lance placed at a Handicap
haunt is offered the battle at once. The gate is checked at every talk that
would propose the quest, and nothing about it is saved.

The talk checks, in order, after any [follow-up](#talk-flow):

1. **Owed reward.** While the haunt's owed bit is set
   ([the outcome](#the-handicap-outcome)), the owed completion.
2. **Claim bit set**, the trainer's `QUIRK`, as at any completed quest.
3. **Attempted.** While the trainer's **handicap attempted** bit is set,
   the [callback](#after-a-handicap), whatever the TRs.
4. **Gate not met.** The shared line "Heh. You don't need my handicap
   anymore.", then `QUIRK`, then `BYE`. The claim bit stays clear and the
   attempt is not used up, so the proposal returns at any later talk where
   the gate holds, at this placement or another.
5. **Proposal.** `ASK`, "Your whole team against my {ACE}. Think that's
   enough?", and [YES / NO]. `NO` gives the trainer's `NO`, then `BYE`, and
   changes nothing.

A Handicap haunt's pool holds only trainers who pass the gate at placement
([fill](#fill)), so the gate fails only once the player has caught up
during the placement (the trainer was 40 TR ahead and is no longer). The
line reads true then, and stays true for a trainer the player never sees
fall behind. Both TRs move over a
journey, so the gate can open and close again. The gate is a floor, and the
Handicap haunt's widened [reach band](#candidates) (70) is its ceiling: a
placed trainer is 40 to 70 TR ahead when the quest is offered.

#### The handicap battle

`YES` gives the trainer's `YES`, and the battle follows at once: a normal
singles trainer battle against the placed trainer.

- **The trainer's team** is the signature ace (roster slot 1) alone,
  exactly as their battle snapshot resolves it at their haunt TR (the TR
  [the gate](#the-gate) compared), as One on one's lead ace is: its stage by the
  [downward rule](player-trainer-rating.md#evolution-stages) at
  `teamLevel(tr)` (slot 1's offset is 0), capped at Lv 100, the moves it has
  in the full resolved team, and its normal held item, ability, nature, and
  IVs and EVs. It is **never a second ace** or a filler, even for a Double
  Ace trainer. `{ACE}` names the stage it fights at.
- **Totem aura.** The ace starts the battle at **+1 Attack, Defense,
  Speed, Sp. Atk, and Sp. Def**, shown before the first turn with the
  engine's "…aura flared to life!" message; accuracy and evasion stay at
  0, as a totem's "all stats" boost leaves them. The boost is ordinary
  stat stages, queued for the battle as the engine's totem boost command
  queues them ([Handicap engine](#handicap-engine)), so the player can answer it the
  usual ways (Haze, Clear Smog, Spectral Thief, a copied boost).
- **The smartest AI.** The ace battles with the trainer's
  [resolved flags](trainer-ai.md#resolution) at their best: Basic, their
  play style, **every AI skill tier up to 3 (Predictive)** whatever their
  TR, Ace Pokemon (one ace), and the boss flag's **Omniscient**, whether or
  not the trainer has the boss flag. This is a per-battle override of the
  resolution, written at the [override
  point](trainer-ai.md#runtime-and-the-override-point) and into the
  prediction slots, as every notable battle's flags are.
- **The player** uses their full party and Bag, unrestricted: any lead,
  switching, and items, with experience, level-ups, and evolution as in
  any trainer battle.
- **No prize money and no blackout**, by the route One on one uses. After
  a win the party stays as the battle left it, except that each fainted
  POKéMON gets up with 1 HP: recoil or a Life Orb can faint even the last
  able one, and no whiteout follows. After a loss the whole party is fainted and no whiteout heals it, so the party
  is fully healed (`HealPlayerParty`) before the loss line.

Win or loss counts as the completed quest (+10), never as a first win, even as a first win over the trainer ([talk flow](#talk-flow)).

#### The handicap outcome

When the battle ends, in one script with no save point, the trainer's
**handicap attempted** bit is set, and after a win their **handicap
beaten** bit too. Then:

- **Win:** "…Six against one, and you actually did it.", then `PRAISE`,
  the [reward](#rewards-and-claims) (the next reward-pool entry through
  `GIFT`), and `BYE`: +10 friendship as a completed quest. The line is
  fixed text and says six whatever the party's size.
- **Loss:** "Not bad for being outnumbered. Take this anyway.", then the
  reward through `GIFT`, and `BYE`: +10 friendship as a completed quest.
  There is **no `PRAISE`** after a loss: every v0 `PRAISE` congratulates a
  success ("Even I did not foresee that. Well done."), so it reads wrong
  after a defeat, and the loss line is already the neutral beat. A lesson
  reward, which normally follows `PRAISE`, follows the loss line instead.

The reward sets the claim bit and moves the counter as for any quest. The
attempt is spent before the reward, so a reward that waits (a full Bag, a
cancelled lesson) sets the haunt's **owed bit**, as at
[Trade](#accepted): the next talk is the greeting, then, in place of the
callback, the outcome line again (win or loss by the beaten bit), `PRAISE`
after a win, the reward, and `BYE`. The owed bit clears when the reward is
given and, with the claim bit, when the haunt's placement changes.

#### After a handicap

At any Handicap haunt whose placed trainer's attempted bit is set, the
**callback** takes the proposal's place while the claim bit is clear:

| Outcome | Callback |
| --- | --- |
| Won (beaten bit set) | "Still thinking about our six-on-one?" |
| Lost | "Come back when you can take me one-on-one." |

then `BYE`, with no `QUIRK` in that talk: the callback is the trainer's
remark for the step. It sets the claim bit, with no reward and no
friendship, as Egg sitting's egg and Courier's parcel do, so it plays once
per placement; every later talk there is the greeting, `QUIRK`, and `BYE`,
as after any completed quest, until the placement changes. A Handicap haunt
whose trainer has made their attempt therefore never proposes again.

#### Handicap limits

- **One attempt per trainer, ever**, across all their Handicap haunts, so
  at most one Handicap reward per trainer.
- **Resets.** The attempted bit is saved with the next save, like every
  outcome; a reset before saving reloads a save in which the attempt is
  unused. That is accepted, as for any one-time battle in the game.
- **The beaten bit is a record.** In v0 it only picks the callback line
  and the owed completion's outcome line; nothing else reads it. It is kept
  for later gossip, phone calls, and the trainer card ([Later](../roadmap/specs/notable-haunts.md#later)).

### Rewards and claims

Each haunt has a saved **claim bit**. It is set when the reward is given
(at an Egg sitting haunt, when the egg is given; at a Courier haunt, when
the parcel is given; at a Handicap haunt, also when a
[callback](#after-a-handicap) plays) and cleared when the haunt's
placement changes, so each placement pays out once, and a new trainer at
the haunt can give it again.

The reward comes from the trainer, never from the quest: the haunt carries
the ask, and the trainer carries the reward. Finishing any haunt quest with
a trainer pays from their **reward pool**, wherever they are placed.

**Reward pool.** Each notable trainer authors one ordered reward pool, held
in the catalog
([Notable trainers](notable-trainers.md#haunt-and-routine-values))
like the buddy. Each entry is an **item** (one `ITEM_*` constant) or a
**lesson** (below), and has a **from world progress** gate: the entry opens
once world progress (`GetTrainerRating()`, the player's TR) reaches the
gate. The trainer's own TR plays no part, so Lance's and Agatha's pools, whose
TR never changes, don't open all at once. The v0 pools are in
[notable trainer reward pools](notable-haunt-reward-pools.md).

**What a quest pays.** Each trainer has a saved **reward counter**: a plain
count (0-15, 4 bits) of the pool entries the player has received from them.
When a quest completes, the next entry (the one after the counter) is the
reward if it exists and its gate is at most the current world progress.
Otherwise, because the pool is used up or the next entry is still gated, the
trainer pays the **fallback** and the counter doesn't move. Entries come
strictly in order: a gated entry is never skipped.

- **Item:** given with `GIFT`, whose `{ITEM}` names it. With no room in the
  Bag, the reward waits: the claim stays open and the counter doesn't move.
- **Lesson:** the player picks a POKéMON from the party or boxes on the
  storage screen's move tutor mode, and the trainer teaches it the first move
  in their [move pool](notable-trainers.md#move-pools) that it can learn and
  doesn't know yet. Only POKéMON with such a move can be picked. "Can learn"
  is the move pool's eligibility for an entry with a from level, at any
  level: a level-up move of the current species or an earlier form, a
  TM/tutor move of the current species, or an egg move of the line's base
  species. The move pool's from levels play no part here. The move is
  learned through the usual learn-move prompts, replacing a move if the
  POKéMON knows four. The lesson uses `PRAISE` and no `GIFT`. Cancelling
  leaves the claim open and the counter unchanged; with no POKéMON that can
  learn anything from the pool, the trainer answers `NOT_READY`.
- **Fallback:** prize money, exactly what a win over the trainer would pay
  right now: the [prize money](#prize-money) rule for their
  signature POKéMON (slot 1 has offset 0 and is always last in battle order,
  so its level is `teamLevel(tr)`) with their class's rate. A system line
  names the amount; there is no `GIFT`, and the counter doesn't move.

The fallback is money because it always fits: it needs no Bag room, so it
never waits; it grows with the trainer; it adds nothing a battle with the
trainer doesn't already pay, so it can't bend the item curve; and it leaves
no pile of
repeated items. A repeat of the trainer's type item was the alternative,
rejected because it can wait on a full Bag and, repeated, is worth nothing.

The claim bit and the counter change together, when the reward is given
(for the fallback, only the claim bit). A reward that waits or is cancelled
changes neither. Egg sitting is the exception: the egg sets the claim bit,
and the hatched [follow-up](#the-follow-up) moves only the counter.
Courier is the same: the parcel sets the claim bit at the sender's haunt,
and the [delivery](#delivery) moves only the recipient's counter.

**Pool rules**, checked with the catalog:

- A pool has 1 to 15 entries, the most a 4-bit counter records; v0 authors
  five or six.
- Every item is an existing `ITEM_*` constant in
  [items.h](../../game/include/constants/items.h), never `ITEM_NONE`.
- Gates are whole numbers from 0 and never decrease along the pool.
- A lesson entry needs a trainer with a non-empty move pool.
- Every `GIFT` line fits 70 characters with the longest item name in that
  trainer's pool (v0 names reach 16 characters: PEWTER CRUNCHIES).

## Dialogue

A haunt's dialogue is assembled from two sources:

- **Haunt lines**, authored per haunt: its quest line, a done line for a
  walk, a Lost something, or a Catch me one (and optionally for a One on
  one), a hint per
  lost spot, and optionally a loss line for a One on one. The Quiz's
  question templates, done line, and loss line are shared by every Quiz
  haunt. A Bring me haunt authors its kind, and a Bring me or Swap battle
  haunt may author its own done line (and a Swap battle one its loss
  line), with the defaults in their sections. A Trade or Wanted haunt may
  author its done line; the refusal line, Wanted's proposal, offer, and
  no-offer lines, and the trade-back proposal are shared. Every Egg
  sitting line is shared: the proposal and the
  [follow-up](#the-follow-up)'s question, hatched, still-an-egg,
  given-back, and gone lines. Every Courier line is shared too: the
  proposal, the away lines, the trail, and the delivery. So is every
  Handicap line: the proposal, the gate's line, the win and loss lines, and
  the two callbacks ([Handicap](#handicap)). They
  describe only the place and the activity, never a trainer's personality or
  history, so they read true for every candidate.
  A quest line is the proposal that follows `ASK` ("Walk it with me, out to
  the VERMILION side?"), so the same line works after any attention-getter.
  **Writing rules:** haunt lines carry the content of the proposal, and
  haunt lines never imply the trainer needs help or is asking a favour, so
  every trainer can voice every quest; voice bits carry only personality.
  Egg sitting's proposal and its still-an-egg line, and Courier's proposal
  and trail, are the exceptions: a plain favour with no need behind it,
  which every trainer can still voice. Courier's lines name another
  trainer and a haunt, but only through derived slots.
  No Egg sitting line before the hatched follow-up mentions hatching or
  hints that the player keeps the hatchling.
- **Voice bits**, fifteen per trainer: `HELLO`, `AGAIN`, `CLOSE`, `MEET`,
  `HEARD` (with `{PLAYER}`), `NOT_YET`, `NEWS`,
  `ASK` (an attention-getter only, never a request), `YES` (pure approval
  of the answer: no movement, timing, or assumed activity), `NO`,
  `NOT_READY`, `PRAISE` (these three assume no specific activity, movement,
  or place), `GIFT`, `BYE`, and `QUIRK`
  ([voice bits](notable-haunt-voice-bits.md)). They carry the
  personality and never mention a place. Haunts use thirteen of them in v0:
  `NOT_YET` is reserved for places that host battles (such as Gyms or
  future rematch spots), and `NEWS` is unused by haunts, reserved for world
  news or later uses. Haunts carry no gossip in v0.

Both use these slots:

| Slot | Resolves to |
| --- | --- |
| `{PLAYER}` | The player's name. |
| `{ITEM}` | The reward item (only in `GIFT`). |
| `{ACE}` | The signature POKéMON's current species; in a quiz question, that question's ace at its current species. |
| `{BUDDY}` | The buddy slot's current species ([trainer values](#trainer-values)). |
| `{LOCAL}` | The haunt's catch species (only in a Catch me one line). |
| `{HINT}` | The active lost spot's hint (only in a Lost something line). |
| `{KIND}` | The haunt's item kind's display text, such as "BERRY" or "healing item" (only in a Bring me line and its refusal). |
| `{FILLER}` | The trainer's offered filler at its current stage, such as "OMANYTE" (only in a Trade proposal, [the offer](#the-offer), or Wanted's offer line, [Wanted's offer](#wanteds-offer)). |
| `{WANTED}` | The haunt's wanted species for the placed trainer, such as "ZUBAT" (only in Wanted's proposal, offer, and no-offer lines; [the wanted species](#the-wanted-species)). |
| `{TRADED}` | The nickname of the POKéMON the player traded to the trainer (only in a trade-back proposal). |
| `{OTHER}` | The [recipient](#the-recipient)'s name (only in Courier's proposal, trail, and away lines). |
| `{PLACE}` | The `Name` of the recipient's current haunt at that moment, such as "CERULEAN CAPE": a hint, not a pin (only in Courier's proposal and trail). |
| `{SENDER}` | The sender's name (only in Courier's delivery line). |
| `{LEAGUE}` | The accepted event's league, such as "INDIGO LEAGUE" (only in Courier's [away line](#away-lines)). |

The namebox (BROCK) and system messages (the [YES / NO] prompt, the
number given, the quiz's answer options, a lesson's pick, the fallback
amount, the found keepsake, a refused Bring me pick, a held item with no
Bag room at a trade, a received egg or one sent to the PC, the
player's explanation of a gone egg, and a received PARCEL) are generic
text, the same for every trainer.

## Worked example: Diglett's Cave

**Tags.** Region Kanto; theme Ground; not elite; no hometown; activities
train and lie low (trainers come to train in the tunnel or to keep out of
sight); setting remote; capacity 1; quest Walk with me. Maps
`DiglettsCave_EntranceNorth_hns`, `DiglettsCave_Tunnel_hns`, and
`DiglettsCave_EntranceSouth_hns`. The standing tile is in the north
entrance, where Brock's HNS cameo stood; the exit is the south
entrance's warp to `MAP_VERMILION_CITY_HNS`. The tunnel's
[land table](kanto-encounter-tables.md#digletts-cave) is mostly
Diglett and Dugtrio, with Geodude, Sandshrew, Zubat, Onix, and Dunsparce.

**Candidates.** Every Kanto trainer who isn't aloof (Brock, Misty,
Lt. Surge, Erika, Janine, Blaine, Giovanni, Blue, Lorelei, Bruno) and every
non-aloof traveller from elsewhere (Bugsy, Will, Brawly, Drake). Sabrina,
Agatha, Lance, Glacia, Wallace, and Steven are aloof, and this haunt is not
elite.
Every quest type is open to every trainer.

**Scores** at 3 badges (world progress 30; placeholder weights; momentum
from the explorer's growth curves):

| Trainer | Theme | Style | Momentum | Score |
| --- | ---: | ---: | ---: | ---: |
| Giovanni | 4 (Rhyperior, Ground) | 2 (Brawler) | 0 (settled) | 6 |
| Brock | 4 (Steelix, Ground) | 0 (Field marshal) | 1 (rising) | 5 |
| Drake | 2 (Flygon, Ground) | 2 (Sweeper) | 1 (rising) | 5 |
| Erika | 0 | 2 (Hexer) | 1 (rising) | 3 |
| Janine | 0 | 2 (Hexer) | 1 (rising) | 3 |
| Lorelei | 0 | 2 (Sweeper) | 1 (rising) | 3 |
| Bruno | 0 | 2 (Brawler) | 1 (rising) | 3 |
| Bugsy | 0 | 2 (Sweeper) | 0 (settled) | 2 |
| Brawly | 0 | 2 (Brawler) | 0 (settled) | 2 |

Everyone else scores 0 or 1, too little to be drawn. Drake fits as well
as Brock, but his TR 67 is more than 30 above the player's 30, so he is
out of reach ([candidates](#candidates)) until 5 badges, and the draw
weighs Giovanni (36) against Brock (25) and the 3s (9 each). The cave is
open on about 18% of days, one in six
([days](#days-badges-and-placement)); on its open days:

- **Giovanni** holds it most often: 64% on a new save, 38% to 44% from 1
  to 4 badges, and 28% to 37% after.
- **Brock** is kept out on a new save: the north entrance is off Route 2,
  which meets Pewter, so the cave is next door to his Gym until his badge
  ([qualifier 5](#candidates)). Then about a quarter of the time (18% to
  26%) through 4 badges, and 14% to 23% later.
- **Drake**, a Hoenn traveller, joins at 5 badges, once within reach, and
  holds it on 11% to 19% of its open days from then on.
- **The rest:** Erika, Janine, Brawly, and Bugsy, and from 4 badges
  Bruno, at 2% to 13% each.

The scenes below follow one save through the cave. Friendship points are
the [talk flow's](#talk-flow) and
[Notable trainers'](notable-trainers.md#friendship) events; rewards come
from each trainer's
[reward pool](notable-haunt-reward-pools.md).

**Scene 1: Giovanni's first meeting** (1 badge, world progress 10). The
cave is open today, and its draw falls on Giovanni. His TR
is 24 and his team level 15. The player's TR 10 is below
`min(80, 24 − 10) = 14`, so his fame hasn't reached the player, and he
greets with `MEET`. Talking adds nothing, so he stays a Stranger, and the
quest is proposed at once:

```text
GIOVANNI: I am GIOVANNI. Remember the name. Others have       MEET
          learned to.
GIOVANNI: I have a proposition.                               ASK
GIOVANNI: Walk it with me, out to the VERMILION side?         quest line
> No
GIOVANNI: Hmph. You'll regret wasting my time.                NO
GIOVANNI: Go. We will meet again.                             BYE
```

Declining costs nothing. Giovanni is still a Stranger, but he has
introduced himself, so the next talk greets with `AGAIN`
([acquaintance](notable-story-continuity.md#1-acquaintance)) and
proposes again:

```text
GIOVANNI: You again. I am beginning to remember your face.    AGAIN
GIOVANNI: I have a proposition.                               ASK
GIOVANNI: Walk it with me, out to the VERMILION side?         quest line
> Yes
GIOVANNI: A wise decision.                                    YES
```

Answering Yes in the first talk gives the same `YES` straight after `MEET`
and the proposal. Either way the talk ends at `YES`, and the walk starts.

**Scene 2: the walk.** Giovanni follows the player through the tunnel:

```text
  (wild pairs, such as two DIGLETT, are tag battles, with
   GIOVANNI's best three beside the player's first three; at
   TR 24 his team is two, DIGLETT and RHYHORN)
```

If the player heads back to the north entrance's warp to Route 2:

```text
HAUNT: Giving up on the walk?
> Yes
GIOVANNI: Hmph. You'll regret wasting my time.                NO
```

The walk ends with no reward and the claim bit clear, and Giovanni is back
at his standing tile; answering No steps the player back one tile and the walk
goes on. A whiteout in a tag battle ends the walk the same way, silently:
the player wakes at the POKéMON Center, and the next talk at the cave is
`AGAIN` and the proposal again. Reaching the Vermilion exit with Giovanni
following completes it, on the exit tile before the player passes through:

```text
GIOVANNI: That's the VERMILION side. We made it through.      done line
GIOVANNI: Impressive. I rarely have cause to say that.        PRAISE
GIOVANNI: Take this NUGGET. Consider it a loan, not a         GIFT
          kindness.
GIOVANNI: Go. We will meet again.                             BYE
```

The NUGGET is the first entry of Giovanni's
[pool](notable-haunt-reward-pools.md#giovanni) (from world progress
0); the walk plays no part. His reward counter is now 1, so his next quest,
here after a placement change or at any other haunt, pays SOFT SAND. The
quest adds 10 points (0 + 10 = 10), so he is now Met.

**Scene 3: talking after completion.** The claim bit is set for this
placement, so every talk is the greeting, `QUIRK`, and `BYE`:

```text
GIOVANNI: You again. I am beginning to remember your face.    AGAIN
GIOVANNI: Ah, MEOWTH. The only one who never disappoints me.  QUIRK
GIOVANNI: Go. We will meet again.                             BYE
```

His buddy is roster slot 4 (Persian, offset 0), which steps down to MEOWTH
below level 28. His Burst growth holds his TR at 24 (team level 15) until
4 badges, then jumps to 60 (team level 30), so the line says MEOWTH until
then and PERSIAN after. Repeat talks add no points.

**Scene 4: Drake, a Stranger, on another day** (5 badges, world progress
50). The cave is open again, and now that Drake is within reach its draw
falls on him. The haunt's trainer changed, so its claim bit cleared and
the walk is open again. Drake's TR is 79, so his fame threshold is
`min(80, 79 − 10) = 69`, above the player's TR 50, and he introduces
himself:

```text
DRAKE: I am DRAKE. I raise dragons. Do you know what that     MEET
       takes?
DRAKE: Hmph. Listen.                                          ASK
DRAKE: Walk it with me, out to the VERMILION side?            quest line
> Yes
DRAKE: Good. That took virtue.                                YES
  (the walk runs as in scene 2, with DRAKE's best three,
   DRAGONAIR, VIBRAVA, and SHELGON, beside the player)
DRAKE: That's the VERMILION side. We made it through.         done line
DRAKE: Superb! You have earned my respect.                    PRAISE
DRAKE: Take this DRAGON FANG. A worthy trainer should have    GIFT
       it.
DRAKE: Go. And keep your heart strong.                        BYE
```

DRAGON FANG is the first entry of his
[pool](notable-haunt-reward-pools.md#drake), and the quest makes him Met
(10 points). A Hoenn Elite Four member met in a Kanto tunnel is what the
traveller trait is for, and the reach band keeps him for the middle of the
journey, when his Lv 35 dragons are a partner rather than a carry.

**Scene 5: Giovanni, a Friend, at 6 badges** (world progress 60). Giovanni
holds the cave again. Since scene 2 the player walked it with him again at
3 badges (+10), finished his quests at Mt. Moon outside at 2 badges (+10)
and at the Pewter Museum at 5 badges (+10), and beat him at the Viridian Gym
(+10): 50 points, a Friend. His pool paid the NUGGET at 1 badge, SOFT SAND
at 2, and the AMULET COIN (from world progress 50) at 5; the walk at 3
badges came while the AMULET COIN was still gated, so it paid the fallback
prize money and left his counter where it was. His counter is 3, and his
fourth entry, a lesson, opens at world progress 60. His stage is Friend
when the talk starts, so he greets with `HELLO`:

```text
GIOVANNI: So. {PLAYER}. You keep turning up.                  HELLO
GIOVANNI: I have a proposition.                               ASK
GIOVANNI: Walk it with me, out to the VERMILION side?         quest line
> Yes
GIOVANNI: A wise decision.                                    YES
  (the walk runs as in scene 2; at TR 60 his best three are
   DUGTRIO, PERSIAN, and RHYHORN)
GIOVANNI: That's the VERMILION side. We made it through.      done line
GIOVANNI: Impressive. I rarely have cause to say that.        PRAISE
  (the player picks a POKéMON on the storage screen;
   GIOVANNI teaches it the first move in his pool it can
   learn and doesn't know yet)
GIOVANNI: Go. We will meet again.                             BYE
```

A lesson uses `PRAISE` and no `GIFT`. His counter is now 4, and his next
entry, the PROTECTOR, waits for world progress 95, so quests with him
until 11 badges pay the fallback. The quest adds 10 points (50 + 10 = 60),
which reaches Close. Talking to him again during this placement:

```text
GIOVANNI: {PLAYER}. You have earned my trust. Do not waste    CLOSE
          it.
GIOVANNI: Ah, PERSIAN. The only one who never disappoints me. QUIRK
GIOVANNI: Go. We will meet again.                             BYE
```

## Worked example: Celadon Game Corner

**Tags.** Region Kanto; no theme types; not elite; no hometown; activity
gamble; setting public; capacity 1; quest One on one, framed as a bet. Map
`CeladonCity_GameCorner_hns`. The standing tile is tile (12, 11), the
walkable tile at the south end of the east bank of slot machines (the
machines fill x 12-13, y 6-10); the buddy stands beside it at (13, 11). Both
tiles are free of collision and of the room's existing objects.

**Quest.** The haunt authors its own One on one lines
([One on one](#one-on-one)):

| Line | Text |
| --- | --- |
| Quest line | "One POKéMON each, winner takes the pot. Your best against {ACE}?" |
| Done line (win) | "Jackpot! You cleaned out the house." |
| Loss line | "The house wins this time. Come back for a rematch." |

`YES` runs the trainer's `YES`, then the player picks one POKéMON on the
choose-party screen limited to one, and the trainer sends their signature ace
alone at its current stage, the one `{ACE}` just named. A win is the done
line, `PRAISE`, the next reward-pool entry through `GIFT`, and `BYE`, worth
+10 friendship as a completed quest (not as a first win). A loss is the
loss line and `BYE`: no penalty, no coins, and the quest stays open this
placement. `NO` is the trainer's `NO`, as anywhere.

**Who's likely, and why.** With no theme and no hometown, only the activity
scores here, so the v0 score is 2 for a Gambler and 0 for everyone else
(no momentum lists gamble). The setting is public, so no aloof trainer is a
candidate. The Gamblers who reach Kanto are Lt. Surge and Blaine; Flannery
and Winona stay in Hoenn.

- **Lt. Surge and Blaine** are its regulars. Both score 2, the least a
  draw takes, so they weigh the same. On a new save and at 1 badge Blaine
  is out of reach (TR 37 and 43, more than 30 ahead), so the Game Corner
  is Surge's on 97% to 98% of its open days and empty on the rest, when an
  earlier haunt drew him that day. From 2 badges they split it about
  evenly. It is open on about 17% of days (18% from 8 badges)
  ([days](#days-badges-and-placement)).
- **Giovanni** is a Brawler, so v0 gives him 0 here, under the 2 a draw
  takes, and he never lands here. The pull the design wants, the Game
  Corner as the old Rocket hideout's front and a gambling or business
  angle, needs a trainer-level affinity that v0 lacks and waits for the
  routine design.
- **Erika** is Celadon's own Gym Leader, but the Game Corner carries no
  hometown tag, and as a Hexer (lie low) gambling isn't her thing: 0
  points, and she never lands here. Keeping her out by design rather than
  by luck is for the routine design.
Blaine is no traveller and Cinnabar is far away, which should make him
rare here, but v0 has no distance; that also waits for the routine design.

**Lt. Surge, at Met** (1 badge, world progress 10). The Game Corner is
open today, and with Blaine still out of reach Surge is its only draw. The player's one badge is Surge's, and that first win (+10)
made him Met. His TR is 40 and his team level 25, so his signature Raichu
(slot 1) steps down to PIKACHU (Raichu needs Lv 30): `{ACE}` says PIKACHU,
and PIKACHU, Lv 25, is what he sends. He greets with `AGAIN`:

```text
LT. SURGE: Hey, kid! You again! Starting to grow on me, ya    AGAIN
           know!
LT. SURGE: Listen up, soldier!                                ASK
LT. SURGE: One POKéMON each, winner takes the pot. Your best  quest line
           against PIKACHU?
> Yes
LT. SURGE: Now that's a soldier!                              YES
  (the player picks one POKéMON on the choose-party screen,
   limited to one; LT. SURGE sends PIKACHU, Lv 25, alone,
   and it faints)
LT. SURGE: Jackpot! You cleaned out the house.                done line
LT. SURGE: Ahaha! You're the real deal, kid! Outstanding!     PRAISE
LT. SURGE: Supply drop, kid: one MAGNET! Use it well!         GIFT
LT. SURGE: Dismissed, kid! Stay sharp!                        BYE
```

MAGNET is the first entry of his
[pool](notable-haunt-reward-pools.md#lt-surge) (from world progress
0). The quest adds 10 points (10 + 10 = 20), which crosses the Friend
threshold, so he hands over his number with the one system line
[Notable trainers](notable-trainers.md#friendship) describes.
Talking to him again during this placement:

```text
LT. SURGE: Hey, kid! {PLAYER}! Still standing? Good!          HELLO
LT. SURGE: ELECTRIC POKéMON saved me in the war! PIKACHU      QUIRK
           never lets me forget.
LT. SURGE: Dismissed, kid! Stay sharp!                        BYE
```

His buddy is slot 1 too, so the `QUIRK` names PIKACHU until his team level
reaches 30, at 3 badges, where it says RAICHU.

**Blaine, a Stranger: a loss, then a win** (4 badges, world progress 40).
The Game Corner is open, and its draw falls on Blaine. The player hasn't been to Cinnabar, so he is
a Stranger, and his reward counter is 0. His TR is 61, so his fame
threshold is `min(80, 61 − 10) = 51`, above the player's TR 40. His team
level is 30, and his signature Magmortar (slot 1) steps down below Lv 45 to
MAGMAR, so `{ACE}` says MAGMAR. He greets with `MEET`:

```text
BLAINE: Hah! I am BLAINE! Quizmaster and red-hot Fire         MEET
        trainer!
BLAINE: Hey, kid, hear me out.                                ASK
BLAINE: One POKéMON each, winner takes the pot. Your best     quest line
        against MAGMAR?
> Yes
BLAINE: Hah! Now you're talking! Hah!                         YES
  (the player picks one POKéMON; BLAINE sends MAGMAR,
   Lv 30, alone, and the player's POKéMON faints)
BLAINE: The house wins this time. Come back for a rematch.    loss line
BLAINE: Hah! Better have BURN HEAL next time!                 BYE
```

The claim bit stays clear, his counter stays at 0, and no points change.
He has introduced himself, so the next talk greets with `AGAIN` and
proposes the bet again:

```text
BLAINE: Hah! Back again! You're getting to be a familiar      AGAIN
        face!
BLAINE: Hey, kid, hear me out.                                ASK
BLAINE: One POKéMON each, winner takes the pot. Your best     quest line
        against MAGMAR?
> Yes
BLAINE: Hah! Now you're talking! Hah!                         YES
  (this time the player's POKéMON wins)
BLAINE: Jackpot! You cleaned out the house.                   done line
BLAINE: Hah! You've got fire! Now that's hot stuff!           PRAISE
BLAINE: Your prize for a correct answer: BURN HEAL! Hah!      GIFT
BLAINE: Hah! Better have BURN HEAL next time!                 BYE
```

BURN HEAL is the first entry of Blaine's
[pool](notable-haunt-reward-pools.md#blaine): the pool follows the trainer,
whichever haunt he is at, so his next quest here or at the Cinnabar shore
pays CHARCOAL. The quest adds 10 points (0 + 10 = 10), so he is now Met.
His `GIFT` speaks of a correct answer, true to the quizmaster, though here
it pays a bet.

**What this example shows.** The public setting keeps every aloof trainer
out before any score is read, so the aloof filter works on setting alone. A
haunt with no theme and no hometown draws its trainers by activity alone,
here gamble from the Gambler play style, and the reasons the design wants
beyond that (Giovanni's history, Erika's distaste, Blaine's distance) are
left to the routine design rather than faked with tags. One on one is a
battle quest whose loss is harmless: no blackout, no money, no penalty, and
the proposal comes back at the next talk, while the win pays like any other
quest. Capacity 1 indoors means one trainer at one standing tile beside the slot
machines, with room for the buddy and nothing else in the way.

## Worked example: Cerulean Cape

**Tags.** Region Kanto; theme Water; not elite; hometown Cerulean;
activities relax and sightsee (trainers come to unwind by the sea or take
in the view); setting remote; capacity 1; quest Lost something. Map
`Route25_hns`, the cape at the east end of Route 25, past Bill's house
(door warp at (85, 13)). The cape proper is the fenced clifftop at x
97-100, y 12-19, reached by the steps at (98-99, 21-22) from the lower path
(y 23). The standing tile is (100, 14), near the cape's north-east corner;
the buddy stands beside it at (99, 14). Both tiles are free of collision
and of the map's objects, clear of the Suicune scene's tiles ((99, 12),
(98, 14), and its triggers on y 16) and of the story date's (100, 17) and
(100, 18).

**Lost spots**, in authored order, each checked against the map's
collision:

| # | Spot | Tile | Found from | Hint |
| ---: | --- | --- | --- | --- |
| 0 | The grass inside the cape's west fence | (97, 18), walkable | (97, 17), (98, 18), or (97, 19) | "near the fence" |
| 1 | The cliff foot at the east end of the lower path, where the cape's rock meets the sea | (102, 22), rock | (102, 23), facing north | "by the rocks" |
| 2 | The south bank of the pond in front of Bill's house | (84, 22), walkable | (83, 22), (85, 22), or (84, 23) | "by the pond" |

There is no bench outside Bill's house, so the third spot uses the pond,
the landmark in front of the house (x 78-91, y 19-21). The active spot is
the placed trainer's catalog position mod 3
([Lost something](#lost-something)): Misty (position 1) hides it by the
rocks, Lorelei (position 9) near the fence.

**Quest.** The haunt authors:

| Line | Text |
| --- | --- |
| Quest line | "Something valuable went missing around here, {HINT}. Find it?" |
| Done line | "That's the one. Good eyes." |

`YES` gives the trainer's `YES` and `BYE`, and arms the active spot. Facing
it and pressing A finds the keepsake; the Dowsing Machine, if the player has
it, responds near it. The next talk is the greeting, the done line,
`PRAISE`, the next reward-pool entry through `GIFT`, and `BYE`, worth +10
friendship. `NO` is the trainer's `NO` and `BYE`. The search survives
leaving Route 25 and coming back, and expires when the Cape's placement
changes.

**Who's likely, and why.** The setting is remote but the Cape is not elite,
so no aloof trainer is a candidate. Scores at 2 badges (world progress 20;
placeholder weights; momentum from the explorer's growth curves):

| Trainer | Theme | Style | Momentum | Hometown | Score |
| --- | ---: | ---: | ---: | ---: | ---: |
| Misty | 4 (Starmie, Water) | 2 (Field marshal) | 1 (settled) | 3 | 10 |
| Lorelei | 4 (Lapras, Water) | 0 (Sweeper) | 0 (rising) | 0 | 4 |
| Will | 2 (Slowbro, Water) | 2 (Field marshal) | 0 (rising) | 0 | 4 |
| Brock | 0 | 2 (Field marshal) | 0 (rising) | 0 | 2 |

Everyone else scores 0 or 1, a settled trainer's 1 for relax and
sightsee, too little to be drawn. At 2 badges Lorelei (TR 57) and Will
(TR 58) are more than 30 above the player's 20, so they are out of reach
([candidates](#candidates)), and the draw weighs Misty's 100 against
Brock's 4. The Cape is open on about 17% of days
([days](#days-badges-and-placement)); on its open days:

- **Misty** is the iconic pairing: her hometown, her Water theme, and a
  Field marshal's sightsee, plus relax while she is settled. HGSS puts her
  on the cape, on the date that HNS keeps at (100, 17) during the Power
  Plant story, and HNS's own Misty cameo stood on Route 25 at (81, 17),
  just west of Bill's house ("I love the sunset here!"). She scores 10
  while settled and 9 while rising (from 5 badges until near the end),
  which, squared, makes her the Cape's regular: 73% to 80% of its open
  days from 2 badges through 4, 53% to 74% from 5. On the other days an earlier
  haunt in the day's fill order has drawn her first, or the draw fell on
  someone else. She is never here while she is in an accepted event
  lineup or is the partner, nor while her Route 25 date is on
  ([candidates](#candidates)). These shares assume the date is over by 2
  badges, as it is once the player has beaten her at Cerulean; before
  it, Brock holds 79% to 82% of the Cape's open days, and on the rest no
  candidate is left and the Cape stays empty.
- **Lorelei** has Water/Ice aces (Lapras, Cloyster), is from Kanto, and is
  not aloof, so the Cape scores her 4 or 5 on theme and momentum; as a
  Sweeper her play style adds nothing. She is within reach from 5 badges
  and then holds it on 16% to 25% of its open days.
- **Will** scores 4 too and joins at 6 badges, with 13% to 22%.
- **Brock** takes the rest on his Field marshal's sightsee: 17% to 20%
  from 2 badges through 4, 5% or less after.

What v0 can't say waits for the routine design: a pull that keeps Misty at
her own Cape rather than another Water or sightseeing haunt, the sunset
hour the HNS cameo loved, and a reason beyond theme for Lorelei to be
here. These counts follow the v0 weights and the current Kanto list, and
move with them.

**Misty, a Friend** (2 badges, world progress 20). The Cape is open today,
and its draw falls on Misty. At 1 badge the player found her at the Pewter
Museum on one of its open days and took her quiz there (+10,
MYSTIC WATER, the first entry of her
[pool](notable-haunt-reward-pools.md#misty)); since then they beat her at
Cerulean (+10), so she is a Friend (20 points), and her reward counter is
1. Her lost spot is by the rocks. Her TR is 30 and her team level 19, so
her buddy, slot 2 (Golduck, offset −2), is Lv 17 and steps down to PSYDUCK
(Golduck needs Lv 33); `{BUDDY}` says PSYDUCK until 11 badges. She greets
with `HELLO`:

```text
MISTY: Hey, {PLAYER}! Took you long enough!                   HELLO
MISTY: Okay, listen up!                                       ASK
MISTY: Something valuable went missing around here, by the    quest line
       rocks. Find it?
> Yes
MISTY: Now that's what I like to hear!                        YES
MISTY: See ya! ...PSYDUCK, get back in your ball! Not again!  BYE
```

The lost spot is armed. Leaving for Cerulean and coming back changes nothing;
the player searches the rocky corner below the cape:

```text
  (the player walks down the steps to the lower path, faces
   the rock at (102, 22) from (102, 23), and presses A)
HAUNT: {PLAYER} found the lost keepsake!
```

Talking to Misty again:

```text
MISTY: Hey, {PLAYER}! Took you long enough!                   HELLO
MISTY: That's the one. Good eyes.                             done line
MISTY: Wow, not bad! You'd almost make a decent Water         PRAISE
       trainer!
MISTY: Take this PEARL! Don't say I never gave you anything!  GIFT
MISTY: See ya! ...PSYDUCK, get back in your ball! Not again!  BYE
```

PEARL is the second entry of her pool (from world progress 0). The quest
adds 10 points (20 + 10 = 30), and she stays a Friend; from now on every
talk this placement is `HELLO`, her `QUIRK`, and `BYE`.

**Lorelei, a Stranger: no, then yes** (5 badges, world progress 50). The
Cape is open today, and, now that Lorelei is within reach, its draw falls
on her (about one open day in five at 5 badges). The player has never met her, so she is a Stranger, and
her reward counter is 0. Her TR is 77, so her fame threshold is
`min(80, 77 − 10) = 67`, above the player's TR 50. Her lost spot is near
the fence. Her buddy is slot 1, Lapras, which never evolves, so `{BUDDY}`
is always LAPRAS. She greets with `MEET`, and the player declines first:

```text
LORELEI: I am LORELEI. No one can best me with icy POKéMON.   MEET
LORELEI: Hmph. I have something to say.                       ASK
LORELEI: Something valuable went missing around here, near    quest line
         the fence. Find it?
> No
LORELEI: Pity. I'll find someone else.                        NO
LORELEI: Come along, LAPRAS. Until next time.                 BYE
```

Declining arms nothing and costs nothing. She has introduced herself, so
the next talk greets with `AGAIN`
([acquaintance](notable-story-continuity.md#1-acquaintance)) and
proposes again:

```text
LORELEI: Ah, you again. I am beginning to know you.           AGAIN
LORELEI: Hmph. I have something to say.                       ASK
LORELEI: Something valuable went missing around here, near    quest line
         the fence. Find it?
> Yes
LORELEI: Good. I expected nothing less.                       YES
LORELEI: Come along, LAPRAS. Until next time.                 BYE
```

The player searches inside the cape's west fence, then talks to her:

```text
  (the player faces the grass at (97, 18), inside the west
   fence, and presses A)
HAUNT: {PLAYER} found the lost keepsake!
LORELEI: Ah, you again. I am beginning to know you.           AGAIN
LORELEI: That's the one. Good eyes.                           done line
LORELEI: Impressive. You kept your cool. I respect that.      PRAISE
LORELEI: Take this NEVER-MELT ICE. Consider it a cool         GIFT
         reward.
LORELEI: Come along, LAPRAS. Until next time.                 BYE
```

NEVER-MELT ICE is the first entry of Lorelei's
[pool](notable-haunt-reward-pools.md#lorelei) (from world progress
0). Her next entry, a lesson, opened at world progress 45, so her next
quest anywhere teaches a move. The quest adds 10 points (0 + 10 = 10), and
she is now Met.

**What this example shows.** Exploration is the quest: the proposal points
at a place, the player walks the cape and its lower path looking for it,
and the Dowsing Machine helps, with no battle at all. The lost spot comes from
the placement, so Misty always hides it by the rocks and Lorelei near the
fence, and the search waits while the player comes and goes. A hometown
pull and a theme pull compete for one haunt: Misty brings both, so the
draw makes her the regular, and Lorelei, on theme alone, and Will turn up
on some days once they are within reach. And it is
the calmest mood in the list: remote, relax and sightsee, a clifftop by
the sea, where the quest is a stroll.

## Worked example: Pewter Museum

**Tags.** Region Kanto; theme Rock; not elite; hometown Pewter; activities
study and sightsee (trainers come to read up on fossils or just look
around); setting public; capacity 1; quest Quiz. Map
`PewterCity_Museum_1F_hns`. The fossil displays are two glass cases at x
3-6 on y 4 and y 7, each with a "Bones of an ancient dragon POKéMON" sign at
(4, 4) and (4, 7). The standing tile is (7, 4), the walkable tile at the east
end of the upper case; the buddy stands beside it at (8, 4). Both tiles are
free of collision and of the room's objects, and they block neither the
signs' reading tiles ((4, 3), (4, 5), (4, 6), (4, 8)) nor the way from the
doors at (14, 9) and (22, 9) to the stairs at (8, 8).

**Quest.** The Museum uses the shared [Quiz](#quiz) lines:

| Line | Text |
| --- | --- |
| Quest line | "Three questions on type matchups. Think you can answer them?" |
| Done line | "All correct. You really know your stuff." |
| Loss line | "Not quite. Brush up and try again." |

`YES` gives the trainer's `YES` and three questions on their aces at their
current stages. All three right is the done line, `PRAISE`, the next
reward-pool entry through `GIFT`, and `BYE`, worth +10 friendship; a wrong
answer is the loss line and `BYE`, with no penalty, and the quiz stays open
this placement. `NO` is the trainer's `NO`, as anywhere.

**Who's likely, and why.** The setting is public, so no aloof trainer is a
candidate. That keeps out Steven, who collects rare stones and would love
the fossils, and never comes. Scores at 2 badges (world progress 20;
placeholder weights; momentum from the explorer's growth curves):

| Trainer | Theme | Style | Momentum | Hometown | Score |
| --- | ---: | ---: | ---: | ---: | ---: |
| Brock | 2 (Aerodactyl, Rock) | 2 (Field marshal) | 0 (rising) | 3 | 7 |
| Giovanni | 4 (Rhyperior, Rock) | 0 (Brawler) | 1 (settled) | 0 | 5 |
| Misty | 0 | 2 (Field marshal) | 1 (settled) | 0 | 3 |
| Blue | 0 | 2 (Tactician) | 0 (rising) | 0 | 2 |
| Will | 0 | 2 (Field marshal) | 0 (rising) | 0 | 2 |

Everyone else scores 0 or 1. Study and sightsee are both play-style
activities (study for Bombers, Field marshals, and Tacticians; sightsee for
Field marshals), so the Museum draws on style more than most haunts. It
is open on about 19% of days ([days](#days-badges-and-placement)); on its
open days:

- **Brock** is the home fit: Pewter is his hometown, Aerodactyl gives the
  Rock theme (his signature Steelix is Steel/Ground), and as a Field marshal
  studying is his routine. He scores 7 while rising and 8 while settled, the
  Museum's best. Before his badge he is at his Gym a few streets away, so he
  isn't placed here ([candidates](#candidates)); from 1 badge he holds it on
  48% to 60% of its open days. On the rest, an earlier haunt in the day's
  [fill](#fill) order has drawn him, most often Viridian City (Ground and
  sightsee, where his Steelix scores 4 on theme), or the draw fell on
  someone else.
- **Giovanni** scores 5 on Rhyperior's Rock type and holds it on 53% of
  its open days on a new save, with Brock away, and 20% to 34% after.
- **Misty** holds it on 19% on a new save and 4% to 13% after, on her Field
  marshal style and a settled trainer's sightsee.
- **Blue** is Oak's grandson, and the play-style table already maps his
  Tactician style to study, so the Museum scores him 2 with no Rock ace at
  all. He holds it on 28% of its open days on a new save and 5% to 9%
  after, and Will, within reach from 6 badges, on 5% to 11%.
- **Blaine** is a scientist, and his Gym's quiz machines (RBY/FRLG) make
  him a natural quizmaster, but as a Gambler with Fire aces he scores 0, or
  1 while settled, under the 2 a draw takes, and never lands here; that Cinnabar is far away and he
  doesn't travel isn't modelled.

What v0 can't say waits for the routine design: distance from home for
Blaine, a scholarly pull for Blue beyond his play style, and a pull that
keeps Brock at his own town's museum rather than Viridian City. These
counts follow the v0 weights and the current Kanto list, and move with
them.

**Brock, a Friend** (2 badges, world progress 20). The Museum is open
today, and its draw falls on Brock. The player beat him at Pewter for
their first badge (+10), and on an open day at 1 badge he held the Museum
and the player took his quiz (+10, PEWTER CRUNCHIES, the first entry of
his [pool](notable-haunt-reward-pools.md#brock)); the Museum has closed
and reopened since, so the claim bit cleared. He is a Friend (20 points), and his reward counter is 1. His TR is 35
and his team level 22, and his team of three is ONIX, GEODUDE, and ZUBAT:
his Aerodactyl slot hasn't joined yet, so his only ace on the team is his
signature Steelix, stepped down to ONIX (Lv 22; Steelix needs Lv 35). All
three questions are about ONIX (Rock/Ground), one per template, following
the [generation rules](#quiz):

| # | Template | Correct | Options (multiplier against ONIX) |
| ---: | --- | --- | --- |
| 1 | weakness | FIGHTING | NORMAL (0.5), FIGHTING (2), FLYING (0.5), POISON (0.25) |
| 2 | resistance | NORMAL | NORMAL (0.5), FIGHTING (2), GROUND (2), STEEL (2) |
| 3 | immunity | ELECTRIC | FIGHTING (2), GROUND (2), STEEL (2), ELECTRIC (0) |

Water and Grass hit ONIX four times over, but Fighting comes first in
chart order, so it is the answer. These are the same three questions he
asked at 1 badge, since his ace was ONIX then too. He greets with
`HELLO`:

```text
BROCK: Hey, {PLAYER}! Good to see you. Eating well, I hope?   HELLO
BROCK: Hey, I've got an idea.                                 ASK
BROCK: Three questions on type matchups. Think you can        quest line
       answer them?
> Yes
BROCK: Great! That's the spirit!                              YES
BROCK: What type hits ONIX super effectively?                 question 1
  [NORMAL / FIGHTING / FLYING / POISON]
> FIGHTING
BROCK: What does ONIX's type resist?                          question 2
  [NORMAL / FIGHTING / GROUND / STEEL]
> NORMAL
BROCK: Which move type can't touch ONIX?                      question 3
  [FIGHTING / GROUND / STEEL / ELECTRIC]
> ELECTRIC
BROCK: All correct. You really know your stuff.               done line
BROCK: Nicely done! That's rock-hard willpower if I ever saw  PRAISE
       it.
BROCK: Take this HARD STONE. A good breeder always shares     GIFT
       supplies.
BROCK: Take care! And keep your POKéMON well fed!             BYE
```

HARD STONE is the second entry of his pool (from world progress 0). The
quest adds 10 points (20 + 10 = 30), and he stays a Friend. The questions
teach the matchups of the ONIX the player just faced at his Gym.

**Blue at Met: a wrong answer, then all right** (8 badges, world progress
80). The Museum is open, and its draw falls on Blue (about one open day
in sixteen at 8 badges). The player beat him once in a rival battle (+10), so he is
Met, and his reward counter is 0. His TR is 90 and his team level 39, and
his full team of six has three aces: ARCANINE (slot 6), KADABRA (slot 3;
Alakazam needs Lv 42), and his signature UMBREON (slot 1). In battle order,
aces last in reverse slot order, they are ARCANINE, KADABRA, and UMBREON,
one question each, each on its own preferred template:

| # | Ace | Template | Correct | Options (multiplier) |
| ---: | --- | --- | --- | --- |
| 1 | ARCANINE (Fire) | weakness | GROUND | GROUND (2), BUG (0.5), STEEL (0.5), FIRE (0.5) |
| 2 | KADABRA (Psychic) | resistance | FIGHTING | FIGHTING (0.5), BUG (2), GHOST (2), DARK (2) |
| 3 | UMBREON (Dark) | immunity | PSYCHIC | FIGHTING (2), BUG (2), PSYCHIC (0), FAIRY (2) |

Ground comes before Rock and Water in chart order, so it answers question
1. He greets with `AGAIN`, and the player slips on question 2:

```text
BLUE: Oh, you again. Keep this up and I'll remember you!      AGAIN
BLUE: Hey, {PLAYER}. A second?                                ASK
BLUE: Three questions on type matchups. Think you can answer  quest line
      them?
> Yes
BLUE: Heh, knew you'd say yes!                                YES
BLUE: What type hits ARCANINE super effectively?              question 1
  [GROUND / BUG / STEEL / FIRE]
> GROUND
BLUE: What does KADABRA's type resist?                        question 2
  [FIGHTING / BUG / GHOST / DARK]
> DARK
BLUE: Not quite. Brush up and try again.                      loss line
BLUE: Smell ya later!                                         BYE
```

No penalty and no change: the claim bit stays clear, his counter stays at
0, and no points change. The next talk asks the same questions, since his
stages haven't changed:

```text
BLUE: Oh, you again. Keep this up and I'll remember you!      AGAIN
BLUE: Hey, {PLAYER}. A second?                                ASK
BLUE: Three questions on type matchups. Think you can answer  quest line
      them?
> Yes
BLUE: Heh, knew you'd say yes!                                YES
BLUE: What type hits ARCANINE super effectively?              question 1
  [GROUND / BUG / STEEL / FIRE]
> GROUND
BLUE: What does KADABRA's type resist?                        question 2
  [FIGHTING / BUG / GHOST / DARK]
> FIGHTING
BLUE: Which move type can't touch UMBREON?                    question 3
  [FIGHTING / BUG / PSYCHIC / FAIRY]
> PSYCHIC
BLUE: All correct. You really know your stuff.                done line
BLUE: Not bad! ...For someone who isn't me, anyway.           PRAISE
BLUE: Take this SILK SCARF. Gramps says I should share. Ugh.  GIFT
BLUE: Smell ya later!                                         BYE
```

SILK SCARF is the first entry of Blue's
[pool](notable-haunt-reward-pools.md#blue) (from world progress
0); his next, BLACK GLASSES, is open too (from world progress 20). The quest
adds 10 points (10 + 10 = 20), which crosses the Friend threshold, so he
hands over his number.

**What this example shows.** Knowledge is the challenge: the quiz is about
the POKéMON the trainer actually uses right now, so it teaches the matchups
the player will need against them, and it changes as their team grows:
Brock's is all ONIX early, Blue's covers three different aces late.
Studying is a routine step, drawn from play style: Brock comes for his
hometown and Rock theme, but Blue comes on his Tactician style alone, the
Museum as the home of Oak's grandson, with no Rock ace at all. A public,
indoor place keeps every aloof trainer out before any score is read, which
is why Steven, the one trainer who would travel for fossils, never visits.

## Worked example: Viridian Forest

**Tags.** Region Kanto; themes Bug and Grass; not elite; no hometown;
activities study and sightsee (trainers come to watch the forest's bugs or
just wander it); setting remote; capacity 1; quest Catch me one, `{LOCAL}`
PIKACHU. Map `ViridianForest_hns`. The standing tile is (39, 53) on the
strip of short grass (x 39-40, y 50-57) that runs through the tall-grass
clearing south of the forest's centre (x 25-42, y 49-60); the buddy stands
beside it at (40, 53). Both tiles are free of collision and of the map's
objects, outside every wandering trainer's range and clear of the Pichu
scene triggers. HNS's Bugsy cameo stood at (37, 30), on the path north of
the clearing ("I came to KANTO to look for BUG-TYPE POKéMON").

**Quest.** PIKACHU is on the forest's own
[land table](kanto-encounter-tables.md#viridian-forest), day
and night, among Caterpie, Weedle, Paras, Pidgey, and the night's Spinarak,
Venonat, and Hoothoot. It fills slots 7 and 9, worth 5% and 4% of land
encounters, so 9%: about one encounter in eleven in the clearing's grass,
at the forest's Road level. The haunt authors:

| Line | Text |
| --- | --- |
| Quest line | "A wild {LOCAL} lives around here. Catch one and show me?" |
| Done line | "That's a fine one. Thanks for showing me." |

`YES` gives the trainer's `YES` and `BYE`. The next talk with a PIKACHU in
the party or the boxes opens the storage screen with everything else
dimmed; showing it plays the done line, `PRAISE`, the next reward-pool
entry through `GIFT`, and `BYE`, worth +10 friendship, and the player keeps
the PIKACHU. With none to show, it is `NOT_READY` and `BYE`. `NO` is the
trainer's `NO`. The quest stays open all placement.

**Who's likely, and why.** The setting is remote but the forest is not
elite, so no aloof trainer is a candidate. Scores at 1 badge (world
progress 10; placeholder weights; momentum from the explorer's growth
curves):

| Trainer | Theme | Style | Momentum | Score |
| --- | ---: | ---: | ---: | ---: |
| Bugsy | 4 (Scizor, Bug) | 0 (Sweeper) | 1 (settled) | 5 |
| Erika | 4 (Vileplume, Grass) | 0 (Hexer) | 0 (rising) | 4 |
| Janine | 4 (Venomoth, Bug) | 0 (Hexer) | 0 (rising) | 4 |
| Misty | 0 | 2 (Field marshal) | 1 (settled) | 3 |

Brock, Blue, and Will score 2 on study or sightsee; everyone else 0 or 1,
too little to be drawn. The forest is open on about 18% of days
([days](#days-badges-and-placement)); on its open days:

- **Bugsy** is a Johto traveller with Bug aces (Scizor and Heracross), and
  the HNS cameo put him here. He holds it on 20% to 35% of its open
  days, more often than anyone from 1 to 12 badges; after that he and Janine
  trade the lead.
- **Erika** has Grass aces (Vileplume and Victreebel) and is from Kanto.
  She holds it on 18% to 26%.
- **Janine**'s Venomoth scores the same as Erika, and she holds it on 22%
  to 36%.
- **Misty, Brock, and Blue** take the rest, 4% to 12% each, and Will
  joins at 6 badges.

What v0 can't say waits for the routine design: Bugsy's research trip as a
reason to prefer the forest over any Bug-friendly haunt, Erika's taste for
gardens over a wild wood, and why Janine, Kanto's other Bug user, would
come. These counts follow the v0 weights and the current Kanto list, and
move with them.

**Bugsy, a Stranger** (1 badge, world progress 10). The forest is open
today, and its draw falls on Bugsy, its likeliest host. The player hasn't met him. His TR
is 26 and his team level 17, so his fame threshold is
`min(80, 26 − 10) = 16`, above the player's TR 10, and his buddy, slot 1
(Scizor), steps down to SCYTHER (Scizor needs Lv 40). He greets with
`MEET`:

```text
BUGSY: I'm BUGSY! I never lose when it comes to Bug           MEET
       POKéMON!
BUGSY: Oh! Hey, hey, wait a second!                           ASK
BUGSY: A wild PIKACHU lives around here. Catch one and show   quest line
       me?
> Yes
BUGSY: Yes! Science thanks you! I do, too!                    YES
BUGSY: Bye! If you spot a rare bug, tell me first!            BYE
```

The player walks into the clearing's tall grass and catches a PIKACHU
(about one encounter in eleven), then talks to him again. He has
introduced himself, so he greets with `AGAIN`
([acquaintance](notable-story-continuity.md#1-acquaintance)):

```text
BUGSY: Hi again! I'm starting to learn your habits. For       AGAIN
       research!
  (the storage screen opens over the party and boxes, with
   everything but PIKACHU dimmed; the player picks the
   PIKACHU, which stays in the party)
BUGSY: That's a fine one. Thanks for showing me.              done line
BUGSY: Wow! That was amazing! Can I write it down?            PRAISE
BUGSY: Take this SILVER POWDER! I found it during my          GIFT
       research.
BUGSY: Bye! If you spot a rare bug, tell me first!            BYE
```

SILVER POWDER is the first entry of his
[pool](notable-haunt-reward-pools.md#bugsy) (from world progress
0). The quest adds 10 points (0 + 10 = 10), and he is now Met. Talking to
him again during this placement:

```text
BUGSY: Hi again! I'm starting to learn your habits. For       AGAIN
       research!
BUGSY: I measure SCYTHER every day. For research! It hates    QUIRK
       that.
BUGSY: Bye! If you spot a rare bug, tell me first!            BYE
```

His buddy is slot 1, so the `QUIRK` names SCYTHER until his team level
reaches 40, at 16 badges.

**Erika at Met** (5 badges, world progress 50). The forest is open again,
and its draw falls on Erika. The player beat her at Celadon
(+10), so she is Met, and her reward counter is 0. The PIKACHU caught for
Bugsy is in a box by now. She greets with `AGAIN`:

```text
ERIKA: Oh, hello again. I remember you. Please, relax a       AGAIN
       while.
ERIKA: Might I suggest something?                             ASK
ERIKA: A wild PIKACHU lives around here. Catch one and show   quest line
       me?
> Yes
ERIKA: How kind of you. Thank you ever so much.               YES
ERIKA: Farewell. Oh... I think I'll close my eyes a           BYE
       moment...
```

The asked bit is set. The next talk opens the storage screen at once:

```text
ERIKA: Oh, hello again. I remember you. Please, relax a       AGAIN
       while.
  (the storage screen opens; the player picks the PIKACHU
   in box 2, which stays there)
ERIKA: That's a fine one. Thanks for showing me.              done line
ERIKA: Oh my, how splendid! You have a gardener's patience.   PRAISE
ERIKA: Please accept this ROSE INCENSE. A small gift, but     GIFT
       sincere.
ERIKA: Farewell. Oh... I think I'll close my eyes a           BYE
       moment...
```

ROSE INCENSE is the first entry of Erika's
[pool](notable-haunt-reward-pools.md#erika) (from world progress
0). The quest adds 10 points (10 + 10 = 20), which crosses the Friend
threshold, so she hands over her number. A player
with no PIKACHU would have heard her `NOT_READY` instead ("Perhaps not
yet. Patience helps flowers bloom, too.") and could come back after
catching one.

**What this example shows.** Catching is the challenge: the ask sends the
player into the grass for a species they may not have yet, which pushes
the POKéDEX along, and they keep what they catch. The species comes from
the haunt's own wild table, so the ask always fits the place and never
asks for something that doesn't live there. The forest is a traveller's
natural home: Bugsy, from Johto, turns up where the HNS cameo had
him, on theme alone. And it gives the player a reason to linger in an
early area, and to come back to it later with a new trainer in the
clearing.

With this example, the worked haunts cover the first five quest types: Walk
with me (Diglett's Cave), One on one (Celadon Game Corner), Lost something
(Cerulean Cape), Quiz (Pewter Museum), and Catch me one (Viridian Forest);
Route 1 adds Bring me, Viridian City Courier, and the Lavender Soul House
Egg sitting, the Saffron Fighting Dojo Swap battle, and the Cinnabar shore
Trade. The League plaza adds Handicap, and Johto's
[National Park](#worked-example-national-park) Wanted.

## Worked example: Route 1

**Tags.** Region Kanto; themes Normal and Flying; not elite; no hometown;
activity train (trainers come to run their POKéMON on the open road);
setting public; capacity 1; quest Bring me, kind healing. Map `Route1_hns`.
The standing tile is (26, 34), on the sand just north of the grass gap
(x 24-25, y 36-39) where Route 1 meets Pallet Town, so a player coming up
from Pallet walks straight past it. It is free of collision and of the
map's objects (the nearest, Schoolboy Danny and the mart clerk, stand at
(20, 27) and (18, 28)).

**Quest.** The road is where trainers run their POKéMON, and running them
all day uses up potions: the ask is small enough for a beginner to help
with, and fits a trainer of any strength. The haunt uses the
[Bring me](#bring-me) proposal and authors its done line:

| Line | Text |
| --- | --- |
| Quest line | "Got a healing item on you? Bring me one." |
| Done line | "Thanks. Training out here is hard on my team." |

The kind is healing, the Medicine pocket's `ITEM_TYPE_HEALTH_RECOVERY`
items, from POTION and FRESH WATER up to REVIVE and SACRED ASH; status
cures such as ANTIDOTE are not healing items. The Viridian City mart, one
route north, sells POTIONS, and the player can give the cheapest they
hold.

**Who's likely, and why.** Scores at 2 badges (world progress 20;
placeholder weights; momentum from the explorer's growth curves):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Drake | 4 (Salamence, Flying) | 2 (Sweeper) | 1 (rising) | 7 | out of reach |
| Will | 4 (Xatu, Flying) | 0 (Field marshal) | 1 (rising) | 5 | out of reach |
| Giovanni | 2 (Persian, Normal) | 2 (Brawler) | 0 (settled) | 4 | 16 |
| Brock | 2 (Aerodactyl, Flying) | 0 (Field marshal) | 1 (rising) | 3 | 9 |
| Janine | 2 (Crobat, Flying) | 0 (Hexer) | 1 (rising) | 3 | 9 |
| Misty | 2 (Gyarados, Flying) | 0 (Field marshal) | 0 (settled) | 2 | 4 |
| Bugsy | 0 | 2 (Sweeper) | 0 (settled) | 2 | 4 |
| Brawly | 0 | 2 (Brawler) | 0 (settled) | 2 | 4 |

Lorelei and Bruno (3 each) are out of reach too, and everyone else scores
under 2. Drake fits the route best, but his TR 59 is more than 30 above
the player's 20 ([candidates](#candidates)), so on a new save and through
4 badges the route belongs to the Gym Leaders and the younger travellers.
It is open on about 17% of days (18% from 8 badges), one in six
([days](#days-badges-and-placement)); on its open days:

- **Giovanni** holds it most often: 40% on a new save, 32% to 35% from 1
  to 4 badges.
- **Janine, Brock, Bugsy, Brawly, and Misty** share the rest, 2% to 20%
  each, and Bruno joins at 4 badges.
- **Drake** takes over at 5 badges, once within reach, with 28% to 39%,
  and **Will** joins at 6 with 11% to 19%. Giovanni stays at 10% to 18%.

No haunt opens on day 1 ([days](#days-badges-and-placement)), so no one
waits here for a player just leaving Pallet; the route's first open days
are days 4, 5, 10, and 12.

The scenes below follow one save through the route.

**Scene 1: Janine, a Stranger** (2 badges, world progress 20, day 10).
The route is open today, and its draw falls on Janine (9 of 46). Her TR
is 45, so her fame threshold, `min(80, 45 − 10) = 35`, is above the
player's TR 20, and she introduces herself:

```text
JANINE: I'm JANINE, daughter of KOGA, and a ninja in          MEET
        training!
JANINE: Hee hee! Psst, psst!                                  ASK
JANINE: Got a healing item on you? Bring me one.              quest line
> Yes
JANINE: Thank you! Father would call that honorable.          YES
  (the Bag opens on the Medicine pocket; the player picks
   an ANTIDOTE)
That's not a healing item.                                    system line
  (the screen stays open; the player picks a POTION, and
   one POTION leaves the Bag)
JANINE: Thanks. Training out here is hard on my team.         done line
JANINE: Amazing! Father would be impressed. I am, too!        PRAISE
JANINE: Take this POISON BARB. A ninja's gift, straight from  GIFT
        the shadows!
JANINE: Farewell! *Poof!* ...I'm still working on that part.  BYE
```

POISON BARB is the first entry of her
[pool](notable-haunt-reward-pools.md#janine) (from world progress 0). The
quest adds 10 points (0 + 10 = 10), so she is Met. Talking to her again
today is the greeting, `QUIRK`, and `BYE`:

```text
JANINE: Fufufu! You again! I'm starting to see through you!   AGAIN
JANINE: Sorry to disappoint you... I'm only joking! It's      QUIRK
        really me!
JANINE: Farewell! *Poof!* ...I'm still working on that part.  BYE
```

**Scene 2: the next day** (day 11). The route is closed: nobody stands at
(26, 34), and the road to Viridian is just a road. Bugsy is in Viridian
Forest today, and Brock in Viridian City.

**Scene 3: Janine again, and an empty Bag** (day 12). The route opens
again, and the draw falls on Janine a second time. The day between left
the haunt empty, so this is a new placement: the claim bit cleared, and
the quest is open. She is Met, so she greets with `AGAIN`. The player used
their last POTION in Viridian Forest:

```text
JANINE: Fufufu! You again! I'm starting to see through you!   AGAIN
JANINE: Hee hee! Psst, psst!                                  ASK
JANINE: Got a healing item on you? Bring me one.              quest line
> Yes
JANINE: Thank you! Father would call that honorable.          YES
JANINE: Not yet! Even a ninja has to train first.             NOT_READY
JANINE: Farewell! *Poof!* ...I'm still working on that part.  BYE
```

The Bag doesn't open, and nothing changes. The player walks up to the
Viridian City mart, buys a POTION, and comes back the same day; the next
talk proposes again, and this time the POTION goes over:

```text
JANINE: Thanks. Training out here is hard on my team.         done line
JANINE: Amazing! Father would be impressed. I am, too!        PRAISE
JANINE: Take this SMOKE BALL. A ninja's gift, straight from   GIFT
        the shadows!
JANINE: Farewell! *Poof!* ...I'm still working on that part.  BYE
```

SMOKE BALL is her second entry. The quest adds 10 points (10 + 10 = 20),
which crosses the Friend threshold, so she hands over her number. Had the
route stayed open with Janine through day 11, the claim would have carried
over, and every talk on days 11 and 12 would have been the greeting and
`QUIRK` alone. A quest
pays at most once a day at a haunt, and only on the days it is open.

**Scene 4: Drake, a Stranger** (5 badges, world progress 50, day 22). At
TR 79 Drake is now within 30 of the player, and the route's draw falls on
him (49 of 119). His fame
threshold, `min(80, 79 − 10) = 69`, is above the player's TR 50, so he
introduces himself:

```text
DRAKE: I am DRAKE. I raise dragons. Do you know what that     MEET
       takes?
DRAKE: Hmph. Listen.                                          ASK
DRAKE: Got a healing item on you? Bring me one.               quest line
> Yes
DRAKE: Good. That took virtue.                                YES
  (the player picks a SUPER POTION)
DRAKE: Thanks. Training out here is hard on my team.          done line
DRAKE: Superb! You have earned my respect.                    PRAISE
DRAKE: Take this DRAGON FANG. A worthy trainer should have    GIFT
       it.
DRAKE: Go. And keep your heart strong.                        BYE
```

DRAGON FANG is the first entry of his
[pool](notable-haunt-reward-pools.md#drake), and the quest makes him Met
(10 points). An Elite Four member grinding his dragons on the first road
of Kanto runs through potions like anyone else.

**What this example shows.** Route 1 is the first stretch of road out of
Pallet, and nothing is guaranteed there: on most days it is just a route,
and on some a trainer is out training and short of potions. The ask is
one cheap item, so it suits the first route and costs a new player almost
nothing, and the reward is the trainer's early pool entry, matched to the
player's progress by the [reach band](#candidates). It is the first worked
[Bring me](#bring-me) haunt: a wrong pick refused on the Bag screen, a Bag
with nothing to give answered with `NOT_READY`, and the quest open until
the item comes. And it shows how claims follow the day: a haunt that
closes and reopens, even with the same trainer, offers its quest again.

## Worked example: Viridian City

**Tags.** Region Kanto; theme Ground; not elite; no hometown; activity
sightsee (trainers stop to look round the evergreen town at Kanto's
crossroads); setting public; capacity 1; quest Courier. Map
`ViridianCity_hns`. The standing tile is (22, 28), on the sand at the
north-west corner of the crossroads, where the road from Route 2 meets the
roads to Route 1 and Route 22, so a player passing through in any direction
walks by it. It is free of collision and of the map's objects (the
nearest, the Youngster at (27, 30) and the lamp at (22, 25)), and well
away from the Gym door at (43, 14), with the locked-door trigger at
(43, 15) and Blue's story object at (42, 15).

**Quest.** Viridian is where roads cross, and where the story hands the
player Oak's parcel, so a trainer passing through asks a traveller heading
on to drop a parcel off with a friend: an errand any trainer might ask of
anyone going the same way, not a call for help. The haunt uses the
[Courier](#courier) proposal, which names the recipient and their current
haunt; the recipient pays when the player meets them, anywhere.

**No hometown.** Viridian is Giovanni's home, and only his, but he is
never placed here (the [story](#design-rules) keeps his Gym shut while he
is away, and after his departure he stays out of sight at home), so a
hometown tag would pull no one. The haunt has none.

**Who's likely, and why.** Scores at 1 badge (world progress 10;
placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Brock | 4 (Steelix, Ground) | 2 (Field marshal) | 0 (rising) | 6 | 36 |
| Misty | 0 | 2 (Field marshal) | 1 (settled) | 3 | 9 |
| Drake | 2 (Flygon, Ground) | 0 (Sweeper) | 0 (rising) | 2 | out of reach |
| Will | 0 | 2 (Field marshal) | 0 (rising) | 2 | out of reach |

Bugsy and Brawly score 1 on a settled trainer's sightsee, under the 2 a
draw takes. Pewter is two maps away, past Route 2, so Brock isn't kept from
Viridian before his badge ([candidates](#candidates)). The town is open on
about 17% of days (18% from 8 badges); on its open days:

- **Brock** holds it most often: his signature Steelix gives the Ground
  theme, and a Field marshal sightsees. 76% on a new save, 67% to 72%
  from 1 to 4 badges, 55% to 73% after.
- **Misty** takes most of the rest on her Field marshal style: 20% to 29%
  through 4 badges, 5% to 14% after.
- **Drake** joins at 5 badges, once within reach, with 10% to 22%, and
  **Will** at 6, with 9% to 20%.
- On 1% to 5% of its open days through 4 badges, an earlier haunt in the
  day's [fill](#fill) order has drawn both Brock and Misty, and no one is
  left; the town stands empty.

The scenes below follow one save through two parcels.

**Scene 1: Misty, a parcel for the mountain** (1 badge, world progress 10,
day 6). The town is open today, and Misty is its only candidate left (9 of
9): Brock was drawn first, at the Safari Zone. She is a Stranger: her TR
is 29, so her fame threshold, `min(80, 29 − 10) = 19`, is above the
player's TR 10, and she introduces herself. The player has no S.S. Ticket
yet, so only a trainer placed in Kanto or on Sevii can be named ([the
recipient](#the-recipient)): Brock at the Safari Zone, Giovanni at Mt.
Moon outside, and Lt. Surge at Cape Brink, all three from Kanto, like
Misty. The region list, counting from the first trainer after Misty in
catalog order, is Lt. Surge, Giovanni, and Brock, and its entry `10 mod 3
= 1` is Giovanni.

```text
MISTY: I'm MISTY! My policy? An all-out offensive with Water  MEET
       types!
MISTY: Okay, listen up!                                       ASK
MISTY: Could you take this to GIOVANNI? Last I heard, they    quest line
       were around MT. MOON OUTSIDE.
> Yes
MISTY: Now that's what I like to hear!                        YES
{PLAYER} received the PARCEL.                                 system line
MISTY: See ya! ...PSYDUCK, get back in your ball! Not again!  BYE
```

The haunt's claim bit is set, with no reward and no friendship yet: both
wait for the delivery. Talking to Misty again today, the parcel is
active, so there is no parcel to give: `AGAIN`, `QUIRK`, and `BYE`.

**Scene 2: Giovanni, a delivery** (the same day). The player heads back
through Pewter, along Route 3 and up through Mt. Moon, and finds Giovanni
on the summit at his standing tile. He is a Stranger: his TR is 24, so
his fame threshold, `min(80, 24 − 10) = 14`, is above the player's TR 10,
and he introduces himself before the delivery takes the place of his own
proposal:

```text
GIOVANNI: I am GIOVANNI. Remember the name. Others have       MEET
          learned to.
GIOVANNI: A parcel from MISTY? For me? Thank you!             delivery
GIOVANNI: Impressive. I rarely have cause to say that.        PRAISE
GIOVANNI: Take this NUGGET. Consider it a loan, not a         GIFT
          kindness.
GIOVANNI: Go. We will meet again.                             BYE
```

NUGGET is the first entry of his
[pool](notable-haunt-reward-pools.md#giovanni); his reward counter moves,
Misty's doesn't. The delivery adds 10 points to each, so both are Met
(10). The PARCEL is gone, and the courier is settled. Talking to Giovanni
again, the summit's own quest
([Lost something](#worked-example-mt-moon-outside)) is open: the delivery
never touches his haunt's claim bit.

**Scene 3: Brock, a parcel that goes cold** (3 badges, world progress 30,
day 21). The town is open, and Brock is its only candidate left (36 of
36): Misty was drawn first, at the Vermilion harbour. The player beat him
at Pewter for their first badge (+10), so he is Met and greets with
`AGAIN`. The player has no S.S. Ticket yet, so only trainers placed in
Kanto or on Sevii count: the region list is Misty, Erika (at Cape Brink),
and Blaine (at the Game Corner), and `30 mod 3 = 0` gives Misty.

```text
BROCK: Oh, hi again! Still getting to know each other, huh?   AGAIN
BROCK: Hey, I've got an idea.                                 ASK
BROCK: Could you take this to MISTY? Last I heard, they were  quest line
       around VERMILION HARBOUR.
> Yes
BROCK: Great! That's the spirit!                              YES
{PLAYER} received the PARCEL.                                 system line
BROCK: Take care! And keep your POKéMON well fed!             BYE
```

The player doesn't get to Vermilion today. On day 22 Viridian is open
again with Brock, the same placement, so its claim stays set. But the
harbour's trainer changed (Lt. Surge holds it now), and it held the
recipient, so the trail bit cleared, and the first talk with Brock is the
[trail](#refreshing-the-trail). Misty is at the Route 34 Day-Care in Johto
today, and the trail names the haunt she holds, wherever it is:

```text
BROCK: Oh, hi again! Still getting to know each other, huh?   AGAIN
BROCK: Still got my parcel?                                   trail
BROCK: Last I heard, MISTY was around ROUTE 34 DAY-CARE.      trail
BROCK: Take care! And keep your POKéMON well fed!             BYE
```

The trail bit is set again, so the next talk is `AGAIN`, `QUIRK`, and
`BYE`. Nothing expires: the PARCEL waits in the Key Items pocket.

**Scene 4: Misty, at her cape** (day 23). Misty holds the Cerulean Cape
today (100 of 104). Her parcel on day 6 made her Met, and the player beat
her at Cerulean for their second badge (+10), so she reached 20, a Friend,
and her number was registered then. She greets with `HELLO`:

```text
MISTY: Hey, {PLAYER}! Took you long enough!                   HELLO
MISTY: A parcel from BROCK? For me? Thank you!                delivery
MISTY: Wow, not bad! You'd almost make a decent Water         PRAISE
       trainer!
MISTY: Take this MYSTIC WATER! Don't say I never gave you     GIFT
       anything!
MISTY: See ya! ...PSYDUCK, get back in your ball! Not again!  BYE
Registered BROCK's number in the POKéGEAR.                    system line
```

MYSTIC WATER is the first entry of her
[pool](notable-haunt-reward-pools.md#misty). Misty reaches 30, and Brock
20, a Friend, so his number is registered on the spot, though he is on a
Celadon rooftop today. The cape's own [Lost something](#worked-example-cerulean-cape)
quest is still open on her next talk.

**Scene 5: Drake, a parcel home** (5 badges, world progress 50, day 36).
Later in the same save, Drake, a Hoenn traveller, holds Viridian City (4
of 44), and the player holds the S.S. Ticket from Bill. Two other Hoenn
trainers are placed today, Roxanne at Granite Cave and Brawly at Mt.
Mortar, and the player has met no Hoenn leader, so no [home
Gym](#the-recipient) adds one. The region list, in catalog order after
Drake, is Roxanne and Brawly, and entry `50 mod 2 = 0` is Roxanne, at
Granite Cave. Drake's fame threshold, 69, is above the player's TR 50, so
he introduces himself:

```text
DRAKE: I am DRAKE. I raise dragons. Do you know what that     MEET
       takes?
DRAKE: Hmph. Listen.                                          ASK
DRAKE: Could you take this to ROXANNE? Last I heard, they     quest line
       were around GRANITE CAVE.
> Yes
DRAKE: Good. That took virtue.                                YES
{PLAYER} received the PARCEL.                                 system line
DRAKE: Go. And keep your heart strong.                        BYE
```

Granite Cave is on Dewford's island in Hoenn: the S.S. Aqua from Vermilion
reaches Slateport, and Dewford lies beyond. The player makes the trip
while Roxanne still holds the cave. Her TR is 44, so her fame threshold,
`min(80, 44 − 10) = 34`, is at or below the player's TR 50: she has heard
of them, and the delivery follows her greeting:

```text
ROXANNE: You're {PLAYER}? Your name is in all my notes!       HEARD
ROXANNE: A parcel from DRAKE? For me? Thank you!              delivery
ROXANNE: Wonderful! That was textbook-perfect!                PRAISE
ROXANNE: Take this HARD STONE. A reward for such a good       GIFT
         student!
ROXANNE: Goodbye! Don't forget to review your notes!          BYE
```

HARD STONE is the first entry of Roxanne's
[pool](notable-haunt-reward-pools.md#roxanne), and both trainers are now
Met (10 points). Had no Hoenn trainer been placed today, the region list
would have been the Hoenn Gym Leaders the player has met who are at home
in their Gyms, so a parcel can go home to a Gym; this player has met none,
so it would have fallen back to anyone placed. Had Roxanne moved on before
the player arrived, Drake's trail would have named her new place, and the
delivery would have worked there too: the parcel never pins her.

**What this example shows.** Viridian is the town every journey crosses,
so its quest is the one that sends the player on: a small errand, asked
the way Oak's parcel was, that pays when it lands. The parcel follows the
day's placement, not the map: it can land the same afternoon a forest
away, or wait days while the recipient drifts round Kanto, with the
sender's trail telling the player when the news has changed. The reward
comes from the recipient, at whatever haunt they hold, and both trainers
grow closer, so one parcel can make two friends. A traveller's parcel can
go home, to a trainer abroad or to a Gym Leader the player has met, which
gives the player a reason to sail. It is the first worked
[Courier](#courier) haunt.

## Worked example: Mt. Moon outside

**Tags.** Region Kanto; themes Rock and Fairy; not elite; no hometown;
activity sightsee (trainers climb up for the view from the top of Mt.
Moon: the white rock, and the CLEFAIRY that dance round it at night);
setting remote; capacity 1; quest Lost something. Map `MtMoon_Outside_hns`,
the open square on the mountain's top, reached through the cave from
Route 4 (cave doors at (32, 10) and (36, 22)). The standing
tile is (26, 15), on the lawn south of the shop (door at (22, 12)) and its
sign (26, 12). It is free of collision and of the map's objects, clear of
the night CLEFAIRY (all inside the fenced garden, x 7-19), the JIRACHI
event in the garden pond (13, 11), and the MOON STONE at (6, 24).

**Quest.** A trainer who climbed up to look round has dropped something
on the summit. It is a small favour any trainer might ask, strong or
weak, and it walks the player round the square. The haunt uses the
[Lost something](#lost-something) proposal and authors its done line and
two spots:

| Line | Text |
| --- | --- |
| Quest line | "Something valuable went missing around here, {HINT}. Find it?" |
| Done line | "That's it. I must have dropped it taking in the view." |

| # | Spot | Tile | Faced from | Hint |
| ---: | --- | --- | --- | --- |
| 0 | The flowers beside the white rock, at the top of the garden | (12, 5), walkable | (11, 5) or (12, 6) | "by the white rock" |
| 1 | The sand between the boulders at the foot of the square | (13, 24), walkable | (13, 23) or (14, 24) | "by the boulders" |

The white rock itself, (13, 5), keeps its own sign event, so the spot is
the tile beside it. Two spots, not three: with the active spot at the
trainer's catalog position mod 2, Brock and Will look by the white rock
and Giovanni and Misty by the boulders, so both spots get used; a third
would fall to none of the summit's regulars.

**Who's likely, and why.** Scores at 2 badges (world progress 20;
placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Giovanni | 4 (Rhyperior, Rock) | 0 (Brawler) | 1 (settled) | 5 | 25 |
| Brock | 2 (Aerodactyl, Rock) | 2 (Field marshal) | 0 (rising) | 4 | 16 |
| Misty | 0 | 2 (Field marshal) | 1 (settled) | 3 | 9 |
| Will | 2 (Gardevoir, Fairy) | 2 (Field marshal) | 0 (rising) | 4 | out of reach |

Everyone else scores 0 or 1. The summit is open on about 17% of days
([days](#days-badges-and-placement)); on its open days:

- **Giovanni** holds it most often at most badge counts: 44% on a new
  save, 38% to 54% from 1 to 4 badges, 30% to 49% after. Brock edges ahead
  at 8 to 10 badges and draws level at 16 and 17, and Will leads at 18, 19,
  and 24. His grunts are digging for fossils in the cave
  below; he says nothing of it, and nothing in his lines gives him away
  ([design rule 2](#design-rules)).
- **Brock** comes for Aerodactyl's Rock type and a Field marshal's
  sightsee: 41% on a new save, 20% to 39% after. Mt. Moon is on Route 4's
  side, away from Pewter, so he comes before his badge too.
- **Misty** holds it on 15% to 23% through 4 badges, 6% to 14% after.
- **Will** joins at 6 badges, once within reach, for Gardevoir's Fairy
  type and a Field marshal's sightsee: 27% to 37%, the summit's second or
  third host.

The scenes below follow one save.

**Scene 1: Giovanni, by the boulders** (2 badges, world progress 20, day
8). The summit is open, and its draw falls on Giovanni (25 of 50). His TR
is 24, so his fame threshold, `min(80, 24 − 10) = 14`, is at or below the
player's TR 20: he has heard of them. His catalog position is 7, and
`7 mod 2 = 1`, so the boulders are his spot.

```text
GIOVANNI: So. You are {PLAYER}. I have heard your name.       HEARD
          Often.
GIOVANNI: I have a proposition.                               ASK
GIOVANNI: Something valuable went missing around here, by     quest line
          the boulders. Find it?
> Yes
GIOVANNI: A wise decision.                                    YES
GIOVANNI: Go. We will meet again.                             BYE
```

The player goes down to the sand, faces (13, 24), and presses A:
"{PLAYER} found the lost keepsake!". Back at the lawn, he was introduced,
so he greets with `AGAIN`:

```text
GIOVANNI: You again. I am beginning to remember your face.    AGAIN
GIOVANNI: That's it. I must have dropped it taking in the     done line
          view.
GIOVANNI: Impressive. I rarely have cause to say that.        PRAISE
GIOVANNI: Take this NUGGET. Consider it a loan, not a         GIFT
          kindness.
GIOVANNI: Go. We will meet again.                             BYE
```

NUGGET is the first entry of his
[pool](notable-haunt-reward-pools.md#giovanni), and the quest makes him
Met (10 points). Talking to him again today is `AGAIN`, `QUIRK` ("Ah,
MEOWTH. The only one who never disappoints me."), and `BYE`.

**Scene 2: Brock, a search left open** (day 26). The summit is open with
Brock (16 of 50). The player beat him at Pewter (+10), so he is Met. His
catalog position is 0, so his spot is the white rock.

```text
BROCK: Oh, hi again! Still getting to know each other, huh?   AGAIN
BROCK: Hey, I've got an idea.                                 ASK
BROCK: Something valuable went missing around here, by the    quest line
       white rock. Find it?
> Yes
BROCK: Great! That's the spirit!                              YES
BROCK: Take care! And keep your POKéMON well fed!             BYE
```

The player leaves for Cerulean without looking. On day 27 the summit is
closed, so the placement changed: the search and the claim bit clear, and
whatever Brock lost there stays lost. Nothing is owed and nothing is
taken.

**Scene 3: Brock again, at night** (day 36). Brock holds the summit again,
a new placement, so the quest is open; a trainer placed at the same haunt
looks in the same spot, so it is the white rock again. The player says
yes, and it is night: the CLEFAIRY are out in the garden. The player climbs
the garden steps at (13, 7), walks round to (12, 6), faces the flowers by
the white rock, and finds the keepsake among the dancers.

```text
BROCK: Oh, hi again! Still getting to know each other, huh?   AGAIN
BROCK: That's it. I must have dropped it taking in the view.  done line
BROCK: Nicely done! That's rock-hard willpower if I ever saw  PRAISE
       it.
BROCK: Take this PEWTER CRUNCHIES. A good breeder always      GIFT
       shares supplies.
BROCK: Take care! And keep your POKéMON well fed!             BYE
Registered BROCK's number in the POKéGEAR.                    system line
```

PEWTER CRUNCHIES is the first entry of his
[pool](notable-haunt-reward-pools.md#brock), and the quest takes him to
20, a Friend.

**What this example shows.** A remote summit makes a natural place to lose
something: trainers come up for the view, and the search sends the player
round the whole square, from the white rock at the top of the garden to
the sand at its foot, past what the place is known for. The spot comes
from the trainer, so different regulars look in different places, and the
same trainer always looks in the same one. An unfinished search costs
nothing and simply lapses when the placement changes. And Giovanni,
standing over the mountain his grunts are digging, is a meeting that reads
one way now and another once the player knows who he is.

## Worked example: Rock Tunnel

**Tags.** Region Kanto; themes Rock and Fighting; not elite; no hometown;
activity train (trainers come to toughen up their POKéMON in the long dark
tunnel); setting remote; capacity 1; quest Walk with me. Maps
`RockTunnel_B1F_hns` and `RockTunnel_1F_hns`. Both of the tunnel's doors to
Route 10 are on B1F: the north one at (17, 2), towards Cerulean and the
Power Plant, and the south one at (18, 37), towards Lavender Town. The way
between them climbs to 1F and comes back down, through the warps between
the floors.

- **Start.** The standing tile is (19, 3), just inside the north door, to
  the side of the way in. It is free of collision and of the map's
  objects (the nearest is the breakable rock at (20, 2)).
- **Exit.** The south door's warp to `MAP_ROUTE10_HNS`, at (18, 37) on
  B1F.
- **Wrong exit.** The north door's warp to `MAP_ROUTE10_HNS`, at (17, 2)
  on B1F. The warps between the floors stay inside the quest maps.
- **Doable.** Neither floor needs Flash (`requires_flash` is false on
  both), and a path from the start to the exit, about 260 steps over both
  floors, passes none of the breakable rocks, so the walk needs no field
  move. The check reads collision and objects only, so the path's ledges
  need confirming when the walk is built.

| Line | Text |
| --- | --- |
| Quest line | "Walk it with me, out to the LAVENDER side?" |
| Done line | "The exit! That's the LAVENDER side. We made it through." |

The tunnel's [land tables](kanto-encounter-tables.md#rock-tunnel)
are Golbat, Graveler, Machoke, Onix, and Dunsparce, and on B1F Marowak,
Rhyhorn, and Kangaskhan by day, with Primeape by day and Haunter and
Misdreavus by night, and rare Hitmonchan, Hitmonlee, and Tyrogue: mostly a
Rock and Fighting crowd for the walk's tag battles.

**Who's likely, and why.** Scores at 2 badges (world progress 20;
placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Bruno | 4 (Machamp, Fighting) | 2 (Brawler) | 1 (rising) | 7 | out of reach |
| Giovanni | 4 (Rhyperior, Rock) | 2 (Brawler) | 0 (settled) | 6 | 36 |
| Brawly | 4 (Hariyama, Fighting) | 2 (Brawler) | 0 (settled) | 6 | 36 |
| Bugsy | 2 (Heracross, Fighting) | 2 (Sweeper) | 0 (settled) | 4 | 16 |
| Brock | 2 (Aerodactyl, Rock) | 0 (Field marshal) | 1 (rising) | 3 | 9 |
| Lorelei | 0 | 2 (Sweeper) | 1 (rising) | 3 | out of reach |
| Drake | 0 | 2 (Sweeper) | 1 (rising) | 3 | out of reach |

Bruno fits best, but his TR 56 is more than 30 above the player's 20 until 4
badges ([candidates](#candidates)). The tunnel is open on about 18% of days
(19% from 8 badges) ([days](#days-badges-and-placement)); on its open days:

- **Brawly**, Hoenn's Fighting Gym Leader on his travels, holds it most
  often through 3 badges: 39% to 40%. After that he holds it on 21% to 29%,
  about as often as Giovanni and Bruno. His Gym is a region away, so he
  travels before the player has his badge.
- **Giovanni** holds it on 32% to 35% through 4 badges, 20% to 29% after.
- **Bruno** joins at 4 badges, once within reach, with 18% to 30%: the
  Kanto Elite Four's own fighter, training in the dark.
- **Bugsy** takes 9% to 21%, **Brock** 3% to 9%, and from 5 badges
  **Drake** and **Lorelei** up to 7%.

The scenes below follow one save.

**Scene 1: Brawly, a walk at the player's pace** (2 badges, world progress
20, day 7). The tunnel is open, and its draw falls on Brawly (36 of 97).
His TR is 24, so his fame threshold, `min(80, 24 − 10) = 14`, is at or
below the player's TR 20: he has heard of them.

```text
BRAWLY: Dude, you're {PLAYER}? Everyone's buzzing about you!  HEARD
BRAWLY: Hey! Quick question!                                  ASK
BRAWLY: Walk it with me, out to the LAVENDER side?            quest line
> Yes
BRAWLY: Awesome! Totally righteous, dude!                     YES
```

Brawly follows the player down into B1F, up through 1F, and back down to
the south door:

```text
  (wild pairs, such as GRAVELER and MACHOKE, are tag battles,
   with BRAWLY's best three beside the player's first three; at
   TR 24 his team is two, SHROOMISH Lv 13 and MAKUHITA Lv 15)
```

His team is below the player's level cap of 20, so here the player
carries the walk, and Brawly is company in the dark more than help. At
the south door:

```text
BRAWLY: The exit! That's the LAVENDER side. We made it        done line
        through.
BRAWLY: Whoa! You made a much bigger splash than I expected!  PRAISE
BRAWLY: Take this BLACK BELT! Keep riding high!               GIFT
BRAWLY: Later! Stay stoked!                                   BYE
```

BLACK BELT is the first entry of his
[pool](notable-haunt-reward-pools.md#brawly), and the walk makes him Met
(10 points). Brawly is back at his standing tile at the north door; the
next talk there is `AGAIN`, `QUIRK` ("MAKUHITA and I train like we surf:
wipe out, get back up!"), and `BYE`.

**Scene 2: Bruno, a walk that nearly ends early** (5 badges, world
progress 50, day 8). The tunnel's draw falls on Bruno (49 of 199). His TR
is 68, so his fame threshold, `min(80, 68 − 10) = 58`, is above the
player's TR 50, and he introduces himself:

```text
BRUNO: I am BRUNO! I train with my POKéMON, body and soul!    MEET
BRUNO: Hey. Listen closely.                                   ASK
BRUNO: Walk it with me, out to the LAVENDER side?             quest line
> Yes
BRUNO: Hoo hah! A true fighter's answer!                      YES
```

His team is five at level 32. His best three, the last three of his
battle order, are HITMONTOP (Lv 30) and his aces HITMONLEE and MACHOKE
(Lv 32), about four levels above the player's cap of 28: a partner who
pulls his weight, not one who carries the walk. Low on POKéMON after a
long fight on 1F, the player turns back for the north door:

```text
Giving up on the walk?                                        system line
> No
```

The player is stepped back one tile, and the walk goes on. Had they
answered Yes, Bruno's `NO` ("Hmph. A fighter knows his limits. I respect
that.") would have ended the walk with no reward, and Bruno would be back
at the north door with the quest still open. They push on to the south
door instead:

```text
BRUNO: The exit! That's the LAVENDER side. We made it         done line
       through.
BRUNO: Hoo hah! Superior power! You've earned my respect!     PRAISE
BRUNO: Take this BLACK BELT. Use it to grow even stronger!    GIFT
BRUNO: Train hard! Hoo hah!                                   BYE
```

BLACK BELT is the first entry of Bruno's
[pool](notable-haunt-reward-pools.md#bruno) as well, and he is Met.

**What this example shows.** Rock Tunnel is long and dark, and a fighter
training there asks the player to come along, so every wild pair on the
way is fought side by side. The partner matches the meeting: early on a
travelling Gym Leader no stronger than the player, later an Elite Four
member a few levels ahead, never one who walks the player through. The
walk is checked to be doable with no field move. A wrong exit asks before
it ends anything, and giving up costs nothing but the reward.

## Worked example: Power Plant

**Tags.** Region Kanto; theme Electric; not elite; no hometown; activity
study (trainers come to look over the plant's machinery); setting remote;
capacity 1; quest Catch me one, VOLTORB. Maps
`Route10_PowerPlantEntrance_hns` and `PowerPlant_Frlg`. The entrance hall is
the working plant, with its staff, its manager, and the Machine Part story;
the old generating hall behind it is the FRLG Power Plant, which a worker in
the entrance hall offers to take the player into
([Power Plant old generating hall](frlg-kanto-power-plant.md)),
with no badge or story state needed. The player arrives at (5, 36).

The standing tile is (8, 36) in the old hall, two steps east of the arrival
tile and off the way north, so the trainer is the first thing a player
sees inside. It is free of collision and of the hall's objects, and clear of
the exit triggers at (4, 37) to (6, 37). The haunt stands nowhere in the
entrance hall, so it never shares a room with the manager's Machine Part
scenes, and nothing in its lines speaks of the plant's state
([design rule 2](#design-rules)).

**Quest.** A trainer studying the old machinery asks to see the POKéMON
that live off it. VOLTORB fills two of the hall's
[land slots](kanto-encounter-tables.md#power-plant) (slot 2,
20%, and slot 4, 10%, VOLTORB–ELECTRODE), so one turns up within a few
encounters, and the hall is open at every world progress. The haunt uses
the [Catch me one](#catch-me-one) proposal and done line:

| Line | Text |
| --- | --- |
| Quest line | "A wild VOLTORB lives around here. Catch one and show me?" |
| Done line | "That's a fine one. Thanks for showing me." |

The hall's two Electrode decoys, item balls at (30, 38) and (36, 5), stay
as they are: a player hunting VOLTORB may find an ELECTRODE first, which
doesn't count, since Catch me one takes the species itself.

**Who's likely, and why.** Scores at 3 badges (world progress 30;
placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Lt. Surge | 4 (Raichu, Electric) | 0 (Gambler) | 0 (rising) | 4 | 16 |
| Brock | 0 | 2 (Field marshal) | 0 (rising) | 2 | 4 |
| Misty | 0 | 2 (Field marshal) | 0 (settled) | 2 | 4 |
| Blue | 0 | 2 (Tactician) | 0 (rising) | 2 | 4 |
| Will | 0 | 2 (Field marshal) | 0 (rising) | 2 | out of reach |

Studying is a play-style activity (Bombers, Field marshals, and
Tacticians), and momentum never adds it, so only Lt. Surge's theme lifts
anyone above 2. The plant is open on about 18% of days
([days](#days-badges-and-placement)); on its open days:

- **Lt. Surge** holds it most often: 58% to 61% through 4 badges, 48% to
  57% after. Route 10 is far from Vermilion, so he comes before his badge
  too.
- **Blue, Brock, and Misty** share most of the rest, 10% to 17% each, and
  **Will** joins at 6 badges with up to 14%.

Early on the plant opens rarely: days 2, 33, 37, and 40 are its first
four open days.

**Scene 1: Lt. Surge, a soldier's errand** (3 badges, world progress 30,
day 37). The plant is open, and its draw falls on Lt. Surge (16 of 28).
The player beat him at Vermilion for their third badge (+10), so he is Met.
The player asks the worker to see the old hall and arrives beside him:

```text
LT. SURGE: Hey, kid! You again! Starting to grow on me, ya    AGAIN
           know!
LT. SURGE: Listen up, soldier!                                ASK
LT. SURGE: A wild VOLTORB lives around here. Catch one and    quest line
           show me?
> Yes
LT. SURGE: Now that's a soldier!                              YES
LT. SURGE: Dismissed, kid! Stay sharp!                        BYE
```

The player works north into the hall, opens the item ball at (30, 38), and
it is an ELECTRODE: a fight, but not the one asked for. A few steps of
floor later a wild VOLTORB appears, and the player catches it. Back at
(8, 36), the asked bit is set, so the talk opens the storage screen with
everything but VOLTORB dimmed:

```text
LT. SURGE: Hey, kid! You again! Starting to grow on me, ya    AGAIN
           know!
  (the storage screen; the player picks the VOLTORB)
LT. SURGE: That's a fine one. Thanks for showing me.          done line
LT. SURGE: Ahaha! You're the real deal, kid! Outstanding!     PRAISE
LT. SURGE: Supply drop, kid: one MAGNET! Use it well!         GIFT
LT. SURGE: Dismissed, kid! Stay sharp!                        BYE
Registered LT. SURGE's number in the POKéGEAR.                system line
```

The VOLTORB stays with the player. MAGNET is the first entry of his
[pool](notable-haunt-reward-pools.md#lt-surge), and the quest takes him to
20 points, a Friend. Lt. Surge keeps a VOLTORB of his own, his slot 2.

**Scene 2: Lt. Surge again, a gated entry** (day 40). The plant was
closed on days 38 and 39, so day 40 is a new placement with Lt. Surge
again: the claim and asked bits cleared, and the quest is open. He is a
Friend, so he greets with `HELLO`. The player says yes, and the VOLTORB
from scene 1, now in a box, counts at once: the next talk opens the
storage screen, and the player picks it. His next entry is a lesson,
gated at world progress 40, and the player is at 30. Entries come
strictly in order, so he pays the fallback, prize money for a win over him
right now, named by a system line in place of `GIFT`, and his reward
counter stays at 1. The quest adds 10 points (30).

**What this example shows.** A place with its own story going on can
still host a haunt, if the haunt stands apart from it: here the haunt is
in the old hall, away from the manager and the Machine Part, so the
trainer never stands in the middle of the plant's trouble. Catch me one
asks for the species itself, so the hall's ELECTRODE decoys are a joke at
the hunter's expense rather than a shortcut, and a POKéMON caught once
counts again at a later placement. And a gated entry is never skipped:
the quest pays the fallback until the lesson opens.

## Worked example: Lavender Soul House

**Tags.** Region Kanto; theme Ghost; not elite; no hometown; activity lie
low (trainers come for somewhere quiet, out of the way); setting public;
capacity 1; quest Egg sitting. Map `LavenderTown_SoulHouse_hns`, Lavender's
chapel, which holds memorials moved from Pokémon Tower and its own
mourners ([Pokémon Tower](frlg-kanto-pokemon-tower.md)). The
standing tile is (14, 9), at the back of the chapel beside the east
memorial statue, reached up the centre aisle. It is free of collision and
of the chapel's objects: the Clefairy mourner at (11, 11), the girl at
(13, 13), the teacher at (8, 15), and the old woman at (15, 15). It plays
no part in the Tower story: Mr. Fuji's Soul House actor is absent during
the incident and moves to his house after the rescue, and the haunt's
lines say nothing of either ([design rule 2](#design-rules)).

**Quest.** A trainer who came to the chapel for some quiet asks the player
to look after an egg: a new life in a house of memorials, and a favour of
trust that any trainer might ask. The haunt uses the
[Egg sitting](#egg-sitting) proposal, "Could you hold on to this egg for a
while?", which mentions no hatching and no keeping. A quiz, the catalog's
first idea, was dropped: a test is the wrong ask in a place of mourning
([design rule 1](#design-rules)).

**Who's likely, and why.** Scores at 3 badges (world progress 30;
placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Erika | 0 | 2 (Hexer) | 0 (rising) | 2 | 4 |
| Janine | 0 | 2 (Hexer) | 0 (rising) | 2 | 4 |

The Ghost theme pulls no one: Agatha is aloof and never visits a public
haunt, and Morty doesn't travel. Lying low is the Hexer's activity, so the
chapel is Erika's and Janine's. It is open on about 17% of days
([days](#days-badges-and-placement)), and on its open days Erika holds it
on 50% to 55% and Janine on 45% to 50%; on under 1% both were drawn
earlier that day and it stands empty. Neither's Gym is near Lavender, so
both come before their badges.

**The eggs.** Each trainer's egg is their highest-numbered filler slot,
walked back to what breeding would give ([the egg](#the-egg)):

| Trainer | Slot 6 | Egg | Egg cycles | Steps to hatch | Egg move from the pool |
| --- | --- | --- | ---: | ---: | --- |
| Erika | Bellossom | ODDISH | 20 | about 5,400 | SYNTHESIS (her pool's first Oddish egg move) |
| Janine | Muk | GRIMER | 20 | about 5,400 | none: no move in her pool is a Grimer egg move |

The scenes below follow one save.

**Scene 1: Erika, an egg in the chapel** (3 badges, world progress 30,
day 37). The chapel is open, and its draw falls on Erika (4 of 8). Her TR
is 51, so her fame threshold, `min(80, 51 − 10) = 41`, is above the
player's TR 30, and she introduces herself:

```text
ERIKA: Pleased to meet you. I am ERIKA. I teach flower        MEET
       arranging.
ERIKA: Might I suggest something?                             ASK
ERIKA: Could you hold on to this egg for a while?             quest line
> Yes
ERIKA: How kind of you. Thank you ever so much.               YES
{PLAYER} received an EGG.                                     system line
ERIKA: Farewell. Oh... I think I'll close my eyes a moment... BYE
```

The claim bit is set, with no reward and no friendship yet: both wait for
the hatching. Erika now has an outstanding egg, and the haunt's follow-up
bit is set, so this meeting never asks after it. Talking to her again
today is `AGAIN`, `QUIRK` ("Mm... zzz... Oh! Pardon me. I must have dozed
off."), and `BYE`; so is day 38, when she holds the chapel again in the
same placement.

**Scene 2: Erika in the forest, the egg not yet hatched** (day 43). Erika
holds Viridian Forest. It is a new meeting at another haunt, so the
follow-up takes the place of the forest's proposal. The player has walked
about 3,000 steps with the egg in the party:

```text
ERIKA: Oh, hello again. I remember you. Please, relax a       AGAIN
       while.
ERIKA: Still holding on to my egg?                            follow-up
ERIKA: Thanks for keeping it safe. Could you hold on to it a  still an egg
       little longer?
> Yes
ERIKA: How kind of you. Thank you ever so much.               YES
ERIKA: Farewell. Oh... I think I'll close my eyes a moment... BYE
```

The next talk is the forest's own
[Catch me one](#worked-example-viridian-forest).

**Scene 3: the hatching** (day 47). A few thousand steps later the egg
hatches into ODDISH, Lv 1, knowing SYNTHESIS. Erika is at the Safari Zone
today, and the hatched follow-up plays at the first talk:

```text
ERIKA: Oh, hello again. I remember you. Please, relax a       AGAIN
       while.
ERIKA: Still holding on to my egg?                            follow-up
ERIKA: It hatched?! ...It's already attached to you. Keep it. hatched
       It belongs with you now.
ERIKA: Oh my, how splendid! You have a gardener's patience.   PRAISE
ERIKA: Please accept this ROSE INCENSE. A small gift, but     GIFT
       sincere.
ERIKA: Farewell. Oh... I think I'll close my eyes a moment... BYE
```

This is the first line that says the player keeps the hatchling. ROSE
INCENSE is the first entry of her
[pool](notable-haunt-reward-pools.md#erika), and the quest makes her Met
(10 points). Her egg is settled, so a later Egg sitting quest gives her
second egg.

**Scene 4: Janine, an egg that went away** (day 49). Janine holds the
chapel (4 of 8), introduces herself (her fame threshold, 45, is above the
player's 30), and gives her GRIMER egg the same way. Before it hatches,
the player trades the egg to a friend over a link. On day 59 Janine holds
the chapel again: a new placement, so the follow-up bit is clear, and
neither the egg nor a hatchling can be found:

```text
JANINE: Fufufu! You again! I'm starting to see through you!   AGAIN
JANINE: Still holding on to my egg?                           follow-up
{PLAYER} explained what happened...                           system line
JANINE: ...You WHAT?!                                         gone
JANINE: ...Well. I hope it's in good hands, wherever it is.   gone
JANINE: Farewell! *Poof!* ...I'm still working on that part.  BYE
```

The egg is settled with no reward, no friendship change, and no penalty.
The claim bit is clear in this placement, so the next talk proposes
again, and a yes gives her second egg.

**What this example shows.** The ask suits the room: in a chapel, the
quest is a quiet favour of trust, not a test. Egg sitting spans meetings:
the egg is given at one haunt and settled at whichever haunt the trainer
holds when the player next meets them, so it travels with the day's
placement as Courier's parcel does. It pays only once the egg hatches,
and says so only then. An egg that goes away costs the player nothing but
the reward, and the trainer takes it with a sigh.

## Worked example: Vermilion harbour

**Tags.** Region Kanto; themes Water and Electric; not elite; hometown
Vermilion; activity sightsee; setting public; capacity 1; quest
[Walk with me, by sea](#by-sea). Maps `VermilionCity_PortOutside_hns`, the
harbour pier, and `VermilionCity_PortInside_hns`, the berth where the S.S.
Aqua docks by day and the S.S. Anne by night
([S.S. ferries](ss-ferries.md#at-a-dock-port)). Their next stops
from Vermilion are Slateport (Hoenn) and One Island (Sevii). The standing
tile is (16, 8) on the pier, two steps up from the berth's door at
(15, 10) and beside the walkway, clear of the fisherman at (22, 6). The
wrong exit is the pier's north edge into Vermilion City. The catalog's
first idea, Catch me one: CHINCHOU, was dropped for the one quest that
uses what only a port has: the boats.

**Quest.** "I'm catching the next boat out. Come along?" An invitation,
which reads true from a Gym Leader on shore leave and from a traveller
heading home ([design rule 1](#design-rules)). The walk ends at whichever
port the boarded ship reaches next, so the player lands in a new region
with a friend beside them and a reward in hand. It is offered only while a
ship in service is at the berth and the player holds the S.S. Ticket
([design rule 5](#design-rules)).

**Who's likely, and why.** Scores at 3 badges (world progress 30;
placeholder weights):

| Trainer | Theme | Style | Momentum | Hometown | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Misty | 4 (Starmie, Water) | 2 (Field marshal) | 1 (settled) | 0 | 7 | 49 |
| Lt. Surge | 4 (Raichu, Electric) | 0 (Gambler) | 0 (rising) | 3 | 7 | 49 |
| Lorelei | 4 (Lapras, Water) | 0 (Sweeper) | 0 (rising) | 0 | 4 | out of reach |
| Will | 2 (Slowbro, Water) | 2 (Field marshal) | 0 (rising) | 0 | 4 | out of reach |
| Brock | 0 | 2 (Field marshal) | 0 (rising) | 0 | 2 | 4 |

The harbour is open on 18% to 19% of days
([days](#days-badges-and-placement)); on its open days:

- **Misty** holds it on 69% to 70% before 3 badges, 39% to 41% at 3 and 4,
  and 20% to 30% after. **Brock** takes 24% to 26% early, then 2% to 5%.
- **Lt. Surge** is kept off his own harbour until his badge
  ([qualifier 5](#candidates)), then holds it on 54% to 56% at 3 and 4
  badges and 40% to 48% after.
- **Lorelei** joins at 5 badges (11% to 19%) and **Will** at 6 (up to
  15%).
- On a new save and early on, 5% to 6% of open days find it empty, when
  everyone drawable was drawn elsewhere first.

**Scene 1: Lt. Surge, shore leave to Slateport** (3 badges, world progress
30, day 13, by day). The harbour is open, and its draw falls on Lt. Surge
(49 of 102). The player beat him at Vermilion for their third badge (+10),
so he is Met, and they got the S.S. Ticket from Bill. The S.S. Aqua is at
the berth:

```text
LT. SURGE: Hey, kid! You again! Starting to grow on me, ya    AGAIN
           know!
LT. SURGE: Listen up, soldier!                                ASK
LT. SURGE: I'm catching the next boat out. Come along?        quest line
> Yes
LT. SURGE: Now that's a soldier!                              YES
```

Lt. Surge follows the player down the pier and into the berth. The sailor
says "Welcome aboard the S.S. Aqua, next stop Slateport.", and both walk
aboard. Once the Aqua casts off, the player talks to Lt. Surge, who
offers his cabin: "Sleep until we reach Slateport?" They sleep, and wake
as the Aqua arrives 6 hours later. Stepping off at Slateport ends the walk:

```text
LT. SURGE: Here we are! Thanks for the company. Go on, have a done line
           look around.
LT. SURGE: Ahaha! You're the real deal, kid! Outstanding!     PRAISE
LT. SURGE: Supply drop, kid: one MAGNET! Use it well!         GIFT
LT. SURGE: Dismissed, kid! Stay sharp!                        BYE
Registered LT. SURGE's number in the POKéGEAR.                system line
```

MAGNET is the first entry of his
[pool](notable-haunt-reward-pools.md#lt-surge), and the quest makes him a
Friend (20 points). The player is in Hoenn, free to look around or sail
straight back; Lt. Surge is back on his pier.

**Scene 2: Misty, by night to One Island** (day 21). Misty holds the
harbour (49 of 102); the player beat her for their second badge, so she is
Met. Before the S.S. Anne adventure ends with the captain's reward, the
Anne at the berth by night isn't in service, and a talk would be `AGAIN`,
`QUIRK`, and `BYE` until the Aqua came in at 8:00. This player has
finished it, so at 21:00 the Anne is in service:

```text
MISTY: Oh, it's you again. Fine, I guess I'm getting used to  AGAIN
       you.
MISTY: Okay, listen up!                                       ASK
MISTY: I'm catching the next boat out. Come along?            quest line
> Yes
MISTY: Now that's what I like to hear!                        YES
```

Aboard the Anne, still in port, the player has second thoughts and heads
for the exit:

```text
Giving up on the walk?                                        system line
> No
```

They are stepped back aboard. The Anne casts off for One Island, and past
midnight day 22 begins at sea. Day 22 draws Lt. Surge for the harbour
(49 of 102), but the saved placement holds Misty while she walks, so she
stays beside the player, and Lt. Surge takes the pier once the walk ends.
At One Island the launch takes them ashore:

```text
MISTY: Here we are! Thanks for the company. Go on, have a     done line
       look around.
MISTY: Wow, not bad! You'd almost make a decent Water         PRAISE
       trainer!
MISTY: Take this MYSTIC WATER! Don't say I never gave you     GIFT
       anything!
MISTY: See ya! ...PSYDUCK, get back in your ball! Not again!  BYE
Registered MISTY's number in the POKéGEAR.                    system line
```

MYSTIC WATER is the first entry of her
[pool](notable-haunt-reward-pools.md#misty), and she is a Friend (20
points). The player is on the Sevii Islands.

**What this example shows.** A haunt can send the player abroad without
sending them on an errand: the trainer goes too, so the first step into a
new region is a trip with a friend, ending in a reward and a "go have a
look around". The ship decides the destination, so the same haunt leads to
Hoenn by day and to the Sevii Islands by night, and the ask is offered only
when a ship can take the player. Its sister nudge is
[Courier](#the-recipient)'s home Gyms, where a traveller's parcel goes home
without them ([Viridian City](#worked-example-viridian-city), scene 5).

## Worked example: Celadon rooftop

**Tags.** Region Kanto; theme Grass; not elite; hometown Celadon; activity
sightsee; setting public; capacity 1; quest Bring me, kind drink. Maps
`CeladonCity_DepartmentStore_RoofDay_hns` and its night copy
`CeladonCity_DepartmentStore_RoofNight_hns`, which share one layout and
the same objects. The roof of the Celadon Dept. Store has three vending
machines at (10, 3) to (12, 3), selling FRESH WATER (¥200), SODA POP (¥300),
and LEMONADE (¥350), a SUPER NERD at (11, 4), and a worker at (8, 6). The
standing tile is (9, 8), by the south railing looking out over the city,
clear of the machines' front tiles and of the door at (15, 6).

**Quest.** "Got a drink on you? Bring me one." A trainer up on the roof to
take in the view would like a drink, and the machines are a few steps
away, so the quest can always be done ([design rule 5](#design-rules)). It
nods to FRLG's thirsty girl on this roof, who traded TMs for drinks and
was removed from Wayfarer
([removed FRLG extras](item-givers.md#removed-frlg-extras)); the haunt pays
from the trainer's pool, never with her TMs. The drink kind is a new
[kind](#bring-me) row: the three vending drinks, MOOMOO MILK, and BERRY
JUICE. The haunt authors its done line:

| Line | Text |
| --- | --- |
| Quest line | "Got a drink on you? Bring me one." |
| Done line | "Ahh, that hits the spot up here. Thanks!" |

The catalog's first idea, Lost something, was dropped: a roof a few tiles
across hides nothing, and the quest would have been the third worked Lost
something.

**Who's likely, and why.** Scores at 4 badges (world progress 40;
placeholder weights):

| Trainer | Theme | Style | Momentum | Hometown | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Erika | 4 (Vileplume, Grass) | 0 (Hexer) | 0 (rising) | 3 | 7 | 49 |
| Misty | 0 | 2 (Field marshal) | 1 (settled) | 0 | 3 | 9 |
| Brock | 0 | 2 (Field marshal) | 0 (rising) | 0 | 2 | 4 |
| Will | 0 | 2 (Field marshal) | 0 (rising) | 0 | 2 | out of reach |

The roof is open on 19% to 20% of days
([days](#days-badges-and-placement)); on its open days:

- **Erika** is kept off her own town's roof until her badge
  ([qualifier 5](#candidates)), then holds it on 77% to 83% at 4 to 6
  badges and 66% to 80% after: the roof is hers once she is beaten.
- **Misty** (44% to 57%) and **Brock** (38% to 52%) share it before
  then, and stay on at 4% to 14% each after.
- **Will** joins at 6 badges (6% to 17%).
- Before Erika's badge, 4% to 6% of open days find it empty.

**Scene 1: Brock, a thirsty afternoon** (1 badge, world progress 10, day
4). The roof is open, and its draw falls on Brock (4 of 13). The player
beat him at Pewter for their first badge (+10), so he is Met. The player
has no drink:

```text
BROCK: Oh, hi again! Still getting to know each other, huh?   AGAIN
BROCK: Hey, I've got an idea.                                 ASK
BROCK: Got a drink on you? Bring me one.                      quest line
> Yes
BROCK: Great! That's the spirit!                              YES
BROCK: Not yet. Even Rock types need time to harden.          NOT_READY
BROCK: Take care! And keep your POKéMON well fed!             BYE
```

The player buys a LEMONADE from the machine and talks to him again. After
the same greeting, proposal, and yes, the Bag opens on the Medicine pocket.
The player tries a POTION first:

```text
That's not a drink.                                           system line
```

The screen stays open, and the player picks the LEMONADE:

```text
BROCK: Ahh, that hits the spot up here. Thanks!               done line
BROCK: Nicely done! That's rock-hard willpower if I ever saw  PRAISE
       it.
BROCK: Take this PEWTER CRUNCHIES. A good breeder always      GIFT
       shares supplies.
BROCK: Take care! And keep your POKéMON well fed!             BYE
Registered BROCK's number in the POKéGEAR.                    system line
```

PEWTER CRUNCHIES is the first entry of his
[pool](notable-haunt-reward-pools.md#brock), and the quest makes him a
Friend (20 points). The LEMONADE cost ¥350.

**Scene 2: Erika, at home on the roof** (4 badges, world progress 40, day
16). With her badge won, Erika can hold her town's roof, and today she
does (49 of 53). The player beat her for their fourth badge, so she is
Met, and carries a FRESH WATER, the cheapest vending-machine drink, from an
earlier visit:

```text
ERIKA: Oh, hello again. I remember you. Please, relax a       AGAIN
       while.
ERIKA: Might I suggest something?                             ASK
ERIKA: Got a drink on you? Bring me one.                      quest line
> Yes
ERIKA: How kind of you. Thank you ever so much.               YES
  (the Bag kind screen; the player picks the FRESH WATER)
ERIKA: Ahh, that hits the spot up here. Thanks!               done line
ERIKA: Oh my, how splendid! You have a gardener's patience.   PRAISE
ERIKA: Please accept this ROSE INCENSE. A small gift, but     GIFT
       sincere.
ERIKA: Farewell. Oh... I think I'll close my eyes a moment... BYE
Registered ERIKA's number in the POKéGEAR.                    system line
```

ROSE INCENSE, from her perfume shop, is the first entry of her
[pool](notable-haunt-reward-pools.md#erika). Talking to her again is
`AGAIN`, `QUIRK` ("Mm... zzz... Oh! Pardon me. I must have dozed off."),
and `BYE`: a nap on a sunny roof.

**What this example shows.** The place sets the ask: a roof with vending
machines asks for a drink, and because the machines are right there, the
quest is never out of reach. A new kind is one new table row. The
near-Gym rule makes the roof a slow reveal: Misty and Brock early, then
Erika's, once the player has beaten her.

## Worked example: Saffron Fighting Dojo

**Tags.** Region Kanto; theme Fighting; not elite; hometown Saffron;
activity train; setting public; capacity 1; quest Swap battle. Map
`SaffronCity_FightingDojo_hns`, the Dojo's training hall: a sparring mat in
the middle, the Karate Master at (14, 7), a black belt at (15, 9), a nurse
at (11, 7), the HITMONLEE and HITMONCHAN balls at (13, 5) and (15, 5), and
six training POKéMON round the walls. The standing tile is (12, 10), on the
mat's west side, clear of them all and of the way from the door at
(14, 14) to the back room's warp at (14, 4). The haunt adds nothing to the
Karate Master's challenge or his gift, and its lines say nothing of them
([design rule 2](#design-rules)).

**Quest.** "One POKéMON each. Pick your best?" It reads like a sparring
match, which a Dojo is for. After the pick the twist comes: the player
fights with the trainer's signature ace, and the trainer with a copy of
the player's pick. In a training hall it is a drill that any trainer,
strong or weak, would set: command a POKéMON that isn't yours, and face
your own best from the other side ([design rule 1](#design-rules)). Nothing
can be lost, and every player has a POKéMON to pick, so it can always be
done ([design rule 5](#design-rules)). The haunt uses the
[Swap battle](#swap-battle) default lines:

| Line | Text |
| --- | --- |
| Quest line | "One POKéMON each. Pick your best?" |
| Reveal | "Here's the twist: you take {ACE}, and I'll take yours!" |
| Done line | "You made it listen. Not bad at all." |
| Loss line | "It had a mind of its own. Try again?" |

The catalog's first idea, One on one, is the plain sparring match; it was
swapped for its sibling, which fits a training hall just as well and had no
worked haunt.

**Who's likely, and why.** Scores at 4 badges (world progress 40;
placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Bruno | 4 (Machamp, Fighting) | 2 (Brawler) | 1 (rising) | 7 | 49 |
| Brawly | 4 (Hariyama, Fighting) | 2 (Brawler) | 1 (rising) | 7 | 49 |
| Bugsy | 2 (Heracross, Fighting) | 2 (Sweeper) | 0 (settled) | 4 | 16 |
| Giovanni | 0 | 2 (Brawler) | 1 (rising) | 3 | 9 |
| Lorelei | 0 | 2 (Sweeper) | 1 (rising) | 3 | out of reach |
| Drake | 0 | 2 (Sweeper) | 1 (rising) | 3 | out of reach |

Training is the Brawler's and the Sweeper's activity, and rising momentum
points at it too; the Dojo's Fighting theme pulls the two Fighting
specialists ahead. Sabrina, whose hometown this is, is aloof, so she
never comes to a public haunt ([candidates](#candidates)). The Dojo is open
on 18% of days ([days](#days-badges-and-placement)); on its open
days:

- **Brawly**, a Hoenn traveller, holds it on 64% to 65% before 4 badges,
  then 31% to 43%.
- **Bruno** joins at 4 badges, once within reach, and holds it on 28% to
  43%.
- **Bugsy** takes 29% to 31% early and 12% to 27% after.
- **Giovanni** comes on 2% to 7%, and **Drake** and **Lorelei** join at 5
  badges with up to 9% each.

**Scene 1: Brawly, a drill that obeys** (1 badge, world progress 10, day
9). The Dojo is open, and its draw falls on Brawly (36 of 56). At TR 24
his fame threshold, 14, is above the player's TR 10, so he introduces
himself. His signature ace is HARIYAMA, which at his TR is still MAKUHITA,
Lv 15. The player's level cap at TR 10 is 18, so MAKUHITA is below it and
always obeys:

```text
BRAWLY: I'm BRAWLY! Fighting and surfing, that's my whole     MEET
        deal!
BRAWLY: Hey! Quick question!                                  ASK
BRAWLY: One POKéMON each. Pick your best?                     quest line
> Yes
BRAWLY: Awesome! Totally righteous, dude!                     YES
  (the choose-one screen; the player picks their strongest,
   Lv 16)
BRAWLY: Here's the twist: you take MAKUHITA, and I'll take    reveal
        yours!
  (a singles battle: the player's MAKUHITA against a copy of
   their own pick; the player wins)
BRAWLY: You made it listen. Not bad at all.                   done line
BRAWLY: Whoa! You made a much bigger splash than I expected!  PRAISE
BRAWLY: Take this BLACK BELT! Keep riding high!               GIFT
BRAWLY: Later! Stay stoked!                                   BYE
```

The real party comes back untouched, and the player gains no experience.
BLACK BELT is the first entry of Brawly's
[pool](notable-haunt-reward-pools.md#brawly), and the quest makes him Met
(10 points).

**Scene 2: Bruno, an ace that won't listen** (4 badges, world progress 40,
day 50). Later in the same save, Bruno holds the Dojo (49 of 123). At TR 67
his fame threshold, 57, is above the player's 40, so he introduces himself.
His signature ace, MACHAMP, is MACHOKE at Lv 32, seven levels above the
player's level cap of 25, so it may loaf or use another move:

```text
BRUNO: I am BRUNO! I train with my POKéMON, body and soul!    MEET
BRUNO: Hey. Listen closely.                                   ASK
BRUNO: One POKéMON each. Pick your best?                      quest line
> Yes
BRUNO: Hoo hah! A true fighter's answer!                      YES
  (the player picks their strongest, Lv 26)
BRUNO: Here's the twist: you take MACHOKE, and I'll take      reveal
       yours!
  (MACHOKE loafs around twice, and the copy wins)
BRUNO: It had a mind of its own. Try again?                   loss line
BRUNO: Train hard! Hoo hah!                                   BYE
```

A loss costs nothing: the claim bit stays clear, and the next talk proposes
again. Knowing the twist now, the player picks a POKéMON MACHOKE can beat,
a Lv 22 one weak to Fighting, and wins despite one more loafing turn:

```text
BRUNO: Hoo hah! You again! Your face is familiar now!         AGAIN
  (proposal, yes, the pick, the reveal, and the battle)
BRUNO: You made it listen. Not bad at all.                    done line
BRUNO: Hoo hah! Superior power! You've earned my respect!     PRAISE
BRUNO: Take this BLACK BELT. Use it to grow even stronger!    GIFT
BRUNO: Train hard! Hoo hah!                                   BYE
```

BLACK BELT is the first entry of Bruno's
[pool](notable-haunt-reward-pools.md#bruno) too, and he is Met (10
points). His `MEET` talk introduced him, so the second talk greeted with
`AGAIN`; the loss itself added no friendship.

**What this example shows.** A training hall asks for a drill, not a
bout: the swap turns the player's best against them and hands them a
POKéMON that obeys only as far as their progress allows, so the same quest
is easy with Brawly early and a real test with Bruno. The twist works once
per trainer as a surprise; after that it is a puzzle the player solves by
choosing what to pick. And because the party is parked and restored, the
player can try again for free.

## Worked example: Dojo back room

**Tags.** Region Kanto; theme Psychic; elite, gate TR 80; hometown
Saffron; activity study; setting remote; capacity 1; quest Quiz. Map
`SaffronCity_FightingDojoVIP_hns`, the large lounge behind the Dojo, reached
through the warp at (14, 4) of the training hall. In HNS it is the rematch
room; the haunt absorbs it, and its rematch seats, nurse, and clerk are
retired ([cameos and the Dojo](#cameos-and-the-dojo)). The standing tile is (5, 37),
by the south-west table where Sabrina's rematch seat stood, a quiet corner
off the way from the door at (22, 40). Nothing in the Dojo's story happens
here.

**Quest.** "Three questions on type matchups. Think you can answer them?"
A quiet room for trainers who come to study, and a Psychic theme: a test
of the mind is the natural ask, from Sabrina or from anyone else drawn
here ([design rule 1](#design-rules)). The questions are about the
trainer's own aces, so they change with who is drawn and how far they have
grown. [Handicap](#handicap) was weighed for an elite room and dropped: its
gate needs the trainer 40 TR above the player, and at 8 badges Sabrina (TR
63), Misty (68), and Will (96) are all below the player's 80 plus 40. Only
the aloof Steven (TR 123) passes it, at 8 badges alone, and Lance from 18
badges, so it would almost never be offered.

**Who's likely, and why.** Scores at 8 badges (world progress 80;
placeholder weights):

| Trainer | Theme | Style | Hometown | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Sabrina | 4 (Alakazam, Psychic) | 0 (Hexer) | 3 | 7 | 49 |
| Misty | 4 (Starmie, Psychic) | 2 (Field marshal) | 0 | 6 | 36 |
| Will | 4 (Xatu, Psychic) | 2 (Field marshal) | 0 | 6 | 36 |
| Steven | 4 (Metagross, Psychic) | 2 (Field marshal) | 0 | 6 | out of reach |
| Blue | 2 (Alakazam, Psychic) | 2 (Tactician) | 0 | 4 | 16 |
| Brock | 0 | 2 (Field marshal) | 0 | 2 | 4 |
| Brawly | 2 (Medicham, Psychic) | 0 (Brawler) | 0 | 2 | 4 |

The room opens only from world progress 80, and then on 18% of days
([days](#days-badges-and-placement)). It is remote, so the aloof may come:
it is the one Kanto haunt Sabrina can reach that is hers
([candidates](#candidates)). On its open days:

- **Sabrina** holds it on 35% at 8 to 10 badges and 24% to 35% after.
- **Misty** takes 16% to 25%, **Will** 18% to 25%, and **Blue** 9% to
  14%.
- **Steven**, aloof too, joins at 11 badges with up to 24%, though not at
  16, 17, or 24, where his TR jumps out of reach.
- **Brock** and **Brawly** come on 1% to 4% each.

**Scene 1: Sabrina, a quiz on her own** (8 badges, world progress 80, day
7). The room is open, and its draw falls on Sabrina (49 of 145). The player
beat her for a badge, so she is Met. Her aces, in battle order, are ESPEON
and KADABRA. ESPEON is pure Psychic, so it has no immunity to ask about:
question 3 takes the first template not yet asked about ESPEON, the
resistance one:

```text
SABRINA: We meet again. I remember you. That is rare.         AGAIN
SABRINA: I foresee something. Pay attention.                  ASK
SABRINA: Three questions on type matchups. Think you can      quest line
         answer them?
> Yes
SABRINA: As I foresaw.                                        YES
SABRINA: What type hits ESPEON super effectively?             question 1
  [NORMAL / FIGHTING / BUG / PSYCHIC]
> BUG
SABRINA: What does KADABRA's type resist?                     question 2
  [FIGHTING / BUG / GHOST / DARK]
> FIGHTING
SABRINA: What does ESPEON's type resist?                      question 3
  [FIGHTING / BUG / GHOST / DARK]
> FIGHTING
SABRINA: All correct. You really know your stuff.             done line
SABRINA: Even I did not foresee that. Well done.              PRAISE
SABRINA: Take this TWISTED SPOON. My visions say you will     GIFT
         need it.
SABRINA: We will meet again. I have seen it.                  BYE
Registered SABRINA's number in the POKéGEAR.                  system line
```

Question 1's wrong options are FIGHTING and PSYCHIC, the two types
ESPEON resists, then NORMAL, the first neutral one, since there are only two
resisted types. TWISTED SPOON is the first entry of her
[pool](notable-haunt-reward-pools.md#sabrina), and she is a Friend (20
points).

**Scene 2: Will, a wrong guess** (day 25). Will holds the room (36 of
109). At TR 96 his fame threshold is `min(80, 86) = 80`, which the
player's TR 80 meets, so he has heard of them. His aces, in battle order,
are GARDEVOIR, SLOWBRO, and XATU, all dual-typed:

```text
WILL: So you are {PLAYER}. Your name has reached me, mask and HEARD
      all.
WILL: Hmm. I have something to say.                           ASK
WILL: Three questions on type matchups. Think you can answer  quest line
      them?
> Yes
WILL: Very good.                                              YES
WILL: What type hits GARDEVOIR super effectively?             question 1
  [FIGHTING / POISON / PSYCHIC / DRAGON]
> DRAGON
WILL: Not quite. Brush up and try again.                      loss line
WILL: Farewell. Do not keep me waiting next time.             BYE
```

DRAGON can't touch GARDEVOIR at all: its Fairy type is immune. Every
wrong option is clearly wrong, so none is arguable: FIGHTING is resisted
twice over, PSYCHIC once, and DRAGON not at all. The quiz stays open, and
the next attempt asks the same questions, since Will's aces are unchanged:

```text
WILL: We meet again. I am beginning to know you.              AGAIN
  (the proposal and yes)
WILL: What type hits GARDEVOIR super effectively?             question 1
  [FIGHTING / POISON / PSYCHIC / DRAGON]
> POISON
WILL: What does SLOWBRO's type resist?                        question 2
  [FIGHTING / BUG / GHOST / GRASS]
> FIGHTING
WILL: Which move type can't touch XATU?                       question 3
  [GROUND / ROCK / GHOST / ELECTRIC]
> GROUND
WILL: All correct. You really know your stuff.                done line
WILL: ...Impressive. The mask hides a great deal, but not     PRAISE
      that.
WILL: Take this STRANGE SOUVENIR. Consider it a courtesy.     GIFT
WILL: Farewell. Do not keep me waiting next time.             BYE
```

STRANGE SOUVENIR is the first entry of his
[pool](notable-haunt-reward-pools.md#will), and he is Met (10 points).

**What this example shows.** The same quest can fit two very different
rooms: the Pewter Museum's quiz is a beginner's lesson about one ONIX,
and the back room's is a late-game test on dual types, because the
questions come from whoever is drawn. Remote elite haunts are where the
aloof can be met, so this room is where the player finds Sabrina once her
Gym is behind them. And a quest type is chosen against the numbers: an
elite room sounds like a place for a Handicap, but the gate shows nobody
here would be far enough ahead.

## Worked example: Safari Zone

**Tags.** Region Kanto; themes Normal and Poison; not elite; hometown
Fuchsia; activity sightsee; setting public; capacity 1; quest Catch me one,
FURFROU. Maps `FuchsiaCity_SafariZoneEntrance_hns`, the entrance hall, and
the Safari's Beach, Brush, Cave, and Mountain areas. The standing tile is
(8, 8) in the hall, in the opening between the corridor to the counter and
the lobby, so the player passes the trainer on the way in and out. It is
clear of the counter's triggers at (4, 5) to (6, 5), the doors at (5, 13)
and (5, 2), and the hall's objects. The Safari's own story, Baoba's lost
Gold Teeth and the Devon attendant's Surf
([Fuchsia Safari](frlg-kanto-safari-teeth.md)), happens inside the
areas and isn't touched. Steven's object in the lobby is a permanent HNS
event, and Steven is aloof, so he is never placed at a public haunt
([candidates](#candidates)).

**Quest.** "A wild FURFROU lives around here. Catch one and show me?" A
trainer touring the Safari asks for the Safari's own rarity. FURFROU is in
the [Kanto Safari tables](safari-encounter-tables.md#kanto-safari-beach):
by day the Beach's slot 9 (4%), the Brush's slots 7 and 12 (5% and 1%), and
the Mountain's slot 10 (4%); by night the Beach's and the Brush's slot 10
(4% each). The Beach is the gate's own area and the Brush joins it, both on
foot, and admission (¥500) is the only cost, so the quest can be done at
any world progress
([design rule 5](#design-rules)). It is the hardest catch of the worked
haunts: a rare slot, Safari Balls only, a step limit, and a FURFROU that
may run. Any form counts, so a trimmed FURFROU is still one.

**Who's likely, and why.** Scores at 5 badges (world progress 50;
placeholder weights):

| Trainer | Theme | Style | Hometown | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Janine | 4 (Venomoth, Poison) | 0 (Hexer) | 3 | 7 | 49 |
| Erika | 4 (Vileplume, Poison) | 0 (Hexer) | 0 | 4 | 16 |
| Brock | 0 | 2 (Field marshal) | 0 | 2 | 4 |
| Misty | 0 | 2 (Field marshal) | 0 | 2 | 4 |
| Giovanni | 2 (Persian, Normal) | 0 (Brawler) | 0 | 2 | 4 |
| Will | 0 | 2 (Field marshal) | 0 | 2 | out of reach |

The Safari is open on 17% to 18% of days
([days](#days-badges-and-placement)); on its open days:

- **Janine** is kept off her own town's Safari until her badge
  ([qualifier 5](#candidates)), then holds it on 54% to 66%.
- **Erika**, whose Grass aces are half Poison, holds it on 44% to 52%
  before then and 14% to 22% after.
- **Giovanni** takes 12% to 28% early and 4% to 11% later, **Misty** 13% to
  25% early, and **Brock** 8% to 19%; each falls to a few percent once
  Janine arrives.
- **Will** joins at 6 badges (4% to 10%).

**Scene 1: Erika, two days on the trail** (4 badges, world progress 40,
day 46). The Safari is open, and its draw falls on Erika (16 of 29). The
player beat her for their fourth badge, so she is Met:

```text
ERIKA: Oh, hello again. I remember you. Please, relax a       AGAIN
       while.
ERIKA: Might I suggest something?                             ASK
ERIKA: A wild FURFROU lives around here. Catch one and show   quest line
       me?
> Yes
ERIKA: How kind of you. Thank you ever so much.               YES
ERIKA: Farewell. Oh... I think I'll close my eyes a moment... BYE
```

The player pays ¥500 and walks the Beach and the Brush until the steps run
out, with no FURFROU seen. Back in the hall the asked bit is set and there
is nothing to show, so the storage screen doesn't open:

```text
ERIKA: Oh, hello again. I remember you. Please, relax a       AGAIN
       while.
ERIKA: Perhaps not yet. Patience helps flowers bloom, too.    NOT_READY
ERIKA: Farewell. Oh... I think I'll close my eyes a moment... BYE
```

On day 47 the draw falls on Erika again (16 of 29). The trainer hasn't
changed, so it is the same placement, and the asked bit holds: she doesn't
ask again, and the quest is still open. On a second run the player meets a
FURFROU in the Brush, which runs after two balls, and later another, which
is caught. In the hall the storage screen opens with everything but
FURFROU dimmed:

```text
ERIKA: Oh, hello again. I remember you. Please, relax a       AGAIN
       while.
  (the storage screen; the player picks the FURFROU)
ERIKA: That's a fine one. Thanks for showing me.              done line
ERIKA: Oh my, how splendid! You have a gardener's patience.   PRAISE
ERIKA: Please accept this ROSE INCENSE. A small gift, but     GIFT
       sincere.
ERIKA: Farewell. Oh... I think I'll close my eyes a moment... BYE
Registered ERIKA's number in the POKéGEAR.                    system line
```

ROSE INCENSE is the first entry of her
[pool](notable-haunt-reward-pools.md#erika), and she is a Friend (20
points). Had the Safari closed on day 47, or drawn someone else, the asked
bit would have cleared, and the next trainer would have asked afresh.

**Scene 2: Janine, the FURFROU already caught** (5 badges, world progress
50, day 54). With her badge won, Janine can hold her town's Safari, and
today she does (49 of 77). The player beat her for their fifth badge, so
she is Met:

```text
JANINE: Fufufu! You again! I'm starting to see through you!   AGAIN
JANINE: Hee hee! Psst, psst!                                  ASK
JANINE: A wild FURFROU lives around here. Catch one and show  quest line
        me?
> Yes
JANINE: Thank you! Father would call that honorable.          YES
JANINE: Farewell! *Poof!* ...I'm still working on that part.  BYE
```

The FURFROU from scene 1 is in a box, and boxes count, so the very next
talk opens the storage screen, and the player picks it:

```text
JANINE: Fufufu! You again! I'm starting to see through you!   AGAIN
  (the storage screen; the player picks the boxed FURFROU)
JANINE: That's a fine one. Thanks for showing me.             done line
JANINE: Amazing! Father would be impressed. I am, too!        PRAISE
JANINE: Take this POISON BARB. A ninja's gift, straight from  GIFT
        the shadows!
JANINE: Farewell! *Poof!* ...I'm still working on that part.  BYE
Registered JANINE's number in the POKéGEAR.                   system line
```

POISON BARB is the first entry of her
[pool](notable-haunt-reward-pools.md#janine), and she is a Friend (20
points).

**What this example shows.** A Catch me one can be hard: the Safari's
rarest catch costs a fee, a run or two, and some luck, and the ask holds
for as long as the same trainer holds the haunt, across days. Once it is
caught, it pays again at every later placement, so the hard part is done
once. And the near-Gym rule shapes the cast: Erika's Safari early, then
Janine's once her Gym is behind the player.

## Worked example: Seafoam Islands

**Tags.** Region Kanto; themes Ice and Water; not elite; no hometown;
activity train; setting remote; capacity 1; quest One on one. Map
`SeafoamIslands_1F_Frlg` (`MAP_SEAFOAM_ISLANDS_1F`), the FRLG cave's top
floor, entered from Route 20 by its west door at (6, 21) or its east door
at (32, 21). The standing tile is (8, 18), a few steps in from the west
door, clear of the floor's two Strength boulders at (22, 12) and (32, 9),
the ICE HEAL ball at (11, 8), and the ladders down. The cave's story,
ARTICUNO and the boulder currents, lies on the floors below and isn't
touched.

**Quest.** "Your best POKéMON against {ACE}. Up for it?" Trainers come to
the cold to train, and a one-on-one bout is what training asks for, from
the strongest trainer drawn or the weakest ([design rule 1](#design-rules)).
The haunt authors no done line and no loss line, so a win goes straight to
`PRAISE` and a loss uses `NOT_READY` ([One on one](#one-on-one)); the
[Celadon Game Corner](#worked-example-celadon-game-corner) is the framed
version, a bet. Reaching Seafoam takes Surf, across Route 19 or from
Cinnabar, but the quest itself needs only one POKéMON, so it can be done on
any day the player can get there ([design rule 5](#design-rules)). The
chosen POKéMON keeps its damage, and every POKéMON Center is a Surf
away, so a lost bout is felt.

**Who's likely, and why.** Scores at 5 badges (world progress 50;
placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Lorelei | 4 (Lapras, Ice) | 2 (Sweeper) | 1 (rising) | 7 | 49 |
| Misty | 4 (Starmie, Water) | 0 (Field marshal) | 1 (rising) | 5 | 25 |
| Giovanni | 0 | 2 (Brawler) | 1 (rising) | 3 | 9 |
| Bruno | 0 | 2 (Brawler) | 1 (rising) | 3 | 9 |
| Bugsy | 0 | 2 (Sweeper) | 1 (rising) | 3 | 9 |
| Brawly | 0 | 2 (Brawler) | 1 (rising) | 3 | 9 |
| Drake | 0 | 2 (Sweeper) | 1 (rising) | 3 | 9 |
| Will | 2 (Slowbro, Water) | 0 (Field marshal) | 1 (rising) | 3 | out of reach |

Training is the Brawler's and the Sweeper's activity, so the bout-seekers
spread the rest evenly. The cave is open on 17% to 19% of days
([days](#days-badges-and-placement)); on its open days:

- **Misty** holds it on about half before 4 badges, 31% at 4, and 17% to
  25% after.
- **Lorelei** joins at 5 badges, once within reach, and holds it on 37% to
  45%.
- **Brawly**, **Giovanni**, and **Bugsy** take 16% to 19% each through 3
  badges, and at 4 badges **Bruno** takes 22%; all four fall to 3% to 12%
  once Lorelei comes.
- **Drake** and **Will** join at 5 and 6 badges, with up to 9% each.

**Scene 1: Lorelei, ice against the cold** (5 badges, world progress 50,
day 5). The cave is open, and its draw falls on Lorelei (49 of 119). At TR
77 her fame threshold, 67, is above the player's 50, so she introduces
herself. Her lead ace is LAPRAS, Lv 34:

```text
LORELEI: I am LORELEI. No one can best me with icy POKéMON.   MEET
LORELEI: Hmph. I have something to say.                       ASK
LORELEI: Your best POKéMON against LAPRAS. Up for it?         quest line
> Yes
LORELEI: Good. I expected nothing less.                       YES
  (the choose-one screen; the player picks a Lv 33 POKéMON
   with an Electric move, and it beats LAPRAS)
LORELEI: Impressive. You kept your cool. I respect that.      PRAISE
LORELEI: Take this NEVER-MELT ICE. Consider it a cool reward. GIFT
LORELEI: Come along, LAPRAS. Until next time.                 BYE
```

The POKéMON that fought keeps the experience it earned. NEVER-MELT ICE is
the first entry of her [pool](notable-haunt-reward-pools.md#lorelei), and
she is Met (10 points).

**Scene 2: Drake, a bad match first** (day 30). Drake holds the cave (9
of 119). At TR 79 his fame threshold, 69, is above the player's 50, so he
introduces himself. His lead ace, SALAMENCE, is SHELGON at Lv 35. The
player sends their strongest Water-type, Lv 32, which SHELGON resists, and
loses:

```text
DRAKE: I am DRAKE. I raise dragons. Do you know what that     MEET
       takes?
DRAKE: Hmph. Listen.                                          ASK
DRAKE: Your best POKéMON against SHELGON. Up for it?          quest line
> Yes
DRAKE: Good. That took virtue.                                YES
  (the player's Water-type faints)
DRAKE: Not yet. Raising dragons takes virtue. So does this.   NOT_READY
DRAKE: Go. And keep your heart strong.                        BYE
```

The loss costs nothing but the fainted POKéMON's health: the claim bit
stays clear, and the next talk proposes again. The player picks a Lv 31
POKéMON with an Ice move, twice as strong against the pure Dragon SHELGON,
and wins:

```text
DRAKE: You again. I am beginning to take note of you.         AGAIN
  (proposal, yes, the pick, and the win)
DRAKE: Superb! You have earned my respect.                    PRAISE
DRAKE: Take this DRAGON FANG. A worthy trainer should have    GIFT
       it.
DRAKE: Go. And keep your heart strong.                        BYE
```

DRAGON FANG is the first entry of his
[pool](notable-haunt-reward-pools.md#drake), and he is Met (10 points).

**What this example shows.** One on one needs no framing to fit a
training ground: the plain proposal and the defaults are enough. It
rewards knowing the ace, since `{ACE}` names it before the pick, so the
player can choose the counter; a wrong pick costs a fainted POKéMON far
from a Center, and nothing else. The cave belongs to the ice and water
trainers, Misty early and Lorelei from 5 badges, and to anyone out
training.

## Worked example: Cinnabar shore

**Tags.** Region Kanto; theme Fire; not elite; hometown Cinnabar (Blaine);
activities relax and sightsee (a warm island at the end of the sea route,
where trainers come to lie in the sun and look round); setting public;
capacity 1; quest Trade. Map `CinnabarIsland_Frlg`, the FRLG town the
[Cinnabar port](frlg-cinnabar-town-port.md) keeps intact. The
standing tile is (16, 14), on the sand of the south shore, facing the sea.
It is free of collision and of the map's objects, below the POKéMON Center
(door at (14, 11)) and the Mart (door at (19, 11)), and well away from the
Gym door at (20, 4) with its locked-door trigger at (20, 5), and from
Bill's and the SEAGALLOP's story objects at (20, 7) and (23, 7). Reaching
the island takes Surf, down Route 21 from Pallet Town or across Route 20
from the Seafoam Islands.

**Quest.** Cinnabar is where Kanto trades: the island's Lab keeps three
one-time in-game trades, so a trainer lying on its beach offering a swap
fits the place, and a trade is a relaxed ask, made to anyone passing
([design rule 1](#design-rules)). The haunt uses the plain
[Trade](#trade) proposal and the default done line. The catalog first gave
the shore a Quiz, after Blaine's quiz Gym; it was changed because a third
worked Quiz would repeat the Gym's own gimmick next door, and a test
doesn't sit with relaxing.

**Who's likely, and why.** Relax alone made the shore a fixture: Blue held
it on 96% to 99% of its open days until Blaine's badge, and Blaine on 87%
to 93% after ([design rule 4](#design-rules)). Adding sightsee, as a
holiday island should, spreads it among the sightseers. Scores at 5 badges
(world progress 50; placeholder weights):

| Trainer | Theme | Style | Momentum | Hometown | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Blaine | 4 (Magmortar, Fire) | 0 (Gambler) | 0 (rising) | 3 | 7 | kept out |
| Blue | 2 (Arcanine, Fire) | 0 (Tactician) | 0 (rising) | 0 | 2 | 4 |
| Brock | 0 | 2 (Field marshal) | 0 (rising) | 0 | 2 | 4 |
| Misty | 0 | 2 (Field marshal) | 0 (rising) | 0 | 2 | 4 |
| Will | 0 | 2 (Field marshal) | 0 (rising) | 0 | 2 | out of reach |

Blaine is Cinnabar's Gym Leader, so he is kept out until the player beats
him ([qualifier 5](#candidates)); after that he scores 7, or 8 while
settled. The shore is open on 18% to 19% of days
([days](#days-badges-and-placement)); on its open days:

- **Misty** (27% to 45%), **Blue** (27% to 38%), and **Brock** (21% to
  34%) share it before Blaine's badge, and **Will** takes 24% at 6
  badges, once within reach.
- **Blaine** holds it on 67% to 83% once beaten: the shore is his, as the
  rooftop is Erika's.
- The other four fall to 3% to 13% each after.

Each trainer takes only POKéMON of their own types (the
[pick](#the-pick)), and offers their highest-numbered filler: Blaine takes
only Fire POKéMON and offers his slot 6, EEVEE until his team grows into
FLAREON, at line value 525, the best of Eevee's evolutions, so only the
strongest Fire lines, such as GROWLITHE, MAGBY, and the Fire starters,
meet it; Blue takes Dark, Psychic, and Fire POKéMON for SCYTHER (500).

**Scene 1: Blue, a fair trade** (5 badges, world progress 50, day 9). The
shore is open, and its draw falls on Blue (4 of 12). At TR 60 his fame
threshold, `min(80, 60 − 10) = 50`, is the player's TR, so he has heard of
them. His offer is slot 5, Scizor, at member level 28 (team level 30, less
2), stepped down to SCYTHER. The party screen opens with only the player's
Dark, Psychic, and Fire POKéMON lit, and the player picks a SLUGMA:

```text
BLUE: You're {PLAYER}? Everyone's talking about you. Not me,  HEARD
      though.
BLUE: Hey, {PLAYER}. A second?                                ASK
BLUE: I'd trade SCYTHER for one of yours. Interested?         quest line
> Yes
BLUE: Heh, knew you'd say yes!                                YES
  (the party screen; the player picks SLUGMA)
BLUE: That's not a fair trade.                                refused
BLUE: Pfft. Whatever. Your loss!                              NO
BLUE: Smell ya later!                                         BYE
```

SLUGMA's line value is Magcargo's 430, under SCYTHER's 500 (Scizor and
Kleavor both total 500), so the [value check](#the-value-check) refuses it.
Nothing is lost, and the quest stays open. On the next talk the player
picks SOOT, a Lv 23 HOUNDOUR holding nothing: Dark and Fire, and its line
value, Houndoom's 500, equals SCYTHER's, which is enough:

```text
BLUE: Oh, you again. Keep this up and I'll remember you!      AGAIN
  (ASK, the proposal, YES, and the party screen; the player
   picks SOOT, and the trade scene plays)
BLUE: A fair trade. Look after that one.                      done line
BLUE: Not bad! ...For someone who isn't me, anyway.           PRAISE
BLUE: Take this SILK SCARF. Gramps says I should share. Ugh.  GIFT
BLUE: Smell ya later!                                         BYE
```

The player receives a Lv 23 SCYTHER, SOOT's level, with OT BLUE and the
fixed personality of Blue's slot 5; it holds nothing, so the trade
evolution, which needs a METAL COAT, doesn't run. SILK SCARF is the first
entry of his [pool](notable-haunt-reward-pools.md#blue), and he is Met (10
points). SOOT now holds Blue's slot 5. At member level 28 it is past
HOUNDOUR's Lv 24, so it [evolves forward](#the-trainers-team-after-a-trade)
and battles as HOUNDOOM; as his highest-numbered filler, it leads his team
out.

**Scene 2: Blue again, the trade-back** (6 badges, world progress 60, day
26). Blue holds the shore again (4 of 12), in a new placement, and he still
holds SOOT, so his quest is the [trade-back](#trade-back). The player's
SCYTHER has reached Lv 31:

```text
BLUE: Oh, you again. Keep this up and I'll remember you!      AGAIN
BLUE: Hey, {PLAYER}. A second?                                ASK
BLUE: I'd trade SOOT back for the one you got from me.        quest line
      Interested?
> Yes
BLUE: Heh, knew you'd say yes!                                YES
  (the party screen, with only Blue's SCYTHER lit; the trade
   scene plays)
BLUE: A fair trade. Look after that one.                      done line
BLUE: Not bad! ...For someone who isn't me, anyway.           PRAISE
BLUE: Take this BLACK GLASSES. Gramps says I should share.    GIFT
      Ugh.
BLUE: Smell ya later!                                         BYE
Registered BLUE's number in the POKéGEAR.                     system line
```

There is no value check on a trade-back. SOOT comes home at Lv 31, the
SCYTHER's level, as a HOUNDOOM, with its nickname, nature, IVs, and
ability, and the level-up moves of a Lv 31 HOUNDOOM. BLACK GLASSES is the
second entry of Blue's pool, and he reaches 20, a Friend. His slot 5 is
his own SCYTHER again.

**What this example shows.** Trade fits a place where trainers have time
to spare: on a beach, a swap is as casual as an ask gets. The offer is
fixed per trainer and the pick is limited to the trainer's types, so the
choice is the player's: which of their POKéMON they'd lend to Blue's team,
knowing it will fight them there, and grow there. The value check refuses
a lowball and nothing else, and the trade-back undoes the trade, with
interest. Blaine, once beaten, is the island's regular, taking only the
strongest Fire POKéMON for his EEVEE. It is the first worked
[Trade](#trade) haunt.

## Worked example: Victory Road

**Tags.** Region Kanto; themes Rock, Fighting, and Dragon; elite, gate TR
80; no hometown; activity train; setting remote; capacity 1; quest Walk
with me. Maps `VictoryRoadKanto_1F_hns`, `VictoryRoadKanto_B1F_hns`, and
`VictoryRoadKanto_B2F_hns`, the HGSS cave between the Reception Gate and
Route 23, below the Indigo Plateau. The
[reach](reach-assignments.md) rates it Hard, "the gauntlet
before the League", and its
[land tables](kanto-encounter-tables.md#victory-road) are
Machop to Machamp, Geodude–Graveler, Onix–Steelix, Cubone–Marowak, Gligar,
and the three Hitmons. Boulders and breakable rocks lie across the floors,
and the cave has no regular trainers.

**Start and exit.** The standing tile is (31, 45) on B2F, in the corridor
just inside the Reception Gate door (the warp at (30, 47)), beside the
path rather than on it. The exit is 1F's warp to `MAP_ROUTE23_HNS` at
(28, 2), so the walk runs the canon way, up through the cave towards the
League. The one wrong exit is B2F's warp back to the Reception Gate; the
warps between floors stay inside the quest maps. The catalog first ran
the walk the other way, from Route 23 down to the gate; that was reversed
so the walk heads where everyone in the cave is going. Silver's alcove on
1F, at (27–29, 7), is a talk-to object the walk passes and doesn't touch.
The way up pushes boulders with STRENGTH, as every crossing of the cave
for the League does.

**Quest.** "Walk it with me, out to the PLATEAU side?" Victory Road is
where trainers come to train for the League, and a last run through it
with company is what training there asks for
([design rule 1](#design-rules)). The done line is "There's the PLATEAU.
We made it through." The haunt is elite, so it is active only from world
progress 80, the league qualification TR, and the walk ends a short way
below the Plateau's POKéMON Center.

**Who's likely, and why.** Scores at 8 badges (world progress 80;
placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Giovanni | 4 (Rhyperior, Rock) | 2 (Brawler) | 1 (rising) | 7 | 49 |
| Brawly | 4 (Hariyama, Fighting) | 2 (Brawler) | 1 (rising) | 7 | 49 |
| Drake | 4 (Salamence, Dragon) | 2 (Sweeper) | 1 (rising) | 7 | 49 |
| Bruno | 4 (Machamp, Fighting) | 2 (Brawler) | 0 (settled) | 6 | 36 |
| Bugsy | 2 (Heracross, Fighting) | 2 (Sweeper) | 1 (rising) | 5 | 25 |
| Brock | 2 (Aerodactyl, Rock) | 0 (Field marshal) | 1 (rising) | 3 | 9 |
| Misty | 2 (Kingdra, Dragon) | 0 (Field marshal) | 1 (rising) | 3 | 9 |
| Lorelei | 0 | 2 (Sweeper) | 1 (rising) | 3 | 9 |
| Lance | 4 (Dragonite, Dragon) | 0 (Tactician) | 0 (settled) | 4 | out of reach |
| Steven | 2 (Aggron, Rock) | 0 (Field marshal) | 1 (rising) | 3 | out of reach |

Lance and Steven are aloof, and this is a remote elite haunt, so both are
candidates ([qualifier 3](#candidates)); Lance, at TR 200, is far out of
reach, and Steven (TR 123) comes within reach at 11 badges. The cave is open on about 19% of
days from 8 badges ([days](#days-badges-and-placement)); on its open days:

- **Brawly**, **Bruno**, **Giovanni**, and **Drake** share it, at 15% to
  25% each: the fighters and the dragon tamer.
- **Bugsy** takes 7% to 14% on his Heracross.
- **Brock**, **Misty**, and **Lorelei** take 1% to 6% each, and
  **Steven** up to 6% from 11 badges, though not at 16, 17, or 24,
  where his TR jumps out of reach.

At the gate the player's TR is 80, at or above every fame threshold
(`min(80, TR − 10)`), so every trainer here who hasn't met them has heard
of them. Most are behind the player by then (Brawly's TR is 57, Bruno's
70), so the partner's three are help in the tag battles, not a carry.

**Scene 1: Brawly, a training run** (8 badges, world progress 80, day 57).
The cave is open, and its draw falls on Brawly (49 of 235). He hasn't met
the player, and his fame threshold, `min(80, 57 − 10) = 47`, is below
their TR 80:

```text
BRAWLY: Dude, you're {PLAYER}? Everyone's buzzing about you!  HEARD
BRAWLY: Hey! Quick question!                                  ASK
BRAWLY: Walk it with me, out to the PLATEAU side?             quest line
> Yes
BRAWLY: Awesome! Totally righteous, dude!                     YES
  (wild pairs, such as GRAVELER and MACHOKE, are tag battles,
   with BRAWLY's best three, BRELOOM, MEDITITE, and HARIYAMA,
   beside the player's first three; the walk climbs B2F, B1F,
   and 1F to the Route 23 door)
BRAWLY: There's the PLATEAU. We made it through.              done line
BRAWLY: Whoa! You made a much bigger splash than I expected!  PRAISE
BRAWLY: Take this BLACK BELT! Keep riding high!               GIFT
BRAWLY: Later! Stay stoked!                                   BYE
```

His best three are the last three of his battle order: his fillers in
reverse (KIRLIA, MACHOP, BRELOOM), then his aces in reverse (MEDITITE,
HARIYAMA). BLACK BELT is the first entry of his
[pool](notable-haunt-reward-pools.md#brawly), and he is Met (10 points).
The player steps out on Route 23 with the Plateau ahead, and Brawly is
back at his standing tile.

**Scene 2: Bruno, a turn back** (day 70). Bruno holds the cave (36 of
226), on the League's doorstep, where he sits as one of the Elite Four. His
fame threshold, `min(80, 70 − 10) = 60`, is below the player's TR:

```text
BRUNO: Hoo hah! You are {PLAYER}! I have heard of your        HEARD
       strength!
BRUNO: Hey. Listen closely.                                   ASK
BRUNO: Walk it with me, out to the PLATEAU side?              quest line
> Yes
BRUNO: Hoo hah! A true fighter's answer!                      YES
```

Two tag battles in, with HITMONTOP, HITMONLEE, and MACHOKE beside them,
the player's party is worn, and they head back for the Reception Gate
door:

```text
HAUNT: Giving up on the walk?
> No
```

The player is stepped back one tile, and the walk goes on; Yes would have
ended it with Bruno's `NO` and no reward. With no POKéMON Center before
the Plateau, the player heals from the Bag and climbs on:

```text
BRUNO: There's the PLATEAU. We made it through.               done line
BRUNO: Hoo hah! Superior power! You've earned my respect!     PRAISE
BRUNO: Take this BLACK BELT. Use it to grow even stronger!    GIFT
BRUNO: Train hard! Hoo hah!                                   BYE
```

BLACK BELT is the first entry of his
[pool](notable-haunt-reward-pools.md#bruno), and he is Met (10 points).
Talking to him again today, back in the cave, is `AGAIN`, `QUIRK` ("MACHOKE
and I have trained together for years. Muscles never lie!"), and `BYE`:
his buddy, slot 1's Machamp, is still MACHOKE at member level 33.

**What this example shows.** The elite gate makes the cave a late-game
haunt: it opens only once the player is qualified for the League, so the
walk is a last training run with a fighter or a dragon tamer, up the road
every trainer there is taking. The cave is Hard and has no POKéMON
Center, so the walk's test is endurance, and the wrong-exit question
gives a worn player a way out without losing their place. Like
[Diglett's Cave](#worked-example-digletts-cave), it ends at the far door,
here with the Plateau in sight.

## Worked example: Cerulean Cave

**Tags.** Region Kanto; theme Psychic; elite, gate TR 80; no hometown;
activity train; setting remote; capacity 1; quest Catch me one, DITTO.
Maps `CeruleanCave_1F_hns`, `CeruleanCave_B1F_hns`, and
`CeruleanCave_B2F_hns`, entered from Cerulean City's door at (7, 10). The
[reach](reach-assignments.md) rates the cave Brutal, the
hardest in Kanto. The standing tile is (36, 21) on 1F, in the entry
corridor beside the path up from the door at (35, 23). It is free of
collision and of the map's objects, below the breakable rocks at (34, 17),
(35, 18), and (36, 18), and clear of the wandering PARASECT on the grass
to the east and the hidden SEA INCENSE at (26, 21). MEWTWO waits on B2F
behind its own flag and threshold; the haunt is two floors away, and its
lines never speak of it ([design rule 2](#design-rules)).

**Reaching it.** A guard at (7, 11) blocks the cave door until the player
clears the Masters, the Seven Island league for those who have been
champion at both Indigo and Hoenn: the Masters' Hall of Fame
(`PokemonLeague_HallOfFame_hns`) sets `FLAG_HIDE_CERULEANCAVE_GUARD`, and
the Indigo League's doesn't. Every league admits a player from TR 80, so
TR 80 is also the earliest a player can be a Master, and the haunt is
active from world progress 80. Before the Masters clear, a trainer drawn
here is placed out of the player's reach, as a trainer at the Seafoam
Islands is before Surf. The quest itself asks only for a catch
([design rule 5](#design-rules)).

**Quest.** "A wild DITTO lives around here. Catch one and show me?"
Trainers come to the cave to train against the strongest wild POKéMON in
Kanto, and DITTO, which turns into whatever it faces, is the one a trainer
most wants to see: a show-me any trainer would ask, from Brawly to Steven
([design rule 1](#design-rules)). DITTO fills more of each floor going down
([land tables](kanto-encounter-tables.md#cerulean-cave)): 1F
slot 9 (4%), B1F slots 6 and 10 (14%), and B2F slot 1 (20%). The haunt uses
the [Catch me one](#catch-me-one) proposal and done line.

**Who's likely, and why.** Scores at 8 badges (world progress 80;
placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Misty | 4 (Starmie, Psychic) | 0 (Field marshal) | 1 (rising) | 5 | 25 |
| Sabrina | 4 (Alakazam, Psychic) | 0 (Hexer) | 1 (rising) | 5 | 25 |
| Will | 4 (Xatu, Psychic) | 0 (Field marshal) | 1 (rising) | 5 | 25 |
| Brawly | 2 (Medicham, Psychic) | 2 (Brawler) | 1 (rising) | 5 | 25 |
| Steven | 4 (Metagross, Psychic) | 0 (Field marshal) | 1 (rising) | 5 | out of reach |
| Blue | 2 (Alakazam, Psychic) | 0 (Tactician) | 1 (rising) | 3 | 9 |
| Giovanni | 0 | 2 (Brawler) | 1 (rising) | 3 | 9 |
| Bugsy, Drake, Lorelei | 0 | 2 (Sweeper) | 1 (rising) | 3 | 9 each |

Sabrina and Steven are aloof, and this is a remote elite haunt, so both are
candidates ([qualifier 3](#candidates)); Steven (TR 123) comes within reach
at 11 badges. Misty is kept from the cave until her badge, since it opens
off her Gym's town ([qualifier 5](#candidates)). The cave is open on about
19% of days from 8 badges ([days](#days-badges-and-placement)); on its
open days:

- **Sabrina** (16% to 23%), **Misty** (11% to 17%), **Brawly** (12% to 21%),
  and **Will** (8% to 19%) share most of it, and **Steven** takes 12% to 18%
  from 11 badges, though not at 16, 17, or 24, where his TR jumps out of
  reach.
- **Blue, Giovanni, Bugsy, Drake, Lorelei, and Bruno** take 1% to 9%
  each.

**Scene 1: Sabrina, no DITTO yet** (12 badges, world progress 100, day
13). The player has cleared the Masters, so the guard is gone. The
cave is open, and its draw falls on Sabrina (25 of 141), who as an aloof
trainer turns up only at remote elite haunts. The player beat her at
Saffron for a badge (+10), so she is Met:

```text
SABRINA: We meet again. I remember you. That is rare.         AGAIN
SABRINA: I foresee something. Pay attention.                  ASK
SABRINA: A wild DITTO lives around here. Catch one and show   quest line
         me?
> Yes
SABRINA: As I foresaw.                                        YES
SABRINA: We will meet again. I have seen it.                  BYE
```

The asked bit is set. The player has no DITTO in the party or the boxes,
so talking to her again before catching one doesn't open the storage
screen:

```text
SABRINA: We meet again. I remember you. That is rare.         AGAIN
SABRINA: No. Your future is not yet clear enough.             NOT_READY
SABRINA: We will meet again. I have seen it.                  BYE
```

DITTO is rare on 1F, so the player smashes the rocks above the corridor
and goes down to B1F, where a wild DITTO soon turns into their lead
POKéMON. They catch it, climb back, and show it:

```text
SABRINA: We meet again. I remember you. That is rare.         AGAIN
  (the storage screen; the player picks the DITTO)
SABRINA: That's a fine one. Thanks for showing me.            done line
SABRINA: Even I did not foresee that. Well done.              PRAISE
SABRINA: Take this TWISTED SPOON. My visions say you will     GIFT
         need it.
SABRINA: We will meet again. I have seen it.                  BYE
Registered SABRINA's number in the POKéGEAR.                  system line
```

The DITTO stays with the player. TWISTED SPOON is the first entry of her
[pool](notable-haunt-reward-pools.md#sabrina), and she reaches 20, a
Friend.

**Scene 2: Steven, the same DITTO** (day 23). Steven holds the cave (16 of
112). He hasn't met the player, and his fame threshold,
`min(80, 123 − 10) = 80`, is below their TR 100, so he has heard of them.
The DITTO from scene 1 is in a box, and any DITTO the player owns counts,
so the walk down is no longer needed:

```text
STEVEN: You're {PLAYER}? I've heard of you! Like a rare gem!  HEARD
STEVEN: Oh, pardon me. Something just occurred to me.         ASK
STEVEN: A wild DITTO lives around here. Catch one and show    quest line
        me?
> Yes
STEVEN: Splendid. I'm glad you're in.                         YES
STEVEN: I'll see you around. Take care.                       BYE
  (the next talk)
STEVEN: Oh, hello again! Good to see you back.                AGAIN
  (the storage screen; the player picks the boxed DITTO)
STEVEN: That's a fine one. Thanks for showing me.             done line
STEVEN: Impressive. You and your POKéMON really shine.        PRAISE
STEVEN: Take this HARD STONE. Think of it as a token of       GIFT
        friendship.
STEVEN: I'll see you around. Take care.                       BYE
```

HARD STONE is the first entry of his
[pool](notable-haunt-reward-pools.md#steven), and he is Met (10 points).
Steven, Hoenn's former Champion, is met in a Kanto cave the player could
only enter as a Master, which is what an aloof trainer at a remote elite
haunt is for.

**What this example shows.** The deepest cave in Kanto is a haunt for the
end of the journey: it opens with the elite gate and is reached only after
the Masters, and it is the one Kanto haunt where an aloof Psychic
master such as Sabrina, or Steven from abroad, turns up. Its catch is a
small ask that grows with the cave, rarer near the door and common at the
bottom, so the player chooses how deep to go. And, as at the
[Power Plant](#worked-example-power-plant), a POKéMON caught once counts at
every later placement.

## Worked example: Indigo Plateau Pokémon Center

**Tags.** Region Kanto; no theme; elite, gate TR 80; no hometown;
activities relax and study (trainers rest in the League's lobby, and size
up the League before a run); setting public; capacity 1; quest Quiz. Map
`IndigoPlateau_PokemonCenter_hns`, the lobby at the top of Route 23, with
the Center's nurse at (19, 10), its Mart clerk at (10, 10), and the League
door at (32, 2). The standing tile is (24, 14), beside the lobby's tables,
off the ways from the entrance (19, 16) to the counter and up to the
League. It is free of collision and of the room's objects (the
Cooltrainer at (29, 10), the Psychic and his ABRA at (30, 14) and
(28, 15)), and clear of the League's entrance trigger at (32, 3).

**Retagged.** The catalog first gave the lobby relax alone, with no theme.
Relax is the Turtles' activity, and no trainer who can be placed here is a
Turtle (Glacia and Wallace are aloof, and the haunt is public), so nobody
reached the 2 a draw takes, and the lobby stood empty on every one of its
open days ([design rule 4](#design-rules)). Study joins relax: a lobby at
the League's door is where trainers size the League up, and it is the
Field marshals' and the Tacticians' activity.

**Quest.** "Three questions on type matchups. Think you can answer them?"
With study, the [Quiz](#quiz) is the League's last revision session:
matchups are what a trainer heading through that door needs, and a
trainer studying the League asks them of anyone passing
([design rule 1](#design-rules)). Two other quest types were ruled out.
[Wanted](#wanted) needs local wild species, and the lobby has none. A
[Handicap](#handicap) needs a trainer at least 40 TR above the player, and
from 2 badges on only aloof trainers ever are, and the lobby is public:
at 8 badges the strongest here, Will, is at TR 96 against the player's 80.

**Who's likely, and why.** Scores at 8 badges (world progress 80;
placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Blue | – | 2 (Tactician) | 0 (rising) | 2 | 4 |
| Brock | – | 2 (Field marshal) | 0 (rising) | 2 | 4 |
| Misty | – | 2 (Field marshal) | 0 (rising) | 2 | 4 |
| Will | – | 2 (Field marshal) | 0 (rising) | 2 | 4 |

The other Field marshals and Tacticians are aloof (Lance and Steven) or
never placed in Kanto (Falkner, Tate & Liza, Wattson the Bomber), and a
settled trainer's relax adds 1, too little alone. A trainer in an
accepted League lineup is never placed ([candidates](#candidates)), so
nobody waits in the lobby for a battle they are already in. The lobby is
open on about 18% of days from 8 badges
([days](#days-badges-and-placement)); on its open days **Will** holds it
on 24% to 40%, **Misty** on 19% to 34%, **Blue** on 19% to 29%, and
**Brock** on 13% to 24%.

**Scene 1: Misty, before a League run** (8 badges, world progress 80, day
8). The lobby is open, and its draw falls on Misty (4 of 16). The player
beat her at Cerulean for a badge, so she is Met. Her aces in battle order
are GYARADOS and STARMIE, so question 3 is about GYARADOS again, with the
template not yet asked about it:

```text
MISTY: Oh, it's you again. Fine, I guess I'm getting used to  AGAIN
       you.
MISTY: Okay, listen up!                                       ASK
MISTY: Three questions on type matchups. Think you can answer quest line
       them?
> Yes
MISTY: Now that's what I like to hear!                        YES
MISTY: What type hits GYARADOS super effectively?             question 1
  [FIGHTING / GROUND / ROCK / BUG]
> ROCK
MISTY: What does STARMIE's type resist?                       question 2
  [FIGHTING / BUG / GHOST / GRASS]
> FIGHTING
MISTY: Which move type can't touch GYARADOS?                  question 3
  [NORMAL / GROUND / ROCK / ELECTRIC]
> GROUND
MISTY: All correct. You really know your stuff.               done line
MISTY: Wow, not bad! You'd almost make a decent Water         PRAISE
       trainer!
MISTY: Take this MYSTIC WATER! Don't say I never gave you     GIFT
       anything!
MISTY: See ya! ...PSYDUCK, get back in your ball! Not again!  BYE
Registered MISTY's number in the POKéGEAR.                    system line
```

Question 1's answer is ROCK, the first type in chart order that hits
GYARADOS twice as hard; ELECTRIC, four times, comes later and isn't
offered. Its wrong options are FIGHTING, GROUND, and BUG, the first three
it resists or is immune to. Question 3 has only two clearly wrong types,
ROCK and ELECTRIC, so NORMAL, the first neutral one, fills the third
place. MYSTIC WATER is the first entry of her
[pool](notable-haunt-reward-pools.md#misty), and she is a Friend (20
points).

**Scene 2: Blue, caught out by UMBREON** (day 36). Blue holds the lobby (4
of 12; Mt. Moon outside drew Brock first). The player has met him
before, so he is Met. At TR 90 his team
has grown to six, and his aces in battle order are ARCANINE, KADABRA, and
UMBREON:

```text
BLUE: Oh, you again. Keep this up and I'll remember you!      AGAIN
BLUE: Hey, {PLAYER}. A second?                                ASK
BLUE: Three questions on type matchups. Think you can answer  quest line
      them?
> Yes
BLUE: Heh, knew you'd say yes!                                YES
BLUE: What type hits ARCANINE super effectively?              question 1
  [GROUND / BUG / STEEL / FIRE]
> GROUND
BLUE: What does KADABRA's type resist?                        question 2
  [FIGHTING / BUG / GHOST / DARK]
> FIGHTING
BLUE: Which move type can't touch UMBREON?                    question 3
  [FIGHTING / BUG / PSYCHIC / FAIRY]
> FAIRY
BLUE: Not quite. Brush up and try again.                      loss line
BLUE: Smell ya later!                                         BYE
```

FAIRY hits UMBREON twice as hard; its Dark type is immune to PSYCHIC. The
wrong answer ends the attempt with nothing lost, and the next talk asks
the same three questions; the player answers PSYCHIC and finishes:

```text
BLUE: Oh, you again. Keep this up and I'll remember you!      AGAIN
  (the proposal, yes, and the same three questions, all right)
BLUE: All correct. You really know your stuff.                done line
BLUE: Not bad! ...For someone who isn't me, anyway.           PRAISE
BLUE: Take this SILK SCARF. Gramps says I should share. Ugh.  GIFT
BLUE: Smell ya later!                                         BYE
Registered BLUE's number in the POKéGEAR.                     system line
```

SILK SCARF is the first entry of his
[pool](notable-haunt-reward-pools.md#blue), and he reaches 20, a Friend.

**What this example shows.** A haunt has to draw someone: tags that no
placeable trainer scores on leave it empty, and the simulator shows it at
once. With study, the lobby gets the League's scouts, and the third
worked Quiz fits a third place of its own, after the
[Pewter Museum](#worked-example-pewter-museum)'s lesson and the
[Dojo back room](#worked-example-dojo-back-room)'s test: a last revision
at the League's door, on the drawn trainer's own aces.

## Worked example: League plaza

**Tags.** Region Kanto; themes Dragon and Water; elite, gate TR 80; no
hometown; activities train and sightsee (trainers who have nothing left to
prove in Kanto's League train beneath it, and take in the view down Route
23); setting remote; capacity 1; quest Handicap. Map `Route23_hns`, whose
only reachable part is the top: the Victory Road door at (18, 20), the
corridor north of it, the statue plaza, and the path up to the Indigo
Plateau. The map has no objects or scripts, only four statue signs at
(2, 8), (5, 8), (18, 8) and (21, 8), none blocked, and its long southern
part is sealed off. The standing tile is (6, 10) on the statue plaza, and the
buddy's, derived, is (7, 10), both clear of the way from the Victory Road
door to the Plateau. The themes are the route's own: Dratini to Dragonair
by fishing, Goldeen, Poliwag and Gyarados.

**Name.** The map's popup says INDIGO PLATEAU, which haunt 21 already uses,
so the haunt is "LEAGUE PLAZA".

**Quest.** "Your whole team against my {ACE}. Think that's enough?" The
[Handicap](#handicap) is the haunt's whole reason: a trainer 40 to 70 TR
ahead offers the player one humbling battle, at the foot of the League
([design rule 1](#design-rules)). Its hosts are set by
[the gate](#the-gate), not the place: from 2 badges only aloof trainers
are ever 40 TR ahead, and aloof trainers stand only at remote elite
haunts, so a Kanto Handicap haunt has to be both. Elite and remote, the
plaza draws one host per badge band:

| Badges | World progress | Passes the gate here |
| ---: | ---: | --- |
| 0 to 7 | – | inactive below TR 80 |
| 8 | 80 | Steven (TR 123; Wallace, at 119, is one short) |
| 9 to 17 | 85 to 125 | Wallace (TR 126 to 177) |
| 18 to 20 | 130 to 140 | Wallace (TR 180 to 183) and Lance (TR 200) |
| 21 to 24 | 145 to 160 | Lance (TR 200) |

**Who's likely, and why.** Scores of the three who can ever be placed
here (placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Steven | – | 2 (Field marshal: sightsee) | 1 (rising: train) | 3 | 9 |
| Wallace | 4 (Water) | – (Turtle) | 1 (rising: train) | 5 | 25 |
| Lance | 4 (Dragon) | – (Tactician) | 1 (settled: sightsee) | 5 | 25 |

No one else is 40 to 70 TR ahead at any badge count from 8, so the pool
holds one trainer, or two from 18 to 20. The plaza is open on about 17% of
days from 8 badges ([days](#days-badges-and-placement)) and is never
empty when open: **Steven** holds it on every open day at 8 badges,
**Wallace** from 9 to 17, Wallace on 51% and **Lance** on 49% from 18 to
20, and Lance alone from 21. Below 8 badges every placement is unchanged;
from 8 the plaza takes one of Kanto's four open slots on about 1 day in 6,
and each other haunt loses about 1 open day in 100.

**Story.** League rooms seat only an accepted event's lineup, and a
lineup member is never placed ([candidates](#candidates)), so no host
waits outside for a battle they are in. The circuit makes Blue the story's
Indigo Champion, and the Handicap lines never call anyone Champion.
Steven's Space Center copy, Wallace's Cave of Origin copy and Lance's Lake
of Rage copy all stand in other regions ([design rule 2](#design-rules)).

**Rules checked.**

- **Rule 1.** A trainer far ahead offering a handicap is a test and an
  invitation, never a plea, and it reads the same from Steven, Wallace
  or Lance.
- **Rule 3.** The gate and band keep every host 40 to 70 TR ahead, and one
  attempt per trainer, ever, keeps it a moment rather than a grind. The
  reward is the next entry of the host's pool, as at any quest.
- **Rule 4, bent by the quest type.** Within a badge band the host is one
  trainer: that comes from the Handicap gate, which any Kanto Handicap
  haunt shares. Over a journey the plaza has three hosts, opens on about
  1 day in 6, and each host's attempt is spent once, so it is still
  occasional; after the attempt the host gives the callback, then
  `QUIRK`.
- **Rule 5.** A Handicap needs only the player's party and Bag, and the
  plaza is reached as the Indigo Plateau is, so it is doable whenever it
  opens.
- **Rule 6.** The Handicap lines name only the battle and the ace, so they
  read true for each host at every stage.
- **Rule 7.** The shares and open rate are from the host mirror over the
  live catalog; the aces and levels from the trainer catalog's snapshot,
  which the C tests check.

**Scene 1: Steven, the first host** (8 badges, world progress 80, day 5).
The plaza is open, and its draw falls on Steven (9 of 9), at TR 123. The
player hasn't met him, and from TR 80 every stranger has heard of them, so
he greets with `HEARD`. His ace is METAGROSS at Lv 52, slot 1 resolved at
his haunt TR, against a level cap of 35:

```text
STEVEN: You're {PLAYER}? I've heard of you! Like a rare gem!   HEARD
STEVEN: Oh, pardon me. Something just occurred to me.          ASK
STEVEN: Your whole team against my METAGROSS. Think that's     proposal
        enough?
> Yes
STEVEN: Splendid. I'm glad you're in.                          YES
  (the battle: METAGROSS alone, Lv 52)
The opposing METAGROSS's aura flared to life!                  totem aura
  (the player's party falls)
STEVEN: Not bad for being outnumbered. Take this anyway.       loss line
STEVEN: Take this HARD STONE. Think of it as a token of        GIFT
        friendship.
STEVEN: I'll see you around. Take care.                        BYE
```

The loss pays all the same, with no `PRAISE`
([the handicap outcome](#the-handicap-outcome)), and the party is healed
before the loss line. HARD STONE is the first entry of his
[pool](notable-haunt-reward-pools.md#steven), and the completed quest
makes him Met (10). His attempt is spent: wherever he is placed at a
Handicap haunt again, he gives the callback.

**Scene 2: Lance, beaten six to one** (18 badges, world progress 130, day
5). The draw falls on Lance (25 of 50; on day 6 it falls on Wallace). Lance
is league-scaled, but at a haunt his TR is his growth TR, 200, 70 above
the player: the top of the band, and through the gate. His ace is
DRAGONITE at Lv 75, against a level cap of 56. The player hasn't met him
on his Johto journey, so he too greets with `HEARD`:

```text
LANCE: So you're {PLAYER}. Your name has reached even me.      HEARD
LANCE: You. Child. Pay attention.                              ASK
LANCE: Your whole team against my DRAGONITE. Think that's      proposal
       enough?
> Yes
LANCE: A fine answer.                                          YES
  (the battle: DRAGONITE alone, Lv 75, at +1 to all five stats)
LANCE: …Six against one, and you actually did it.              win line
LANCE: Remarkable. You have the heart of a dragon master.      PRAISE
LANCE: Take this DRAGON FANG. Use it well, as I know you will. GIFT
LANCE: Until next time. DRAGONITE, let's go!                   BYE
```

DRAGON FANG is the first entry of his
[pool](notable-haunt-reward-pools.md#lance). On day 17 he holds the plaza
again; his attempted and beaten bits are set, so the talk is the greeting,
"Still thinking about our six-on-one?" and `BYE`, which sets the claim
bit with no reward ([after a handicap](#after-a-handicap)).

**What this example shows.** A Handicap haunt is defined by its gate: the
place only decides which of the few trainers who are far enough ahead can
reach it. Elite and remote, the plaza gets Kanto's late-game hosts in turn,
each once, with no new rule for league-scaled trainers: at a haunt Lance
is rated like everyone else.

## Worked example: Cherrygrove City

**Tags.** Region Johto; no theme; not elite; no hometown; activities
sightsee and relax (trainers stop in the first town on the road out of New
Bark to look round and rest by the sea); setting public; capacity 1; quest
Courier. Map `CherrygroveCity_hns`, 65 by 42 tiles, with Route 29 meeting
its east edge and Route 30 its north edge. The standing tile is (35, 10),
in the west half of the town; the buddy's, derived, is (36, 10). Both are
free of collision and of the map's objects: the nearest are the Lass
wandering one tile around her post at (39, 11), the first house's door at
(34, 13) and the Mart's at (41, 7). The story's own scenes sit at the east
end, the guide gent at (57, 8) with his triggers at (57, 9) to (57, 11),
and Silver's object at (65, 10) with his triggers at (56, 10) and (56,
11), so the standing tile is some twenty tiles from every one of them. The
town's sign at (51, 12) and its two hidden NUGGETs, at (55, 3) and (26,
12), are untouched.

**No theme, no hometown.** Cherrygrove has no Gym and no type of its own,
so a trainer scores here on style and momentum alone, and every Johto
leader or traveller who sightsees or relaxes is a candidate. No Gym is
next door either, so nobody is kept off it ([candidates](#candidates)).

**Quest.** Cherrygrove is where a Johto journey starts to travel, and a
parcel is an errand a trainer might ask of anyone heading the same way: a
favour by design, never a call for help ([design rule 1](#design-rules)).
The haunt uses the [Courier](#courier) proposal, which names the recipient
and their current haunt; the recipient pays when the player meets them,
anywhere. The town is on every Johto start's road and opens on about one
day in six, never on day 1 and never for long ([design rule
4](#design-rules)); its hosts are all within reach of a player with a few
badges ([design rule 3](#design-rules)).

**Who's likely, and why.** Scores at 1 badge (world progress 10;
placeholder weights):

| Trainer | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: |
| Misty | 2 (Field marshal: sightsee) | 1 (settled) | 3 | 9 |
| Whitney | 2 (Turtle: relax) | 1 (settled) | 3 | 9 |
| Brock | 2 (Field marshal) | 0 (rising) | 2 | 4 |
| Falkner | 2 (Field marshal) | 0 (rising) | 2 | 4 |
| Jasmine | 2 (Turtle) | 0 (rising) | 2 | 4 |
| Pryce | 2 (Turtle) | 0 (rising) | 2 | out of reach |
| Will | 2 (Field marshal) | 0 (rising) | 2 | out of reach |

Bugsy, Morty, Chuck, and Koga score 1 or less on a settled trainer's
sightsee, under the 2 a draw takes, and Steven, Glacia, and Wallace score
2 or 3 but are aloof, which keeps them from every public haunt. Pryce and
Will are more than 30 above the player's TR 10 until they come within
reach ([candidates](#candidates)). The town is open on about 16% of days
(21% from 16 badges) ([days](#days-badges-and-placement)); on its open
days:

- **Jasmine** leads on a new save, with 34%, then Whitney on 30% and
  Falkner on 21%; through the rest of the journey Jasmine holds it on 11%
  to 22%.
- **Whitney** holds it most often from 1 to 4 badges, 32% to 49%: a Turtle
  relaxes, and a settled trainer sightsees.
- **Pryce** joins at 3 badges, once within reach, and leads from 5 to 17
  badges, on 26% to 33% from 6 on; after that Falkner and Whitney trade
  the lead.
- **Falkner** takes 12% to 26% over the whole journey, and **Will** joins
  at 6 badges, with 6% to 15%.
- **Misty and Brock**, Kanto travellers on their way through, take 5% to
  12% each.

The scenes below follow one save through two parcels.

**Scene 1: Whitney, a parcel for the school** (1 badge, world progress 10,
day 43). The town is open today, and Whitney holds it (9 of 13): Falkner
was drawn first, at the Trainer School, and Misty and Brock are in Kanto,
so Jasmine's 4 is all that is left beside her 9. She is a Stranger: her TR
is 28, so her fame threshold, `min(80, 28 − 10) = 18`, is above the
player's TR 10, and she introduces herself. The player holds the S.S.
Ticket. The day's other trainers are Erika, Misty, Brock, Falkner,
Giovanni, Blue, Bugsy, and Brawly, and Falkner and Bugsy (at Petalburg
Woods) are the ones from Johto, so the region list is Falkner and Bugsy
and its entry `10 mod 2 = 0` is Falkner.

```text
WHITNEY: Hi! I'm WHITNEY! Everyone got into POKéMON, so I     MEET
         did too!
WHITNEY: Ooh, ooh, I have an idea!                            ASK
WHITNEY: Could you take this to FALKNER? Last I heard, they   quest line
         were around TRAINER SCHOOL.
> Yes
WHITNEY: Yay! You're the best!                                YES
{PLAYER} received the PARCEL.                                 system line
WHITNEY: Bye-bye! Call me sometime, 'kay?                     BYE
```

The haunt's claim bit is set, with no reward and no friendship yet: both
wait for the delivery. Talking to Whitney again today, the parcel is
active, so there is no parcel to give: `AGAIN`, `QUIRK`, and `BYE`.

**Scene 2: Falkner, a delivery** (the same day). The player walks up Route
30 to Violet and into the Trainer School, which is open today, with
Falkner holding it (25 of 29). The player beat him at the Violet Gym for
their first badge (+10), so he is Met and greets with `AGAIN`. The
delivery takes the place of the school's own quiz:

```text
FALKNER: Oh, hello again! We keep running into each other,    AGAIN
         don't we?
FALKNER: A parcel from WHITNEY? For me? Thank you!            delivery
FALKNER: Magnificent! Even my father would admire that.       PRAISE
FALKNER: Take this SHARP BEAK. You've earned it, fair and     GIFT
         square.
FALKNER: Take care! Keep your spirits soaring!                BYE
Registered FALKNER's number in the POKéGEAR.                  system line
```

SHARP BEAK is the first entry of his
[pool](notable-haunt-reward-pools.md#falkner); his reward counter moves,
Whitney's doesn't. The delivery adds 10 points to each: Whitney is now Met
(10), and Falkner reaches 20 (10 + 10), a Friend, so his number is
registered on the spot. The parcel is gone and the courier is settled.
Talking to Falkner again, the school's own
[Quiz](#worked-example-trainer-school) is open: the delivery never touches
his haunt's claim bit.

**Scene 3: Whitney, with no one from Johto to ask** (4 badges, world
progress 40, day 213). Whitney holds the town again (9 of 25). The parcel
is settled, and the player beat her at Goldenrod for their third badge
(+10): with the parcel's 10 she reached 20, a Friend, and her number was
registered then. She greets with `HELLO`. Today's other trainers are
Brawly (Trainer Tower), Wattson (Route 117 Day-Care), Norman (Oldale
Town), Brock (the Lavaridge hot springs), Misty (Olivine Café), Erika
(Celadon rooftop), Blaine (Ember Spa), Blue (Viridian Forest), and Bruno
(Rock Tunnel), none from Johto, so the region list is empty. The player
holds the S.S. Ticket, so the fallback list takes every trainer placed but
Whitney, in catalog order after her and wrapping round: Brawly, Wattson,
Norman, Brock, Misty, Erika, Blaine, Blue, Bruno. Its entry `40 mod 9 = 4`
is Misty, at a Johto haunt:

```text
WHITNEY: Hiii, {PLAYER}! I'm so glad to see you!              HELLO
WHITNEY: Ooh, ooh, I have an idea!                            ASK
WHITNEY: Could you take this to MISTY? Last I heard, they     quest line
         were around OLIVINE CAFE.
> No
WHITNEY: Waaah! Meanie! ...Just kidding. Mostly.              NO
WHITNEY: Bye-bye! Call me sometime, 'kay?                     BYE
```

Nothing is saved: the claim bit stays clear, no friendship moves, and the
next talk proposes again, naming whoever the placement gives then.

**What this example shows.** Cherrygrove is the town that sends the player
on: a small errand, asked as Oak's parcel was, that pays when it lands,
from the recipient's pool and at whatever haunt they hold. Here the
recipient is usually another Johto leader, so the parcel makes friends of
two trainers the player already knows from the Gyms, and the delivery can
land in a haunt with a quest of its own without touching it. A town with
no theme and no hometown is still never random: style and momentum alone
make it Whitney's and Jasmine's early, Pryce's through the middle of the
journey, and Falkner's late, with the Kanto travellers at its edges. And
when no other Johto trainer is placed, the fallback list reaches past the
region, so a Johto sender can name a Kanto trainer who is visiting Johto.
It is the first Johto [Courier](#courier) haunt.

## Worked example: Trainer School

**Tags.** Region Johto; no theme; not elite; hometown Violet; activity
study (a schoolroom: trainers come to brush up); setting public; capacity
1; quest Quiz. Map `VioletCity_TrainerSchool_hns`, a room 10 tiles wide
and 21 deep whose only door is the warp at (4, 19) back to Violet City. At
the head of the class the teacher stands at (4, 3) before two blackboard
signs at (4, 1) and (5, 1), read from (4, 2) and (5, 2), and two
bookshelves at (0, 2) and (1, 2), read from (0, 3) and (1, 3). Earl's
object at (6, 3) is kept hidden by `FLAG_HIDE_TRAINER_SCHOOL_EARL`; the
pupils stand at (3, 7), (6, 10), (4, 13), (3, 16), and (5, 16). The
standing tile is (3, 4), at the teacher's elbow, and the buddy stands
beside it at (2, 4). Both are free of collision and of the room's objects,
and they block neither blackboard's reading tile, nor the shelves', nor
the way from the door to the head of the class.

**Quest.** The school uses the shared [Quiz](#quiz) lines:

| Line | Text |
| --- | --- |
| Quest line | "Three questions on type matchups. Think you can answer them?" |
| Done line | "All correct. You really know your stuff." |
| Loss line | "Not quite. Brush up and try again." |

`YES` gives the trainer's `YES` and three questions on their aces at their
current stages. All three right is the done line, `PRAISE`, the next
reward-pool entry through `GIFT`, and `BYE`, worth +10 friendship; a wrong
answer is the loss line and `BYE`, with no penalty, and the quiz stays
open this placement. A classroom is the plainest place there is for a
quiz: the ask is a test and never a plea ([design rule 1](#design-rules)),
and every trainer the school can draw has a team to be asked about.

**Who's likely, and why.** The setting is public, so no aloof trainer is a
candidate: Lance and Steven both study, and would score 2 here, but never
come. Violet is Falkner's hometown, and the school is a building off
Violet's streets, a short walk from his Gym, so he is next door until he
has been beaten ([candidates](#candidates)). Scores at 2 badges (world
progress 20; placeholder weights):

| Trainer | Style | Momentum | Hometown | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Falkner | 2 (Field marshal: study) | 0 (rising) | 3 (Violet) | 5 | 25 |
| Brock | 2 (Field marshal) | 0 (rising) | 0 | 2 | 4 |
| Misty | 2 (Field marshal) | 0 (settled) | 0 | 2 | 4 |
| Blue | 2 (Tactician: study) | 0 (rising) | 0 | 2 | 4 |
| Will | 2 (Field marshal) | 0 (rising) | 0 | 2 | out of reach |

Study is a play-style activity only (Bombers, Field marshals, and
Tacticians), and no momentum adds to it, so everyone scores the style's 2,
and only Falkner, with Violet's 3, scores more. Will, at TR 58, is more
than 30 above the player's TR 20 until 6 badges. The school is open on
about 17% of days (22% from 16 badges)
([days](#days-badges-and-placement)); on its open days:

- **Falkner** is the home fit: Violet is his hometown, and until the
  player beats him he is at his Gym a short walk away, so he isn't placed
  here before his badge. **Falkner** holds it most often from 1 badge, on
  55% to 70% of its open days.
- On a new save, with Falkner kept out, it falls to Blue on 57% of open
  days, Brock on 20%, and Misty on 16%, and on the days an earlier haunt
  has drawn all three the school stands empty, on 1% to 7% of its open
  days through 2 badges.
- After the first badge Blue holds it on 12% to 22%, Brock on 5% to 8%,
  and Misty on 4% to 11%, all on style alone, and **Will** joins at 6
  badges, with 7% to 11%.

The scenes below follow one save.

**Scene 1: Falkner, three questions about one bird** (1 badge, world
progress 10, day 45). The school is open, and its draw falls on Falkner
(25 of 33). The player beat him at the Violet Gym for their first badge
(+10), so he is Met and greets with `AGAIN`. His TR is 30 and his team
level 19; his team of three is PIDGEOTTO, HOOTHOOT, and DODUO (his
signature PIDGEOT steps down to PIDGEOTTO, which becomes PIDGEOT at Lv
36), and the only ace on it is the PIDGEOTTO. So all three questions are
about it, one per template, following the [generation rules](#quiz):

| # | Template | Correct | Options (multiplier against PIDGEOTTO) |
| ---: | --- | --- | --- |
| 1 | weakness | ROCK | GROUND (0), ROCK (2), BUG (0.5), GHOST (0) |
| 2 | resistance | BUG | ROCK (2), BUG (0.5), ELECTRIC (2), ICE (2) |
| 3 | immunity | GROUND | GROUND (0), ROCK (2), ELECTRIC (2), ICE (2) |

Rock, Electric, and Ice all hit PIDGEOTTO twice over, and Rock comes first
in chart order. On question 3 both Ground and Ghost can't touch it, and
Ground comes first.

```text
FALKNER: Oh, hello again! We keep running into each other,    AGAIN
         don't we?
FALKNER: Excuse me, if I may!                                 ASK
FALKNER: Three questions on type matchups. Think you can      quest line
         answer them?
> Yes
FALKNER: Thank you! Father always said to rely on good        YES
         friends.
FALKNER: What type hits PIDGEOTTO super effectively?          question 1
  [GROUND / ROCK / BUG / GHOST]
> ROCK
FALKNER: What does PIDGEOTTO's type resist?                   question 2
  [ROCK / BUG / ELECTRIC / ICE]
> BUG
FALKNER: Which move type can't touch PIDGEOTTO?               question 3
  [GROUND / ROCK / ELECTRIC / ICE]
> GROUND
FALKNER: All correct. You really know your stuff.             done line
FALKNER: Magnificent! Even my father would admire that.       PRAISE
FALKNER: Take this SHARP BEAK. You've earned it, fair and     GIFT
         square.
FALKNER: Take care! Keep your spirits soaring!                BYE
Registered FALKNER's number in the POKéGEAR.                  system line
```

SHARP BEAK is the first entry of his
[pool](notable-haunt-reward-pools.md#falkner). The quest adds 10 points
(10 + 10 = 20), which crosses the Friend threshold, so he hands over his
number. The questions teach the matchups of the bird the player has just
faced at his Gym.

**Scene 2: Blue, the question that comes round twice** (2 badges, world
progress 20, day 148). The school is open, and the draw falls on Blue (4
of 29): Falkner holds the other 25 points of the pool, but the roll lands
on Blue's four. His TR is 26, so his fame threshold, `min(80, 26 − 10) =
16`, is at or below the player's TR 20: he has heard of them, and greets
with `HEARD`. His team of two is EEVEE (Lv 17, his signature UMBREON
stepped down; Umbreon needs Lv 30) and PIDGEY, and EEVEE is a lone pure
Normal-type ace, the one case the generator can't fill with three
templates: it has one weakness and one immunity but resists nothing.
Question 2 takes immunity instead, and question 3, with every template
spent, repeats question 1:

| # | Template | Correct | Options (multiplier against EEVEE) |
| ---: | --- | --- | --- |
| 1 | weakness | FIGHTING | NORMAL (1), FIGHTING (2), FLYING (1), GHOST (0) |
| 2 | immunity | GHOST | NORMAL (1), FIGHTING (2), FLYING (1), GHOST (0) |
| 3 | weakness (repeats question 1) | FIGHTING | the same four |

```text
BLUE: You're {PLAYER}? Everyone's talking about you. Not me,  HEARD
      though.
BLUE: Hey, {PLAYER}. A second?                                ASK
BLUE: Three questions on type matchups. Think you can answer  quest line
      them?
> Yes
BLUE: Heh, knew you'd say yes!                                YES
BLUE: What type hits EEVEE super effectively?                 question 1
  [NORMAL / FIGHTING / FLYING / GHOST]
> FIGHTING
BLUE: Which move type can't touch EEVEE?                      question 2
  [NORMAL / FIGHTING / FLYING / GHOST]
> GHOST
BLUE: What type hits EEVEE super effectively?                 question 3
  [NORMAL / FIGHTING / FLYING / GHOST]
> FIGHTING
BLUE: All correct. You really know your stuff.                done line
BLUE: Not bad! ...For someone who isn't me, anyway.           PRAISE
BLUE: Take this SILK SCARF. Gramps says I should share. Ugh.  GIFT
BLUE: Smell ya later!                                         BYE
```

SILK SCARF is the first entry of his
[pool](notable-haunt-reward-pools.md#blue). The quest adds 10 points (0 +
10 = 10), and he is now Met. Blue's second ace, the KADABRA of his
ALAKAZAM, joins at 3 badges, and from then his quiz has two aces to ask
about.

**Scene 3: Will, three aces, one slip** (8 badges, world progress 80, day
296). The school is open, and its draw falls on Will (4 of 33), against
Falkner's 25 and Blue's 4. His TR is 96, so his fame
threshold is capped at 80, which the player's TR 80 meets: he greets with
`HEARD`. His team is the full six at Lv 39 to 41, with three aces, XATU
(slot 1), SLOWBRO (slot 3), and GARDEVOIR (slot 6), all at Lv 41. In
battle order, aces last in reverse slot order, they are GARDEVOIR,
SLOWBRO, and XATU, one question each on its own preferred template:

| # | Ace | Template | Correct | Options (multiplier) |
| ---: | --- | --- | --- | --- |
| 1 | GARDEVOIR (Psychic/Fairy) | weakness | POISON | FIGHTING (0.25), POISON (2), PSYCHIC (0.5), DRAGON (0) |
| 2 | SLOWBRO (Water/Psychic) | resistance | FIGHTING | FIGHTING (0.5), BUG (2), GHOST (2), GRASS (2) |
| 3 | XATU (Psychic/Flying) | immunity | GROUND | GROUND (0), ROCK (2), GHOST (2), ELECTRIC (2) |

Poison comes before Ghost and Steel in chart order, so it answers question
1. The player slips on it:

```text
WILL: So you are {PLAYER}. Your name has reached me, mask     HEARD
      and all.
WILL: Hmm. I have something to say.                           ASK
WILL: Three questions on type matchups. Think you can answer  quest line
      them?
> Yes
WILL: Very good.                                              YES
WILL: What type hits GARDEVOIR super effectively?             question 1
  [FIGHTING / POISON / PSYCHIC / DRAGON]
> PSYCHIC
WILL: Not quite. Brush up and try again.                      loss line
WILL: Farewell. Do not keep me waiting next time.             BYE
```

No penalty and no change: the claim bit stays clear, and no points move.
The next talk asks the same three questions, since his stages haven't
changed, and the player passes:

```text
WILL: We meet again. I am beginning to know you.              AGAIN
WILL: Hmm. I have something to say.                           ASK
WILL: Three questions on type matchups. Think you can answer  quest line
      them?
> Yes
WILL: Very good.                                              YES
WILL: What type hits GARDEVOIR super effectively?             question 1
  [FIGHTING / POISON / PSYCHIC / DRAGON]
> POISON
WILL: What does SLOWBRO's type resist?                        question 2
  [FIGHTING / BUG / GHOST / GRASS]
> FIGHTING
WILL: Which move type can't touch XATU?                       question 3
  [GROUND / ROCK / GHOST / ELECTRIC]
> GROUND
WILL: All correct. You really know your stuff.                done line
WILL: ...Impressive. The mask hides a great deal, but not     PRAISE
      that.
WILL: Take this STRANGE SOUVENIR. Consider it a courtesy.     GIFT
WILL: Farewell. Do not keep me waiting next time.             BYE
```

STRANGE SOUVENIR is the first entry of his
[pool](notable-haunt-reward-pools.md#will) (from world progress 0), and
the quest makes him Met (10). The first talk's `HEARD` introduced him, so
the second greets with `AGAIN`.

**What this example shows.** Knowledge is the challenge, and the quiz
follows the team the trainer fields now: Falkner's early school is all
PIDGEOTTO, Blue's on a new save is a lone EEVEE with a question that comes
twice, and Will's, late in the journey, covers three different aces. A
hometown is a pull and a rule at once: the school is Falkner's own town,
so his lead starts only the day the player has beaten him next door, and
before that a new save's school belongs to Blue, Brock, and Misty on style
alone. Studying is a routine step drawn from play style, so Blue and Will
come on their style with no ace on theme, and a public room keeps every
aloof trainer out before a score is read. It is the Johto counterpart of
the [Pewter Museum](#worked-example-pewter-museum)'s lesson.

## Worked example: Sprout Tower

**Tags.** Region Johto; themes Grass and Flying; not elite; no hometown;
activity train (trainers toughen up their POKéMON in the swaying tower);
setting public; capacity 1; quest Handicap. Map `SproutTower_1F_hns`, 25
by 25 tiles, the only floor the haunt lists: the stairs at (6, 5), (2, 7),
and (19, 4) lead to 2F and 3F, where the story's scenes stand, and nothing
in the quest needs them. The door to Violet City is the warp at (10, 16),
between the two statue signs at (8, 16) and (12, 16), and the tower's
central pillar is an object at (10, 9). The standing tile is (7, 12), four
tiles up and three across from the door, and the buddy's, derived, is (8,
12). Both are free of collision and of the map's objects; the nearest are
the sage at (6, 8), the pillar at (10, 9), and a Bellsprout at (1, 11).
The themes are the tower's own: its Bellsprout line, Grass, and its Zubat,
Natu, and Hoothoot, Flying.

**Quest.** "Your whole team against my {ACE}. Think that's enough?" The
[Handicap](#handicap) is the haunt's whole reason: a trainer 40 to 70 TR
ahead offers the player one humbling battle at a place built for training
([design rule 1](#design-rules)). Its hosts are set by [the
gate](#the-gate), not by the place, and Sprout Tower is not elite, so no
aloof trainer can stand here. Only the trainers who start the game 40 or
more TR ahead of a new save are drawn, and the haunt's pool holds only
candidates who are 40 to 70 ahead of the player at placement:

| Badges | World progress | Passes the gate here |
| ---: | ---: | --- |
| 0 | 0 | Drake (TR 45), Bruno (TR 45), Koga (TR 44), and Will (TR 41) |
| 1 | 10 | Drake (TR 52), and Bruno, Koga, and Will (TR 50, the gate's 50) |
| 2 to 24 | 20 to 160 | no one: at 2 badges the nearest is Drake at TR 59, one short of the 60 the gate asks |

So the tower has hosts only at 0 and 1 badges. From 2 badges the player is
too close to every trainer who can stand here, and the simulator shows it
empty at every badge count after: each badge adds 10 to the player's TR at
first and 5 later, faster than these four grow. That is the design: a
haunt with an empty pool stays empty ([fill](#fill)), so the tower is a
first-hours Handicap haunt, and an empty open day is the price of the
gate.

**Who's likely, and why.** Scores at 0 badges (world progress 0;
placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Drake | 4 (Salamence, Flying) | 2 (Sweeper: train) | 0 (settled) | 6 | 36 |
| Koga | 4 (Crobat, Flying) | 0 (Hexer) | 0 (settled) | 4 | 16 |
| Will | 4 (Xatu, Flying) | 0 (Field marshal) | 0 (settled) | 4 | 16 |
| Bruno | 0 | 2 (Brawler: train) | 0 (settled) | 2 | 4 |

Falkner would score 4 on his Pidgeot's Flying, but his TR is 22, nowhere
near 40 ahead, and until his badge the tower, a short walk from his Gym,
is next door. Everyone else is outside the gate. The tower is open on
about 17% of days (22% from 16 badges)
([days](#days-badges-and-placement)); on its open days:

- **Drake** holds it most often, on 44% to 49%: Salamence gives the Flying
  theme, and a Sweeper trains.
- **Will** takes 23% to 25%, and **Koga** 22% to 24%, each on a Flying ace
  alone.
- **Bruno** takes 5% to 7%, on a Brawler's training and nothing else.
- From 2 badges the tower stands empty on 100% of its open days. The tower
  still takes one of Johto's three open slots, so those days show one
  fewer Johto trainer.

**Story.** The Elder's and Silver's scenes are on the upper floors, and no
trainer's story copy stands on 1F, so the tower contradicts nothing
([design rule 2](#design-rules)). Drake, Will, Koga, and Bruno all have
stories elsewhere.

**Rules checked.**

- **Rule 1.** A trainer far ahead who offers a handicap is giving a test
  and an invitation, never a plea, and it reads the same from Drake, Will,
  Koga, or Bruno.
- **Rule 3.** The gate and the band keep every host 40 to 70 TR ahead, and
  one attempt per trainer, ever, keeps it a moment, not a grind.
- **Rule 4, bent by the quest type.** Before the first badge the host is
  one of four, and from the second the tower draws no one, so a player
  meets it only on a few days of the first hours.
- **Rule 5.** A Handicap needs only the player's party and Bag, so it is
  doable whenever it opens, and the tower's door is Violet's.

**Scene 1: Drake, beaten by one Bagon** (0 badges, world progress 0, day
11). The tower is open, and its draw falls on Drake (36 of 72). The player
hasn't met him, and his fame threshold, `min(80, 45 − 10) = 35`, is above
the player's TR 0, so he introduces himself. His ace is his signature
SALAMENCE, stepped down to BAGON at Lv 26 (Shelgon needs Lv 30), against a
level cap of 15, with the totem aura on top:

```text
DRAKE: I am DRAKE. I raise dragons. Do you know what that     MEET
       takes?
DRAKE: Hmph. Listen.                                          ASK
DRAKE: Your whole team against my BAGON. Think that's         proposal
       enough?
> Yes
DRAKE: Good. That took virtue.                                YES
  (the battle: BAGON alone, Lv 26)
The opposing BAGON's aura flared to life!                     totem aura
  (the player's party falls)
DRAKE: Not bad for being outnumbered. Take this anyway.       loss line
DRAKE: Take this DRAGON FANG. A worthy trainer should have    GIFT
       it.
DRAKE: Go. And keep your heart strong.                        BYE
```

The loss pays all the same, with no `PRAISE` ([the handicap
outcome](#the-handicap-outcome)), and the party is healed before the loss
line: no whiteout. DRAGON FANG is the first entry of his
[pool](notable-haunt-reward-pools.md#drake), and the completed quest makes
him Met (10). His attempt is spent: wherever he is placed at a Handicap
haunt again, he gives the callback.

**Scene 2: Drake, the callback** (1 badge, world progress 10, day 18).
Later in the same save the tower is open, and Drake holds it again (49 of
108). The player has beaten Falkner since. Drake's TR is 52, 42 above the
player's 10, so the gate would hold, but it is not even checked: his
attempt is spent, and the [callback](#after-a-handicap) takes the
proposal's place. He is Met, and greets with `AGAIN`:

```text
DRAKE: You again. I am beginning to take note of you.         AGAIN
DRAKE: Come back when you can take me one-on-one.             callback
DRAKE: Go. And keep your heart strong.                        BYE
```

The callback sets the claim bit, with no reward and no friendship, so it
plays once per placement: every later talk today is `AGAIN`, `QUIRK`
("Dragons heed only those with true virtue. Remember that."), and `BYE`. A
Handicap haunt whose trainer has made their attempt never proposes again.
Will and Koga, at the tower on another day, have not made theirs: each
would offer the same proposal, at his own ace.

**Scene 3: an empty open day** (2 badges, world progress 20, day 26). The
player's second badge has just come in. The tower is open today, but its
pool is empty: Drake's TR is 59, Will's and Koga's 58, and Bruno's 56, and
the gate asks 60. The standing tile shows no one. Johto's other two open
haunts today are Tohjo Falls (Chuck) and the Route 34 Day-Care (Jasmine).
Nothing is saved for the tower, and from here on no one is drawn here.

**What this example shows.** A Handicap haunt is a gate before it is a
place: the tower, a public training hall by Violet, has hosts only while
the player is new, and goes quiet the day the player's TR passes the
threshold, with a loss still paying and one attempt per trainer. Drake,
Will, Koga, and Bruno are the first four to be 40 ahead of a new save, and
each of them offers the same proposal in their own voice. The empty days
are real, and the simulator shows them at once. It is the second worked
[Handicap](#handicap) haunt, after the [League
plaza](#worked-example-league-plaza), and the first whose gate closes for
good.

## Worked example: Union Cave

**Tags.** Region Johto; themes Rock, Ground, and Water; not elite; no
hometown; activity train (trainers toughen up their POKéMON in the long
cave); setting remote; capacity 1; quest Walk with me. Map
`UnionCave_1F_hns`, 48 by 60 tiles, the only floor the haunt lists. Its
door to Route 32 is the warp at (32, 7), at the north; its door to Route
33, the Azalea side, is the warp at (32, 45), at the south; and two more
warps, at (10, 30) and (6, 47), go down to B1F. Union Cave is Johto's cave
on the road to Azalea, and a player with one badge or none crosses it on
the way to Bugsy.

- **Start.** The standing tile is (32, 13), six tiles inside the Route 32
  door, and the buddy's, derived, is (31, 13). Both are free of collision
  and of the map's objects (the nearest is the Sandshrew at (29, 9)).
- **Exit.** The Route 33 warp, at (32, 45).
- **Wrong exits.** The Route 32 warp at (32, 7), and both B1F warps, (10,
  30) and (6, 47). The second can't be reached on foot, but the validator
  needs every warp that leaves the quest map listed.
- **Doable.** The floor doesn't need Flash (`requires_flash` is false),
  and the Route 32 warp and the Route 33 warp are in the same on-foot
  component, so the walk needs no field move ([design rule
  5](#design-rules)).

| Line | Text |
| --- | --- |
| Quest line | "Walk it with me, out to the AZALEA side?" |
| Done line | "That's the AZALEA side. We made it through." |

The cave's [land tables](johto-encounter-tables.md#union-cave) are
Geodude, Zubat, Onix, Sandshrew, Rattata, Wooper, Cubone, and Dunsparce,
with Gastly at night: a Rock and Ground crowd for the walk's tag battles.

**Quest.** The walk is an invitation, not a plea: the line names the
Azalea side as where it ends, and reads the same from Jasmine, Chuck,
Giovanni, or Drake ([design rule 1](#design-rules)).

**Who's likely, and why.** The setting is remote and the cave is not
elite, so no aloof trainer is a candidate. Scores at 2 badges (world
progress 20; placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Giovanni | 4 (Rhyperior, Ground/Rock) | 2 (Brawler: train) | 0 (settled) | 6 | 36 |
| Chuck | 4 (Poliwrath, Water) | 2 (Brawler) | 0 (settled) | 6 | 36 |
| Brock | 4 (Steelix, Ground) | 0 | 1 (rising: train) | 5 | 25 |
| Jasmine | 4 (Steelix, Ground) | 0 | 1 (rising) | 5 | 25 |
| Misty | 4 (Starmie, Water) | 0 | 0 (settled) | 4 | 16 |
| Bugsy | 0 | 2 (Sweeper: train) | 0 (settled) | 2 | 4 |
| Brawly | 0 | 2 (Brawler) | 0 (settled) | 2 | 4 |
| Drake | 2 (Flygon, Ground) | 2 (Sweeper) | 1 (rising) | 5 | out of reach |
| Pryce | 4 (Mamoswine, Ground) | 0 | 1 (rising) | 5 | out of reach |

Bruno and Will, at TR 56 and 58, are out of reach too. Bugsy's Gym is the
other side of Route 33, so the cave is next door to him until his badge,
and Falkner's, off Route 32, until his; Falkner's Field marshal style
doesn't train, and he never scores here ([candidates](#candidates)). The
cave is open on about 17% of days (22% from 16 badges)
([days](#days-badges-and-placement)); on its open days:

- **Jasmine** holds it most often on a new save, with 41%, then Giovanni
  on 28%, and from 1 badge she holds it on 18% to 32% through 4 badges.
- **Chuck** joins at 1 badge, once within reach, and holds it most often
  from then on, on 29% to 36% through 4: his Poliwrath gives the Water
  theme, and a Brawler trains. **Pryce** edges ahead at 20, 22, and 23.
- **Giovanni** holds it on 14% to 18% from 1 to 4 badges, 11% to 18%
  after.
- **Bugsy** joins at 2 badges, once his badge is won, with 2% to 6%.
  **Pryce** joins at 3, with 10% to 22%, **Bruno** at 4, with 1% to 5%,
  **Drake** at 5, with 6% to 15%, and **Will** at 6, with 1% to 4%.
- **Brock**, **Misty**, and **Brawly** take the rest, 2% to 13% each.
- Brawly, Drake, Bruno, and Koga are face-only, with no walking frames, so
  they give `QUIRK` here until their sheets are drawn, as Bruno does at
  Rock Tunnel; placement and the shares above don't change.

The scenes below follow one save.

**Scene 1: Jasmine, a walk at the player's pace** (0 badges, world
progress 0, day 18). The cave is open, and its draw falls on Jasmine (16
of 20): Giovanni was drawn first, at Diglett's Cave, and Brock and Misty
in Kanto, so Brawly's 4 is all that is left beside her 16. She is a
Stranger: her TR is 24, so her fame threshold, `min(80, 24 − 10) = 14`, is
above the player's TR 0, and she introduces herself:

```text
JASMINE: Um... I'm JASMINE. I use... the Steel type. Nice to  MEET
         meet you.
JASMINE: Oh, might I have a word?                             ASK
JASMINE: Walk it with me, out to the AZALEA side?             quest line
> Yes
JASMINE: Oh, thank you... Really, thank you.                  YES
```

Jasmine follows the player south through the cave to the Route 33 door:

```text
  (wild pairs, such as GEODUDE and ZUBAT, are tag battles,
   with JASMINE's best three beside the player's first three; at
   TR 24 her team is two, ONIX Lv 15 and MAGNEMITE Lv 13)
```

Her ONIX is level with the player's cap of 15: a partner who pulls her
weight, with her MAGNEMITE a step behind. At the south door:

```text
JASMINE: That's the AZALEA side. We made it through.          done line
JASMINE: That was wonderful... You're really strong.          PRAISE
JASMINE: Um... please take this MAGNET. I hope it helps.      GIFT
JASMINE: Goodbye... Please take care.                         BYE
```

MAGNET is the first entry of her
[pool](notable-haunt-reward-pools.md#jasmine), and the walk makes her Met
(10 points). She is back at her standing tile by the north door; the next
talk there is `AGAIN`, `QUIRK`, and `BYE`.

**Scene 2: Chuck, a walk that is given up, and one that isn't** (2 badges,
world progress 20, day 77). The cave's draw falls on Chuck (36 of 69). His
TR is 34, so his fame threshold, `min(80, 34 − 10) = 24`, is above the
player's TR 20, and he introduces himself:

```text
CHUCK: I'm CHUCK! My POKéMON crush stones and shatter bones!  MEET
CHUCK: Hey, kid! Eyes on me!                                  ASK
CHUCK: Walk it with me, out to the AZALEA side?               quest line
> Yes
CHUCK: WAHAHAH! That's the spirit!                            YES
```

His team is three, POLIWAG (Lv 21) and MANKEY and HITMONTOP (Lv 19), about
level with the player's cap of 20. After a hard fight with a wild pair,
the player turns back toward the Route 32 door, and its trigger stops
them:

```text
Giving up on the walk?                                        system line
> Yes
CHUCK: Hmm! Fine. I'll just train harder!                     NO
```

The walk ends with no reward, and Chuck is back at his standing tile with
the quest still open. The player rests and talks to him again. He has
introduced himself, so he greets with `AGAIN`, and proposes the same walk:

```text
CHUCK: WAHAHAH! You again! I'm getting used to that face!     AGAIN
CHUCK: Hey, kid! Eyes on me!                                  ASK
CHUCK: Walk it with me, out to the AZALEA side?               quest line
> Yes
CHUCK: WAHAHAH! That's the spirit!                            YES
```

This time they reach the Route 33 door together:

```text
CHUCK: That's the AZALEA side. We made it through.            done line
CHUCK: WAHAHAH! Great! That's real fighting spirit!           PRAISE
CHUCK: Take this BLACK BELT! Don't tell my wife I gave it     GIFT
       away!
CHUCK: See you! Keep training! Hah!                           BYE
```

BLACK BELT is the first entry of his
[pool](notable-haunt-reward-pools.md#chuck), and the walk makes him Met
(10 points).

**Scene 3: Drake, a talk without a walk** (5 badges, world progress 50,
day 128). The cave's draw falls on Drake (25 of 225). His TR is 79, so his
fame threshold, `min(80, 79 − 10) = 69`, is above the player's TR 50, and
he introduces himself. His sheet is face-only, so the walk can't start,
and the haunt behaves as if its quest were completed for the talk: the
greeting, `QUIRK`, and `BYE`, with the claim bit clear:

```text
DRAKE: I am DRAKE. I raise dragons. Do you know what that     MEET
       takes?
DRAKE: Dragons heed only those with true virtue. Remember     QUIRK
       that.
DRAKE: Go. And keep your heart strong.                        BYE
```

No walk is proposed when it can't be done ([design rule
5](#design-rules)). When Drake's sheet is drawn, the same placement will
offer the walk, with the claim bit still clear.

**What this example shows.** The cave on the road to Azalea is better with
company, and the ask is an invitation that reads the same from a Gym
leader at the player's own level and from one well ahead of them. The
reward is the crossing itself: the exit is the cave's far door, a wrong
exit costs nothing, and the walk can be started again. The hosts are a
regular and a rotation: Jasmine on a new save, Chuck from 1 badge,
Giovanni and Brock steady, and Pryce, Bruno, Drake, and Will arriving as
they come within reach. Bugsy's Gym is just past the Route 33 door, so he
is kept off until he has been beaten, and the face-only hosts show that a
walk is offered only by a trainer who can walk.

## Worked example: Ruins of Alph

**Tags.** Region Johto; themes Psychic and Rock; not elite; no hometown;
activities study and sightsee (trainers come to read the carvings and
puzzle over the Unown, or just to look); setting remote; capacity 1; quest
Catch me one, `{LOCAL}` SMEARGLE. Map `RuinsOfAlph_Outside_hns`, 46 by 48
tiles, with Route 36 meeting its north edge and Route 32 its east. The
standing tile is (31, 29), in the grass south of the chambers and seven
tiles west of the Route 32 gate's door at (38, 27); the buddy stands
beside it at (32, 29). Both tiles are free of collision and of the map's
objects: the nearest are the two fishermen at (28, 32) and (29, 32),
facing down, the small light at (33, 31), and the sign at (31, 24); the
Unown at (35, 21), the lab door at (36, 16), and the chambers' doors at
(28, 11) and (34, 42) are farther on. The map has 30 objects, and most of
them cluster round the chambers.

**Quest.** SMEARGLE is on the ruins' own [land
table](johto-encounter-tables.md#ruins-of-alph), outside the chambers: by
day it fills slot 2 at 20% and slot 9 at 4% of land encounters, and at
night slot 8 at 5%. So by day about one encounter in four in the grass is
a SMEARGLE, and at night about one in twenty. The haunt authors:

| Line | Text |
| --- | --- |
| Quest line | "A wild SMEARGLE lives around here. Catch one and show me?" |
| Done line | "That's a fine one. Thanks for showing me." |

`YES` gives the trainer's `YES` and `BYE`. The next talk with a SMEARGLE
in the party or the boxes opens the storage screen with everything else
dimmed; showing it plays the done line, `PRAISE`, the next reward-pool
entry through `GIFT`, and `BYE`, worth +10 friendship, and the player
keeps the SMEARGLE. With none to show, it is `NOT_READY` and `BYE`, and
the storage screen doesn't open. `NO` is the trainer's `NO`. The quest
stays open all placement. It needs no field move and no rod, and a
SMEARGLE is on the grass by day at every world progress ([design rule
5](#design-rules)).

**Who's likely, and why.** The setting is remote but the ruins are not
elite, so no aloof trainer is a candidate. Scores at 1 badge (world
progress 10; placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Misty | 4 (Starmie, Psychic) | 2 (Field marshal) | 1 (settled) | 7 | 49 |
| Giovanni | 4 (Rhyperior, Rock) | 0 | 1 (settled) | 5 | 25 |
| Brock | 2 (Aerodactyl, Rock) | 2 (Field marshal) | 0 (rising) | 4 | 16 |
| Blue | 2 (Alakazam, Psychic) | 2 (Tactician) | 0 (rising) | 4 | 16 |
| Brawly | 2 (Medicham, Psychic) | 0 | 1 (settled) | 3 | 9 |
| Falkner | 0 | 2 (Field marshal) | 0 (rising) | 2 | 4 |
| Will | 4 (Xatu, Psychic) | 2 (Field marshal) | 0 (rising) | 6 | out of reach |

Steven and Lance score 7 and 3 but are aloof, and Will, at TR 50, is more
than 30 above the player's TR 10 until 6 badges
([candidates](#candidates)). The ruins are two edges from Violet, so
Falkner isn't kept from them. The ruins are open on about 17% of days (22%
from 16 badges) ([days](#days-badges-and-placement)); on its open days,
after earlier haunts in the day's [fill](#fill) order have drawn their
trainers:

- **Blue** holds it most often from 0 to 4 badges: 35% on a new save and
  28% to 31% from 1 to 4 badges, 15% to 25% after. His Alakazam gives the
  Psychic theme, and the play-style table maps his Tactician style to
  study.
- **Giovanni** holds it on 16% on a new save and 13% to 24% after, on
  Rhyperior's Rock.
- **Misty** scores the most, but an earlier haunt has often drawn her: 13%
  to 22% through 4 badges, and 16% to 26% from 5, when she edges ahead of
  Blue.
- **Will** joins at 6 badges and leads from 6 to 20 badges, once within
  reach, with 19% to 28%.
- **Brock**, **Falkner**, and **Brawly** take the rest, 3% to 17% each.

The scenes below follow one save.

**Scene 1: Blue, a catch and a show** (1 badge, world progress 10, day
38). The ruins are open today, and Blue holds them (16 of 29): Giovanni,
Brock, and Misty were drawn first, at Mt. Moon outside, Viridian City, and
the Olivine Café. The player hasn't met him. His TR is 14, so his fame
threshold, `min(80, 14 − 10) = 4`, is at or below the player's TR 10: he
has heard of them.

```text
BLUE: You're {PLAYER}? Everyone's talking about you. Not me,  HEARD
      though.
BLUE: Hey, {PLAYER}. A second?                                ASK
BLUE: A wild SMEARGLE lives around here. Catch one and show   quest line
      me?
> Yes
BLUE: Heh, knew you'd say yes!                                YES
BLUE: Smell ya later!                                         BYE
```

The player walks into the grass south of the chambers by day and, a few
encounters later, catches a SMEARGLE. Back at the standing tile, Blue has
introduced himself, so he greets with `AGAIN`:

```text
BLUE: Oh, you again. Keep this up and I'll remember you!      AGAIN
  (the storage screen opens over the party and boxes, with
   everything but SMEARGLE dimmed; the player picks the
   SMEARGLE, which stays in the party)
BLUE: That's a fine one. Thanks for showing me.               done line
BLUE: Not bad! ...For someone who isn't me, anyway.           PRAISE
BLUE: Take this SILK SCARF. Gramps says I should share. Ugh.  GIFT
BLUE: Smell ya later!                                         BYE
```

SILK SCARF is the first entry of his
[pool](notable-haunt-reward-pools.md#blue). The quest adds 10 points (0 +
10 = 10), and he is now Met.

**Scene 2: Misty, a SMEARGLE already in the box** (3 badges, world
progress 30, day 47). Misty holds the ruins (49 of 94). Her TR is 33, so
her fame threshold, `min(80, 33 − 10) = 23`, is at or below the player's
TR 30, and she greets with `HEARD`. The SMEARGLE caught for Blue is in box
1 by now, but the asked bit is set only at `YES`, so she must be asked
first:

```text
MISTY: You're {PLAYER}? I've heard things. They'd better be   HEARD
       true!
MISTY: Okay, listen up!                                       ASK
MISTY: A wild SMEARGLE lives around here. Catch one and show  quest line
       me?
> Yes
MISTY: Now that's what I like to hear!                        YES
MISTY: See ya! ...PSYDUCK, get back in your ball! Not again!  BYE
```

The next talk opens the storage screen at once:

```text
MISTY: Oh, it's you again. Fine, I guess I'm getting used to  AGAIN
       you.
  (the storage screen opens; the player picks the SMEARGLE in
   box 1, which stays there)
MISTY: That's a fine one. Thanks for showing me.              done line
MISTY: Wow, not bad! You'd almost make a decent Water         PRAISE
       trainer!
MISTY: Take this MYSTIC WATER! Don't say I never gave you     GIFT
       anything!
MISTY: See ya! ...PSYDUCK, get back in your ball! Not again!  BYE
```

MYSTIC WATER is the first entry of her
[pool](notable-haunt-reward-pools.md#misty). The quest adds 10 points (0 +
10 = 10), and she is now Met. Had the player picked a dimmed POKéMON, or
cancelled, the talk would have ended with `BYE` and changed nothing.

**Scene 3: Will, not yet** (8 badges, world progress 80, day 61). Will
holds the ruins (36 of 124). His TR is 96, so his fame threshold is capped
at 80, which the player's TR 80 meets: he greets with `HEARD`. The player
asks, and answers Yes, with no SMEARGLE in the party or the boxes:

```text
WILL: So you are {PLAYER}. Your name has reached me, mask     HEARD
      and all.
WILL: Hmm. I have something to say.                           ASK
WILL: A wild SMEARGLE lives around here. Catch one and show   quest line
      me?
> Yes
WILL: Very good.                                              YES
WILL: Farewell. Do not keep me waiting next time.             BYE
```

On the way back to the grass, the player talks to him again, still
empty-handed:

```text
WILL: We meet again. I am beginning to know you.              AGAIN
WILL: You are not ready. My XATU sees it clearly.             NOT_READY
WILL: Farewell. Do not keep me waiting next time.             BYE
```

With the asked bit set and no match in the party or the boxes, the talk is
the greeting, `NOT_READY`, and `BYE`, and the storage screen doesn't open.
The quest stays open for the whole placement. Once a SMEARGLE is caught,
the same talk opens the storage screen, and STRANGE SOUVENIR, the first
entry of his [pool](notable-haunt-reward-pools.md#will), makes him Met
(10).

**What this example shows.** Catching is the challenge, and the ask sends
the player into the grass: the SMEARGLE is easy by day and a one-in-twenty
find at night, and the quest holds for the whole placement, so a player
who has to wait for daylight loses nothing. The player keeps the POKéMON,
and one SMEARGLE can answer for any trainer who asks. A theme and a style
pull on the same place: Misty brings Psychic and study and is drawn when
she is free, Blue only his Tactician style, and Will, from 6 badges, both.
The ruins are a remote place the scholars come to, and no Gym leader's
town is next door.

## Worked example: Ilex Forest

**Tags.** Region Johto; themes Grass and Bug; not elite; no hometown;
activities sightsee and lie low (trainers wander the shaded wood, or hide
in it from the road); setting remote; capacity 1; quest Catch me one,
`{LOCAL}` PICHU. Map `IlexForest_hns`, 82 by 73 tiles, with Route 34
meeting its north edge, a gate to Route 34 at (19, 13) and (20, 13) in the
north, and the gate to Azalea Town at (22, 63) in the south. The standing
tile is (20, 61), in the forest's southern clearing two tiles from the
Azalea gate's warp; the buddy stands beside it at (21, 61). Both tiles are
free of collision and of the map's objects; the nearest is the Hoothoot at
(24, 60). The map has 37 objects, most of them on the Farfetch'd and
shrine paths in the middle, and the forest's sign at (23, 27) and the
shrine's at (32, 36) are well away.

**Quest.** The catch species is one the player can show at any world
progress, so it is a slot's own cap ([design rule 5](#design-rules)): not
PARAS, which sits in a PARASECT-capped slot (day slot 4, night slot 5) and
so rolls only PARASECT late in the game. PICHU is
on the forest's own [land table](johto-encounter-tables.md#ilex-forest) as
its own cap in day slots 9 and 12 and night slot 9: by day slot 9 at 4%
and slot 12 at 1%, so 5% of land encounters, and at night slot 9 again at
4%. It can be found at every world progress, and by either light. The
haunt authors:

| Line | Text |
| --- | --- |
| Quest line | "A wild PICHU lives around here. Catch one and show me?" |
| Done line | "That's a fine one. Thanks for showing me." |

`YES` gives the trainer's `YES` and `BYE`. The next talk with a PICHU in
the party or the boxes opens the storage screen with everything else
dimmed; showing it plays the done line, `PRAISE`, the next reward-pool
entry through `GIFT`, and `BYE`, worth +10 friendship, and the player
keeps the PICHU. A PIKACHU doesn't count: it has its own dex number, so
only a PICHU that has not evolved can be shown. With none to show, it is
`NOT_READY` and `BYE`.

**Bugsy is kept out.** He is the forest's natural host, with Scizor's Bug
as his signature, but his Gym is a few steps past the south gate, in
Azalea. The gate building keeps the forest from counting as next door to
Azalea under [qualifier 5](#candidates), so that rule never reaches him.
[Qualifier 4](#candidates), the story rule from [design rule
2](#design-rules), does: Bugsy is never placed in Ilex Forest until his
badge. A trainer met a few steps from the Gym where the story shows him is
in two places at once, as Brock at the Pewter Museum would be.

**Who's likely, and why.** The setting is remote and the forest is not
elite, so no aloof trainer is a candidate. Scores at 1 badge (world
progress 10; placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Misty | 0 | 2 (Field marshal: sightsee) | 1 (settled) | 3 | 9 |
| Morty | 0 | 2 (Hexer: lie low) | 1 (settled) | 3 | 9 |
| Brock | 0 | 2 (Field marshal) | 0 (rising) | 2 | 4 |
| Falkner | 0 | 2 (Field marshal) | 0 (rising) | 2 | 4 |
| Bugsy | 4 (Scizor, Bug) | 0 | 1 (settled) | 5 | story (qualifier 4) |
| Koga | 0 | 2 (Hexer) | 0 (rising) | 2 | out of reach |
| Will | 0 | 2 (Field marshal) | 0 (rising) | 2 | out of reach |

Karen and Steven score 2 and 3 but are aloof, and Koga and Will, at TR 50,
are more than 30 above the player's TR 10 until 5 and 6 badges
([candidates](#candidates)). The forest is open on about 17% of days (22%
from 16 badges) ([days](#days-badges-and-placement)); on its open days:

- **Morty** holds it most often through 1 badge: 50% on a new save, 64% at
  1. A Hexer lies low, and a settled trainer sightsees.
- **Falkner** takes 19% to 32% through 1 badge, and Misty and Brock 7% to
  11% each.
- **Bugsy** joins at 2 badges, once his badge is won, and holds it most
  often from then on, on 29% to 59% of its open days: a signature theme
  scores 4 or 5, against the others' 2 or 3.
- **Morty** falls to 10% to 19% after, Falkner to 11% to 21%, **Koga**
  joins at 5 badges with 10% to 15%, and **Will** at 6, with 8% to 12%.
- Misty and Brock hold it on 4% to 11% each from 2 badges.

The scenes below follow one save.

**Scene 1: Morty, a catch for the ghost-watcher** (1 badge, world progress
10, day 44). The forest is open today, and the draw falls on Morty (9 of
13): Misty and Falkner were drawn first, at the Route 34 Day-Care and the
Game Corner. Bugsy is the forest's best fit, but he is kept out. On this
same day, with the player's second badge in hand, the draw would have
fallen on Bugsy (25 of 33). Morty is a Stranger: his TR is 30, so his fame
threshold, `min(80, 30 − 10) = 20`, is above the player's TR 10, and he
introduces himself:

```text
MORTY: I'm MORTY. I train to see what others cannot.          MEET
MORTY: Ah, a moment of your time.                             ASK
MORTY: A wild PICHU lives around here. Catch one and show     quest line
       me?
> Yes
MORTY: Thank you. I sensed you would agree.                   YES
MORTY: Until we meet again. Keep your eyes open.              BYE
```

The player walks into the grass round the clearing and, after a patient
while (about one encounter in twenty by day), catches a PICHU. Back at the
standing tile, Morty has introduced himself, so he greets with `AGAIN`:

```text
MORTY: We meet again. I sense we will grow close.             AGAIN
  (the storage screen opens over the party and boxes, with
   everything but PICHU dimmed; the player picks the PICHU,
   which stays in the party)
MORTY: That's a fine one. Thanks for showing me.              done line
MORTY: Remarkable. The legend may yet choose you.             PRAISE
MORTY: Take this SPELL TAG. It may help you see further.      GIFT
MORTY: Until we meet again. Keep your eyes open.              BYE
```

SPELL TAG is the first entry of his
[pool](notable-haunt-reward-pools.md#morty). The quest adds 10 points (0 +
10 = 10), and he is now Met.

**Scene 2: Bugsy, the same PICHU** (2 badges, world progress 20, day 71).
The forest is open, and its draw falls on Bugsy (25 of 33): his badge, won
at Azalea (+10), lifts the bar. The player beat him there, so he is Met
and greets with `AGAIN`. The PICHU from Morty's talk is still in the
party, but the asked bit is set only at `YES`:

```text
BUGSY: Hi again! I'm starting to learn your habits. For       AGAIN
       research!
BUGSY: Oh! Hey, hey, wait a second!                           ASK
BUGSY: A wild PICHU lives around here. Catch one and show     quest line
       me?
> Yes
BUGSY: Yes! Science thanks you! I do, too!                    YES
BUGSY: Bye! If you spot a rare bug, tell me first!            BYE
```

The next talk opens the storage screen at once, and the player picks the
same PICHU again:

```text
BUGSY: Hi again! I'm starting to learn your habits. For       AGAIN
       research!
  (the storage screen opens; the player picks the PICHU in
   the party, which stays there)
BUGSY: That's a fine one. Thanks for showing me.              done line
BUGSY: Wow! That was amazing! Can I write it down?            PRAISE
BUGSY: Take this SILVER POWDER! I found it during my          GIFT
       research.
BUGSY: Bye! If you spot a rare bug, tell me first!            BYE
Registered BUGSY's number in the POKéGEAR.                    system line
```

SILVER POWDER is the first entry of his
[pool](notable-haunt-reward-pools.md#bugsy). The quest adds 10 points (10 +
10 = 20), which crosses the Friend threshold, so he hands over his
number. One PICHU has answered for two trainers: showing it moves nothing.

**Scene 3: Koga, too soon** (5 badges, world progress 50, day 48). Koga
holds the forest (4 of 32). His TR is 77, so his fame threshold, `min(80,
77 − 10) = 67`, is above the player's TR 50, and he introduces himself.
The player asks, and answers Yes. By now the PICHU of the earlier days has
grown into a PIKACHU, and none is in the party or the boxes:

```text
KOGA: I am KOGA. I live in shadows, a ninja!                  MEET
KOGA: Hm? Just a moment.                                      ASK
KOGA: A wild PICHU lives around here. Catch one and show me?  quest line
> Yes
KOGA: Fwahahaha! Good. A wise choice.                         YES
KOGA: Until our paths cross again. Fwahahaha!                 BYE
```

On the way past, the player talks to him again, still empty-handed:

```text
KOGA: Fwahaha! You again. Your steps are familiar to me now.  AGAIN
KOGA: Too soon. Patience is the first of the ninja arts.      NOT_READY
KOGA: Until our paths cross again. Fwahahaha!                 BYE
```

The storage screen doesn't open, and the quest stays open for the whole
placement. A PICHU caught later today gets the player POISON BARB, the
first entry of his [pool](notable-haunt-reward-pools.md#koga), and makes
him Met (10).

**What this example shows.** Catching is the challenge, and the ask sends
the player into the grass for a rarity: the PICHU is a one-in-twenty find,
and a PIKACHU doesn't answer. The player keeps the POKéMON, so one PICHU
can show for any trainer who asks. The forest is the Bug and Grass place,
and it is Bugsy's by fit, but his Gym is a few steps past the south gate:
the story keeps him out until the player has beaten him, and the early
days belong to Morty and Falkner. After the badge he holds it on more of
its open days than any other host, and the early days belong to Morty and
Falkner.

## Worked example: Route 34 Day-Care

**Tags.** Region Johto; no theme types; not elite; no hometown; activities
relax and sightsee (trainers come to sit a while, and to look round a
place where eggs are minded); setting public; capacity 1; quest Egg
sitting. Map `Route34_DayCare_hns`, the Day-Care house on Route 34, a
single room whose only exit is the warp at (1, 4) in the west wall. The
standing tile is (1, 6), in the room's south-west corner, two steps south
of the door, with a wall to the west and to the south; the buddy stands
beside it at (2, 6). Both tiles are free of collision and of the room's
objects and warp: the bookshelves along the north wall at (2-5, 1), the
clerk at (10, 3), the Day-Care's DITTO at (12, 4), and the Day-Care lady
at (3, 8), behind the south wall. The haunt adds nothing to the Day-Care's
own service, and its lines say nothing of it ([design rule
2](#design-rules)).

**Quest.** A trainer who looks in at the Day-Care asks the player to hold
on to an egg: a favour of trust, in the one place on the road where eggs
are minded. The haunt uses the [Egg sitting](#egg-sitting) proposal,
"Could you hold on to this egg for a while?", which mentions no hatching
and no keeping and needs no line of its own. Egg sitting asks a favour by
design, so every trainer the Day-Care can draw can voice it ([design rule
1](#design-rules)), and it can be done whenever the Day-Care is open: the
egg goes to the party, or to the PC when the party is full ([design rule
5](#design-rules)).

**Who's likely, and why.** Scores at 1 badge (world progress 10;
placeholder weights):

| Trainer | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: |
| Misty | 2 (Field marshal) | 1 (settled) | 3 | 9 |
| Brock | 2 (Field marshal) | 0 (rising) | 2 | 4 |
| Falkner | 2 (Field marshal) | 0 (rising) | 2 | 4 |
| Jasmine | 2 (Turtle) | 0 (rising) | 2 | 4 |
| Whitney | 2 (Turtle) | 1 (settled) | 3 | kept off |
| Pryce | 2 (Turtle) | 0 (rising) | 2 | out of reach |

With no theme and no hometown, only the activities score. Relax and
sightsee are the Field marshal's and the Turtle's, so the Day-Care is
theirs, and a settled trainer scores one more. Steven, Wallace, and Glacia
would score too, but they are aloof, and a public haunt never draws them
([candidates](#candidates)). Pryce's TR 46 is more than 30 above the
player's 10, so he is out of reach at 1 badge. Whitney is Goldenrod's Gym
Leader and Route 34 meets Goldenrod, so the Day-Care is next door to her
Gym: qualifier 5 keeps her off until her badge. Before the Radio Tower
quiz is solved, qualifier 4 keeps her off as well, since her morning
outing to the Tower stands a short walk away; these examples assume the
quiz is solved. The Day-Care is open on 17% to 21% of days
([days](#days-badges-and-placement)); on its open days:

- **Jasmine** holds it most often through 2 badges, on 43% to 47% of its
  open days, and on 11% to 23% after. Her Gym is in Olivine, far from
  Route 34, so she comes before her badge.
- **Falkner** takes 34% through 2 badges and 12% to 26% after, a Field
  marshal's sightsee.
- **Whitney** joins at 3 badges, her own, and holds it on 10% to 34% of
  its open days; she leads at 3 and 4 badges.
- **Pryce** joins at 3 badges, once within reach, with 11% to 35%; from 6
  badges through 17 he is the Day-Care's regular.
- **Misty and Brock** take 5% to 12% each, and **Will** joins at 6 badges
  with 7% to 15%.
- On 1% of its open days through 2 badges the Day-Care stands empty, when
  everyone drawable was drawn elsewhere first.

**The eggs.** Each trainer's egg is their highest-numbered filler slot,
walked back to what breeding would give ([the egg](#the-egg)):

| Trainer | Filler slot | Egg | Egg cycles | Steps to hatch | Egg move from the pool |
| --- | --- | --- | ---: | ---: | --- |
| Falkner | 6, Honchkrow | MURKROW | 20 | about 5,400 | BRAVE BIRD (his pool's first Murkrow egg move; TAILWIND is not one) |
| Jasmine | 6, Bronzong | BRONZOR | 20 | about 5,400 | none: BRONZOR has no egg moves |
| Whitney | 5, Girafarig | GIRAFARIG | 20 | about 5,400 | none: no move in her pool is a Girafarig egg move |
| Pryce | 6, Abomasnow | SNOVER | 20 | about 5,400 | none: no move in his pool is a Snover egg move |

Whitney's slot 6 is Blissey, an ace, so her egg comes from slot 5. The
scenes below follow one save.

**Scene 1: Falkner, an egg at the Day-Care** (1 badge, world progress 10,
day 5). The Day-Care is open, and its draw falls on Falkner (4 of 8). The
player beat him at Violet City for their first badge (+10), so he is Met
and greets with `AGAIN`:

```text
FALKNER: Oh, hello again! We keep running into each other,    AGAIN
         don't we?
FALKNER: Excuse me, if I may!                                 ASK
FALKNER: Could you hold on to this egg for a while?           quest line
> Yes
FALKNER: Thank you! Father always said to rely on good        YES
         friends.
{PLAYER} received an EGG.                                     system line
FALKNER: Take care! Keep your spirits soaring!                BYE
```

The claim bit is set, with no reward and no friendship yet: both wait for
the hatching. Falkner now has an outstanding egg, and the haunt's
follow-up bit is set, so this meeting never asks after it. Talking to him
again today is `AGAIN`, `QUIRK` ("Some say a jolt of electricity clips a
bird's wings. Nonsense!"), and `BYE`.

**Scene 2: the hatching** (2 badges, world progress 20, day 22). The
player has walked about 6,000 steps with the egg in the party, and it has
hatched into MURKROW, Lv 1, with BRAVE BIRD among its moves. Falkner holds
the Day-Care again (4 of 8), a new placement, and the hatched follow-up
takes the place of the proposal:

```text
FALKNER: Oh, hello again! We keep running into each other,    AGAIN
         don't we?
FALKNER: Still holding on to my egg?                          follow-up
FALKNER: It hatched?! ...It's already attached to you. Keep   hatched
         it. It belongs with you now.
FALKNER: Magnificent! Even my father would admire that.       PRAISE
FALKNER: Take this SHARP BEAK. You've earned it, fair and     GIFT
         square.
FALKNER: Take care! Keep your spirits soaring!                BYE
Registered FALKNER's number in the POKéGEAR.                  system line
```

This is the first line that says the player keeps the hatchling. SHARP
BEAK is the first entry of his
[pool](notable-haunt-reward-pools.md#falkner), and the quest adds 10
points (10 + 10 = 20), which crosses the Friend threshold, so he hands
over his number. The follow-up never touched the claim bit, so the
Day-Care's own quest is still open: the next talk proposes another egg,
his second.

**Scene 3: Whitney, an egg given back** (3 badges, world progress 30, day
37). Whitney is no longer kept off: the player beat her at Goldenrod for
their third badge (+10), so she is Met. The Day-Care is open, and its draw
falls on her (9 of 21). She gives her GIRAFARIG egg, which knows no egg
move:

```text
WHITNEY: Hiii again! I remember you! We should hang out more! AGAIN
WHITNEY: Ooh, ooh, I have an idea!                            ASK
WHITNEY: Could you hold on to this egg for a while?           quest line
> Yes
WHITNEY: Yay! You're the best!                                YES
{PLAYER} received an EGG.                                     system line
WHITNEY: Bye-bye! Call me sometime, 'kay?                     BYE
```

A week later, on day 44, Whitney holds the Day-Care again (9 of 30). The
player has walked only a little with the egg and would rather not keep it:

```text
WHITNEY: Hiii again! I remember you! We should hang out more! AGAIN
WHITNEY: Still holding on to my egg?                          follow-up
WHITNEY: Thanks for keeping it safe. Could you hold on to it  still an egg
         a little longer?
> No
WHITNEY: Of course. Thanks for looking after it.              given back
WHITNEY: Bye-bye! Call me sometime, 'kay?                     BYE
```

The egg leaves the party and is settled with no reward, no friendship, and
no penalty. Her eggs-given count stays at 1, so the next talk proposes
again, and a yes gives her second egg.

**What this example shows.** The ask suits the place: in a Day-Care,
holding an egg is a small favour of trust, not a test. Egg sitting spans
meetings, so the egg is given on one day and settled on another, wherever
the trainer is placed. The trainer's touch is small: Falkner's egg knows a
move he uses, and the other three trainers' know none. A hatched egg pays
and is the first to say the player keeps it; an egg handed back costs
nothing but the reward. And the draw follows the story: Whitney, who would
otherwise be the Day-Care's regular, is kept off until her badge, so the
early Day-Care belongs to Jasmine and Falkner, and Pryce arrives once he
is within reach.

## Worked example: Goldenrod Game Corner

**Tags.** Region Johto; no theme types; not elite; hometown Goldenrod
(Whitney); activities gamble and sightsee; setting public; capacity 1;
quest Swap battle. Map `GoldenrodCity_GameCorner_hns`, the city's Game
Corner: two banks of slot machines (x 5-6 and x 10-11, y 6-10), the coin
clerk at (3, 2), the prize clerks at (16, 2) and (18, 2), the two VOLTORB
FLIP attendants at (16, 5) and (16, 8), and six patrons, among them the
Pokéfan at (2, 6) and the gentleman at (4, 9). The door is the warp at (2,
12), on the south wall. The standing tile is (1, 11), in the south-west
corner, one step up from the walkway along the south wall, and the buddy
stands just above it at (1, 10), so the tile in front of the door stays
clear for a player walking in. Both tiles are free of collision
and of the room's objects and warp, clear of the Pokéfan and the
gentleman. The haunt adds nothing to the coin clerk, the prizes, or
VOLTORB FLIP, and its lines say nothing of them ([design rule
2](#design-rules)).

**Quest.** "One POKéMON each. Pick your best?" It reads like a bet across
the slot machines, which a Game Corner is for. After the pick the twist
comes: the player fights with the trainer's signature ace, and the trainer
with a copy of the player's pick, so the house plays the player's own
stake back at them. It is a stunt any trainer, strong or weak, would pull
in an arcade, and it can always be done: every player has a POKéMON to
pick, and nothing can be lost ([design rule 1](#design-rules), [design
rule 5](#design-rules)). The haunt uses the [Swap battle](#swap-battle)
default lines:

| Line | Text |
| --- | --- |
| Quest line | "One POKéMON each. Pick your best?" |
| Reveal | "Here's the twist: you take {ACE}, and I'll take yours!" |
| Done line | "You made it listen. Not bad at all." |
| Loss line | "It had a mind of its own. Try again?" |

**Who's likely, and why.** Scores at 2 badges (world progress 20;
placeholder weights):

| Trainer | Style | Momentum | Hometown | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Misty | 2 (Field marshal) | 1 (settled) | 0 | 3 | 9 |
| Brock | 2 (Field marshal) | 0 (rising) | 0 | 2 | 4 |
| Falkner | 2 (Field marshal) | 0 (rising) | 0 | 2 | 4 |
| Whitney | 0 | 1 (settled) | 3 | 4 | kept off |
| Will | 2 (Field marshal) | 0 (rising) | 0 | 2 | out of reach |

With no theme, only the activities and the hometown score. Sightsee is the
Field marshal's, and gambling is the Gambler's, but every Gambler stays in
their own region and none travels to Johto ([candidates](#candidates)).
Whitney's hometown is Goldenrod, which puts her highest (a hometown's 3
and a settled trainer's 1), though gambling and sightseeing are not a
Turtle's activities. She is also Goldenrod's Gym Leader, so the Game
Corner is next door to her Gym: qualifier 5 keeps her off until her badge,
and, before the Radio Tower quiz is solved, qualifier 4 keeps her off for
the Tower's sake. These examples assume the quiz is solved. The corner is
open on 17% to 21% of days ([days](#days-badges-and-placement)); on its
open days:

- **Falkner** holds it most often through 2 badges, on 55% to 57% of its
  open days, and on 17% to 31% after.
- **Whitney** joins at 3 badges, her own, and from then on holds it most
  often, on 35% to 58%: her hometown's pull and a settled trainer's
  momentum make her its regular.
- **Misty** takes 8% to 16%, **Brock** 7% to 19%, and **Will** joins at 6
  badges with 10% to 20%.
- Through 2 badges, 11% to 12% of open days find the corner empty, when
  everyone drawable was drawn elsewhere first; once Whitney can come, up
  to 1%.

The scenes below follow one save.

**Scene 1: the empty corner** (2 badges, world progress 20, day 25). The
Game Corner is open, and nobody stands at (1, 11). Falkner is at the Ruins
of Alph, Misty at the Vermilion harbour, and Brock in Viridian City, and
Whitney is kept off, so the draw has no one left. The player sees an
ordinary arcade, with the door and the walkway as always.

**Scene 2: Falkner, a bird that won't listen** (day 27). The corner opens
again, and its draw falls on Falkner (4 of 13). The player beat him at
Violet City, so he is Met. His TR is 37, so his team level is 23, and his
signature Pidgeot (slot 1) steps down to PIDGEOTTO (Pidgeot needs Lv 36):
`{ACE}` says PIDGEOTTO, Lv 23. The player's level cap at TR 20 is 20, so
it stands three levels above the cap and may loaf:

```text
FALKNER: Oh, hello again! We keep running into each other,    AGAIN
         don't we?
FALKNER: Excuse me, if I may!                                 ASK
FALKNER: One POKéMON each. Pick your best?                    quest line
> Yes
FALKNER: Thank you! Father always said to rely on good        YES
         friends.
  (the choose-one screen; the player picks their strongest,
   Lv 21)
FALKNER: Here's the twist: you take PIDGEOTTO, and I'll take  reveal
         yours!
  (PIDGEOTTO loafs around twice, and the copy wins)
FALKNER: It had a mind of its own. Try again?                 loss line
FALKNER: Take care! Keep your spirits soaring!                BYE
```

A loss costs nothing: the claim bit stays clear, and the next talk
proposes again. Knowing the twist now, the player picks a Lv 17 MAGNEMITE,
which resists Flying moves, and wins despite one more loafing turn:

```text
FALKNER: Oh, hello again! We keep running into each other,    AGAIN
         don't we?
  (proposal, yes, the pick, the reveal, and the battle)
FALKNER: You made it listen. Not bad at all.                  done line
FALKNER: Magnificent! Even my father would admire that.       PRAISE
FALKNER: Take this SHARP BEAK. You've earned it, fair and     GIFT
         square.
FALKNER: Take care! Keep your spirits soaring!                BYE
Registered FALKNER's number in the POKéGEAR.                  system line
```

SHARP BEAK is the first entry of his
[pool](notable-haunt-reward-pools.md#falkner). The win is the quest (+10),
which makes 20 with the badge, so he is a Friend and hands over his
number; the loss added nothing.

**Scene 3: Whitney, a drill that obeys** (3 badges, world progress 30, day
41). Whitney is no longer kept off: the player beat her for their third
badge (+10), so she is Met. The Game Corner is open, and its draw falls on
her (16 of 24). Her TR is 32, so her team level is 20, and her signature
MILTANK (slot 1) never evolves: `{ACE}` says MILTANK, Lv 20, which is
under the player's cap of 23 and always obeys:

```text
WHITNEY: Hiii again! I remember you! We should hang out more! AGAIN
WHITNEY: Ooh, ooh, I have an idea!                            ASK
WHITNEY: One POKéMON each. Pick your best?                    quest line
> Yes
WHITNEY: Yay! You're the best!                                YES
  (the choose-one screen; the player picks their strongest,
   Lv 22)
WHITNEY: Here's the twist: you take MILTANK, and I'll take    reveal
         yours!
  (a singles battle: the player's MILTANK against a copy of
   their own pick; the player wins)
WHITNEY: You made it listen. Not bad at all.                  done line
WHITNEY: Wow! That was so cool! MILTANK thinks so too!        PRAISE
WHITNEY: This MOOMOO MILK is for you! Yay, presents!          GIFT
WHITNEY: Bye-bye! Call me sometime, 'kay?                     BYE
Registered WHITNEY's number in the POKéGEAR.                  system line
```

The real party comes back untouched, and the player gains no experience.
MOOMOO MILK is the first entry of her
[pool](notable-haunt-reward-pools.md#whitney), and with the badge's 10 she
reaches 20, a Friend. Talking to her again today is `HELLO`, `QUIRK`
("Waaaah! ...Sorry. I cry when I lose. I'm fine now!"), and `BYE`.

**What this example shows.** An arcade asks for a bet, and the swap turns
the player's own best against them: a stunt, not a test, and free to
retry. The same quest is a real puzzle with Falkner and an easy win with
Whitney, because the ace obeys only up to the player's cap: Falkner's
PIDGEOTTO is three levels over it, Whitney's MILTANK three under. And the
corner is the clearest case of the Goldenrod rule: the city's own leader,
with the strongest pull anywhere, is kept off until her badge, so the
early corner is Falkner's or empty, and from the third badge it is hers.

## Worked example: National Park

**Tags.** Region Johto; themes Bug and Normal; not elite; no hometown;
activities relax and sightsee (trainers come to walk the lawns and watch
the bugs); setting public; capacity 1; quest [Wanted](#wanted). Map
`NationalPark_Normal_hns`, the park's open lawns, entered by the south
gate's warps at (11-14, 49) and the east gate's at (40, 19). The standing
tile is (21, 33), on the grass south of the central lawns, and the buddy
stands beside it at (22, 33). Both tiles are free of collision and of the
map's objects and triggers; the nearest are Jack at (25, 30) and the lass
at (22, 39), and the Bug-Catching Contest's sign at (31, 33) is ten tiles
east. The park's Bug-Catching Contest is not this haunt's map: the gate
sends everyone to the normal map, and only a player who enters the contest
is warped to `NationalPark_BugContest_hns`, whose tables sit under
day-suffixed keys that Wanted never reads (it reads the base header
alone). So the catalog lists the normal map alone, and the haunt adds
nothing to the contest or its gate ([design rule 2](#design-rules)).

**Quest.** The park is where Johto's bug catchers and trainers meet, so a
trainer asking for a species that lives on its lawns is the one ask that
reads true from everyone: a trade for a POKéMON of the place. The haunt
uses the [Wanted](#wanted) proposal, "I'm looking for {WANTED}. Got one to
trade?", and the default done line, "A fair trade. Look after that one."
It is a [Trade](#trade) with a fixed ask, so the held item rule, the trade
scene, the received filler, the traded slot, and the trade-back are
Trade's ([design rule 1](#design-rules)). The wanted species is derived,
never authored: the strongest species that lives on the park's land table
and shares a type with the trainer's aces, and the offered filler is the
trainer's best filler worth no more than it ([Wanted](#wanted)). The land
table, day and night, is the only table the park's base header has, and
its species, with each line's value (the best final form's base stat
total), are:

| Line value | Local species |
| ---: | --- |
| 545 | TOGEPI (Togekiss) |
| 525 | STANTLER (Wyrdeer) |
| 520 | GIRAFARIG (Farigiraf) |
| 505 | NIDORAN♀ and NIDORINA, NIDORAN♂ and NIDORINO (Nidoqueen, Nidoking), MURKROW (Honchkrow) |
| 500 | PSYDUCK and GOLDUCK, GASTLY and HAUNTER (Gengar), SCYTHER, PINSIR |
| under 500 | MISDREAVUS, NOCTOWL, GRANBULL, VENOMOTH, ARIADOS, BUTTERFREE, BEEDRILL, SUNKERN, and their earlier stages |

Scores at 1 badge (world progress 10; placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | --- | ---: | ---: | ---: | ---: |
| Whitney | 4 (Miltank, Normal) | 2 (Turtle) | 1 (settled) | 7 | 49 |
| Falkner | 4 (Pidgeot, Normal) | 2 (Field marshal) | 0 (rising) | 6 | 36 |
| Bugsy | 4 (Scizor, Bug) | 0 | 1 (settled) | 5 | 25 |
| Misty | 0 | 2 (Field marshal) | 1 (settled) | 3 | 9 |
| Giovanni | 2 (Persian, Normal) | 0 | 1 (settled) | 3 | 9 |
| Brock | 0 | 2 (Field marshal) | 0 (rising) | 2 | 4 |
| Jasmine | 0 | 2 (Turtle) | 0 (rising) | 2 | 4 |
| Pryce | 0 | 2 (Turtle) | 0 (rising) | 2 | out of reach |

The park's two themes pull the Normal and Bug aces up, and relax and
sightsee add the Turtle's and the Field marshal's. Aloof trainers are not
candidates at a public haunt. The park is open on 17% to 20% of days
([days](#days-badges-and-placement)); on its open days:

- **Whitney** and **Falkner** hold it between them at every badge count:
  Whitney on 28% to 45%, Falkner on 26% to 37%. Goldenrod's Gym is not
  next door to the park, so Whitney comes before her badge.
- **Bugsy** comes for the Bug theme on 9% to 19%; his Gym is in Azalea,
  far from the park.
- **Giovanni** takes 1% to 6%, **Jasmine** 2% to 8%, and **Misty and
  Brock** 1% to 3% each. **Pryce** joins at 3 badges, once within reach,
  with 3% to 9%, and **Will** at 6 with 1% to 4%.

What each likely host wants and offers, from the land table and the
catalog rosters, with each trainer at a badge count where they can be
drawn here ([days](#days-badges-and-placement)):

| Trainer (ace types) | Wanted | Offer |
| --- | --- | --- |
| Whitney (Normal) | STANTLER, Normal (525) | Slot 5, GIRAFARIG (520); URSARING's line (555) is above |
| Falkner (Normal, Flying, Steel) | STANTLER, Normal | Slot 6, HONCHKROW's line (505), over DODRIO and XATU (470) |
| Bugsy (Bug, Steel, Fighting) | SCYTHER, Bug (ties PINSIR at 500, lower number) | Slot 6, ARIADOS's line (400); YANMEGA (515) is above |
| Giovanni (Ground, Rock, Normal, Poison) | STANTLER, Normal | Slot 3, NIDOQUEEN's line (505), over DUGTRIO and MAROWAK (425) |
| Pryce (Ice, Ground, Dark) | MURKROW, Dark (505) | Slot 6, ABOMASNOW's line (494); CLOYSTER (525) is above |
| Jasmine (Steel, Ground, Electric) | TOGEPI: nothing local shares a type, so the fallback names the strongest species of any type (545) | Slot 2, MAGNEZONE's line (535) |

Every host has a fair offer: the only two trainers with none here, Lance
and Clair, are aloof and are never placed at a public haunt, so [no fair
offer](#no-fair-offer) never plays. The scenes below follow one save.

**Scene 1: Whitney, STANTLER for GIRAFARIG** (1 badge, world progress 10,
day 5). The park is open, and its draw falls on Whitney (49 of 114). Her
TR is 28, so her fame threshold, `min(80, 28 - 10) = 18`, is above the
player's TR 10, and she introduces herself. Her offered filler is slot 5,
Girafarig, at member level 18, so GIRAFARIG. The party screen opens with
only the player's STANTLER lit, and the player picks DASHER, a Lv 14
STANTLER caught on the park's lawns:

```text
WHITNEY: Hi! I'm WHITNEY! Everyone got into POKéMON, so I did MEET
         too!
WHITNEY: Ooh, ooh, I have an idea!                            ASK
WHITNEY: I'm looking for STANTLER. Got one to trade?          quest line
> Yes
WHITNEY: Yay! You're the best!                                YES
WHITNEY: My GIRAFARIG for your STANTLER, then.                offer
  (the party screen; the player picks DASHER, and the trade
   scene plays)
WHITNEY: A fair trade. Look after that one.                   done line
WHITNEY: Wow! That was so cool! MILTANK thinks so too!        PRAISE
WHITNEY: This MOOMOO MILK is for you! Yay, presents!          GIFT
WHITNEY: Bye-bye! Call me sometime, 'kay?                     BYE
```

There is no value check: DASHER's line value, Wyrdeer's 525, is at least
GIRAFARIG's 520 by construction. The player receives a Lv 14 GIRAFARIG,
DASHER's level, with OT WHITNEY, her fixed personality for that slot, and
Girafarig's level-up moves at Lv 14. MOOMOO MILK is the first entry of her
[pool](notable-haunt-reward-pools.md#whitney), and the quest makes her Met
(10 points). DASHER now holds her slot 5; as a trained member it would
become WYRDEER only at member level 35, so for now it battles as STANTLER.

**Scene 2: Bugsy, a Bug for a Bug** (3 badges, world progress 30, day 17).
The park is open, and its draw falls on Bugsy (25 of 122). The player beat
him at Azalea for their second badge, so he is Met. He wants SCYTHER and
offers his slot 6, Ariados, which at member level 17 is SPINARAK (Ariados
needs Lv 22). The player picks a Lv 23 SCYTHER:

```text
BUGSY: Hi again! I'm starting to learn your habits. For       AGAIN
       research!
BUGSY: Oh! Hey, hey, wait a second!                           ASK
BUGSY: I'm looking for SCYTHER. Got one to trade?             quest line
> Yes
BUGSY: Yes! Science thanks you! I do, too!                    YES
BUGSY: My SPINARAK for your SCYTHER, then.                    offer
  (the party screen; the player picks their SCYTHER, and the
   trade scene plays)
BUGSY: A fair trade. Look after that one.                     done line
BUGSY: Wow! That was amazing! Can I write it down?            PRAISE
BUGSY: Take this SILVER POWDER! I found it during my          GIFT
       research.
BUGSY: Bye! If you spot a rare bug, tell me first!            BYE
Registered BUGSY's number in the POKéGEAR.                    system line
```

The player receives a Lv 23 SPINARAK, not an ARIADOS: the received filler
is never built above the offered stage, though Lv 23 is past Ariados's Lv
22. SILVER POWDER is the first entry of his
[pool](notable-haunt-reward-pools.md#bugsy), and with the badge's 10 he
reaches 20, a Friend. His slot 6 is now the player's SCYTHER, which
evolves forward on his team from member level 35.

**Scene 3: Whitney again, the trade-back** (3 badges, world progress 30,
day 28). The park is open and Whitney holds it again (49 of 82), in a new
placement. She still holds DASHER's slot, so her quest is the
[trade-back](#trade-back). The player beat her for their third badge
(+10), so with Scene 1's 10 she is a Friend, and the player's GIRAFARIG
has grown to Lv 22:

```text
WHITNEY: Hiii, {PLAYER}! I'm so glad to see you!              HELLO
WHITNEY: Ooh, ooh, I have an idea!                            ASK
WHITNEY: I'd trade DASHER back for the one you got from me.   quest line
         Interested?
> Yes
WHITNEY: Yay! You're the best!                                YES
  (the party screen, with only Whitney's GIRAFARIG lit; the
   trade scene plays)
WHITNEY: A fair trade. Look after that one.                   done line
WHITNEY: Wow! That was so cool! MILTANK thinks so too!        PRAISE
WHITNEY: This SILK SCARF is for you! Yay, presents!           GIFT
WHITNEY: Bye-bye! Call me sometime, 'kay?                     BYE
```

There is no value check on a trade-back. DASHER comes home at Lv 22, the
GIRAFARIG's level, with its nickname, nature, IVs, and ability. SILK SCARF
is the second entry of her pool, and the quest takes her to 30. Her slot 5
is her own GIRAFARIG again.

**What this example shows.** Wanted turns what lives on the lawns into the
ask: the player catches a POKéMON of the place and trades it for one of
the trainer's fillers, with no list to author and no value check beyond
the derivation itself. The wanted species follows the trainer's aces, so
Whitney and Falkner want STANTLER, Bugsy SCYTHER, and Pryce MURKROW; a
trainer whose types find nothing local, like Jasmine, falls to the
strongest species of any type. The offer is always fair by construction,
so the park's regulars never hit a dead end. And the contest map changes
nothing: the base header is all Wanted reads. It is the first worked
[Wanted](#wanted) haunt, and it reuses Trade's scene and its trade-back.

## Worked example: Burned Tower

**Tags.** Region Johto; themes Ghost and Fire; not elite; no hometown;
activities lie low and sightsee (trainers come to a ruin for quiet, and to
look at what the fire left); setting remote; capacity 1; quest Lost
something. Map `BurnedTower_1F_hns`, the tower's ground floor, the one map
the catalog lists. B1F is reached only by falling through 1F's holes and
holds a Strength boulder at (6, 13), and the hole at (16, 12) is opened by
a script the map check can't see, so every spot and the stand are on 1F,
on the entrance's side (the door at (15, 22) to Ecruteak City), and away
from it. The standing tile is (21, 7), near the east end of the long hall
along y 7-8, two tiles short of the passage down the tower's east side (x
23-25); the buddy stands beside it at (22, 7). The pair keeps to the hall's
north row: the south row's (22, 8) and (23, 8) are the hall's only way to
the east passage, and with the pair on them the fire-breather at (14, 4),
the ETHER at (3, 7) and the rest of the hall would be cut off. Both tiles
are free of collision and of the map's objects, warps, triggers, and signs: the
B1F warp at (24, 10) is three rows below, Silver's trigger at (15, 12) and
the hole at (16, 12) are well west, and the nearest people, the
fire-breather and the burglar at (3, 15), are far off. Eusine's and Morty's own
copies at (15, 19) and (9, 20) show only before the beasts' release, which
comes before Morty's badge, and the haunt's lines speak only of the ruin
([design rule 2](#design-rules)).

**Lost spots**, in authored order, each checked against the map's
collision:

| # | Spot | Tile | Found from | Hint |
| ---: | --- | --- | --- | --- |
| 0 | The floor at the west end of the hall at y 12, by the west wall | (3, 12), walkable | (2, 12), (4, 12), (3, 11), or (3, 13) | "near the west wall" |
| 1 | The floor in front of the east stone statue (the statue is the sign at (19, 22)) | (19, 21), walkable | (18, 21), (20, 21), or (19, 20) | "by the stone statue" |
| 2 | The east passage, halfway down | (25, 15), walkable | (24, 15), (25, 14), or (25, 16) | "in the east passage" |

The active spot is the placed trainer's catalog position mod 3 ([Lost
something](#lost-something)): Brock (position 0) and Koga (12) look along
the west wall, Misty (1) and Will (22) by the statue, and Blue (8),
Falkner (14), and Morty (17) in the east passage. Ecruteak City, beside
the tower, is where the Dowsing Machine is given, so most players arrive
with it.

**Quest.** The haunt authors:

| Line | Text |
| --- | --- |
| Quest line | "Something valuable went missing around here, {HINT}. Find it?" |
| Done line | "That's it. I must have dropped it poking around the ruins." |

It is a small favour any trainer might ask, strong or weak, and it walks
the player round a ruin that asks for no battle. `YES` gives the trainer's
`YES` and `BYE` and arms the active spot; facing it and pressing A finds
the keepsake; the next talk is the greeting, the done line, `PRAISE`, the
next pool entry through `GIFT`, and `BYE`, worth +10 friendship.

**Who's likely, and why.** Scores at 2 badges (world progress 20;
placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | --- | ---: | ---: | ---: | ---: |
| Misty | 0 | 2 (Field marshal) | 1 (settled) | 3 | 9 |
| Brock | 0 | 2 (Field marshal) | 0 (rising) | 2 | 4 |
| Blue | 2 (Arcanine, Fire) | 0 | 0 (rising) | 2 | 4 |
| Falkner | 0 | 2 (Field marshal) | 0 (rising) | 2 | 4 |
| Morty | 4 (Gengar, Ghost) | 2 (Hexer) | 0 (rising) | 6 | kept off |
| Koga | 0 | 2 (Hexer) | 0 (rising) | 2 | out of reach |
| Will | 0 | 2 (Field marshal) | 0 (rising) | 2 | out of reach |

Lying low is the Hexer's activity and sightsee the Field marshal's, and
the two themes pull Morty (Gengar) and Blue (Arcanine). Karen and Lance,
whose Houndoom and Charizard match Fire, are aloof: the tower is remote
but not elite, so no aloof trainer is a candidate
([candidates](#candidates)). Morty's Gym stands in Ecruteak, next door, so
qualifier 5 keeps him off until his badge, and his own copy in the tower
is gone by then. The tower is open on 16% to 21% of days
([days](#days-badges-and-placement)); on its open days:

- **Blue** holds it most often through 3 badges, on 40% to 44%, with
  **Falkner** on 31% to 36%, **Brock** on 14%, and **Misty** on 9% to 12%.
  On up to 1% of open days it stands empty.
- **Morty** joins at 4 badges, his own, and from then on holds it most
  often, on 60% to 75%: the tower is a Ghost's, and the player meets him
  there once he is beaten.
- After that **Falkner** takes 7% to 13%, **Blue** 5% to 8%, **Misty** 2%
  to 6%, and **Brock** 2% to 4%. **Koga** joins at 5 badges, once within
  reach, with 5% to 11%, and **Will** at 6 with 2% to 7%.

The scenes below follow one save.

**Scene 1: Brock, a search left open** (2 badges, world progress 20, day
24). The tower is open, and its draw falls on Brock (4 of 12). The player
beat him at Pewter, so he is Met. His position is 0, so his spot is the
west wall:

```text
BROCK: Oh, hi again! Still getting to know each other, huh?   AGAIN
BROCK: Hey, I've got an idea.                                 ASK
BROCK: Something valuable went missing around here, along the quest line
       west wall. Find it?
> Yes
BROCK: Great! That's the spirit!                              YES
BROCK: Take care! And keep your POKéMON well fed!             BYE
```

The player goes off without looking. On day 25 the tower is closed, so the
placement changed: the search and the claim bit clear, and whatever Brock
lost there stays lost. Nothing is owed and nothing is taken.

**Scene 2: Blue, no, then yes** (day 30). The tower is open, and its draw
falls on Blue (4 of 13). His TR is 26, so his fame threshold, `min(80, 26 -
10) = 16`, is at or below the player's TR 20: he has heard of them. His
position is 8, and `8 mod 3 = 2`, so his spot is the east passage. The
player declines first:

```text
BLUE: You're {PLAYER}? Everyone's talking about you. Not me,  HEARD
      though.
BLUE: Hey, {PLAYER}. A second?                                ASK
BLUE: Something valuable went missing around here, in the     quest line
      east passage. Find it?
> No
BLUE: Pfft. Whatever. Your loss!                              NO
BLUE: Smell ya later!                                         BYE
```

Declining arms nothing and costs nothing. He has introduced himself, so
the next talk greets with `AGAIN` and proposes again:

```text
BLUE: Oh, you again. Keep this up and I'll remember you!      AGAIN
BLUE: Hey, {PLAYER}. A second?                                ASK
BLUE: Something valuable went missing around here, in the     quest line
      east passage. Find it?
> Yes
BLUE: Heh, knew you'd say yes!                                YES
BLUE: Smell ya later!                                         BYE
```

The Dowsing Machine beeps along the east passage. The player faces (25,
15) from (24, 15) and presses A, then talks to him:

```text
  (the player faces the floor at (25, 15) and presses A)
HAUNT: {PLAYER} found the lost keepsake!
BLUE: Oh, you again. Keep this up and I'll remember you!      AGAIN
BLUE: That's it. I must have dropped it poking around the     done line
      ruins.
BLUE: Not bad! ...For someone who isn't me, anyway.           PRAISE
BLUE: Take this SILK SCARF. Gramps says I should share. Ugh.  GIFT
BLUE: Smell ya later!                                         BYE
```

SILK SCARF is the first entry of his
[pool](notable-haunt-reward-pools.md#blue), and the quest makes him Met
(10 points); the player has never fought him.

**Scene 3: Morty, the tower's regular** (4 badges, world progress 40, day
37). The tower is open, and its draw falls on Morty (36 of 57). The player
beat him at Ecruteak for their fourth badge (+10), so he is Met. His
position is 17, and `17 mod 3 = 2`, so his spot is the east passage too:

```text
MORTY: We meet again. I sense we will grow close.             AGAIN
MORTY: Ah, a moment of your time.                             ASK
MORTY: Something valuable went missing around here, in the    quest line
       east passage. Find it?
> Yes
MORTY: Thank you. I sensed you would agree.                   YES
MORTY: Until we meet again. Keep your eyes open.              BYE
```

The player finds the keepsake at (25, 15) and talks to him again:

```text
MORTY: We meet again. I sense we will grow close.             AGAIN
MORTY: That's it. I must have dropped it poking around the    done line
       ruins.
MORTY: Remarkable. The legend may yet choose you.             PRAISE
MORTY: Take this SPELL TAG. It may help you see further.      GIFT
MORTY: Until we meet again. Keep your eyes open.              BYE
Registered MORTY's number in the POKéGEAR.                    system line
```

SPELL TAG is the first entry of his
[pool](notable-haunt-reward-pools.md#morty), and the quest adds 10 points
(10 + 10 = 20), which crosses the Friend threshold, so he hands over his
number. Talking to him again today is `HELLO`, `QUIRK`, and `BYE`.

**What this example shows.** A ruin is a place to look around in, so the
ask is a search, not a fight: the proposal points at a corner of the
tower, and the Dowsing Machine, given in the city beside it, helps. The
spot comes from the placement, so Brock searches the west wall and Blue
and Morty the east passage, and a search left open simply lapses with the
day. Every spot and the stand sit on 1F, away from the hole that the map
check can't see, and the lines say nothing of the tower's story. The draw
follows the story too: Morty is kept off until his badge, so the early
tower is Blue's and Falkner's, and from the fourth badge it is the Ghost
master's.

## Worked example: Moomoo Farm

**Tags.** Region Johto; theme Normal; not elite; no hometown; activity
relax (trainers come to sit among the animals); setting public; capacity
1; quest Bring me, kind berry. Map `Route39_Barn_hns`, the barn on Route
39: an entrance room (x 1-15, y 15-18) with the door at (8, 18), and an
aisle at x 7-9 running north between the stalls to the north stall, where
the farm's sick MILTANK stands at (13, 5) between the twins at (12, 5) and
(14, 5). The standing tile is (13, 15), in the entrance room's north-east
corner, five tiles from the door and clear of the aisle; the buddy stands
beside it at (12, 15). Both tiles are free of collision and of the map's
objects: the nearest, the TAUROS at (13, 12), stands in its stall behind
the wall. The barn's own errand, the sick MILTANK's call for ORAN BERRYs,
is counted by the farm's own variable, and the haunt neither reads nor
moves it ([design rule 2](#design-rules)).

**Quest.** A farm is a place where berries are always wanted, and the ask
is one cheap item from the player's own Bag. The haunt uses the [Bring
me](#bring-me) proposal and authors its done line:

| Line | Text |
| --- | --- |
| Quest line | "Got a BERRY on you? Bring me one." |
| Done line | "Thanks. You can never have too many of those on a farm." |

The kind is berry, the whole Berries pocket, so any berry the player holds
will do, an ORAN BERRY included. The done line speaks of the farm, never
the cow: a line that implied the berry went to the sick MILTANK would
contradict the farm's count, which this quest never moves. With no berry
in the Bag, `YES` is followed by `NOT_READY` and `BYE`, and the Bag
doesn't open. And since the pocket holds only berries, there is no wrong
pick to refuse; cancelling the Bag screen ends the talk with `BYE` and
costs nothing.

**Who's likely, and why.** Scores at 1 badge (world progress 10;
placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | --- | ---: | ---: | ---: | ---: |
| Whitney | 4 (Miltank, Normal) | 2 (Turtle) | 1 (settled) | 7 | 49 |
| Falkner | 4 (Pidgeot, Normal) | 0 | 0 (rising) | 4 | 16 |
| Giovanni | 2 (Persian, Normal) | 0 | 1 (settled) | 3 | 9 |
| Jasmine | 0 | 2 (Turtle) | 0 (rising) | 2 | kept off |
| Pryce | 0 | 2 (Turtle) | 0 (rising) | 2 | out of reach |

The Normal theme pulls the three Normal aces, and relax is the Turtle's
activity, so Whitney, who has both, is the farm's regular, with her
Miltank beside the farm's. Wallace and Glacia, Turtles too, are aloof and
never come to a public haunt ([candidates](#candidates)). Pryce's TR 46 is
out of reach at 1 badge. Jasmine is Olivine's Gym Leader, and Route 39
meets Olivine: while she tends AMPHY in the Lighthouse, her Gym object is
hidden, so qualifier 4 keeps her off the farm, and from then until her
badge qualifier 5 does. The farm is open on 16% to 21% of days
([days](#days-badges-and-placement)); on its open days:

- **Whitney** holds it most often at every badge count: 62% to 68% through
  5 badges, and 42% to 57% after.
- **Falkner** takes 20% to 31%, and **Giovanni** 4% to 11%.
- **Pryce** joins at 3 badges, once within reach, with 6% to 17%, and
  **Jasmine** joins at 6 badges, her own, with 4% to 8%. On up to 2% of
  open days the farm stands empty.

The scenes below follow one save.

**Scene 1: Falkner, a cancelled Bag** (1 badge, world progress 10, day
12). The farm is open, and its draw falls on Falkner (16 of 65). The
player beat him for their first badge, so he is Met. The Bag opens on the
Berries pocket, and the player, who would rather keep their berries for
now, cancels:

```text
FALKNER: Oh, hello again! We keep running into each other,    AGAIN
         don't we?
FALKNER: Excuse me, if I may!                                 ASK
FALKNER: Got a BERRY on you? Bring me one.                    quest line
> Yes
FALKNER: Thank you! Father always said to rely on good        YES
         friends.
  (the Bag opens on the Berries pocket; the player cancels)
FALKNER: Take care! Keep your spirits soaring!                BYE
```

Nothing changes, and the quest stays open. On the next talk the player has
made up their mind and gives an ORAN BERRY:

```text
FALKNER: Oh, hello again! We keep running into each other,    AGAIN
         don't we?
  (ASK, the proposal, YES, and the Bag; the player picks an
   ORAN BERRY, and one leaves the Bag)
FALKNER: Thanks. You can never have too many of those on a    done line
         farm.
FALKNER: Magnificent! Even my father would admire that.       PRAISE
FALKNER: Take this SHARP BEAK. You've earned it, fair and     GIFT
         square.
FALKNER: Take care! Keep your spirits soaring!                BYE
Registered FALKNER's number in the POKéGEAR.                  system line
```

SHARP BEAK is the first entry of his
[pool](notable-haunt-reward-pools.md#falkner). The quest adds 10 points
(10 + 10 = 20), which crosses the Friend threshold, so he hands over his
number. The farm's count of ORAN BERRYs for the MILTANK is where it was.

**Scene 2: Whitney, an empty Bag of berries** (day 16). The farm is open,
and its draw falls on Whitney (49 of 74). Her TR is 28, so her fame
threshold, `min(80, 28 - 10) = 18`, is above the player's TR 10, and she
introduces herself. The player has no berry on them:

```text
WHITNEY: Hi! I'm WHITNEY! Everyone got into POKéMON, so I did MEET
         too!
WHITNEY: Ooh, ooh, I have an idea!                            ASK
WHITNEY: Got a BERRY on you? Bring me one.                    quest line
> Yes
WHITNEY: Yay! You're the best!                                YES
WHITNEY: Nuh-uh! Not yet! Come back when you're ready!        NOT_READY
WHITNEY: Bye-bye! Call me sometime, 'kay?                     BYE
```

The Bag doesn't open, and nothing changes. The player picks a berry on the
way and comes back the same day. She has introduced herself, so she greets
with `AGAIN`:

```text
WHITNEY: Hiii again! I remember you! We should hang out more! AGAIN
  (ASK, the proposal, YES, and the Bag; the player picks a
   CHERI BERRY)
WHITNEY: Thanks. You can never have too many of those on a    done line
         farm.
WHITNEY: Wow! That was so cool! MILTANK thinks so too!        PRAISE
WHITNEY: This MOOMOO MILK is for you! Yay, presents!          GIFT
WHITNEY: Bye-bye! Call me sometime, 'kay?                     BYE
```

MOOMOO MILK is the first entry of her
[pool](notable-haunt-reward-pools.md#whitney), and a farm is the place for
it. The quest makes her Met (10 points).

**Scene 3: Pryce, a Stranger at the farm** (4 badges, world progress 40,
day 51). Pryce holds the farm (4 of 69). His TR is 63, so his fame
threshold, `min(80, 63 - 10) = 53`, is above the player's TR 40:

```text
PRYCE: I am PRYCE. I've been with POKéMON since before you    MEET
       were born.
PRYCE: Ho ho. Now, listen well.                               ASK
PRYCE: Got a BERRY on you? Bring me one.                      quest line
> Yes
PRYCE: Hm. You have a good heart.                             YES
  (the Bag opens on the Berries pocket; the player picks an
   ORAN BERRY)
PRYCE: Thanks. You can never have too many of those on a      done line
       farm.
PRYCE: Hm! You remind me of myself, long ago.                 PRAISE
PRYCE: Take this RAGE CANDY BAR. At my age, I've little use   GIFT
       for it.
PRYCE: Go on, then. Don't keep your POKéMON waiting.          BYE
```

RAGE CANDY BAR is the first entry of his
[pool](notable-haunt-reward-pools.md#pryce), and the quest makes him Met
(10 points). His buddy is slot 1, which at his team level of 31 is still
SWINUB, so talking to him again today is `AGAIN`, `QUIRK` ("SWINUB and I
have been together a long, long time."), and `BYE`.

**What this example shows.** A farm wants berries, and the ask costs the
player one: the cheapest they hold, or none at all, in which case the
trainer waits and the quest stays open. The place has its own errand, and
the haunt keeps clear of it: its berry goes to the trainer, its done line
is about the farm, and the barn's MILTANK count is never touched. The draw
follows the place and the story: Normal aces and a Turtle's relax make
Whitney the farm's regular, and Jasmine, whose home is next door, comes
only after her badge.

## Worked example: Olivine harbour

**Tags.** Region Johto; theme Water; not elite; hometown Olivine
(Jasmine); activity sightsee; setting public; capacity 1; quest [Walk with
me, by sea](#by-sea). Maps `OlivineCity_PortOutside_hns`, the harbour's
pier, and `OlivineCity_PortInside_hns`, the berth where the S.S. Aqua
docks by day and the S.S. Tidal by night ([S.S.
ferries](ss-ferries.md#at-a-dock-port)). Their next stops from Olivine are
Vermilion (Kanto) for the Aqua and Slateport (Hoenn) for the Tidal. The
pier is a strip at x 14-16 that runs north from the berth's door at (15,
10) to Olivine City at the map's north edge, with a jetty at y 5-6. The
standing tile is (16, 8), on the pier's east side, two steps up from the
door, and the buddy stands beside it at (15, 8), the same pair as at
Vermilion. Both tiles are free of collision and of the map's objects: the
fishermen on the jetty at (12, 5) and (21, 6), and the hidden PEARL at
(10, 6). The story's own copies, Sabrina on the pier at (24, 5) and Prof.
Oak in the berth at (8, 16), play out their scenes and show only then; the
haunt says nothing of either, and Sabrina is aloof and never placed at a
public haunt ([design rule 2](#design-rules)). The wrong exit is the
pier's north edge, into Olivine City.

**Quest.** "I'm catching the next boat out. Come along?" An invitation,
which reads true from a Gym Leader on shore leave and from a traveller
heading home ([design rule 1](#design-rules)). The haunt authors the
by-sea proposal and the done line:

| Line | Text |
| --- | --- |
| Quest line | "I'm catching the next boat out. Come along?" |
| Done line | "Here we are! Thanks for the company. Go on, have a look around." |

The walk ends at whichever port the boarded ship reaches next, so the
player lands in a new region with a friend beside them. It is offered only
while a ship in service is at the berth and the player holds the S.S.
Ticket ([design rule 5](#design-rules)); otherwise the talk is the
greeting, `QUIRK`, and `BYE`, and the claim bit stays clear. A Johto start
gets its Ticket from the maiden voyage, and until that voyage is over the
Aqua is out of service, so by day the harbour offers nothing; the Tidal,
always in service, comes in at night, but the player has no Ticket for it
yet.

**Who's likely, and why.** Scores at 2 badges (world progress 20;
placeholder weights):

| Trainer | Theme | Style | Momentum | Hometown | Score | Weight |
| --- | --- | ---: | ---: | ---: | ---: | ---: |
| Misty | 4 (Starmie, Water) | 2 (Field marshal) | 1 (settled) | 0 | 7 | 49 |
| Chuck | 4 (Poliwrath, Water) | 0 | 1 (settled) | 0 | 5 | 25 |
| Brock | 0 | 2 (Field marshal) | 0 (rising) | 0 | 2 | 4 |
| Falkner | 0 | 2 (Field marshal) | 0 (rising) | 0 | 2 | 4 |
| Jasmine | 0 | 0 | 0 (rising) | 3 | 3 | kept off |
| Will | 2 (Slowbro, Water) | 2 (Field marshal) | 0 (rising) | 0 | 4 | out of reach |

Water pulls hardest. Clair, Glacia, and Wallace match it too, but they are
aloof, and a public haunt never draws them ([candidates](#candidates)).
Jasmine's hometown is Olivine, so the harbour would be hers, but while she
tends AMPHY in the Lighthouse her Gym object is hidden, so qualifier 4
keeps her off the city's next-door haunts, the harbour, the Café, and
Moomoo Farm, and from then until her badge qualifier 5 does. Chuck's Gym
is in Cianwood, across the sea, so the harbour is not next door to it, but
his TR 34 is more than 30 above a new save's. The harbour is open on 16%
to 21% of days ([days](#days-badges-and-placement)); on its open days:

- **Falkner** holds it most often on a new save, on 50%, and on 6% to 16%
  after. **Misty** takes 21% on a new save and 16% to 32% after, and
  **Brock** 17% on a new save and 3% to 10% after.
- **Chuck** joins at 1 badge, once within reach, and from then on holds it
  most often, on 61% to 63% through 3 badges and 25% to 50% after.
- **Jasmine** joins at 6 badges, her own, with 13% to 18%, and **Will** at
  6 with 13% to 17%.
- On a new save 12% of open days find the harbour empty, when everyone
  drawable was drawn elsewhere first; from 1 badge, up to 1%.

The scenes below follow one save.

**Scene 1: Falkner, before the voyage** (0 badges, world progress 0, day
7, by day). The harbour is open, and its draw falls on Falkner (9 of 9):
everyone else the harbour could draw had gone elsewhere. His TR is 22, so
his fame threshold, `min(80, 22 - 10) = 12`, is above the player's TR 0,
and he introduces himself. The maiden voyage is still pending, so the Aqua
at the berth isn't in service, and the player holds no Ticket:

```text
FALKNER: I'm FALKNER. I carry on my father's work with bird   MEET
         POKéMON.
FALKNER: Some say a jolt of electricity clips a bird's wings. QUIRK
         Nonsense!
FALKNER: Take care! Keep your spirits soaring!                BYE
```

The claim bit stays clear, so the walk is proposed once the voyage is
over, the Aqua is in service, and the Ticket is in hand. The Olivine
sailor, for his part, runs the maiden voyage.

**Scene 2: Chuck, by day to Vermilion** (2 badges, world progress 20, day
32). The voyage is long over, and the player holds the Ticket. The harbour
is open, and its draw falls on Chuck (25 of 29). His TR is 34, so his fame
threshold, 24, is above the player's TR 20, and he introduces himself. The
S.S. Aqua is at the berth:

```text
CHUCK: I'm CHUCK! My POKéMON crush stones and shatter bones!  MEET
CHUCK: Hey, kid! Eyes on me!                                  ASK
CHUCK: I'm catching the next boat out. Come along?            quest line
> Yes
CHUCK: WAHAHAH! That's the spirit!                            YES
```

Chuck follows the player. At the pier's north edge, the player has second
thoughts and heads for Olivine City:

```text
Giving up on the walk?                                        system line
> No
```

The player is stepped back a tile and walks on, down the pier and into the
berth. The sailor says "Welcome aboard the S.S. Aqua, next stop
Vermilion.", and both walk aboard. The Aqua casts off, and six hours later
it arrives. Stepping off at Vermilion ends the walk:

```text
CHUCK: Here we are! Thanks for the company. Go on, have a     done line
       look around.
CHUCK: WAHAHAH! Great! That's real fighting spirit!           PRAISE
CHUCK: Take this BLACK BELT! Don't tell my wife I gave it     GIFT
       away!
CHUCK: See you! Keep training! Hah!                           BYE
```

BLACK BELT is the first entry of his
[pool](notable-haunt-reward-pools.md#chuck), and the quest makes him Met
(10 points). The player is in Kanto, free to look around or sail straight
back; Chuck is back on his pier.

**Scene 3: Jasmine, by night to Slateport** (6 badges, world progress 60,
day 56). Jasmine is kept off no longer: the player has beaten her for
their sixth badge (+10), so she is Met. The harbour is open, and its draw
falls on her (9 of 54). It is night, and the S.S. Tidal is at the berth:

```text
JASMINE: Oh... um... hello again. I remember you.             AGAIN
JASMINE: Oh, might I have a word?                             ASK
JASMINE: I'm catching the next boat out. Come along?          quest line
> Yes
JASMINE: Oh, thank you... Really, thank you.                  YES
```

The sailor says "Welcome aboard the S.S. Tidal, next stop Slateport.",
and, if Hoenn hasn't been entered yet, the boarding runs its state setup
first. Once the Tidal casts off, the player talks to Jasmine, who offers
her cabin: "Sleep until we reach Slateport?" They sleep. The leg takes six
hours and crosses midnight, but aboard the day stays the boarding day, and
the saved placement holds Jasmine until the walk ends, so she stays beside
the player. Stepping off at Slateport ends the walk:

```text
JASMINE: Here we are! Thanks for the company. Go on, have a   done line
         look around.
JASMINE: That was wonderful... You're really strong.          PRAISE
JASMINE: Um... please take this MAGNET. I hope it helps.      GIFT
JASMINE: Goodbye... Please take care.                         BYE
Registered JASMINE's number in the POKéGEAR.                  system line
```

MAGNET is the first entry of her
[pool](notable-haunt-reward-pools.md#jasmine), and the quest adds 10
points (10 + 10 = 20), which crosses the Friend threshold, so she hands
over her number. The player is in Hoenn.

**What this example shows.** A harbour is the one place that can send the
player abroad, and the quest does it with a friend beside them. The ship
decides the destination: the Aqua goes to Kanto by day, the Tidal to Hoenn
by night. The ask is made only when it can be done, so a Johto start
before its voyage hears only `QUIRK`, and the wrong exit, the pier's north
edge, asks "Giving up on the walk?" before it lets the player go. The draw
follows the story: Jasmine, whose home this is, is kept off until her
badge, so the early harbour is Falkner's and then Chuck's, and Cianwood
across the sea is not next door.

## Worked example: Olivine Café

**Tags.** Region Johto; theme Water; not elite; hometown Olivine; activities
relax and sightsee (a harbour town's café, where sailors and travellers sit
and talk); setting public; capacity 1; quest Trade. Map
`OlivineCity_Cafe_hns`, the café entered from Olivine City by its door at
(8, 43): one small room, 8 tiles wide and 10 high. The standing tile is (3,
6), in the room's west column, with the buddy beside it at (4, 6). Both are
free of collision and of the room's four objects: the cook at (7, 4), the
sailor at (4, 3) who hands out HM STRENGTH, a second sailor at (6, 7), and
Jasmine's HNS cameo at (5, 4). The cameo is retired
([cameos](#cameos-and-the-dojo)), so no copy of her ever stands in the room.
The exit warp is at (3, 8), two tiles below the standing tile, and the tile
between is left clear.

**Quest.** A café is where trainers have time to spare, so a swap across the
table is as casual an ask as there is, made to anyone who sits down ([design
rule 1](#design-rules)). The haunt uses the plain [Trade](#trade) proposal
and the default done line. It is the second worked Trade, after the
[Cinnabar shore](#worked-example-cinnabar-shore), with a Johto cast and
Water in place of Fire. Jasmine's own trade, RUSTY at her Gym, belongs to
her Gym object and is independent of this haunt: a haunt Trade never reads
it, and hers never reads the haunt.

**Who's likely, and why.** Water, relax, and sightsee suit sailors and Water
trainers, and Jasmine's hometown adds 3 to anyone from Olivine. Scores at 2
badges (world progress 20; placeholder weights):

| Trainer | Theme | Style | Momentum | Hometown | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Misty | 4 (Starmie, Water) | 2 (Field marshal) | 1 (settled) | 0 | 7 | 49 |
| Chuck | 4 (Poliwrath, Water) | 0 (Brawler) | 1 (settled) | 0 | 5 | 25 |
| Whitney | 0 | 2 (Turtle) | 1 (settled) | 0 | 3 | 9 |
| Brock | 0 | 2 (Field marshal) | 0 (rising) | 0 | 2 | 4 |
| Falkner | 0 | 2 (Field marshal) | 0 (rising) | 0 | 2 | 4 |
| Jasmine | 0 | 2 (Turtle) | 0 (rising) | 3 | 5 | kept out |
| Will | 2 (Slowbro, Water) | 2 (Field marshal) | 0 (rising) | 0 | 4 | out of reach |
| Pryce | 0 | 2 (Turtle) | 0 (rising) | 0 | 2 | out of reach |

Glacia and Wallace (6 each), Clair, and Steven also score on Water or
sightsee, but they are aloof and the Café isn't an elite haunt, so none is a
candidate ([candidates](#candidates)). Jasmine is Olivine's Gym Leader, so
she is kept out until the player beats her ([qualifier 5](#candidates));
while she tends AMPHY at the Lighthouse, her Gym object is hidden, and
qualifier 4 keeps her off the town's next-door haunts for the same reason.
The Café is open on 17% to 21% of days ([days](#days-badges-and-placement));
on its open days:

- At 0 badges **Whitney** holds it on 35% and **Falkner** 34%, and **Misty**
  and **Brock** share the rest; **Chuck** joins at 1 badge, once within
  reach.
- **Chuck** then holds it on 34% to 47% at 1 to 5 badges, and 17% to 23%
  after.
- **Misty**, whose Water aces score highest, takes 15% to 20% from 6 badges,
  and **Whitney** and **Falkner** fall to 3% to 10% and 4% to 11%.
- **Jasmine** holds it most often once her badge is won, 25% to 30%: the
  Café is her town's, as the roof is Erika's.
- **Will** joins at 6 badges (10% to 13%), and **Pryce** at 3 badges (3% to
  12%).

Each trainer takes only POKéMON of their own aces' types (the
[pick](#the-pick)) and offers their highest-numbered filler. Chuck's aces
are Water, Fighting, and Steel; Jasmine's are Steel, Ground, and Electric;
Whitney's are Normal.

**Scene 1: Chuck, a swap refused and then made** (2 badges, world progress
20, day 8). The Café is open, and its draw falls on Chuck (25 of 42). At TR
34 his fame threshold, `min(80, 34 − 10) = 24`, is above the player's TR 20,
so he introduces himself. His offer is slot 5, Heracross, at member level 19
(team level 21, less 2); it has no earlier stage, so it stays HERACROSS,
line value 500. The party screen opens with only the player's Water,
Fighting, and Steel POKéMON lit, and the player picks a Lv 15 GOLDEEN:

```text
CHUCK: I'm CHUCK! My POKéMON crush stones and shatter bones!  MEET
CHUCK: Hey, kid! Eyes on me!                                  ASK
CHUCK: I'd trade HERACROSS for one of yours. Interested?      quest line
> Yes
CHUCK: WAHAHAH! That's the spirit!                            YES
  (the party screen; the player picks GOLDEEN)
CHUCK: That's not a fair trade.                               refused
CHUCK: Hmm! Fine. I'll just train harder!                     NO
CHUCK: See you! Keep training! Hah!                           BYE
```

GOLDEEN's line value is Seaking's 450, under HERACROSS's 500, so the [value
check](#the-value-check) refuses it. Nothing is lost, and the quest stays
open. Talking adds no friendship, but he has introduced himself, so the next
talk greets with `AGAIN`. The player picks BOBBER, a Lv 17 PSYDUCK holding
nothing: Water, and its line value, Golduck's 500, equals HERACROSS's, which
is enough:

```text
CHUCK: WAHAHAH! You again! I'm getting used to that face!     AGAIN
  (ASK, the proposal, YES, and the party screen; the player
   picks BOBBER, and the trade scene plays)
CHUCK: A fair trade. Look after that one.                     done line
CHUCK: WAHAHAH! Great! That's real fighting spirit!           PRAISE
CHUCK: Take this BLACK BELT! Don't tell my wife I gave it     GIFT
       away!
CHUCK: See you! Keep training! Hah!                           BYE
```

The player receives a Lv 17 HERACROSS, BOBBER's level, with OT CHUCK and the
fixed personality of Chuck's slot 5; it holds nothing. BLACK BELT is the
first entry of his [pool](notable-haunt-reward-pools.md#chuck), and he is
Met (10 points). BOBBER now holds Chuck's slot 5. At member level 19 it is
under PSYDUCK's evolution level of 33, so it battles as PSYDUCK, and it
[evolves forward](#the-trainers-team-after-a-trade), never back, once the
level reaches 33.

**Scene 2: Jasmine, at home** (6 badges, world progress 60, day 130). With
her badge won, Jasmine can hold her town's Café, and today she does (25 of
62). The player beat her for their sixth badge, so she is Met. Her TR is 78
and her team level 35, so her offer, slot 6, is Bronzong at member level 33
(35, less 2), exactly BRONZONG's evolution level, so it stays BRONZONG at
line value 500. The player first picks a Lv 26 VOLTORB:

```text
JASMINE: Oh... um... hello again. I remember you.             AGAIN
JASMINE: Oh, might I have a word?                             ASK
JASMINE: I'd trade BRONZONG for one of yours. Interested?     quest line
> Yes
JASMINE: Oh, thank you... Really, thank you.                  YES
  (the party screen; the player picks VOLTORB)
JASMINE: That's not a fair trade.                             refused
JASMINE: Oh... I understand. It's all right.                  NO
JASMINE: Goodbye... Please take care.                         BYE
```

VOLTORB's line value is Electrode's 490, a little under 500. The next talk,
the player picks SPARKY, a Lv 28 FLAAFFY, whose line value is Ampharos's
510:

```text
JASMINE: Oh... um... hello again. I remember you.             AGAIN
  (ASK, the proposal, YES, and the party screen; the player
   picks SPARKY, and the trade scene plays)
JASMINE: A fair trade. Look after that one.                   done line
JASMINE: That was wonderful... You're really strong.          PRAISE
JASMINE: Um... please take this MAGNET. I hope it helps.      GIFT
JASMINE: Goodbye... Please take care.                         BYE
Registered JASMINE's number in the POKéGEAR.                  system line
```

The player receives BRONZOR, not BRONZONG: the received filler is built at
the level of the POKéMON given, Lv 28, and steps down to the stage that
level allows, since BRONZONG waits until Lv 33. MAGNET is the first entry of
her [pool](notable-haunt-reward-pools.md#jasmine), and the quest makes her a
Friend (20 points). SPARKY now holds her slot 6; at member level 33 it is
past FLAAFFY's level 30, so it evolves forward and battles as AMPHAROS.

**Scene 3: Whitney, with nothing to offer** (0 badges, world progress 0, day
19). The Café is open, and its draw falls on Whitney (9 of 18). At TR 26 her
fame threshold, 16, is above the player's TR 0, so she introduces herself.
Her offer is slot 5, Girafarig, at member level 15. The player has only
their starter, a CYNDAQUIL, which is not Normal, and is in any case the last
able POKéMON, so nothing on the party screen could be picked:

```text
WHITNEY: Hi! I'm WHITNEY! Everyone got into POKéMON, so I did MEET
         too!
WHITNEY: Ooh, ooh, I have an idea!                            ASK
WHITNEY: I'd trade GIRAFARIG for one of yours. Interested?    quest line
> Yes
WHITNEY: Yay! You're the best!                                YES
WHITNEY: Nuh-uh! Not yet! Come back when you're ready!        NOT_READY
WHITNEY: Bye-bye! Call me sometime, 'kay?                     BYE
```

The screen doesn't open and nothing changes, and the quest stays open for
the placement.

**What this example shows.** A Trade needs a place where trainers sit and
talk, and a café by the harbour is one. The offer is fixed per trainer, and
the pick is limited to the trainer's own types, so who is at the table
decides what the player can offer: Chuck's three types, Jasmine's Steel and
Electric, and nothing at all for Whitney's Normal at 0 badges. The value
check weighs the whole evolutionary line, so a GOLDEEN is refused where a
PSYDUCK passes, and a Lv 28 FLAAFFY buys a BRONZOR, not a BRONZONG, because
a received filler is never built above the level given. And the near-Gym
rule makes Jasmine's regular seat a slow reveal: Chuck and the Water
trainers early, then her own town's Café once she has been beaten.

## Worked example: Cianwood shore

**Tags.** Region Johto; theme Fighting; not elite; hometown Cianwood;
activity train (trainers come to the sea cliffs to work their POKéMON);
setting public; capacity 1; quest Bring me, kind healing. Map
`CianwoodCity_hns`, the town on its sea cliff, whose one open edge is on the
east, onto Route 41's water. Reaching it takes Surf or Fly. The standing
tile is (16, 40), with the buddy at (17, 40), on the path along the north
wall of the Gym's roof. Both are free of collision and of the map's objects:
the nearest, a POKéFAN at (20, 36) and the Cliff Edge Gate's door at (14,
36), are four tiles away. The Gym's door is at (15, 44) on its south side,
and its sign at (17, 44), so a walk around the building separates the pair
from the door. The north shore, where the Suicune scene's trigger stands at
(18, 22) and Eusine's object at (18, 29), is a dozen tiles away, and the
story's. Haunt lines describe only the place and the activity ([design rule
6](#design-rules)), so none mentions either.

**Quest.** The cliffs are where trainers work their POKéMON, and working
them uses up potions, as it does on [Route 1](#worked-example-route-1): the
ask is one cheap item, small enough for a beginner to give and fitting a
trainer of any strength. The haunt reuses Route 1's kind, healing, so Kanto
and Johto each have one healing Bring me, and authors a done line of its own
for the sea:

| Line | Text |
| --- | --- |
| Quest line | "Got a healing item on you? Bring me one." |
| Done line | "Thanks. Training by the sea is hard on my team." |

The kind is the Medicine pocket's `ITEM_TYPE_HEALTH_RECOVERY` items, from
POTION and FRESH WATER up to REVIVE and SACRED ASH. The Pharmacy's SECRET
POTION is a key item, and key items never count. Reaching Cianwood takes
Surf or Fly, but the quest itself needs only a POTION, which the player can
have bought in Olivine, across the water, so it can be done on any day the
player can get there ([design rule 5](#design-rules)).

**Who's likely, and why.** Train is the Brawler's activity, and Fighting is
the town's theme. Scores at 3 badges (world progress 30; placeholder
weights):

| Trainer | Theme | Style | Momentum | Hometown | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Brawly | 4 (Hariyama, Fighting) | 2 (Brawler) | 0 (settled) | 0 | 6 | 36 |
| Bugsy | 2 (Heracross, Fighting) | 2 (Sweeper) | 0 (settled) | 0 | 4 | 16 |
| Giovanni | 0 | 2 (Brawler) | 0 (settled) | 0 | 2 | 4 |
| Chuck | 4 (Poliwrath, Fighting) | 2 (Brawler) | 0 (settled) | 3 | 9 | kept out |
| Bruno | 4 (Machamp, Fighting) | 2 (Brawler) | 1 (rising) | 0 | 7 | out of reach |
| Drake | 0 | 2 (Sweeper) | 1 (rising) | 0 | 3 | out of reach |

Chuck is Cianwood's Gym Leader, so he is kept out until the player beats him
([qualifier 5](#candidates)); after that he scores 9. Clair is aloof, and
the shore isn't elite. The shore is open on 16% to 20% of days
([days](#days-badges-and-placement)); on its open days:

- **Brawly** holds it on 54% to 58% at 0 to 3 badges, **Bugsy** on 33% to
  35%, and **Giovanni** on 8%; 1% to 3% of open days find it empty.
- **Bruno** joins at 4 badges, once within reach, with 14% to 41%.
- **Chuck** joins at 5 badges, his own, and holds it most often from then
  on, 36% to 50%: the shore is his, as the Cinnabar shore is Blaine's.
- **Drake** joins at 5 badges (1% to 6%); **Brawly** keeps 15% to 23% after
  Chuck comes, and **Bugsy** 8% to 13%.

**Scene 1: Brawly, a bad pick first** (3 badges, world progress 30, day 11).
The shore is open, and its draw falls on Brawly (36 of 40). The player beat
him at Dewford, so he is Met. The player has an ETHER in the Bag and a
POTION:

```text
BRAWLY: Hey, you again! Getting to know you is a total wave!  AGAIN
BRAWLY: Hey! Quick question!                                  ASK
BRAWLY: Got a healing item on you? Bring me one.              quest line
> Yes
BRAWLY: Awesome! Totally righteous, dude!                     YES
  (the Bag opens on the Medicine pocket; the player tries the
   ETHER)
That's not a healing item.                                    system line
  (the screen stays open, and the player picks the POTION,
   which leaves the Bag)
BRAWLY: Thanks. Training by the sea is hard on my team.       done line
BRAWLY: Whoa! You made a much bigger splash than I expected!  PRAISE
BRAWLY: Take this BLACK BELT! Keep riding high!               GIFT
BRAWLY: Later! Stay stoked!                                   BYE
Registered BRAWLY's number in the POKéGEAR.                   system line
```

BLACK BELT is the first entry of his
[pool](notable-haunt-reward-pools.md#brawly), and the quest makes him a
Friend (10 + 10 = 20 points). Talking to him again today is `HELLO`,
`QUIRK`, and `BYE`. His buddy is slot 1, Hariyama, at member level 15, which
steps down to MAKUHITA (Hariyama needs Lv 24):

```text
BRAWLY: Hey, {PLAYER}! Totally stoked to see you!             HELLO
BRAWLY: MAKUHITA and I train like we surf: wipe out, get back QUIRK
        up!
BRAWLY: Later! Stay stoked!                                   BYE
```

**Scene 2: Chuck, at home** (6 badges, world progress 60, day 7). With his
badge won, Chuck can hold his own town's shore, and today he does (81 of
166). The player beat him for their fifth Johto badge, so he is Met. The
player has no POTION left, but carries a FRESH WATER, the cheapest healing
item they hold:

```text
CHUCK: WAHAHAH! You again! I'm getting used to that face!     AGAIN
CHUCK: Hey, kid! Eyes on me!                                  ASK
CHUCK: Got a healing item on you? Bring me one.               quest line
> Yes
CHUCK: WAHAHAH! That's the spirit!                            YES
  (the Bag kind screen; the player picks the FRESH WATER)
CHUCK: Thanks. Training by the sea is hard on my team.        done line
CHUCK: WAHAHAH! Great! That's real fighting spirit!           PRAISE
CHUCK: Take this BLACK BELT! Don't tell my wife I gave it     GIFT
       away!
CHUCK: See you! Keep training! Hah!                           BYE
Registered CHUCK's number in the POKéGEAR.                    system line
```

BLACK BELT is the first entry of his
[pool](notable-haunt-reward-pools.md#chuck), and he is a Friend (20 points).
Talking to him again today is `HELLO`, `QUIRK` ("Hyaaah! ...My wife says I
overdo my training. She's right."), and `BYE`. **What this example shows.**
A trainer who trains by the sea needs potions, and the place sets the done
line: the same kind as Route 1, said differently. Reaching Cianwood takes
Surf or Fly, so the shore's regulars are whoever the draw gives, and the ask
is small whatever they bring. The near-Gym rule shapes the cast: Brawly and
Bugsy early, Bruno once he is in reach, and Chuck, who is kept off until his
badge, then holds the shore he stands beside.

## Worked example: Johto Safari Zone

**Tags.** Region Johto; themes Normal and Ground; not elite; no hometown;
activity sightsee; setting public; capacity 1; quest Catch me one, DEDENNE.
Map `SafariZone_Low_Left_hns`, the zone's low-left area, 36 tiles wide and
32 high, with no warps of its own: it meets Low Middle on its east edge and
Top Left on its north. The player comes in from Route 48 through the gate
(`SafariZoneGate_hns`, door at (16, 8)) and the entrance hall, whose north
edge opens on Low Middle, and walks west. The standing tile is (30, 16),
five tiles from the east edge, with the buddy at (31, 16). Both are free of
collision and of the map's objects, which are all wild-POKéMON props: the
nearest, a FEAROW at (34, 24), is eight rows down. The stand is inside the
zone, not at the gate as the [Kanto Safari's](#worked-example-safari-zone)
is, so a catch is always possible once the player is in.

**Quest.** "A wild DEDENNE lives around here. Catch one and show me?" A
trainer touring the zone asks for the zone's own rarity: DEDENNE is one of
the Kalos species the Johto Safari keeps for itself ([Safari
Zones](safari-zones.md#the-kalos-reserve)). On the [Low left
table](safari-encounter-tables.md#johto-safari-low-left) it sits in the land
table by day, slot 5 (10%), and by night, slot 7 (5%), and in the trees and
rocks table, slot 3 (5%), day and night. DEDENNE is its own slot cap, with
no earlier stage to step down to, so it can be caught at every world
progress. The trainer stands in the very area that holds the slots, so the
catch can be made beside the asker, in one visit. Reaching the zone is the
story's: the Lighthouse medicine, Baoba's call to Olivine, and meeting him
at the gate (which gives the POKéBLOCK CASE), then the ¥500 admission.
Before that a trainer drawn here is out of the player's reach, as at the
Seafoam Islands, and meets nobody ([design rule 5](#design-rules)).

**Who's likely, and why.** Sightsee alone is a thin draw, so the theme does
the work. Scores at 4 badges (world progress 40; placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Brock | 4 (Steelix, Ground) | 2 (Field marshal) | 0 (rising) | 6 | 36 |
| Falkner | 4 (Pidgeot, Normal) | 2 (Field marshal) | 0 (rising) | 6 | 36 |
| Whitney | 4 (Miltank, Normal) | 0 (Turtle) | 1 (settled) | 5 | 25 |
| Giovanni | 4 (Rhyperior, Ground) | 0 (Brawler) | 0 (rising) | 4 | 16 |
| Jasmine | 4 (Steelix, Ground) | 0 (Turtle) | 0 (rising) | 4 | 16 |
| Pryce | 4 (Mamoswine, Ground) | 0 (Turtle) | 0 (rising) | 4 | 16 |
| Misty | 0 | 2 (Field marshal) | 1 (settled) | 3 | 9 |
| Will | 0 | 2 (Field marshal) | 0 (rising) | 2 | out of reach |
| Drake | 2 (Flygon, Ground) | 0 (Sweeper) | 0 (rising) | 2 | out of reach |

The zone is open on 16% to 20% of days ([days](#days-badges-and-placement));
on its open days:

- **Falkner** holds it on 28% to 32% at 0 to 2 badges and most often from 3
  badges on, 24% to 33%.
- **Whitney** takes 12% to 29% through 5 badges and 11% to 16% after, and
  **Jasmine** 15% to 23% and 10% to 13%.
- **Pryce** joins at 3 badges (11% to 20%).
- **Brock** and **Giovanni** hold it on 7% to 16% each, and **Misty** on 1%
  to 4%; **Drake** joins at 5 badges and **Will** at 6, with a few percent
  each.

**Scene 1: Falkner, a catch beside the asker** (3 badges, world progress 30,
day 40). The zone is open, and its draw falls on Falkner (36 of 113). The
player beat him at Violet for their first badge, so he is Met:

```text
FALKNER: Oh, hello again! We keep running into each other,    AGAIN
         don't we?
FALKNER: Excuse me, if I may!                                 ASK
FALKNER: A wild DEDENNE lives around here. Catch one and show quest line
         me?
> Yes
FALKNER: Thank you! Father always said to rely on good        YES
         friends.
FALKNER: Take care! Keep your spirits soaring!                BYE
```

The player is already in the zone, with Safari Balls, and walks into the
grass beside him. After a few encounters a DEDENNE appears by day, and a
Safari Ball holds it. The asked bit is set, so the next talk opens the
storage screen with everything but DEDENNE dimmed:

```text
FALKNER: Oh, hello again! We keep running into each other,    AGAIN
         don't we?
  (the storage screen; the player picks the DEDENNE)
FALKNER: That's a fine one. Thanks for showing me.            done line
FALKNER: Magnificent! Even my father would admire that.       PRAISE
FALKNER: Take this SHARP BEAK. You've earned it, fair and     GIFT
         square.
FALKNER: Take care! Keep your spirits soaring!                BYE
Registered FALKNER's number in the POKéGEAR.                  system line
```

SHARP BEAK is the first entry of his
[pool](notable-haunt-reward-pools.md#falkner), and he is a Friend (20
points). The DEDENNE stays with the player. Had the player met none before
the steps ran out, the asked bit would have held, and a talk with the
DEDENNE not yet caught is the greeting, `NOT_READY` ("Not yet. Even
fledglings need time before they fly."), and `BYE`, without opening the
screen.

**Scene 2: Pryce, the DEDENNE already boxed** (8 badges, world progress 80,
day 43). The zone is open, and its draw falls on Pryce (25 of 121). He has
been in reach since 3 badges, and the player beat him at Mahogany for their
seventh Johto badge, so he is Met:

```text
PRYCE: Ah, you again. An old man remembers a good face.       AGAIN
PRYCE: Ho ho. Now, listen well.                               ASK
PRYCE: A wild DEDENNE lives around here. Catch one and show   quest line
       me?
> Yes
PRYCE: Hm. You have a good heart.                             YES
PRYCE: Go on, then. Don't keep your POKéMON waiting.          BYE
```

The DEDENNE from scene 1 is in a box, and boxes count, so the very next talk
opens the storage screen:

```text
PRYCE: Ah, you again. An old man remembers a good face.       AGAIN
  (the storage screen; the player picks the boxed DEDENNE)
PRYCE: That's a fine one. Thanks for showing me.              done line
PRYCE: Hm! You remind me of myself, long ago.                 PRAISE
PRYCE: Take this RAGE CANDY BAR. At my age, I've little use   GIFT
       for it.
PRYCE: Go on, then. Don't keep your POKéMON waiting.          BYE
Registered PRYCE's number in the POKéGEAR.                    system line
```

RAGE CANDY BAR is the first entry of his
[pool](notable-haunt-reward-pools.md#pryce), and he is a Friend (20 points).

**What this example shows.** A Catch me one can sit right in the species'
own grass: the trainer stands in the area that holds DEDENNE's slots, so the
asker, the catch, and the show all happen on one map, in one visit. It is
gated only by the story's way into the zone and the admission, and a trainer
drawn before that meets nobody. Once the DEDENNE is caught it pays again at
every later placement, so the hard part is done once. Falkner holds the zone
most often, with the Ground and Normal trainers around him, and Pryce, from
3 badges, is the old hand who comes for the quiet.

## Worked example: Mt. Mortar

**Tags.** Region Johto; themes Fighting and Rock; not elite; no hometown;
activity train (trainers come to the cave to work their fighters); setting
remote; capacity 1; quest Catch me one, TYROGUE. Map
`MtMortar_1F_South_hns`, the south half of the mountain's first floor, 88
tiles wide and 50 high; the other three floors play no part. The floor is
split into separate pockets on foot, one for each of the four Route 42
doors, and the standing tile is in the west door's pocket: (16, 37), three
tiles north of the door's warp at (16, 40), with the buddy at (17, 37). Both
are free of collision and of the map's objects, which are wild-POKéMON
props: the nearest, a ZUBAT at (14, 35), is two tiles away. The pocket holds
the species' own ground, so the catch can be made without leaving it.

**Quest.** "A wild TYROGUE lives around here. Catch one and show me?"
Trainers train in the cave, and a baby Fighting POKéMON is what a trainer of
fighters would want to see. TYROGUE is slot 9 of the [Mt. Mortar 1F
south](johto-encounter-tables.md#mt-mortar) land table, day and night (4%),
so it is a slow catch. It is its own slot cap, a baby with no earlier stage,
so it can be caught at every world progress ([design rule
5](#design-rules)). The Karate King's TYROGUE gift further in is a separate
beat and is unchanged; a TYROGUE from there counts the same if shown. A
TYROGUE that has evolved into a HITMONTOP, HITMONLEE, or HITMONCHAN does
not, since those are other species.

**Who's likely, and why.** Fighters and rock trainers come to train. Scores
at 2 badges (world progress 20; placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Giovanni | 4 (Rhyperior, Rock) | 2 (Brawler) | 0 (settled) | 6 | 36 |
| Chuck | 4 (Poliwrath, Fighting) | 2 (Brawler) | 0 (settled) | 6 | 36 |
| Brawly | 4 (Hariyama, Fighting) | 2 (Brawler) | 0 (settled) | 6 | 36 |
| Bugsy | 2 (Heracross, Fighting) | 2 (Sweeper) | 0 (settled) | 4 | 16 |
| Brock | 2 (Aerodactyl, Rock) | 0 (Field marshal) | 1 (rising) | 3 | 9 |
| Bruno | 4 (Machamp, Fighting) | 2 (Brawler) | 1 (rising) | 7 | out of reach |
| Drake | 0 | 2 (Sweeper) | 1 (rising) | 3 | out of reach |

Bruno fits the cave best, but his TR 56 is more than 30 above the player's
20 ([candidates](#candidates)), so through 3 badges the cave belongs to the
Gym Leaders and Giovanni. It is open on 17% to 22% of days
([days](#days-badges-and-placement)); on its open days:

- At 0 badges **Brawly** (40%), **Bugsy** (27%), and **Giovanni** (26%) hold
  it.
- **Chuck** joins at 1 badge, once within reach, and holds it most often
  through 3 badges, on 33%; **Brawly** keeps 28%, **Giovanni** 21% to 23%,
  and **Bugsy** 12% to 14%.
- **Bruno** joins at 4 badges, with 17% to 24%, and shares the cave with
  Chuck (20% to 28%), Brawly (16% to 25%), Giovanni (13% to 19%), and Bugsy
  (8% to 14%).
- **Drake** joins at 5 badges (2% to 5%), and **Brock** takes 3% to 6%
  throughout.

**Scene 1: Giovanni, a long wait for a baby** (2 badges, world progress 20,
day 21). The cave is open, and its draw falls on Giovanni (36 of 88). At TR
24 his fame threshold, `min(80, 24 − 10) = 14`, is below the player's TR 20,
so he has heard of them:

```text
GIOVANNI: So. You are {PLAYER}. I have heard your name.       HEARD
          Often.
GIOVANNI: I have a proposition.                               ASK
GIOVANNI: A wild TYROGUE lives around here. Catch one and     quest line
          show me?
> Yes
GIOVANNI: A wise decision.                                    YES
GIOVANNI: Go. We will meet again.                             BYE
```

The player walks the cave's grass beside him and has met no TYROGUE when the
talk comes round again. The asked bit is set, with nothing to show, so the
storage screen doesn't open:

```text
GIOVANNI: You again. I am beginning to remember your face.    AGAIN
GIOVANNI: You are not worth my time yet. Come back stronger.  NOT_READY
GIOVANNI: Go. We will meet again.                             BYE
```

Some encounters later a TYROGUE shows itself, and a thrown ball holds it.
The asked bit holds across the player's comings and goings. The next talk
opens the storage screen with everything but TYROGUE dimmed:

```text
GIOVANNI: You again. I am beginning to remember your face.    AGAIN
  (the storage screen; the player picks the TYROGUE)
GIOVANNI: That's a fine one. Thanks for showing me.           done line
GIOVANNI: Impressive. I rarely have cause to say that.        PRAISE
GIOVANNI: Take this NUGGET. Consider it a loan, not a         GIFT
          kindness.
GIOVANNI: Go. We will meet again.                             BYE
```

NUGGET is the first entry of his
[pool](notable-haunt-reward-pools.md#giovanni), and he is Met (10 points).

**Scene 2: Bruno, the TYROGUE already boxed** (8 badges, world progress 80,
day 23). The cave is open, and its draw falls on Bruno (36 of 201). His fame
threshold, `min(80, 70 − 10) = 60`, is below the player's TR 80, so he has
heard of them:

```text
BRUNO: Hoo hah! You are {PLAYER}! I have heard of your        HEARD
       strength!
BRUNO: Hey. Listen closely.                                   ASK
BRUNO: A wild TYROGUE lives around here. Catch one and show   quest line
       me?
> Yes
BRUNO: Hoo hah! A true fighter's answer!                      YES
BRUNO: Train hard! Hoo hah!                                   BYE
```

The TYROGUE from scene 1 is still in its box, a Lv 12 that never evolved,
and boxes count, so the very next talk opens the storage screen:

```text
BRUNO: Hoo hah! You again! Your face is familiar now!         AGAIN
  (the storage screen; the player picks the boxed TYROGUE)
BRUNO: That's a fine one. Thanks for showing me.              done line
BRUNO: Hoo hah! Superior power! You've earned my respect!     PRAISE
BRUNO: Take this BLACK BELT. Use it to grow even stronger!    GIFT
BRUNO: Train hard! Hoo hah!                                   BYE
```

BLACK BELT is the first entry of his
[pool](notable-haunt-reward-pools.md#bruno), and he is Met (10 points).

**What this example shows.** A Catch me one can be a long wait: the slot is
a rare one, so the ask is a short walk for some players and an evening for
others, and the asked bit holds the quest open meanwhile. Kept in a box, the
catch pays every later placement, with no trip back to the cave. The pocket
the stand sits in is the pocket where the slot rolls, so the player never
leaves the trainer's side to hunt. And the cave is the trainers' own: the
Fighting and Rock trainers early, Chuck and Brawly most often, and Bruno
once he is in reach.

## Worked example: Lake of Rage

**Tags.** Region Johto; themes Water and Dragon; not elite; no hometown;
activities sightsee and relax (a still lake under the mountains, where
trainers come to watch the water); setting remote; capacity 1; quest Lost
something. Map `LakeOfRage_hns`, 64 tiles wide and 47 high, entered on foot
from Route 43 along its south edge. The standing tile is (30, 45), on the
open field below the lake, with the buddy at (31, 45). Both are free of
collision and of the map's objects: the nearest, the Fishing Guru's cottage
door at (39, 41) and its sign at (37, 41), are a few tiles away to the
north-east. Lance's story copy and his DRAGONITE stand at (30, 37) and (31,
37) while the Mahogany adventure runs, eight rows up, and the Red GYARADOS
and the thunderstorm are the story's, so the haunt's lines stay neutral
([design rule 2](#design-rules)). Lance is aloof, so he is never placed
here; only his copy is.

The map swaps layouts. Until the Mahogany story reaches its state 14 the
lake is always at high tide, in a thunderstorm; from then on it alternates
with the Shoal Cave's tide, and a high tide may bring the storm back. Every
tile below is dry and reached on foot in both layouts, which the validator
checks one layout at a time.

**Lost spots**, in authored order, each checked against the map's collision
in both layouts:

| # | Spot | Tile | Hint |
| ---: | --- | --- | --- |
| 0 | The grass on the lake's west shore, beside a hidden MAX REVIVE | (5, 36) | "on the west shore" |
| 1 | The shore tile beside the lake's own sign and Gramps | (31, 35) | "by the lakeside sign" |
| 2 | The field between the Fishing Guru's sign and the cottage | (36, 42) | "near the cottage" |

The active spot is the placed trainer's catalog position mod 3 ([Lost
something](#lost-something)): Misty (position 1) hides it by the lakeside
sign, Drake (position 35) near the cottage, and Chuck (position 18) on the
west shore.

**Quest.** The haunt authors:

| Line | Text |
| --- | --- |
| Quest line | "Something valuable went missing around here, {HINT}. Find it?" |
| Done line | "That's the one. I must have dropped it watching the water." |

Trainers who come to watch the water drop things, and a stroll along the
shore finds them, with no battle at all. `YES` arms the active spot, and the
Dowsing Machine answers near it.

**Who's likely, and why.** Scores at 4 badges (world progress 40;
placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Misty | 4 (Starmie, Water) | 2 (Field marshal) | 1 (settled) | 7 | 49 |
| Chuck | 4 (Poliwrath, Water) | 0 (Brawler) | 0 (rising) | 4 | 16 |
| Whitney | 0 | 2 (Turtle) | 1 (settled) | 3 | 9 |
| Brock | 0 | 2 (Field marshal) | 0 (rising) | 2 | 4 |
| Falkner | 0 | 2 (Field marshal) | 0 (rising) | 2 | 4 |
| Jasmine | 0 | 2 (Turtle) | 0 (rising) | 2 | 4 |
| Pryce | 0 | 2 (Turtle) | 0 (rising) | 2 | 4 |
| Will | 2 (Slowbro, Water) | 2 (Field marshal) | 0 (rising) | 4 | out of reach |
| Drake | 4 (Salamence, Dragon) | 0 (Sweeper) | 0 (rising) | 4 | out of reach |

Lance, the dragon master, fits the lake best, and Glacia and Wallace score
on Water, but all three are aloof, and the lake isn't an elite haunt, so
none is a candidate ([candidates](#candidates)). The lake is open on 17% to
21% of days ([days](#days-badges-and-placement)); on its open days:

- At 0 badges **Whitney** holds it on 29%, **Jasmine** 25%, and **Falkner**
  20%, with **Misty** and **Brock** the rest.
- **Chuck** joins at 1 badge, once within reach, and holds it most often
  through 4 badges, on 31% to 49%.
- **Misty** takes 9% to 21% through 4 badges and 13% to 24% after.
- **Drake** joins at 5 badges, once within reach, with 16% to 27%, and
  **Chuck** keeps 16% to 30%.
- **Will** joins at 6 badges (9% to 13%), and **Pryce** at 3 badges (5% to
  13%).

**Scene 1: Misty, a keepsake by the sign** (4 badges, world progress 40, day
4). The lake is open, and its draw falls on Misty (49 of 86). The player
beat her at Cerulean for their second Kanto badge, so she is Met. Her TR is
34 and her team level 21, so her buddy, slot 2 (Golduck, offset −2), is Lv
19 and steps down to PSYDUCK (Golduck needs Lv 33). Her active spot is by
the lakeside sign:

```text
MISTY: Oh, it's you again. Fine, I guess I'm getting used to  AGAIN
       you.
MISTY: Okay, listen up!                                       ASK
MISTY: Something valuable went missing around here, by the    quest line
       lakeside sign. Find it?
> Yes
MISTY: Now that's what I like to hear!                        YES
MISTY: See ya! ...PSYDUCK, get back in your ball! Not again!  BYE
```

The lost spot is armed. The player walks to the sign on the lake's shore and
searches:

```text
  (the player walks to the lakeside sign and steps on (31,
   35))
HAUNT: {PLAYER} found the lost keepsake!
```

Talking to Misty again:

```text
MISTY: Oh, it's you again. Fine, I guess I'm getting used to  AGAIN
       you.
MISTY: That's the one. I must have dropped it watching the    done line
       water.
MISTY: Wow, not bad! You'd almost make a decent Water         PRAISE
       trainer!
MISTY: Take this MYSTIC WATER! Don't say I never gave you     GIFT
       anything!
MISTY: See ya! ...PSYDUCK, get back in your ball! Not again!  BYE
Registered MISTY's number in the POKéGEAR.                    system line
```

MYSTIC WATER is the first entry of her
[pool](notable-haunt-reward-pools.md#misty), and she is a Friend (20
points).

**Scene 2: Drake, a search the tide leaves alone** (11 badges, world
progress 95, day 41). The lake is open, and its draw falls on Drake (25 of
114). At TR 93 his fame threshold, `min(80, 93 − 10) = 80`, is below the
player's TR 95, so he has heard of them. His active spot is near the
cottage:

```text
DRAKE: You are {PLAYER}. Sailors speak of you. Rumors, at     HEARD
       least.
DRAKE: Hmph. Listen.                                          ASK
DRAKE: Something valuable went missing around here, near the  quest line
       cottage. Find it?
> Yes
DRAKE: Good. That took virtue.                                YES
DRAKE: Go. And keep your heart strong.                        BYE
```

The player leaves for Route 43 and comes back. If the lake has gone from
high tide to low in between, the field below the cottage is the same dry
ground, and the spot is where it was:

```text
  (the player steps on (36, 42), near the cottage)
HAUNT: {PLAYER} found the lost keepsake!
DRAKE: You again. I am beginning to take note of you.         AGAIN
DRAKE: That's the one. I must have dropped it watching the    done line
       water.
DRAKE: Superb! You have earned my respect.                    PRAISE
DRAKE: Take this DRAGON FANG. A worthy trainer should have    GIFT
       it.
DRAKE: Go. And keep your heart strong.                        BYE
```

DRAGON FANG is the first entry of his
[pool](notable-haunt-reward-pools.md#drake), and he is Met (10 points).

**What this example shows.** A lake that swaps layouts is still a quiet
place to stroll: the stand and all three spots are on dry, walkable ground
in both, so a tide turning mid-search costs the player nothing. Exploration
is the quest, with no battle at all. The spot comes from the placement, so
Misty always hides it by the sign and Drake near the cottage, and the search
waits while the player comes and goes. The cast follows the water and the
dragons: Whitney and the first Gym Leaders at the start, Chuck and Misty
through the middle, and Drake from 5 badges, while Lance, who fits it best,
stays in the story.

## Worked example: Tohjo Falls

**Tags.** Region Johto; themes Water and Rock; not elite; no hometown;
activities train and sightsee (trainers come to the waterfall's cavern to
work their POKéMON and look at the falls); setting remote; capacity 1; quest
One on one. Map `TohjoFalls_Cavern_hns`, the cavern behind the falls, 78
tiles wide and 30 high. It has three warps: the west door at (37, 23) and
the east door at (68, 23), each to Route 27, and a third at (46, 16) into
Giovanni's room, whose object at (5, 4) the story hides and shows. The
standing tile is (64, 22), on the east shelf (x 63 to 69, y 22 to 23) just
inside the east door, with the buddy at (65, 22). Both are free of collision
and of the map's objects. Water lies west of x 62, so the shelf is the dry
ground the east door opens on; the west door's ledge has no way in on foot,
and the haunt's reach is the east door's. Giovanni's room is behind the door
at (46, 16); the haunt never uses it.

**Quest.** "Your best POKéMON against {ACE}. Up for it?" A waterfall cavern
is where a trainer comes to train, and a one-on-one bout is what training
asks for ([design rule 1](#design-rules)). The haunt authors no done line
and no loss line, so a win goes straight to `PRAISE` and a loss uses
`NOT_READY` ([One on one](#one-on-one)). The quest needs only one POKéMON,
so it can be done on any day the player can reach the cavern ([design rule
5](#design-rules)). The chosen POKéMON keeps its damage, and the nearest
Center is out of the cavern and up Route 27, so a lost bout is felt.

**Who's likely, and why.** Giovanni's story room is in this cavern, so he is
never placed here: with a score of 7 he would otherwise lead the table, but
his last scene stands beside the cavern ([qualifier 4](#candidates)). Scores
at 6 badges (world progress 60; placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Misty | 4 (Starmie, Water) | 2 (Field marshal) | 1 (rising) | 7 | 49 |
| Chuck | 4 (Poliwrath, Water) | 2 (Brawler) | 1 (settled) | 7 | 49 |
| Brock | 2 (Aerodactyl, Rock) | 2 (Field marshal) | 1 (rising) | 5 | 25 |
| Will | 2 (Slowbro, Water) | 2 (Field marshal) | 1 (rising) | 5 | 25 |
| Bruno | 0 | 2 (Brawler) | 1 (settled) | 3 | 9 |
| Falkner | 0 | 2 (Field marshal) | 1 (rising) | 3 | 9 |
| Bugsy | 0 | 2 (Sweeper) | 1 (rising) | 3 | 9 |
| Brawly | 0 | 2 (Brawler) | 1 (settled) | 3 | 9 |
| Drake | 0 | 2 (Sweeper) | 1 (rising) | 3 | 9 |
| Giovanni | 4 (Rhyperior, Rock) | 2 (Brawler) | 1 (settled) | 7 | kept out |

Training is the Brawler's, the Field marshal's, and the Sweeper's activity,
so the bout-seekers fill out the rest. The cavern is open on 16% to 21% of
days ([days](#days-badges-and-placement)); on its open days:

- At 0 badges **Bugsy** holds it on 23%, **Brock** and **Brawly** on 20%
  each, and **Falkner** and **Misty** on 18% each.
- **Chuck** joins at 1 badge, once within reach, and holds it most often
  from then on: 44% to 49% through 4 badges, and 30% to 36% after.
- **Misty** takes 12% to 18% from 5 badges, and **Brock** 9% to 14% from 4.
- **Bruno** joins at 4 badges with 5% to 9%, **Drake** at 5 badges with up
  to 9%, and **Will** at 6 badges with 8% to 14%.

**Scene 1: Chuck, a bad match first** (2 badges, world progress 20, day 12).
The cavern is open, and its draw falls on Chuck (49 of 76). At TR 34 his
fame threshold, `min(80, 34 − 10) = 24`, is above the player's TR 20, so he
introduces himself. His lead ace, POLIWRATH, is POLIWAG at Lv 21 (it grows
to POLIWHIRL at 25). The player sends their Lv 20 CYNDAQUIL, a Fire-type
that POLIWAG resists, and loses:

```text
CHUCK: I'm CHUCK! My POKéMON crush stones and shatter bones!  MEET
CHUCK: Hey, kid! Eyes on me!                                  ASK
CHUCK: Your best POKéMON against POLIWAG. Up for it?          quest line
> Yes
CHUCK: WAHAHAH! That's the spirit!                            YES
  (the choose-one screen; the player picks CYNDAQUIL, which
   faints)
CHUCK: Not yet! Toughen up and come back!                     NOT_READY
CHUCK: See you! Keep training! Hah!                           BYE
```

The loss costs nothing but the fainted POKéMON's health: the claim bit stays
clear, and the next talk proposes again. The player picks a Lv 20 POKéMON
with a Grass move, which POLIWAG takes double, and wins:

```text
CHUCK: WAHAHAH! You again! I'm getting used to that face!     AGAIN
  (proposal, yes, the pick, and the win)
CHUCK: WAHAHAH! Great! That's real fighting spirit!           PRAISE
CHUCK: Take this BLACK BELT! Don't tell my wife I gave it     GIFT
       away!
CHUCK: See you! Keep training! Hah!                           BYE
```

BLACK BELT is the first entry of his
[pool](notable-haunt-reward-pools.md#chuck), and he is Met (10 points).

**Scene 2: Brock, rock against water** (2 badges, world progress 20, day
58). The cavern is open, and its draw falls on Brock (25 of 101). The player
beat him at Pewter for their first Kanto badge, so he is Met. His TR is 35
and his team level 22, so his lead ace, STEELIX, is ONIX at Lv 22 (Steelix
needs a trade or an item, so there is no level to step down to, and it stays
ONIX):

```text
BROCK: Oh, hi again! Still getting to know each other, huh?   AGAIN
BROCK: Hey, I've got an idea.                                 ASK
BROCK: Your best POKéMON against ONIX. Up for it?             quest line
> Yes
BROCK: Great! That's the spirit!                              YES
  (the choose-one screen; the player picks a Lv 20 POKéMON
   with a Water move, which ONIX's Rock and Ground halves
   both take double, and it wins)
BROCK: Nicely done! That's rock-hard willpower if I ever saw  PRAISE
       it.
BROCK: Take this PEWTER CRUNCHIES. A good breeder always      GIFT
       shares supplies.
BROCK: Take care! And keep your POKéMON well fed!             BYE
Registered BROCK's number in the POKéGEAR.                    system line
```

PEWTER CRUNCHIES is the first entry of his
[pool](notable-haunt-reward-pools.md#brock), and the quest makes him a
Friend (20 points).

**Scene 3: Will, a psychic ace** (8 badges, world progress 80, day 107). The
cavern is open, and its draw falls on Will (25 of 61). At TR 96 his fame
threshold is capped at 80, which the player's TR 80 meets, so he has heard
of them. His lead ace is XATU, Lv 41; the player's level cap at this
progress is 35:

```text
WILL: So you are {PLAYER}. Your name has reached me, mask and HEARD
      all.
WILL: Hmm. I have something to say.                           ASK
WILL: Your best POKéMON against XATU. Up for it?              quest line
> Yes
WILL: Very good.                                              YES
  (the choose-one screen; the player picks a Lv 35 POKéMON
   with a Rock move, which XATU's Flying half takes double,
   and it wins)
WILL: ...Impressive. The mask hides a great deal, but not     PRAISE
      that.
WILL: Take this STRANGE SOUVENIR. Consider it a courtesy.     GIFT
WILL: Farewell. Do not keep me waiting next time.             BYE
```

STRANGE SOUVENIR is the first entry of his
[pool](notable-haunt-reward-pools.md#will), and he is Met (10 points). Had
the pick lost, the line would have been "You are not ready. My XATU sees it
clearly."

**What this example shows.** The cavern keeps the quest simple: one POKéMON,
one bout, and no framing beyond the place. `{ACE}` names the lead before the
pick, so the player can choose the counter: Grass against POLIWAG, Water
against ONIX, Rock against XATU. A wrong pick costs a fainted POKéMON and
nothing else. The cavern belongs to the Water and Rock trainers, with Chuck
at the front from 1 badge, and Giovanni's story room next door is the
story's, so he is never placed here.

## Worked example: Mt. Silver

**Tags.** Region Johto; themes Ice, Dark, and Dragon; elite, gate TR 120; no
hometown; activity train; setting remote; capacity 1; quest One on one. Map
`MtSilver_Outside_hns`, the mountain's outdoor slope, 44 tiles wide and 36
high, entered from Route 28 along its east edge, with the Pokémon Center's
door at (25, 14) and the Waterfall room's warp at (17, 7). The standing tile
is (30, 16), a dozen steps in from Route 28, with the buddy at (31, 16).
Both are free of collision and of the map's objects, which are wild-POKéMON
props (VENUSAUR at (34, 8), URSARING at (16, 4), BLASTOISE at (32, 26),
SKARMORY at (24, 11)) and a hidden FULL RESTORE at (16, 22); the nearest,
the Center's door, is five tiles west and two up. Nothing of the mountain's
story, the summit and what waits there, is touched.

**Quest.** "Your best POKéMON against {ACE}. Up for it?" The mountain is
where the strongest trainers train, and a one-on-one bout is what training
asks for ([design rule 1](#design-rules)). The haunt authors no done line
and no loss line, so a win goes straight to `PRAISE` and a loss uses
`NOT_READY` ([One on one](#one-on-one)). The mountain opens only from world
progress 120, and every trainer drawn there is strong, so the bout is a real
test: the player's level cap at world progress 120 is 50, and the lead aces
run from the high 40s up. The chosen POKéMON keeps its damage, and the
Center at (25, 14) is a short walk away.

**Who's likely, and why.** It is remote and elite, so the aloof may come
([candidates](#candidates)): Clair and Karen, who are never placed at a
public haunt, are the two best fits for Dragon and Dark. Scores at 16 badges
(world progress 120; placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Clair | 4 (Kingdra, Dragon) | 2 (Sweeper) | 1 (rising) | 7 | 49 |
| Drake | 4 (Salamence, Dragon) | 2 (Sweeper) | 0 (settled) | 6 | 36 |
| Blue | 4 (Umbreon, Dark) | 0 (Tactician) | 1 (rising) | 5 | 25 |
| Karen | 4 (Umbreon, Dark) | 0 (Hexer) | 1 (rising) | 5 | 25 |
| Pryce | 4 (Mamoswine, Ice) | 0 (Turtle) | 0 (settled) | 4 | 16 |
| Glacia | 4 (Walrein, Ice) | 0 (Turtle) | 0 (settled) | 4 | 16 |
| Misty | 2 (Kingdra, Dragon) | 0 (Field marshal) | 1 (rising) | 3 | 9 |
| Giovanni | 0 | 2 (Brawler) | 1 (rising) | 3 | 9 |
| Bugsy | 0 | 2 (Sweeper) | 1 (rising) | 3 | 9 |
| Chuck | 0 | 2 (Brawler) | 1 (rising) | 3 | 9 |
| Brawly | 0 | 2 (Brawler) | 1 (rising) | 3 | 9 |
| Bruno | 0 | 2 (Brawler) | 0 (settled) | 2 | 4 |

Lance, the dragon master, fits the mountain best, but his TR is far more
than 30 above the player's 120, so he is out of reach
([candidates](#candidates)). The mountain is closed below 16 badges, and
from then on it is open on 20% of days ([days](#days-badges-and-placement));
on its open days:

- **Clair** holds it most often, 24% to 27%.
- **Drake** takes 13% to 17%, **Karen** 12% to 16%, and **Pryce** 7% to 13%.
- **Blue** holds it on 10% to 12% and **Glacia** on 6% to 11%.
- **Giovanni**, **Chuck**, and **Bruno** come on 1% to 6% each, **Brawly**
  and **Bugsy** on 1% to 4%, and **Misty** on 0% to 2%.

**Scene 1: Clair, a dragon against a dragon** (16 badges, world progress
120, day 11). The mountain is open, and its draw falls on Clair (49 of 216).
The player beat her for their eighth Johto badge, so she is Met. At TR 111
her team level is 47, and her lead ace, KINGDRA, holds LEFTOVERS at Lv 47;
the player's cap is 50:

```text
CLAIR: You again? Hmph. I suppose I'm used to you now.        AGAIN
CLAIR: Hmph. Hear me out.                                     ASK
CLAIR: Your best POKéMON against KINGDRA. Up for it?          quest line
> Yes
CLAIR: Naturally. I expected nothing less.                    YES
  (the choose-one screen; the player picks a Lv 50 DRAGONITE
   with a Dragon move, which KINGDRA's Dragon typing takes
   double, and it wins)
CLAIR: ...Fine. I'll admit it. That was impressive.           PRAISE
CLAIR: Take this DRAGON FANG. Don't read anything into it.    GIFT
CLAIR: Go on. And don't tell LANCE I was nice to you.         BYE
Registered CLAIR's number in the POKéGEAR.                    system line
```

The POKéMON that fought keeps the experience it earned. DRAGON FANG is the
first entry of her [pool](notable-haunt-reward-pools.md#clair), and the
quest makes her a Friend (20 points).

**Scene 2: Karen, a bad match first** (16 badges, world progress 120, day
139). Karen holds the mountain (25 of 155). At TR 128 her fame threshold is
capped at 80, which the player's TR 120 clears, so she has heard of them.
Her lead ace, UMBREON, is Lv 55, five above the player's cap. The player
sends a Lv 50 Psychic-type, which a Dark-type is immune to, and loses:

```text
KAREN: You're {PLAYER}? I've heard you trust your POKéMON.    HEARD
KAREN: Ahem. A word.                                          ASK
KAREN: Your best POKéMON against UMBREON. Up for it?          quest line
> Yes
KAREN: Good. I like decisive trainers.                        YES
  (the choose-one screen; the player's Psychic-type faints)
KAREN: Not yet. Come back when you've really grown.           NOT_READY
KAREN: Go on. Keep battling with your favorites.              BYE
```

The loss costs nothing but the fainted POKéMON's health: the claim bit stays
clear, and the next talk proposes again. The player picks a Lv 50 POKéMON
with a Fighting move, which a Dark-type takes double, and wins:

```text
KAREN: Oh, you again. You're growing on me. A little.         AGAIN
  (proposal, yes, the pick, and the win)
KAREN: Well done. You trust your POKéMON. That's what         PRAISE
       matters.
KAREN: Take this BLACK GLASSES. Don't waste it.               GIFT
KAREN: Go on. Keep battling with your favorites.              BYE
```

BLACK GLASSES is the first entry of her
[pool](notable-haunt-reward-pools.md#karen), and she is Met (10 points).

**Scene 3: the mountain shut** (15 badges, world progress 115, day 40). The
gate is world progress 120, one badge more, so the mountain is closed on
every day, day 40 included. Nobody stands on the slope.

**What this example shows.** An elite remote haunt is the only place the
aloof walk the world: Clair and Karen, who never meet the player on a road
or in a town, stand here, and the gate keeps them from a player who isn't
ready for them. One on one needs no framing: the cap puts the player's best
at Lv 50 against aces in the mid 40s and 50s, so a wrong pick loses and a
counter wins, and `{ACE}` names the lead before the pick so the player can
choose. The mountain belongs to the dragon, ice, and dark trainers, Clair
most of all, and it stays shut until 16 badges.

## Worked example: Oldale Town

**Tags.** Region Hoenn; no theme; not elite; no hometown; activities
sightsee and train (trainers stop in the first town on the road out of
Littleroot to look round and to work their teams on the way); setting
public; capacity 1; quest Courier. Map `OldaleTown`, 20 by 20 tiles, with
Route 101 meeting its south edge, Route 102 its west edge, and Route 103
its north edge. The standing tile is (5, 9), in the west half of the
town; the buddy's, derived, is (6, 9). Both are free of collision and of
the map's objects: the nearest are the first house's door at (5, 7), two
tiles north of the standing tile with the tile between left clear, and the
footprints man at (8, 9), three tiles east of it. The Pokémon Center's
doors are at (6, 16) and the Mart's at (14, 6). The story's own scene is
the rival's, at the south end: his object at (11, 19) and its triggers at
(8, 19) to (10, 19), ten tiles from the standing tile. The town's sign at
(11, 9) is untouched.

**No theme, no hometown.** Oldale has no Gym and no type of its own, so a
trainer scores here on style and momentum alone. It is two edges from
Petalburg (Route 102 lies between), so it is not next door to any Gym
([candidates](#candidates)), and no leader is kept off it.

**Quest.** Oldale is the first town every Hoenn journey crosses, on the
way from Route 101 to Route 102 and Petalburg, and a parcel is an errand
a trainer might ask of anyone heading the same way: a favour by design,
never a call for help ([design rule 1](#design-rules)). The haunt uses the
[Courier](#courier) proposal, which names the recipient and their current
haunt; the recipient pays when the player meets them, anywhere. The town
opens on about one day in five or six, never on day 1 and never for long
([design rule 4](#design-rules)).

**Who's likely, and why.** Norman is never placed for a player raised in
his household ([qualifier 4](#candidates)), so these examples read a
player from Kanto or Johto, who meets him as a stranger. Scores at 0
badges (world progress 0; placeholder weights):

| Trainer | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: |
| Brock | 2 (Field marshal: sightsee) | 1 (settled) | 3 | 9 |
| Misty | 2 (Field marshal: sightsee) | 1 (settled) | 3 | 9 |
| Giovanni | 2 (Brawler: train) | 1 (settled) | 3 | 9 |
| Bugsy | 2 (Sweeper: train) | 1 (settled) | 3 | 9 |
| Brawly | 2 (Brawler) | 1 (settled) | 3 | 9 |
| Norman | 2 (Sweeper) | 1 (settled) | 3 | 9 |
| Bruno | 2 (Brawler) | 1 (settled) | 3 | out of reach |
| Will | 2 (Field marshal) | 1 (settled) | 3 | out of reach |
| Sidney | 2 (Sweeper) | 1 (settled) | 3 | out of reach |
| Drake | 2 (Sweeper) | 1 (settled) | 3 | out of reach |

Roxanne, Wattson, Flannery, Winona, Juan, and Phoebe play styles that
neither sightsee nor train, so they score 1 at most, under the 2 a draw
takes. Steven, Glacia, and Wallace are aloof, and Tate & Liza are never
placed. Bruno, Will, Sidney, and Drake are more than 30 above the player's
TR 0 until they come within reach ([candidates](#candidates)). Every
candidate scores alike here, so the shares come from the fill: Kanto's and
Johto's haunts fill first and often take Misty, Brock, Giovanni, and Bugsy
for their own, while Norman and Brawly are drawn nowhere else. The town is
open on about 19% of days (17% from 8 badges)
([days](#days-badges-and-placement)); on its open days:

- **Norman** holds it most often through 4 badges, on 41% on a new save
  and 26% to 34% from 1 to 4 badges.
- **Bugsy** takes 15% to 23% through 4 badges and 9% to 14% after, and
  **Brawly** 18% to 20% through 3 badges, then 9% to 17%.
- **Giovanni** holds it on 13% to 15% through 3 badges, then 6% to 14%.
- **Bruno** joins at 4 badges, once within reach, with 8% to 19%;
  **Sidney** and **Drake** join at 5 badges, with 13% to 19% and 9% to 13%,
  and **Will** at 6, with 3% to 8%. From 5 badges Norman and Sidney trade
  the lead.
- **Misty and Brock** take 2% to 9% each through 3 badges. On 1% to 2%
  of its open days through 3 badges an earlier haunt has drawn the whole
  pool and the town stands empty.

The scenes below follow one save through two parcels.

**Scene 1: Norman, a parcel for the market** (0 badges, world progress 0,
day 24). The town is open today, and Norman holds it (9 of 18): Brawly,
the only other trainer left in the pool, has the same weight, and the roll
lands on the second 9. His TR is 26, so his fame threshold, `min(80, 26 −
10) = 16`, is above the player's TR 0, and he introduces himself. The
day's other trainers are Giovanni, Misty, Brock, Koga, Bugsy, Falkner,
Winona, Lt. Surge, and Blue. Winona is the only one from Hoenn, so the
region list is Winona alone, and its entry `0 mod 1 = 0` is Winona, at the
Slateport market.

```text
NORMAN: I'm NORMAN. A GYM LEADER, but a father first.         MEET
NORMAN: Ahem. Might I have a word?                            ASK
NORMAN: Could you take this to WINONA? Last I heard, they     quest line
        were around SLATEPORT MARKET.
> Yes
NORMAN: Thank you. I knew you had it in you.                  YES
{PLAYER} received the PARCEL.                                 system line
NORMAN: Take care. And keep training hard.                    BYE
```

The haunt's claim bit is set, with no reward and no friendship yet: both
wait for the delivery. Talking to Norman again today, the parcel is
active, so there is no parcel to give: `AGAIN`, `QUIRK`, and `BYE`.

**Scene 2: Winona, a delivery** (the same day). The player makes for
Slateport and finds the [market](#worked-example-slateport-market) open,
with Winona holding it (9 of 18). She is a Stranger: her TR is 18, so her
fame threshold, `min(80, 18 − 10) = 8`, is above the player's TR 0, and
she introduces herself before the delivery takes the place of the
market's own Trade proposal:

```text
WINONA: I am WINONA. I have become one with bird POKéMON.     MEET
WINONA: A parcel from NORMAN? For me? Thank you!              delivery
WINONA: Splendid! You soared beautifully.                     PRAISE
WINONA: Please take this SHARP BEAK. May it lift your         GIFT
        spirits.
WINONA: Farewell. May you soar ever higher.                   BYE
```

SHARP BEAK is the first entry of her
[pool](notable-haunt-reward-pools.md#winona); her reward counter moves,
Norman's doesn't. The delivery adds 10 points to each, so both are Met
(10). The parcel is gone and the courier is settled. Talking to Winona
again, the market's own [Trade](#trade) is open: the delivery never
touches her haunt's claim bit.

**Scene 3: Bugsy, with no one from Johto to ask** (0 badges, world
progress 0, day 58). The town is open, and Bugsy holds it (9 of 27),
against Brawly's 9 and Norman's 9. His TR is 24, so his fame threshold,
14, is above the player's TR 0, and he introduces himself. He is from
Johto, and no other Johto trainer is placed today (the day's others are
Blue, Lt. Surge, Giovanni, Misty, Bruno, Brock, Juan, Roxanne, and
Brawly); with no badges the player has met no Johto leader, so no home Gym
counts either, and the region list is empty. The player has no S.S. Ticket
yet, so the fallback list takes only the trainers placed in Hoenn, in
catalog order after him and wrapping round: Roxanne and Juan. Its entry `0
mod 2 = 0` is Roxanne, at Fortree City:

```text
BUGSY: I'm BUGSY! I never lose when it comes to Bug POKéMON!  MEET
BUGSY: Oh! Hey, hey, wait a second!                           ASK
BUGSY: Could you take this to ROXANNE? Last I heard, they     quest line
       were around FORTREE CITY.
> No
BUGSY: Aww... Okay. I'll add it to my notes anyway.           NO
BUGSY: Bye! If you spot a rare bug, tell me first!            BYE
```

Nothing is saved: the claim bit stays clear, no friendship moves, and the
next talk proposes again, naming whoever the placement gives then.

**What this example shows.** Oldale is the town that sends the player on:
a small errand that pays when it lands, from the recipient's pool and at
whatever haunt they hold. Here a Hoenn sender names the Hoenn trainer
placed today, so the parcel makes friends of two trainers at once, and
the delivery can land in a haunt with a quest of its own without touching
it. A town with no theme and no hometown is still never random: style and
momentum alone make it Norman's early and Norman's and Sidney's later,
with Kanto's and Johto's travellers at its edges. And when no one from
the sender's own region is placed, the fallback list reaches past it, so a
Johto traveller in Hoenn can name a Hoenn trainer. It is the first Hoenn
[Courier](#courier) haunt.

## Worked example: Petalburg Woods

**Tags.** Region Hoenn; themes Bug and Grass; not elite; no hometown;
activities sightsee and relax (trainers wander the shaded wood, or sit
out of the sun in it); setting remote; capacity 1; quest Catch me one,
`{LOCAL}` WURMPLE. Map `PetalburgWoods`, 48 by 44 tiles, entered from
Route 104 by its north warps at (14, 5) and (15, 5) and its south warps at
(16, 38), (17, 38), (36, 38), and (37, 38). The standing tile is (17, 35),
in the wood's south end three tiles above the warps at (16, 38) and (17,
38); the buddy stands beside it at (18, 35). Both tiles are free of
collision and of the map's objects, and no object stands near them: the
nearest are the wood's sign at (14, 32) and the bug catcher at (7, 32).
The story's own scene, the Devon researcher and the Aqua grunt, sits far
to the north, at (26, 17) to (26, 23), with a trigger at (26, 23), and the
two cuttable trees stand at (19, 10) and (19, 11). The haunt shows none of
it and its lines never mention it ([design rule 2](#design-rules)).

**Quest.** The catch species is one the player can show at any world
progress, so it is a slot's own cap ([design rule 5](#design-rules)):
not SHROOMISH, which sits in slots capped at BRELOOM and so rolls only
BRELOOM late in the game, and not CASCOON, whose slot rolls WURMPLE early
and CASCOON later. WURMPLE is on the wood's own
[land table](hoenn-encounter-tables.md#petalburg-woods) as a slot of its
own by day: day slot 1, a WURMPLE-only slot, at 20% of land encounters. At
night it is found only early, in slot 4, until that slot reaches CASCOON.
So the quest can always be done by day and, early in the journey, by
night too. The haunt authors:

| Line | Text |
| --- | --- |
| Quest line | "A wild WURMPLE lives around here. Catch one and show me?" |
| Done line | "That's a fine one. Thanks for showing me." |

`YES` gives the trainer's `YES` and `BYE`. The next talk with a WURMPLE in
the party or the boxes opens the storage screen with everything else
dimmed; showing it plays the done line, `PRAISE`, the next reward-pool
entry through `GIFT`, and `BYE`, worth +10 friendship, and the player
keeps the WURMPLE. A SILCOON or a CASCOON doesn't count: each has its own
dex number, so only a WURMPLE that has not evolved can be shown. With none
to show, it is `NOT_READY` and `BYE`.

**Roxanne is kept out.** The wood is off Route 104, a forest with no edges
of its own, and every warp leads back to the route, which meets Rustboro
and Petalburg both. So it is next door to Roxanne's Gym until the player
beats her, and to Norman's Petalburg Gym until the player beats him
([qualifier 5](#candidates)). Norman, a sweeper, scores nothing in a wood
for sightsee and relax, so **Norman** is never placed here either way.

**Who's likely, and why.** The setting is remote and the wood is not
elite, so no aloof trainer is a candidate. Scores at 1 badge (world
progress 10; placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Bugsy | 4 (Scizor, Bug) | 0 | 1 (settled) | 5 | 25 |
| Misty | 0 | 2 (Field marshal: sightsee) | 1 (settled) | 3 | 9 |
| Roxanne | 0 | 2 (Turtle: relax) | 1 (settled) | 3 | 9 |
| Brock | 0 | 2 (Field marshal) | 0 (rising) | 2 | 4 |
| Will | 0 | 2 (Field marshal) | 0 (rising) | 2 | out of reach |

Wallace, Steven, and Glacia score 2 or 3 but are aloof, and Will, at TR 50,
is more than 30 above the player's TR 10 until 6 badges. Roxanne scores 3
here from her first badge. The wood is open on about 18% of days (16% from
8 badges) ([days](#days-badges-and-placement)); on its open days:

- **Bugsy** holds it most often, on 39% to 50% of its open days: the wood
  is his signature Scizor's Bug, and a signature theme scores 4 or 5,
  against the others' 2 or 3.
- **Roxanne** joins at 1 badge, once her badge is won, with 41% to 42%
  through 3 badges and 25% to 35% after.
- **Misty and Brock** take 3% to 11% each over the whole journey, and
  **Will** joins at 6 badges, with 4% to 11%.
- On a new save, with Roxanne kept out, the wood stands empty on 40% of
  its open days, since Bugsy, Misty, and Brock are the only candidates and
  an earlier haunt has often drawn all three; it falls to 7% to 8% at 1 to
  3 badges, and to 4% or less after.

Scenes 1 and 2 follow one save; Scene 3 is a new one.

**Scene 1: Bugsy, a catch for the researcher** (1 badge, world progress
10, day 5). The wood is open today, and the draw falls on Bugsy (25 of 34),
against Roxanne's 9. He is a Stranger: his TR is 26, so his fame
threshold, `min(80, 26 − 10) = 16`, is above the player's TR 10, and he
introduces himself:

```text
BUGSY: I'm BUGSY! I never lose when it comes to Bug POKéMON!  MEET
BUGSY: Oh! Hey, hey, wait a second!                           ASK
BUGSY: A wild WURMPLE lives around here. Catch one and show   quest line
       me?
> Yes
BUGSY: Yes! Science thanks you! I do, too!                    YES
BUGSY: Bye! If you spot a rare bug, tell me first!            BYE
```

The player walks into the grass round the clearing and, after a short
while (WURMPLE's own slot alone is one encounter in five by day), catches
a WURMPLE. Back at the standing tile, Bugsy has introduced himself, so he
greets with `AGAIN`:

```text
BUGSY: Hi again! I'm starting to learn your habits. For       AGAIN
       research!
  (the storage screen opens over the party and boxes, with
   everything but WURMPLE dimmed; the player picks the
   WURMPLE, which stays in the party)
BUGSY: That's a fine one. Thanks for showing me.              done line
BUGSY: Wow! That was amazing! Can I write it down?            PRAISE
BUGSY: Take this SILVER POWDER! I found it during my          GIFT
       research.
BUGSY: Bye! If you spot a rare bug, tell me first!            BYE
```

SILVER POWDER is the first entry of his
[pool](notable-haunt-reward-pools.md#bugsy). The quest adds 10 points (0 +
10 = 10), and he is now Met.

**Scene 2: Roxanne, the same WURMPLE** (2 badges, world progress 20, day
20). The wood is open, and its draw falls on Roxanne (4 of 4), the only
candidate left: Bugsy was drawn first, at Union Cave, and Misty and Brock
at the Vermilion harbour and Mt. Moon outside. Her badge, won at Rustboro
(+10), lifted the bar and made her Met, so she greets with `AGAIN`. The
WURMPLE from Bugsy's talk is still in a box, but the asked bit is set
only at `YES`:

```text
ROXANNE: Hello again! I remember you. Your progress is        AGAIN
         fascinating!
ROXANNE: Um... excuse me? Sorry!                              ASK
ROXANNE: A wild WURMPLE lives around here. Catch one and show quest line
         me?
> Yes
ROXANNE: Excellent! Full marks for you!                       YES
ROXANNE: Goodbye! Don't forget to review your notes!          BYE
```

The next talk opens the storage screen at once, and the player picks the
same WURMPLE again:

```text
ROXANNE: Hello again! I remember you. Your progress is        AGAIN
         fascinating!
  (the storage screen opens; the player picks the WURMPLE in
   the box, which stays there)
ROXANNE: That's a fine one. Thanks for showing me.            done line
ROXANNE: Wonderful! That was textbook-perfect!                PRAISE
ROXANNE: Take this HARD STONE. A reward for such a good       GIFT
         student!
ROXANNE: Goodbye! Don't forget to review your notes!          BYE
Registered ROXANNE's number in the POKéGEAR.                  system line
```

HARD STONE is the first entry of her
[pool](notable-haunt-reward-pools.md#roxanne). The quest adds 10 points
(10 + 10 = 20), which crosses the Friend threshold, so she hands over her
number. One WURMPLE has answered for two trainers: showing it moves
nothing.

**Scene 3: an empty wood** (0 badges, world progress 0, day 5). The wood is
open today, but no one stands at the standing tile. Roxanne is kept out
until her badge, and the three candidates left, Bugsy, Misty, and Brock,
were drawn first, at the National Park, Seafoam Islands, and the
Goldenrod Game Corner, so the pool is empty and the haunt stays empty. The
buddy's tile is empty too. On this same day, with the player's first badge
in hand, Bugsy would hold the wood (Scene 1), so the empty wood is the
state of a new save, not of the haunt.

**What this example shows.** Catching is the challenge, and the ask sends
the player into the grass for a WURMPLE: a one-in-five find by day that
stops answering once it has become a SILCOON or a CASCOON. The player
keeps the POKéMON, so one can show for any trainer who asks. The wood is
the Bug and Grass place and Bugsy's by fit, so he holds it on about
half its open days, but on a new save his lead is not enough: Roxanne is
next door and kept out, and the pool often runs dry, so the wood is empty
on two open days in five until her badge brings her in as the wood's
second host.

## Worked example: Pokémon School

**Tags.** Region Hoenn; no theme; not elite; hometown Rustboro; activities
study and sightsee (a schoolroom: trainers come to brush up, and to look
in on a class); setting public; capacity 1; quest Quiz. Map
`RustboroCity_PokemonSchool`, a room 12 tiles wide and 11 deep whose only
exits are the two warps at (5, 10) and (6, 10) back to Rustboro City. At
the head of the class the teacher stands at (5, 3) before four blackboard
signs at (4, 2) to (7, 2), and a student's notebook sign stands at (3, 5).
The pupils stand at (3, 6), (8, 6), (9, 6), (3, 8), and (10, 8), and
Scott's object at (0, 10) is hidden by
`FLAG_HIDE_RUSTBORO_CITY_POKEMON_SCHOOL_SCOTT`. The standing tile is (6,
5), two rows below the teacher's elbow; the buddy stands beside it at (7,
5). Both are free of collision and of the room's objects: the nearest are
the Game Boy kid at (8, 6), diagonally below the buddy's tile, and the
teacher, as close above. They block neither the blackboards' reading tiles
nor the way from the door to the head of the class.

**Quest.** The school uses the shared [Quiz](#quiz) lines:

| Line | Text |
| --- | --- |
| Quest line | "Three questions on type matchups. Think you can answer them?" |
| Done line | "All correct. You really know your stuff." |
| Loss line | "Not quite. Brush up and try again." |

`YES` gives the trainer's `YES` and three questions on their aces at their
current stages. All three right is the done line, `PRAISE`, the next
reward-pool entry through `GIFT`, and `BYE`, worth +10 friendship; a wrong
answer is the loss line and `BYE`, with no penalty, and the quiz stays
open this placement. The school's own lesson, the blackboards and the
teacher, stays untouched: the haunt asks only about the trainer's team. A
classroom is the plainest place there is for a quiz: the ask is a test and
never a plea ([design rule 1](#design-rules)), and every trainer the
school can draw has a team to be asked about.

**Who's likely, and why.** The setting is public, so no aloof trainer is a
candidate: Lance and Steven both score here, but never come. Rustboro is
Roxanne's hometown, and the school is a building off Rustboro's streets, a
short walk from her Gym, so she is next door until she has been beaten
([candidates](#candidates)). Study is a play-style activity only (Bombers,
Field marshals, and Tacticians). Scores at 2 badges (world progress 20;
placeholder weights):

| Trainer | Style | Momentum | Hometown | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Misty | 2 (Field marshal: study) | 1 (settled) | 0 | 3 | 9 |
| Roxanne | 0 | 0 (rising) | 3 (Rustboro) | 3 | 9 |
| Brock | 2 (Field marshal) | 0 (rising) | 0 | 2 | 4 |
| Blue | 2 (Tactician: study) | 0 (rising) | 0 | 2 | 4 |
| Wattson | 2 (Bomber: study) | 0 (rising) | 0 | 2 | 4 |
| Will | 2 (Field marshal) | 0 (rising) | 0 | 2 | out of reach |

Will, at TR 58, is more than 30 above the player's TR 20 until 6 badges,
and Wattson, at TR 32 on a new save, until world progress reaches 10. The
school is open on about 18% of days (16% from 8 badges)
([days](#days-badges-and-placement)); on its open days:

- **Roxanne** is the home fit: Rustboro is her hometown, and until the
  player beats her she is at her Gym a short walk away, so she is kept out
  until her badge. **Roxanne** joins at 1 badge, on 58% of its open days
  there, and 43% to 48% from 2 to 7 badges.
- On a new save, with Roxanne kept out, it falls to Blue on 53% of open
  days, Brock on 9%, and Misty on 4%, and on the days an earlier haunt has
  drawn all three the school stands empty, on 34% of its open days.
- **Wattson** joins at 1 badge, once within reach, on 17% to 28% through 9
  badges, then 34% to 37% from 10 badges, when **Roxanne and Wattson** trade
  the lead: a Bomber studies, and Roxanne's hometown pulls her up.
- After the first badge Blue holds it on 12% to 22%, Brock and Misty on 2%
  to 7% each, and **Will** joins at 6 badges, with 5% to 10%.

The scenes below each follow a different save.

**Scene 1: Brock, one ONIX, three questions** (0 badges, world progress
0, day 45). The school is open, and the draw falls on Brock (9 of 9), the
only candidate left: Blue was drawn first, at the Trainer School, and
Roxanne is kept out. His TR is 25, so his fame threshold, `min(80, 25 −
10) = 15`, is above the player's TR 0, and he introduces himself. His team
of two is ONIX (Lv 16; his signature STEELIX steps down to ONIX, which
becomes STEELIX at Lv 35) and GEODUDE, and the only ace
is the ONIX, so all three questions are about it, one per template,
following the [generation rules](#quiz):

| # | Template | Correct | Options (multiplier against ONIX) |
| ---: | --- | --- | --- |
| 1 | weakness | FIGHTING | NORMAL (0.5), FIGHTING (2), FLYING (0.5), POISON (0.25) |
| 2 | resistance | NORMAL | NORMAL (0.5), FIGHTING (2), GROUND (2), STEEL (2) |
| 3 | immunity | ELECTRIC | FIGHTING (2), GROUND (2), STEEL (2), ELECTRIC (0) |

Fighting, Ground, Water, Grass, Ice, and Steel all hit ONIX super
effectively, and Fighting comes first in chart order; Normal comes first
of the types it resists.

```text
BROCK: I'm BROCK. I train Rock types, and I cook for them     MEET
       too!
BROCK: Hey, I've got an idea.                                 ASK
BROCK: Three questions on type matchups. Think you can answer quest line
       them?
> Yes
BROCK: Great! That's the spirit!                              YES
BROCK: What type hits ONIX super effectively?                 question 1
  [NORMAL / FIGHTING / FLYING / POISON]
> FIGHTING
BROCK: What does ONIX's type resist?                          question 2
  [NORMAL / FIGHTING / GROUND / STEEL]
> NORMAL
BROCK: Which move type can't touch ONIX?                      question 3
  [FIGHTING / GROUND / STEEL / ELECTRIC]
> ELECTRIC
BROCK: All correct. You really know your stuff.               done line
BROCK: Nicely done! That's rock-hard willpower if I ever saw  PRAISE
       it.
BROCK: Take this PEWTER CRUNCHIES. A good breeder always      GIFT
       shares supplies.
BROCK: Take care! And keep your POKéMON well fed!             BYE
```

PEWTER CRUNCHIES is the first entry of his
[pool](notable-haunt-reward-pools.md#brock). The quest adds 10 points (0 +
10 = 10), and he is now Met.

**Scene 2: Roxanne, three questions about one NOSEPASS** (1 badge, world
progress 10, day 7). The school is open, and the draw falls on Roxanne (16
of 24), against Blue's 4 and Wattson's 4. The player beat her at the
Rustboro Gym for their first badge (+10), so she is Met and greets with
`AGAIN`. Her TR is 28 and her team level 18; her team of two is NOSEPASS
(her signature PROBOPASS steps down to it) and SUDOWOODO, and the only ace
on it is the NOSEPASS, a pure Rock type with no immunity. Question 3 can't
use immunity, and the templates that have answers, weakness and resistance,
were both asked about NOSEPASS already, so it takes the first template in
order that still has an unused answer: weakness again, with the next
type that hits it:

| # | Template | Correct | Options (multiplier against NOSEPASS) |
| ---: | --- | --- | --- |
| 1 | weakness | FIGHTING | NORMAL (0.5), FIGHTING (2), FLYING (0.5), POISON (0.5) |
| 2 | resistance | NORMAL | NORMAL (0.5), FIGHTING (2), GROUND (2), STEEL (2) |
| 3 | weakness (a second answer) | GROUND | NORMAL (0.5), FLYING (0.5), POISON (0.5), GROUND (2) |

```text
ROXANNE: Hello again! I remember you. Your progress is        AGAIN
         fascinating!
ROXANNE: Um... excuse me? Sorry!                              ASK
ROXANNE: Three questions on type matchups. Think you can      quest line
         answer them?
> Yes
ROXANNE: Excellent! Full marks for you!                       YES
ROXANNE: What type hits NOSEPASS super effectively?           question 1
  [NORMAL / FIGHTING / FLYING / POISON]
> FIGHTING
ROXANNE: What does NOSEPASS's type resist?                    question 2
  [NORMAL / FIGHTING / GROUND / STEEL]
> NORMAL
ROXANNE: What type hits NOSEPASS super effectively?           question 3
  [NORMAL / FLYING / POISON / GROUND]
> GROUND
ROXANNE: All correct. You really know your stuff.             done line
ROXANNE: Wonderful! That was textbook-perfect!                PRAISE
ROXANNE: Take this HARD STONE. A reward for such a good       GIFT
         student!
ROXANNE: Goodbye! Don't forget to review your notes!          BYE
Registered ROXANNE's number in the POKéGEAR.                  system line
```

HARD STONE is the first entry of her
[pool](notable-haunt-reward-pools.md#roxanne). The quest adds 10 points
(10 + 10 = 20), which crosses the Friend threshold, so she hands over her
number. The questions teach the matchups of the Rock type the player has
just faced at her Gym.

**Scene 3: Wattson, two aces and a repeat** (2 badges, world progress 20,
day 45). The school is open, and its draw falls on Wattson (4 of 12),
against Brock's 4 and Blue's 4. His TR is 45, so his fame threshold,
`min(80, 45 − 10) = 35`, is above the player's TR 20, and he introduces
himself. His team of four is MANECTRIC (Lv 26), VOLTORB, MAGNEMITE (Lv 26;
his MAGNEZONE steps down), and CHINCHOU, and two of them are aces, the
MANECTRIC (slot 1) and the MAGNEMITE (slot 3). In battle order, aces last
in reverse slot order, they are MAGNEMITE and MANECTRIC, and the list
repeats to three, so question 3 asks about the MAGNEMITE again:

| # | Ace | Template | Correct | Options (multiplier) |
| ---: | --- | --- | --- | --- |
| 1 | MAGNEMITE (Electric/Steel) | weakness | FIGHTING | NORMAL (0.5), FIGHTING (2), FLYING (0.25), POISON (0) |
| 2 | MANECTRIC (Electric) | resistance | FLYING | NORMAL (1), FIGHTING (1), FLYING (0.5), GROUND (2) |
| 3 | MAGNEMITE | immunity | POISON | FIGHTING (2), POISON (0), GROUND (4), FIRE (2) |

MANECTRIC resists Flying, Electric, and Steel, and Flying comes first. It
has few strong matchups, so the wrong options on question 2 are Ground,
the one type that hits it hard, and the first two neutral types:

```text
WATTSON: Wahahahah! I'm WATTSON! Old, but still full of       MEET
         sparks!
WATTSON: Hey, hey, listen up!                                 ASK
WATTSON: Three questions on type matchups. Think you can      quest line
         answer them?
> Yes
WATTSON: Wahahahah! Electrifying!                             YES
WATTSON: What type hits MAGNEMITE super effectively?          question 1
  [NORMAL / FIGHTING / FLYING / POISON]
> FIGHTING
WATTSON: What does MANECTRIC's type resist?                   question 2
  [NORMAL / FIGHTING / FLYING / GROUND]
> FLYING
WATTSON: Which move type can't touch MAGNEMITE?               question 3
  [FIGHTING / POISON / GROUND / FIRE]
> POISON
WATTSON: All correct. You really know your stuff.             done line
WATTSON: Wahahahah! Simply shocking! Well done!               PRAISE
WATTSON: Take this MAGNET! Wahahahah! Don't spend it all at   GIFT
         once!
WATTSON: Wahahahah! Off you go! Stay charged!                 BYE
```

MAGNET is the first entry of his
[pool](notable-haunt-reward-pools.md#wattson), and the quest makes him
Met (10).

**What this example shows.** Knowledge is the challenge, and the quiz
follows the team the trainer fields now: Brock's early school is all
ONIX, Roxanne's is a pure Rock type that runs out of templates and asks
twice about weaknesses, and Wattson's covers two different aces and repeats
one. A hometown is a pull and a rule at once: the school is Roxanne's own
town, so her lead starts only the day the player has beaten her next door,
and before that a new save's school belongs to Blue, Brock, and Misty on
style alone, and stands empty on a third of its open days. Studying is a
routine step drawn from play style, so Blue, Brock, and Wattson come on
their style with no ace on theme, and a public room keeps every aloof
trainer out before a score is read. It is the Hoenn counterpart of the
[Trainer School](#worked-example-trainer-school)'s lesson.

## Worked example: Granite Cave

**Tags.** Region Hoenn; themes Rock, Steel, and Fighting; not elite; no
hometown; activity train (trainers come to the cave to work their rock and
fighting teams); setting remote; capacity 1; quest Catch me one, `{LOCAL}`
MAWILE. Map `GraniteCave_1F`, 42 by 15 tiles, entered from Route 106 by
the warp at (37, 12). The standing tile is (35, 12), in the entrance
pocket two tiles from that warp; the buddy stands beside it at (36, 12).
Both are free of collision and of the map's objects: the nearest is the
hiker at (36, 9), three rows north of the buddy, who gives FLASH, and is
gone only if the player got it elsewhere first. The pocket is reached on
foot, with no field move, and holds the species' own ground, so the catch
can be made without leaving it. The floor's other warps, to the basement
at (35, 3) and (17, 11) and to Steven's room at (5, 10), and the item ball
at (17, 7), are well away. The basement's darkness and Steven's room
belong to the story ([design rule 2](#design-rules)), and the haunt's
lines never speak of them.

**Quest.** "A wild MAWILE lives around here. Catch one and show me?"
Trainers train in the cave, and a Steel POKéMON whose jaws bite harder
than they look is what a trainer of rock and fighting teams would want to
see. MAWILE is on the cave's own
[1F land table](hoenn-encounter-tables.md#granite-cave) as its own cap,
with no earlier or later stage, so it can be caught at every world
progress ([design rule 5](#design-rules)): not ARON, which sits in slots
capped at AGGRON (day slot 6, night slot 7) and so rolls only AGGRON late
in the game, and not NOSEPASS, its own cap but by day only. MAWILE is day
slot 9 at 4% of land encounters and night slot 10 at 4%, so it is a slow
catch, about one encounter in twenty-five, by either light. The haunt
authors:

| Line | Text |
| --- | --- |
| Quest line | "A wild MAWILE lives around here. Catch one and show me?" |
| Done line | "That's a fine one. Thanks for showing me." |

`YES` gives the trainer's `YES` and `BYE`. The next talk with a MAWILE in
the party or the boxes opens the storage screen with everything else
dimmed; showing it plays the done line, `PRAISE`, the next reward-pool
entry through `GIFT`, and `BYE`, worth +10 friendship, and the player
keeps the MAWILE. With none to show, it is `NOT_READY` and `BYE`.

**Brawly is kept out.** The cave is entered from Route 106, which meets
Dewford Town, so it is next door to Brawly's Gym, and he is never placed
here until the player has beaten him ([qualifier 5](#candidates)).

**Who's likely, and why.** The setting is remote and the cave is not
elite, so no aloof trainer is a candidate. Scores at 2 badges (world
progress 20; placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Giovanni | 4 (Rhyperior, Rock) | 2 (Brawler: train) | 0 (settled) | 6 | 36 |
| Bugsy | 4 (Scizor, Steel) | 2 (Sweeper: train) | 0 (settled) | 6 | 36 |
| Brawly | 4 (Hariyama, Fighting) | 2 (Brawler) | 0 (settled) | 6 | 36 |
| Brock | 4 (Steelix, Steel) | 0 | 1 (rising) | 5 | 25 |
| Roxanne | 4 (Probopass, Rock) | 0 | 1 (rising) | 5 | 25 |
| Wattson | 2 (Magnezone, Steel) | 0 | 1 (rising) | 3 | 9 |
| Norman | 0 | 2 (Sweeper) | 1 (rising) | 3 | 9 |
| Winona | 2 (Skarmory, Steel) | 0 | 1 (rising) | 3 | 9 |
| Bruno | 4 (Machamp, Fighting) | 2 (Brawler) | 1 (rising) | 7 | out of reach |

Steven (Steel) scores 4 but is aloof, Tate & Liza (Rock) score 5 but are
never placed at haunts, and Bruno, at TR 56, is more than 30 above the
player's TR 20 until 4 badges ([candidates](#candidates)). Sidney and
Drake score 3 on style and momentum, and come later. The cave is open on
about 19% of days (17% from 8 badges)
([days](#days-badges-and-placement)); on its open days:

- On a new save **Roxanne** leads with 33% and **Bugsy** has 31%, then
  Giovanni 13%, Winona 11%, and Norman 10%, and Brock 3%. Brawly is kept
  out, and **Wattson** joins at 1 badge, once within reach, with 1% to 17%.
- **Bugsy** takes 25% at 1 badge, then 15% to 17% through 4 badges and 13%
  to 19% after, and **Roxanne** 18% to 21% at 1 to 3 badges, then 8% to
  16%.
- **Brawly** joins at 2 badges, once his badge is won, and holds it on 15%
  to 20% of its open days from then on: his Hariyama's Fighting and a
  Brawler's style together.
- **Bruno** joins at 4 badges, once within reach, with 15% to 19%, and
  leads at 5 to 7 badges; **Sidney** and **Drake** join at 5, with 2% to
  6% and 1% to 4%.
- **Giovanni** keeps 10% to 14% from 1 badge on, **Winona** falls to 3% to
  10% from 2, **Norman** takes 4% to 10% over the journey, and **Brock**
  3% to 7%.

The scenes below follow one save.

**Scene 1: Roxanne, a catch for the stone-lover** (0 badges, world
progress 0, day 28). The cave is open today, and the draw falls on Roxanne
(16 of 24): Giovanni, Brock, and Bugsy were drawn first, at the Safari
Zone, Viridian City, and the National Park, so Norman's 4 and Winona's 4
are all that is left beside her 16. Her TR is 24, so her fame threshold,
`min(80, 24 − 10) = 14`, is above the player's TR 0, and she introduces
herself:

```text
ROXANNE: I'm ROXANNE. I study POKéMON battles, and I love to  MEET
         teach!
ROXANNE: Um... excuse me? Sorry!                              ASK
ROXANNE: A wild MAWILE lives around here. Catch one and show  quest line
         me?
> Yes
ROXANNE: Excellent! Full marks for you!                       YES
ROXANNE: Goodbye! Don't forget to review your notes!          BYE
```

The player works the cave's floor and, after a long while, catches a
MAWILE. Back at the standing tile, Roxanne has introduced herself, so she
greets with `AGAIN`:

```text
ROXANNE: Hello again! I remember you. Your progress is        AGAIN
         fascinating!
  (the storage screen opens over the party and boxes, with
   everything but MAWILE dimmed; the player picks the MAWILE,
   which stays in the party)
ROXANNE: That's a fine one. Thanks for showing me.            done line
ROXANNE: Wonderful! That was textbook-perfect!                PRAISE
ROXANNE: Take this HARD STONE. A reward for such a good       GIFT
         student!
ROXANNE: Goodbye! Don't forget to review your notes!          BYE
```

HARD STONE is the first entry of her
[pool](notable-haunt-reward-pools.md#roxanne). The quest adds 10 points (0 +
10 = 10), and she is now Met.

**Scene 2: Brawly, the same MAWILE** (2 badges, world progress 20, day
39). The cave is open, and its draw falls on Brawly (36 of 99): his badge,
won at Dewford (+10), lifts the bar, and the player beat him there, so he
is Met and greets with `AGAIN`. The MAWILE from Roxanne's talk is still in
the party, but the asked bit is set only at `YES`:

```text
BRAWLY: Hey, you again! Getting to know you is a total wave!  AGAIN
BRAWLY: Hey! Quick question!                                  ASK
BRAWLY: A wild MAWILE lives around here. Catch one and show   quest line
        me?
> Yes
BRAWLY: Awesome! Totally righteous, dude!                     YES
BRAWLY: Later! Stay stoked!                                   BYE
```

The next talk opens the storage screen at once, and the player picks the
same MAWILE again:

```text
BRAWLY: Hey, you again! Getting to know you is a total wave!  AGAIN
  (the storage screen opens; the player picks the MAWILE in
   the party, which stays there)
BRAWLY: That's a fine one. Thanks for showing me.             done line
BRAWLY: Whoa! You made a much bigger splash than I expected!  PRAISE
BRAWLY: Take this BLACK BELT! Keep riding high!               GIFT
BRAWLY: Later! Stay stoked!                                   BYE
Registered BRAWLY's number in the POKéGEAR.                   system line
```

BLACK BELT is the first entry of his
[pool](notable-haunt-reward-pools.md#brawly). The quest adds 10 points (10 +
10 = 20), which crosses the Friend threshold, so he hands over his
number. One MAWILE has answered for two trainers: showing it moves
nothing.

**Scene 3: Bruno, too soon, then the night** (5 badges, world progress
50, day 45). Bruno holds the cave (49 of 192). His TR is 68, so his fame
threshold, `min(80, 68 − 10) = 58`, is above the player's TR 50, and he
introduces himself. The player asks, and answers Yes. By now the earlier
MAWILE is long gone from the boxes, released, and none is in the party:

```text
BRUNO: I am BRUNO! I train with my POKéMON, body and soul!    MEET
BRUNO: Hey. Listen closely.                                   ASK
BRUNO: A wild MAWILE lives around here. Catch one and show    quest line
       me?
> Yes
BRUNO: Hoo hah! A true fighter's answer!                      YES
BRUNO: Train hard! Hoo hah!                                   BYE
```

On the way past, the player talks to him again, still empty-handed:

```text
BRUNO: Hoo hah! You again! Your face is familiar now!         AGAIN
BRUNO: Not yet. Train harder, then face this again!           NOT_READY
BRUNO: Train hard! Hoo hah!                                   BYE
```

The storage screen doesn't open, and the quest stays open for the whole
placement. The player waits for night, when MAWILE is in slot 10 instead
of slot 9, and catches one there. Showing it plays the done line,
`PRAISE`, and BLACK BELT, the first entry of his
[pool](notable-haunt-reward-pools.md#bruno), and makes him Met (10).

**What this example shows.** Catching is the challenge, and the ask sends
the player into the cave for a rarity: the MAWILE is a one-in-twenty-five
find by either light, and a trainer of rock and fighting teams is the
natural one to ask. The player keeps the POKéMON, so one MAWILE can show
for any trainer who asks. The cave is the Rock, Steel, and Fighting place,
so every trainer with an ace on those types is drawn, and on a new save
Roxanne and Bugsy hold it on nearly two open days in three. The Dewford
Gym is a step from Route 106, so Brawly is kept out until the player has
beaten him, then takes his share with the others. Bruno comes late, on
style and theme together, and leads the cave through 5 to 7 badges.

## Worked example: Seashore House

**Tags.** Region Hoenn; no theme; not elite; no hometown; activities
relax and train (a seaside house on the beach road, where trainers rest
between bouts and warm up for the next); setting public; capacity 1;
quest Swap battle. Map `Route109_SeashoreHouse`, a room 15 tiles wide and
10 deep whose only exits are the two warps at (6, 9) and (7, 9) back to
Route 109. The owner stands at (6, 2), and the three trainers of his
challenge, Dwayne, Johanna, and Simon, at (2, 3), (10, 5), and (14, 9).
The standing tile is (7, 5), in the middle of the room; the buddy stands
beside it at (8, 5). Both are free of collision and of the room's
objects, and they block neither the owner's reading tile nor the way from
the door to him: the nearest object is Johanna, two tiles east of the
buddy. The haunt adds nothing to the owner's challenge or his prize, and
its lines say nothing of them ([design rule 2](#design-rules)).

**Quest.** "One POKéMON each. Pick your best?" It reads like a bout, and a
house with a challenge inside it is a place for bouts. After the pick the
twist comes: the player fights with the trainer's signature ace, and the
trainer with a copy of the player's pick. A battle-minded house suits it
([design rule 1](#design-rules)): any trainer, strong or weak, might set
the drill of commanding a POKéMON that isn't yours and facing your own
best from the other side. Nothing can be lost, and every player has a
POKéMON to pick, so it can always be done
([design rule 5](#design-rules)). The haunt uses the
[Swap battle](#swap-battle) default lines:

| Line | Text |
| --- | --- |
| Quest line | "One POKéMON each. Pick your best?" |
| Reveal | "Here's the twist: you take {ACE}, and I'll take yours!" |
| Done line | "You made it listen. Not bad at all." |
| Loss line | "It had a mind of its own. Try again?" |

**Who's likely, and why.** The house is public, so no aloof trainer is a
candidate: Glacia and Wallace score 3 here, but never come. Relax is the
Turtle's activity, train is the Brawler's and the Sweeper's, and settled
momentum points at relax too, so every trainer who relaxes or trains scores
3 on a new save. No Gym stands next door, so nobody is kept off the house
([candidates](#candidates)). Scores at 0 badges (world progress 0;
placeholder weights):

| Trainer | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: |
| Giovanni | 2 (Brawler: train) | 1 (settled) | 3 | 9 |
| Bugsy | 2 (Sweeper: train) | 1 (settled) | 3 | 9 |
| Roxanne | 2 (Turtle: relax) | 1 (settled) | 3 | 9 |
| Brawly | 2 (Brawler) | 1 (settled) | 3 | 9 |
| Norman | 2 (Sweeper) | 1 (settled) | 3 | 9 |
| Bruno | 2 (Brawler) | 1 (settled) | 3 | out of reach |
| Sidney | 2 (Sweeper) | 1 (settled) | 3 | out of reach |
| Drake | 2 (Sweeper) | 1 (settled) | 3 | out of reach |

Brock and Misty are Field marshals, who sightsee and study, so they score 1
at most, under the 2 a draw takes. Bruno, Sidney, and Drake are more than
30 above the player's TR 0 until they come within reach
([candidates](#candidates)); Norman is never placed for a player raised
in his household ([qualifier 4](#candidates)), and these examples read a
player from Kanto or Johto. Every candidate scores alike at first, so the
shares come from the fill. The house is open on about 20% of days (18%
from 8 badges) ([days](#days-badges-and-placement)); on its open days:

- **Roxanne and Norman** trade the lead through 3 badges, each on 30% on
  a new save, and **Norman** holds 24% to 30% from 1 to 4 badges.
- **Brawly** takes 16% to 17% through 3 badges, **Bugsy** 14% to 17%, and
  **Giovanni** 9% to 12%.
- **Bruno** joins at 4 badges, once within reach, with 9% to 18%;
  **Sidney** and **Drake** join at 5, with 14% to 19% and 8% to 12%. From
  4 badges **Norman, Roxanne, and Sidney** trade the lead.

Scene 1 is a save of its own; Scenes 2 and 3 follow another.

**Scene 1: Norman, a drill that loafs** (0 badges, world progress 0, day
16). The house is open, and its draw falls on Norman (9 of 36). His TR is
26, so his fame threshold, `min(80, 26 − 10) = 16`, is above the player's
TR 0, and he introduces himself. His signature ace is SLAKING, which at
his TR is still SLAKOTH, Lv 17. Its ability is Truant, so it loafs every
other turn whoever commands it, and with the player's level cap at TR 0 at
15 it stands two levels above the cap, so on its other turns it may
disobey too:

```text
NORMAN: I'm NORMAN. A GYM LEADER, but a father first.         MEET
NORMAN: Ahem. Might I have a word?                            ASK
NORMAN: One POKéMON each. Pick your best?                     quest line
> Yes
NORMAN: Thank you. I knew you had it in you.                  YES
  (the choose-one screen; the player picks their strongest,
   Lv 15)
NORMAN: Here's the twist: you take SLAKOTH, and I'll take     reveal
        yours!
  (a singles battle: the player's SLAKOTH against a copy of
   their own pick; SLAKOTH loafs on its Truant turns, and the
   player wins)
NORMAN: You made it listen. Not bad at all.                   done line
NORMAN: Well done! You've grown. I can see it.                PRAISE
NORMAN: Take this SILK SCARF. Use it wisely.                  GIFT
NORMAN: Take care. And keep training hard.                    BYE
```

The real party comes back untouched, and the player gains no experience.
SILK SCARF is the first entry of his
[pool](notable-haunt-reward-pools.md#norman), and the quest makes him Met
(10 points).

**Scene 2: Roxanne, a party that can't pick** (2 badges, world progress
20, day 6). The house is open, and its draw falls on Roxanne (9 of 36). The
player beat her at Rustboro for their first badge (+10), so she is Met and
greets with `AGAIN`. The player has walked in from a hard fight with every
POKéMON fainted, so the pick has nothing to offer:

```text
ROXANNE: Hello again! I remember you. Your progress is        AGAIN
         fascinating!
ROXANNE: Um... excuse me? Sorry!                              ASK
ROXANNE: One POKéMON each. Pick your best?                    quest line
> Yes
ROXANNE: Excellent! Full marks for you!                       YES
ROXANNE: Not quite. You still need to study a little more.    NOT_READY
ROXANNE: Goodbye! Don't forget to review your notes!          BYE
```

Nothing changes and the quest stays open. After a visit to the Pokémon
Center the player talks to her again. Her signature ace is NOSEPASS
(PROBOPASS stepped down), Lv 21, one level above the player's cap of 20.
Above the cap, obedience is a roll each turn, the cap against the cap plus
the level, so one level over still ignores orders on about half its turns;
NOSEPASS's bulk carries the battle anyway:

```text
ROXANNE: Hello again! I remember you. Your progress is        AGAIN
         fascinating!
  (proposal, yes, the pick, the reveal, and the battle; the
   player picks their strongest, Lv 20, and wins)
ROXANNE: You made it listen. Not bad at all.                  done line
ROXANNE: Wonderful! That was textbook-perfect!                PRAISE
ROXANNE: Take this HARD STONE. A reward for such a good       GIFT
         student!
ROXANNE: Goodbye! Don't forget to review your notes!          BYE
Registered ROXANNE's number in the POKéGEAR.                  system line
```

HARD STONE is the first entry of her
[pool](notable-haunt-reward-pools.md#roxanne). The quest adds 10 points (10 +
10 = 20), which crosses the Friend threshold, so she hands over her
number.

**Scene 3: Sidney, an ace that won't listen** (6 badges, world progress
60, day 53). Later in the same save, Sidney holds the house (9 of 54). At
TR 83 his fame threshold, 73, is above the player's 60, so he introduces
himself. His signature ace, ABSOL, is Lv 36, six levels above the player's
level cap of 30, so it may loaf or use another move:

```text
SIDNEY: I'm SIDNEY of the ELITE FOUR. Let's enjoy ourselves,  MEET
        huh?
SIDNEY: Hey, hey, ooh, listen!                                ASK
SIDNEY: One POKéMON each. Pick your best?                     quest line
> Yes
SIDNEY: That's good! Looking real good!                       YES
  (the player picks their strongest, Lv 30)
SIDNEY: Here's the twist: you take ABSOL, and I'll take       reveal
        yours!
  (ABSOL loafs around twice, and the copy wins)
SIDNEY: It had a mind of its own. Try again?                  loss line
SIDNEY: Later! Let's have another blast sometime!             BYE
```

A loss costs nothing: the claim bit stays clear, and the next talk
proposes again. Knowing the twist now, the player picks a POKéMON ABSOL
can beat, a Lv 26 Psychic type, whose copy ABSOL's Dark moves hit hard,
and wins despite one more loafing turn:

```text
SIDNEY: Hey, it's you again! I like where this is going!      AGAIN
  (proposal, yes, the pick, the reveal, and the battle)
SIDNEY: You made it listen. Not bad at all.                   done line
SIDNEY: How do you like that? Eh, it was fun, so it's all     PRAISE
        good!
SIDNEY: Catch! One BLACK GLASSES for you. Don't mention it.   GIFT
SIDNEY: Later! Let's have another blast sometime!             BYE
```

BLACK GLASSES is the first entry of his
[pool](notable-haunt-reward-pools.md#sidney), and he is Met (10 points).
His `MEET` talk introduced him, so the second talk greeted with `AGAIN`;
the loss itself added no friendship.

**What this example shows.** A house with a challenge inside it asks for a
drill, not a bout: the swap turns the player's best against them and hands
them a POKéMON that obeys only as far as their progress allows, so the
same quest is easy with Norman and Roxanne early and a real test with
Sidney. The drill is a surprise once per trainer; after that it is a
puzzle the player solves by choosing what to pick. And because the party is
parked and restored, the player can try again for free. Relax and train
together pull in the Turtles, Brawlers, and Sweepers, so the house is
Roxanne's and Norman's early and Sidney's later, with no Gym next door to
keep anyone out.

## Worked example: Slateport market

**Tags.** Region Hoenn; no theme; not elite; no hometown; activities
sightsee and gamble (the stalls of the harbour town: trainers browse them,
and haggle for a good swap); setting public; capacity 1; quest Trade. Map
`SlateportCity`, 40 by 60 tiles, with Route 110 meeting its north edge,
Route 109 its south edge, and Route 134 its east edge. The standing tile
is (15, 46), at the market's east edge, just beyond the stalls that stand
between x 4 and 11 and y 37 and 51; the buddy's, derived, is (15, 47).
Both are free of collision and of the map's objects: the nearest is the
man who wanders round his post at (16, 46), beside the standing tile. The
market's sign at (14, 51) and the cook at (5, 43) are well away. The
story's own scenes sit north: the museum's doors at (30, 26) and (31, 26),
the Team Aqua line along y 26 to 27 while its scene shows, Capt. Stern at
(28, 13), and the reporters at (28, 14) and (29, 13), some thirty rows
from the standing tile. The haunt shows none of them and its lines never
speak of them ([design rule 2](#design-rules)).

**Quest.** A market is where a swap is asked as easily as a price, and a
trade is as casual an ask as there is, made to anyone who walks by
([design rule 1](#design-rules)). The haunt uses the plain
[Trade](#trade) proposal and the default done line. It is the Hoenn
counterpart of the [Olivine Café](#worked-example-olivine-café) and
the [Cinnabar shore](#worked-example-cinnabar-shore).

**Who's likely, and why.** Gamble is the Gambler style's only activity, so
Flannery and Winona, the two Hoenn Gamblers, score 2 on style before
momentum, and the Field marshals sightsee. Neither is next door: Flannery's
Gym is in Lavaridge and Winona's in Fortree. Scores at 2 badges (world
progress 20; placeholder weights):

| Trainer | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: |
| Misty | 2 (Field marshal: sightsee) | 1 (settled) | 3 | 9 |
| Flannery | 2 (Gambler: gamble) | 1 (settled) | 3 | 9 |
| Brock | 2 (Field marshal) | 0 (rising) | 2 | 4 |
| Winona | 2 (Gambler) | 0 (rising) | 2 | 4 |
| Will | 2 (Field marshal) | 0 (rising) | 2 | out of reach |

Steven is aloof and Tate & Liza are never placed, and Will, at TR 58, is
more than 30 above the player's TR 20 until 6 badges
([candidates](#candidates)). The market is open on about 20% of days (18%
from 8 badges) ([days](#days-badges-and-placement)); on its open days:

- On a new save **Flannery and Winona** each hold it on 46%, with Brock and
  Misty sharing the rest. **Flannery** holds it most often from 1 to 5
  badges, on 60% to 67% through 4 badges, with Winona on 27% to 29%.
- From 6 badges **Flannery and Winona** trade the lead: Flannery on 31% to
  56%, Winona on 22% to 35%, and Flannery's share jumps from 20 badges.
- **Will** joins at 6 badges, with 10% to 13%, and **Misty and Brock** take
  3% to 12% each over the whole journey.

Each trainer takes only POKéMON of their own aces' types (the
[pick](#the-pick)) and offers their highest-numbered filler. Flannery's
aces are Fire and Ground, Winona's Dragon, Flying, and Steel, and Misty's
Water, Psychic, Flying, and Dragon.

The scenes below each follow a different save.

**Scene 1: Flannery, a swap refused and then made** (1 badge, world
progress 10, day 24). The market is open, and its draw falls on Flannery
(9 of 13), against Winona's 4. At TR 25 her fame threshold, `min(80, 25 −
10) = 15`, is above the player's TR 10, so she introduces herself. Her
offer is slot 6, Rapidash, at member level 14 (team level 16, less 2),
stepped down to PONYTA, whose line value, Rapidash's, is 500. The party
screen opens with only the player's Fire and Ground POKéMON lit, and the
player picks a Lv 14 SANDSHREW:

```text
FLANNERY: I'm FLANNERY! My grandfather taught me all about    MEET
          fire!
FLANNERY: Oh, um... can I say something?                      ASK
FLANNERY: I'd trade PONYTA for one of yours. Interested?      quest line
> Yes
FLANNERY: Yes! That's the fiery spirit I like!                YES
  (the party screen; the player picks SANDSHREW)
FLANNERY: That's not a fair trade.                            refused
FLANNERY: Oh... Right. No, I'm fine! Totally fine!            NO
FLANNERY: See you! Stay fired up!                             BYE
```

SANDSHREW's line value is Sandslash's 450, under PONYTA's 500, so the
[value check](#the-value-check) refuses it. Nothing is lost, and the quest
stays open. Talking adds no friendship, but she has introduced herself, so
the next talk greets with `AGAIN`. The player picks VULPIX, a Lv 16 Fire
type whose line value, Ninetales's, is 505:

```text
FLANNERY: Oh, hi again! I'm starting to get to know you!      AGAIN
  (ASK, the proposal, YES, and the party screen; the player
   picks VULPIX, and the trade scene plays)
FLANNERY: A fair trade. Look after that one.                  done line
FLANNERY: Wow! That was hot! You really burned bright!        PRAISE
FLANNERY: Take this LAVA COOKIE! Keep that fire burning!      GIFT
FLANNERY: See you! Stay fired up!                             BYE
```

The player receives a Lv 16 PONYTA, VULPIX's level, with OT FLANNER (her
name cut to seven letters) and the fixed personality of Flannery's slot 6;
it holds nothing. LAVA COOKIE is the first entry of her
[pool](notable-haunt-reward-pools.md#flannery), and she is Met (10
points). VULPIX now holds her slot 6, which joins her team at team size 6,
and it [evolves forward](#the-trainers-team-after-a-trade), never back.

**Scene 2: Winona, a swap with no pushback** (6 badges, world progress 60,
day 4). The market is open, and its draw falls on Winona (4 of 8), against
Misty's 4: Flannery was drawn first, at the Mauville Game Corner. The
player beat Winona at Fortree for their sixth Hoenn badge (+10), so she is
Met and greets with `AGAIN`. Her offer is slot 6, Staraptor, at member
level 25, stepped down to STARAVIA (Staraptor needs Lv 34), and its line
value is Staraptor's 485. The pick is limited to Dragon, Flying, and
Steel POKéMON, and the player picks SWABLU, a Lv 22 Normal and Flying
type, whose line value, Altaria's, is 490:

```text
WINONA: Ah, hello again. I remember you well.                 AGAIN
WINONA: Hmm. Listen carefully.                                ASK
WINONA: I'd trade STARAVIA for one of yours. Interested?      quest line
> Yes
WINONA: Thank you. That was graceful of you.                  YES
  (the party screen; the player picks SWABLU, and the trade
   scene plays)
WINONA: A fair trade. Look after that one.                    done line
WINONA: Splendid! You soared beautifully.                     PRAISE
WINONA: Please take this SHARP BEAK. May it lift your         GIFT
        spirits.
WINONA: Farewell. May you soar ever higher.                   BYE
Registered WINONA's number in the POKéGEAR.                   system line
```

The player receives a Lv 22 STARAVIA, SWABLU's level, and it is never built
above the stage offered. SHARP BEAK is the first entry of her
[pool](notable-haunt-reward-pools.md#winona), and the quest makes her a
Friend (20 points).

**Scene 3: Misty, a MAGIKARP for a LAPRAS** (2 badges, world progress 20,
day 27). The market is open, and its draw falls on Misty (9 of 22),
against Flannery's 9 and Winona's 4. The player beat her at Cerulean for
their second Kanto badge (+10), so she is Met and greets with `AGAIN`. Her
offer is slot 5, Lapras, at member level 17, which has no earlier stage,
so it stays LAPRAS, line value 535. The party screen opens with the
player's Water, Psychic, Flying, and Dragon POKéMON lit, and the player
picks a Lv 10 MAGIKARP:

```text
MISTY: Oh, it's you again. Fine, I guess I'm getting used to  AGAIN
       you.
MISTY: Okay, listen up!                                       ASK
MISTY: I'd trade LAPRAS for one of yours. Interested?         quest line
> Yes
MISTY: Now that's what I like to hear!                        YES
  (the party screen; the player picks MAGIKARP, and the trade
   scene plays)
MISTY: A fair trade. Look after that one.                     done line
MISTY: Wow, not bad! You'd almost make a decent Water         PRAISE
       trainer!
MISTY: Take this MYSTIC WATER! Don't say I never gave you     GIFT
       anything!
MISTY: See ya! ...PSYDUCK, get back in your ball! Not again!  BYE
Registered MISTY's number in the POKéGEAR.                    system line
```

MAGIKARP's line value is Gyarados's 540, and 540 is at least LAPRAS's 535,
so the check passes: it weighs the whole line and nothing else. The player
receives a Lv 10 LAPRAS, MAGIKARP's level. MYSTIC WATER is the first entry
of her [pool](notable-haunt-reward-pools.md#misty), and the quest makes her
a Friend (20 points). MAGIKARP now holds her slot 5; at member level 17 it
is under GYARADOS's evolution level of 20, so it battles as MAGIKARP and
evolves forward, never back, once the level reaches 20.

**What this example shows.** A Trade needs a place where trainers browse
and haggle, and a harbour market is one. The offer is fixed per trainer,
and the pick is limited to the trainer's own types, so who is at the
stall decides what the player can offer: Flannery's Fire and Ground,
Winona's Dragon, Flying, and Steel, Misty's Water. The value check weighs
the whole evolutionary line, so a SANDSHREW is refused where a VULPIX
passes, a SWABLU buys a STARAVIA, and a MAGIKARP buys a LAPRAS. A received
filler is never built above the level given. And because Gambler is the
only style that gambles, the market belongs to Flannery and Winona, who
hold it on nearly every open day early, with the Field marshals sharing the
rest until Will arrives.

## Worked example: Mauville Game Corner

**Tags.** Region Hoenn; no theme types; not elite; hometown Mauville;
activity gamble (trainers come to try their luck at the machines);
setting public; capacity 1; quest Lost something. Map
`MauvilleCity_GameCorner`, 22 by 11 tiles, a single room and the only
map the haunt lists. Its two doors are the warps at (11, 10) and (12,
10), side by side on the south wall, onto Mauville City. Twelve slot
machines stand in two blocks of six, at x 2-3 and x 7-8 on rows 6-9, and
two roulette tables at x 14-15 and x 18-19 on rows 6-8; the coin clerk
is at (11, 2), the prize clerks at (13, 2) and (14, 2), and nine more
people walk the floor or stand at the machines. The standing tile is (0,
9), on the west edge of the floor one row above the south wall, and the
buddy stands below it at (0, 10). The pair keeps off (1, 9): the slot
machine at (2, 9) is played only facing east from that tile, so a buddy
there would close it. Both tiles are free of collision and of the map's
objects and background events: the nearest are the slot machines at (2,
9) and (3, 9), two and three tiles east, and the man at (1, 7), two rows
north. The room has no triggers, so the pair stands clear of
everything the story uses, and the haunt's lines say nothing of
Mauville's own errands ([design rule 2](#design-rules)).

**Lost spots**, in authored order, each checked against the map's
collision:

| # | Spot | Tile | Found from | Hint |
| ---: | --- | --- | --- | --- |
| 0 | The floor beside the west block of slot machines, next to the cook | (5, 8), walkable | (4, 8), (5, 7), or (5, 9) | "by the slots" |
| 1 | The aisle between the two roulette tables | (16, 7), walkable | (16, 6), (16, 8), or (17, 7) | "by the roulette" |
| 2 | The floor in the south-east corner, beside the old man | (21, 9), walkable | (20, 9), (21, 8), or (21, 10) | "in the east corner" |

The active spot is the placed trainer's catalog position mod 3 ([Lost
something](#lost-something)). The Game Corner draws only three trainers,
Wattson (position 26), Flannery (27), and Winona (29), so Wattson and
Winona search the east corner (`26 mod 3 = 2`, `29 mod 3 = 2`) and
Flannery the slots (`27 mod 3 = 0`). The roulette spot is the active one
for a trainer at position 1 mod 3, and none of the three is. The Dowsing
Machine is given on Route 110, the road into Mauville from Slateport, so
most players arrive with it.

**Quest.** The haunt authors:

| Line | Text |
| --- | --- |
| Quest line | "Something valuable went missing around here, {HINT}. Find it?" |
| Done line | "That's it. I must have dropped it trying my luck." |

A keepsake dropped among the machines is a small favour any trainer
might ask, strong or weak, and it walks the player round a room that
asks for no battle ([design rule 1](#design-rules)). `YES` gives the
trainer's `YES` and `BYE` and arms the active spot; facing it and
pressing A finds the keepsake; the next talk is the greeting, the done
line, `PRAISE`, the next pool entry through `GIFT`, and `BYE`, worth +10
friendship. The player's reach is the whole floor, so the search needs
no field move ([design rule 5](#design-rules)).

**Who's likely, and why.** Gamble is the Gambler's one activity, and the
Game Corner is in Wattson's town. Scores at 2 badges (world progress 20;
placeholder weights):

| Trainer | Style | Momentum | Hometown | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Flannery | 2 (Gambler) | 0 (settled) | 0 | 2 | 4 |
| Winona | 2 (Gambler) | 0 (rising) | 0 | 2 | 4 |
| Wattson | 0 (Bomber) | 0 (rising) | 3 | 3 | kept off |

Flannery and Winona are the two Gamblers Hoenn has, and Wattson's
Mauville hometown scores 3 by itself, so these three are the only
trainers the Game Corner ever draws. Wattson's Gym is in Mauville, so
qualifier 5 keeps him off until his badge, and qualifier 4 keeps him off
after it for as long as he waits outside with his New Mauville request
([candidates](#candidates)). These examples assume the request is not
standing. The Game Corner is open on about 17% of days (15% from 8
badges) ([days](#days-badges-and-placement)); on its open days:

- **Flannery** holds it most often through 2 badges, on 52% to 53%, with
  **Winona** on 46% to 48%.
- **Wattson** joins at 3 badges, his own, and holds it most often from
  then on, on 48% to 55%: the Game Corner is his town's.
- After that **Flannery** takes 24% to 29% and **Winona** 21% to 24%.

The scenes below each follow a different save.

**Scene 1: Flannery, a search at the slots** (1 badge, world progress
10, day 11). The Game Corner is open, and its draw falls on Flannery (4
of 8). Her TR is 25, so her fame threshold, `min(80, 25 - 10) = 15`, is
above the player's TR 10, and she introduces herself. Her spot is the
slots:

```text
FLANNERY: I'm FLANNERY! My grandfather taught me all about    MEET
          fire!
FLANNERY: Oh, um... can I say something?                      ASK
FLANNERY: Something valuable went missing around here, by the quest line
          slots. Find it?
> Yes
FLANNERY: Yes! That's the fiery spirit I like!                YES
FLANNERY: See you! Stay fired up!                             BYE
```

The Dowsing Machine beeps beside the west block of machines. The player
faces (5, 8) from (4, 8) and presses A, then talks to her again:

```text
  (the player faces the floor at (5, 8) and presses A)
HAUNT: {PLAYER} found the lost keepsake!
FLANNERY: Oh, hi again! I'm starting to get to know you!      AGAIN
FLANNERY: That's it. I must have dropped it trying my luck.   done line
FLANNERY: Wow! That was hot! You really burned bright!        PRAISE
FLANNERY: Take this LAVA COOKIE! Keep that fire burning!      GIFT
FLANNERY: See you! Stay fired up!                             BYE
```

LAVA COOKIE is the first entry of her
[pool](notable-haunt-reward-pools.md#flannery), and the quest makes her
Met (10 points); the player has not yet beaten her at Lavaridge. Talking
to her again today is `AGAIN`, `QUIRK` ("I was trying to act all cool...
That's not really me, is it?"), and `BYE`.

**Scene 2: Winona, a search that waits** (2 badges, world progress 20,
day 15). The Game Corner is open, and its draw falls on Winona (4 of 8).
Her TR is 26, so her fame threshold, `min(80, 26 - 10) = 16`, is at or
below the player's TR 20: she has heard of them. Her position is 29, and
`29 mod 3 = 2`, so her spot is the east corner:

```text
WINONA: You are {PLAYER}? Word of you has travelled far.      HEARD
WINONA: Hmm. Listen carefully.                                ASK
WINONA: Something valuable went missing around here, in the   quest line
        east corner. Find it?
> Yes
WINONA: Thank you. That was graceful of you.                  YES
WINONA: Farewell. May you soar ever higher.                   BYE
```

The player steps out to Mauville City to buy a few things and comes
back. The search is still open, since it holds through leaving the map,
and the Dowsing Machine beeps again at the east corner. Talking to her
first proposes again as usual; `YES` changes nothing:

```text
WINONA: Ah, hello again. I remember you well.                 AGAIN
WINONA: Hmm. Listen carefully.                                ASK
WINONA: Something valuable went missing around here, in the   quest line
        east corner. Find it?
> Yes
WINONA: Thank you. That was graceful of you.                  YES
WINONA: Farewell. May you soar ever higher.                   BYE
```

The player faces (21, 9) from (20, 9), presses A, and talks to her:

```text
  (the player faces the floor at (21, 9) and presses A)
HAUNT: {PLAYER} found the lost keepsake!
WINONA: Ah, hello again. I remember you well.                 AGAIN
WINONA: That's it. I must have dropped it trying my luck.     done line
WINONA: Splendid! You soared beautifully.                     PRAISE
WINONA: Please take this SHARP BEAK. May it lift your         GIFT
        spirits.
WINONA: Farewell. May you soar ever higher.                   BYE
```

SHARP BEAK is the first entry of her
[pool](notable-haunt-reward-pools.md#winona), and the quest makes her
Met (10 points). Had the player left for good, the search would have
lapsed at the next placement change, with nothing owed and nothing
taken.

**Scene 3: Wattson, back in his own town** (3 badges, world progress 30,
day 11). The player beat him at Mauville for their third badge (+10), so
he is Met, and his New Mauville request is no longer standing. The Game
Corner is open, and its draw falls on Wattson (9 of 17). His position is
26, and `26 mod 3 = 2`, so his spot is the east corner too:

```text
WATTSON: Wahahahah! You again! Your face is getting familiar! AGAIN
WATTSON: Hey, hey, listen up!                                 ASK
WATTSON: Something valuable went missing around here, in the  quest line
         east corner. Find it?
> Yes
WATTSON: Wahahahah! Electrifying!                             YES
WATTSON: Wahahahah! Off you go! Stay charged!                 BYE
```

The player faces (21, 9) from (21, 8), presses A, and talks to him:

```text
  (the player faces the floor at (21, 9) and presses A)
HAUNT: {PLAYER} found the lost keepsake!
WATTSON: Wahahahah! You again! Your face is getting familiar! AGAIN
WATTSON: That's it. I must have dropped it trying my luck.    done line
WATTSON: Wahahahah! Simply shocking! Well done!               PRAISE
WATTSON: Take this MAGNET! Wahahahah! Don't spend it all at   GIFT
         once!
WATTSON: Wahahahah! Off you go! Stay charged!                 BYE
Registered WATTSON's number in the POKéGEAR.                  system line
```

MAGNET is the first entry of his
[pool](notable-haunt-reward-pools.md#wattson), and the quest adds 10
points (10 + 10 = 20), which crosses the Friend threshold, so he hands
over his number. Talking to him again today is `HELLO`, `QUIRK` ("I
tinker with gadgets and traps for fun! Wahahahah!"), and `BYE`.

**What this example shows.** A room full of machines is a place to lose
something, so the ask is a search, not a fight, and the proposal points
at a corner of the floor; the Dowsing Machine, given on the road in,
helps. The spot comes from the placement: Flannery searches the slots,
Winona and Wattson the east corner, and the roulette goes unused because
none of the three sits at its position. A search outlives a trip out of
the room and lapses with the placement. The cast is as small as Kanto's
Celadon Game Corner's: Gamblers and a hometown Gym Leader. Wattson is
kept off until his badge, and until his New Mauville request is settled,
so the early Game Corner is split between Flannery and Winona and from
the third badge it is Wattson's.
## Worked example: Route 117 Day-Care

**Tags.** Region Hoenn; no theme types; not elite; no hometown;
activities study and relax (trainers come to read up on eggs, and to sit
a while where they are minded); setting public; capacity 1; quest Egg
sitting. Map `Route117_PokemonDayCare`, the Day-Care house on Route 117,
12 by 9 tiles, a single room whose only exits are the two warps at (2,
8) and (3, 8) on the south wall, onto Route 117. The Day-Care lady
stands at (2, 2), in the north-west corner. The standing tile is (6, 4),
in the middle of the open floor, and the buddy stands beside it at (7,
4). Both tiles are free of collision and of the room's objects and
warps: the lady is four columns west and two rows north, and the doors
four rows south. The haunt adds nothing to the Day-Care's own service,
and its lines say nothing of it ([design rule 2](#design-rules)).

**Quest.** A trainer who looks in at the Day-Care asks the player to
hold on to an egg: a favour of trust, in the one place on the road where
eggs are minded. The haunt uses the [Egg sitting](#egg-sitting)
proposal, "Could you hold on to this egg for a while?", which mentions
no hatching and no keeping and needs no line of its own. Egg sitting
asks a favour by design, so every trainer the Day-Care can draw can
voice it ([design rule 1](#design-rules)), and it can be done whenever
the Day-Care is open: the egg goes to the party, or to the PC when the
party is full ([design rule 5](#design-rules)).

**Who's likely, and why.** Scores at 2 badges (world progress 20;
placeholder weights):

| Trainer | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: |
| Misty | 2 (Field marshal) | 1 (settled) | 3 | 9 |
| Brock | 2 (Field marshal) | 0 (rising) | 2 | 4 |
| Blue | 2 (Tactician) | 0 (rising) | 2 | 4 |
| Roxanne | 2 (Turtle) | 0 (rising) | 2 | 4 |
| Wattson | 2 (Bomber) | 0 (rising) | 2 | kept off |
| Will | 2 (Field marshal) | 0 (rising) | 2 | out of reach |

With no theme and no hometown, only the activities score. Study is the
Field marshal's, the Tactician's, and the Bomber's, and relax the
Turtle's, so the Day-Care is theirs, and a settled trainer scores one
more. Steven, Wallace, and Glacia would score too, but they are aloof,
and a public haunt never draws them ([candidates](#candidates)); Tate &
Liza are never placed. Will's TR 58 is more than 30 above the player's
20, so he is out of reach at 2 badges. Route 117 meets Mauville, so the
Day-Care is next door to Wattson's Gym: qualifier 5 keeps him off until
his badge, and qualifier 4 after it for as long as he waits outside with
his New Mauville request. These examples assume the request is not
standing. The Day-Care is open on about 19% of days (17% from 8 badges)
([days](#days-badges-and-placement)); on its open days:

- **Roxanne** holds it most often through 9 badges: on 53% to 60%
  through 2 badges, and 26% to 34% from 3 to 9. Her Gym is in Rustboro,
  far from Route 117, so she comes before her badge.
- **Blue** takes 27% to 35% through 2 badges, then 22% to 27% through 9,
  and 14% to 19% after.
- **Wattson** joins at 3 badges, his own, with 24% to 33% through 9
  badges, and from 10 badges on he holds it most often, on 43% to 51%.
  Roxanne takes 16% to 20% then.
- **Will** joins at 6 badges, once within reach, with 6% to 10%, and
  **Brock** and **Misty** take 4% to 9% each from 3 badges.
- On 4% to 5% of its open days through 2 badges the Day-Care stands
  empty, when everyone drawable was drawn elsewhere first.

**The eggs.** Each trainer's egg is their highest-numbered filler slot,
walked back to what breeding would give ([the egg](#the-egg)):

| Trainer | Filler slot | Egg | Egg cycles | Steps to hatch | Egg move from the pool |
| --- | --- | --- | ---: | ---: | --- |
| Roxanne | 5, Bastiodon | SHIELDON | 30 | about 7,900 | COUNTER (her pool's first Shieldon egg move; ROCK BLAST is not in it) |
| Wattson | 6, Ampharos | MAREEP | 20 | about 5,400 | CHARGE (the only Mareep egg move in his pool) |
| Blue | 5, Scizor | SCYTHER | 25 | about 6,700 | none: no move in his pool is a Scyther egg move |

Roxanne's slot 6 is Rampardos, an ace, and Blue's is Arcanine, so each
takes slot 5. Wattson's slot 6 is a filler, Ampharos, so his egg is its
line's base, Mareep. Scenes 1 and 2 follow one save; Scene 3 another.

**Scene 1: Roxanne, an egg at the Day-Care** (0 badges, world progress
0, day 18). The Day-Care is open, and its draw falls on Roxanne (9 of
18). Her TR is 24, so her fame threshold, `min(80, 24 - 10) = 14`, is
above the player's TR 0, and she introduces herself:

```text
ROXANNE: I'm ROXANNE. I study POKéMON battles, and I love to  MEET
         teach!
ROXANNE: Um... excuse me? Sorry!                              ASK
ROXANNE: Could you hold on to this egg for a while?           quest line
> Yes
ROXANNE: Excellent! Full marks for you!                       YES
{PLAYER} received an EGG.                                     system line
ROXANNE: Goodbye! Don't forget to review your notes!          BYE
```

The claim bit is set, with no reward and no friendship yet: both wait
for the hatching. Roxanne now has an outstanding egg, a SHIELDON that
knows COUNTER, and the haunt's follow-up bit is set, so this meeting
never asks after it. She is a Stranger still, and talking to her again
today is `AGAIN`, `QUIRK`, and `BYE`.

**Scene 2: the hatching** (2 badges, world progress 20, day 62). The
player has walked about 8,000 steps with the egg in the party, and it
has hatched into SHIELDON, Lv 1, with COUNTER among its moves. Roxanne
holds the Day-Care again (4 of 8), a new placement, and the hatched
follow-up takes the place of the proposal. The player beat her at
Rustboro for their first badge (+10), so she is Met:

```text
ROXANNE: Hello again! I remember you. Your progress is        AGAIN
         fascinating!
ROXANNE: Still holding on to my egg?                          follow-up
ROXANNE: It hatched?! ...It's already attached to you. Keep   hatched
         it. It belongs with you now.
ROXANNE: Wonderful! That was textbook-perfect!                PRAISE
ROXANNE: Take this HARD STONE. A reward for such a good       GIFT
         student!
ROXANNE: Goodbye! Don't forget to review your notes!          BYE
Registered ROXANNE's number in the POKéGEAR.                  system line
```

This is the first line that says the player keeps the hatchling. HARD
STONE is the first entry of her
[pool](notable-haunt-reward-pools.md#roxanne), and the quest adds 10
points (10 + 10 = 20), which crosses the Friend threshold, so she hands
over her number. The follow-up never touched the claim bit, so the
Day-Care's own quest is still open: the next talk proposes another egg,
her second.

**Scene 3: Wattson, an egg with no room** (3 badges, world progress 30,
day 35). Wattson is no longer kept off: the player beat him at Mauville
for their third badge (+10), so he is Met, and his request is behind
them. The Day-Care is open, and its draw falls on him (4 of 16). The
player's party is full:

```text
WATTSON: Wahahahah! You again! Your face is getting familiar! AGAIN
WATTSON: Hey, hey, listen up!                                 ASK
WATTSON: Could you hold on to this egg for a while?           quest line
> Yes
WATTSON: Wahahahah! Electrifying!                             YES
{PLAYER} received an EGG.                                     system line
There's no room in the party. The EGG was sent to the PC.     system line
WATTSON: Wahahahah! Off you go! Stay charged!                 BYE
```

The egg is a MAREEP that knows CHARGE, and it sits in a box. A boxed egg
doesn't progress, so it hatches only after the player moves it into the
party and walks about 5,400 steps. Wattson's outstanding bit is set, and
talking to him again today is `AGAIN`, `QUIRK` ("I tinker with gadgets
and traps for fun! Wahahahah!"), and `BYE`. His next placement anywhere
asks "Still holding on to my egg?" first.

**What this example shows.** The ask suits the place: in a Day-Care,
holding an egg is a small favour of trust, not a test. Egg sitting spans
meetings, so the egg is given on one day and settled on another,
wherever the trainer is placed, and a full party only moves the egg to
the PC. The trainer's touch is small: Roxanne's egg knows COUNTER,
Wattson's CHARGE, and Blue's, a Scyther, no move at all. And the draw
follows the story: Wattson, who would otherwise lead, is kept off until
his badge, so the early Day-Care belongs to Roxanne and Blue, and from
10 badges it is Wattson's.
## Worked example: Trainer Hill

**Tags.** Region Hoenn; no theme types; not elite; no hometown; activity
train (trainers come to put their teams through the hill's gauntlet);
setting public; capacity 1; quest Handicap. Map `TrainerHill_Entrance`,
the lobby of the Trainer Hill on Route 111, 19 by 17 tiles, the only map
the haunt lists. Its doors are the warps at (9, 16) and (10, 16) on the
south wall, onto Route 111, and the stairs at (9, 1) lead up to the
challenge floors, which the quest never uses. The attendant Teala stands
at (11, 6), the nurse at (4, 9), the clerk at (14, 9), and two visitors
at (5, 14) and (14, 15); the records sign is at (8, 10), and the
challenge's entry trigger is at (9, 6), in the narrow hall to the
stairs. The standing tile is (15, 11), in the open east side of the
lobby, and the buddy stands beside it at (16, 11). Both tiles are free
of collision and of the map's objects, triggers, and warps: the nearest
object is the clerk, two rows up and one column west, and the trigger is
six columns west and five rows up. The haunt's lines speak of neither
the challenge nor its attendant ([design rule 2](#design-rules)), and
the Hill's own scripts and the haunt's battle never touch one another.

**Quest.** "Your whole team against my {ACE}. Think that's enough?" The
[Handicap](#handicap) is the haunt's whole reason: a trainer 40 to 70 TR
ahead offers the player one humbling battle at a place built for
training ([design rule 1](#design-rules)). Its hosts are set by [the
gate](#the-gate), not by the place, and the Hill is not elite, so no
aloof trainer can stand here. Only the trainers who start the game 40 or
more TR ahead of a new save are drawn, and the haunt's pool holds only
candidates who are 40 to 70 ahead of the player at placement:

| Badges | World progress | Passes the gate here |
| ---: | ---: | --- |
| 0 | 0 | Bruno and Drake (TR 45), and Sidney (TR 41) |
| 1 | 10 | Bruno (TR 50, the gate's 50) and Drake (TR 52); Sidney's TR 49 is one short |
| 2 to 24 | 20 to 160 | no one: at 2 badges the nearest is Drake at TR 59, one short of the 60 the gate asks |

So the Hill has hosts only at 0 and 1 badges, and it is **empty on its
open days from 2 badges on**, at every badge count to 24. The reason is
the gate: each badge adds 10 to the player's TR at first, and 5 later,
faster than these three grow, and no other Hoenn candidate who trains
starts 40 ahead. At 8 badges Drake's TR is 93 and the gate asks 120;
Bruno reaches 94 only at 24 badges, when the gate asks 200. A haunt with
an empty pool stays empty ([fill](#fill)), so the Hill is a first-hours
Handicap haunt, and an empty open day is the price of the gate.
Face-only trainers matter only at a walk, so Bruno, Sidney, and Drake
all offer the battle in their own voices.

**Who's likely, and why.** Scores at 0 badges (world progress 0;
placeholder weights). Train is the Sweeper's and the Brawler's activity,
and with no theme and no hometown it is all that scores:

| Trainer | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: |
| Bruno | 2 (Brawler) | 0 (settled) | 2 | 4 |
| Sidney | 2 (Sweeper) | 0 (settled) | 2 | 4 |
| Drake | 2 (Sweeper) | 0 (settled) | 2 | 4 |
| Norman | 2 (Sweeper) | 0 (settled) | 2 | outside the gate |
| Giovanni, Bugsy, Brawly | 2 | 0 (settled) | 2 | outside the gate |

Norman's TR 26 and the three Gym Leaders' 24 are nowhere near 40 ahead
of a new save. The Hill is open on about 18% of days (16% from 8 badges)
([days](#days-badges-and-placement)); on its open days:

- At 0 badges **Bruno** holds it on 36%, **Sidney** on 35%, and
  **Drake** on 29%.
- At 1 badge **Bruno** holds it on 57% and **Drake** on 43%: Sidney is
  no longer drawn.
- From 2 badges the Hill stands empty on 100% of its open days. It still
  takes one of Hoenn's three open slots, so those days show one fewer
  Hoenn trainer.

**Rules checked.**

- **Rule 1.** A trainer far ahead who offers a handicap is giving a test
  and an invitation, never a plea, and it reads the same from Bruno,
  Sidney, or Drake.
- **Rule 3.** The gate and the band keep every host 40 to 70 TR ahead,
  and one attempt per trainer, ever, keeps it a moment, not a grind.
- **Rule 4, bent by the quest type.** Before the first badge the host is
  one of three, and from the second the Hill draws no one, so a player
  meets it only on a few days of the first hours.
- **Rule 5.** A Handicap needs only the player's party and Bag, so it is
  doable whenever it opens.

**Scene 1: Bruno, beaten and paid anyway** (0 badges, world progress 0,
day 37). The Hill is open, and its draw falls on Bruno (4 of 12). The
player hasn't met him, and his fame threshold, `min(80, 45 - 10) = 35`,
is above the player's TR 0, so he introduces himself. His ace is his
signature MACHAMP, stepped down to MACHOP at Lv 26 (Machoke needs Lv
28), with the totem aura on top:

```text
BRUNO: I am BRUNO! I train with my POKéMON, body and soul!    MEET
BRUNO: Hey. Listen closely.                                   ASK
BRUNO: Your whole team against my MACHOP. Think that's        proposal
       enough?
> Yes
BRUNO: Hoo hah! A true fighter's answer!                      YES
  (the battle: MACHOP alone, Lv 26)
The opposing MACHOP's aura flared to life!                    totem aura
  (the player's party falls)
BRUNO: Not bad for being outnumbered. Take this anyway.       loss line
BRUNO: Take this BLACK BELT. Use it to grow even stronger!    GIFT
BRUNO: Train hard! Hoo hah!                                   BYE
```

The loss pays all the same, with no `PRAISE` ([the handicap
outcome](#the-handicap-outcome)), and the party is healed before the
loss line: no whiteout. BLACK BELT is the first entry of his
[pool](notable-haunt-reward-pools.md#bruno), and the completed quest
makes him Met (10). His attempt is spent: wherever he is placed at a
Handicap haunt again, he gives the [callback](#after-a-handicap), "Come
back when you can take me one-on-one.", once per placement.

**Scene 2: Drake, outnumbered and beaten** (1 badge, world progress 10,
day 31). The Hill is open, and its draw falls on Drake (9 of 18). Drake
is a stranger: his fame threshold, `min(80, 52 - 10) = 42`, is above the
player's TR 10. His signature SALAMENCE steps down to BAGON at Lv 28
(Shelgon needs Lv 30), and the player wins:

```text
DRAKE: I am DRAKE. I raise dragons. Do you know what that     MEET
       takes?
DRAKE: Hmph. Listen.                                          ASK
DRAKE: Your whole team against my BAGON. Think that's enough? proposal
> Yes
DRAKE: Good. That took virtue.                                YES
  (the battle: BAGON alone, Lv 28)
The opposing BAGON's aura flared to life!                     totem aura
  (BAGON faints; no prize money is paid)
DRAKE: …Six against one, and you actually did it.             win line
DRAKE: Superb! You have earned my respect.                    PRAISE
DRAKE: Take this DRAGON FANG. A worthy trainer should have    GIFT
       it.
DRAKE: Go. And keep your heart strong.                        BYE
```

DRAGON FANG is the first entry of his
[pool](notable-haunt-reward-pools.md#drake), and a win counts as the
completed quest (10), never as a first win over him. His attempt is
spent too, so a later Drake at the Hill, or anywhere with a Handicap,
gives "Still thinking about our six-on-one?" instead.

**Scene 3: an empty open day** (2 badges, world progress 20, day 62).
The player's second badge has just come in. The Hill is open today, but
its pool is empty: Bruno's TR is 56, Sidney's 57, and Drake's 59, and
the gate asks 60. The standing tile shows no one. Hoenn's other two open
haunts today are the Hoenn Safari Zone (Norman) and the Route 117
Day-Care (Roxanne). Nothing is saved for the Hill, and from here on no
one is drawn here.

**What this example shows.** A Handicap haunt is a gate before it is a
place: the Hill, a public training hall on Route 111, has hosts only
while the player is new, and goes quiet the day the player's TR passes
the threshold, with a loss still paying and one attempt per trainer.
Bruno, Sidney, and Drake are the first three to be 40 ahead of a new
save, and each offers the same proposal in their own voice, so the
proposal's {ACE} is BAGON from Drake and MACHOP from Bruno at the same
TR. The empty days are real, and the simulator shows them from the
second badge, as it does Johto's [Sprout
Tower](#worked-example-sprout-tower); the Hill is the third worked
[Handicap](#handicap) haunt.
## Worked example: Fiery Path

**Tags.** Region Hoenn; themes Fire and Ground; not elite; no hometown;
activity train (trainers toughen up their POKéMON in the lava-warmed
tunnel); setting remote; capacity 1; quest Walk with me. Map
`FieryPath`, 35 by 38 tiles, the one map the haunt lists. The tunnel
runs through the ridge that splits Route 112, and its two doors are
warps onto Route 112: the south door at (26, 36) and the north door, on
the Mt. Chimney side, at (26, 4).

- **Start.** The standing tile is (26, 32), four tiles inside the south
  door in the passage along x 25-27, and the buddy's, derived, is (27,
  32). Both are free of collision and of the map's objects: the six
  Strength boulders, at (10, 15), (17, 15), (8, 11), (3, 12), (6, 23),
  and (5, 24), and the two item balls, at (8, 3) and (7, 32), are all in
  the west pockets, far from the pair.
- **Exit.** The north warp, at (26, 4).
- **Wrong exit.** The south warp at (26, 36), four tiles from the start.
  The map has no other warp.
- **Doable.** The two doors are in the same on-foot component: the
  passage from the south door climbs to the large chamber at y 20-22,
  leads up the narrow hall at x 19-21, and reaches the north chamber, so
  no boulder is moved and the walk needs no field move ([design rule
  5](#design-rules)). The boulders block only the west item pockets.

| Line | Text |
| --- | --- |
| Quest line | "Walk it with me, out to the north side?" |
| Done line | "That's the north side. Thanks for the company." |

The tunnel's [land table](hoenn-encounter-tables.md#fiery-path) is a mixed
crowd for the walk's tag battles: a Numel line, a Timburr line, Torkoal,
Gulpin, Roggenrola, and Heatmor by day, among others, with Woobat at
night. The haunt has no story scene to avoid; its lines name only the
north side ([design rule 2](#design-rules)).

**Quest.** The walk is an invitation, not a plea: the line names the north
side as where it ends, and reads the same from Norman, Giovanni, or Blue
([design rule 1](#design-rules)).

**Who's likely, and why.** The setting is remote and the tunnel is not
elite, so no aloof trainer is a candidate. Scores at 1 badge (world
progress 10; placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Giovanni | 4 (Rhyperior, Ground) | 2 (Brawler: train) | 0 (settled) | 6 | 36 |
| Brock | 4 (Steelix, Ground) | 0 | 1 (rising: train) | 5 | 25 |
| Blue | 2 (Arcanine, Fire) | 0 | 1 (rising) | 3 | 9 |
| Norman | 0 | 2 (Sweeper: train) | 1 (rising) | 3 | 9 |
| Bugsy | 0 | 2 (Sweeper) | 0 (settled) | 2 | 4 |
| Brawly | 0 | 2 (Brawler) | 0 (settled) | 2 | 4 |
| Flannery | 4 (Torkoal, Fire) | 0 | 0 (settled) | 4 | kept off |
| Drake | 2 (Flygon, Ground) | 2 (Sweeper) | 1 (rising) | 5 | out of reach |
| Bruno | 0 | 2 (Brawler) | 1 (rising) | 3 | out of reach |

Norman is placed here only for a player who wasn't raised in his
household, as these examples assume: a Kanto or Johto start. Route 112
meets Lavaridge, so the tunnel is next door to Flannery's Gym, and
qualifier 5 keeps her off until her badge ([candidates](#candidates)).
Drake's TR 52 and Bruno's 50 are more than 30 above the player's 10, so
both are out of reach at 1 badge. The tunnel is open on about 19% of
days (17% from 8 badges) ([days](#days-badges-and-placement)); on its
open days:

- **Norman** holds it most often through 3 badges, on 26% to 34%, with
  **Giovanni** on 20% to 23% and **Blue** on 15% to 23%. **Bugsy** takes
  8% to 16%, **Brawly** 6% to 13%, and **Brock** 6% to 10%.
- **Flannery** joins at 4 badges, her own, with 19% to 27%, and
  **Bruno** joins at 4 with 2% to 9%. After that **Giovanni** takes 13%
  to 25%, **Norman** 6% to 15%, and **Blue** 5% to 11%.
- **Drake** joins at 5 badges, once within reach, with 10% to 16%, and
  **Sidney** joins at 5 with 4% to 10%.
- Brawly, Flannery, Drake, Sidney, and Bruno are face-only, with no
  walking frames, so Brawly's draws early and, from 5 badges, a large part
  of the tunnel's open days give `QUIRK` here until their sheets are
  drawn, as Bruno does at Rock Tunnel; placement and the shares above
  don't change.

The scenes below each follow a different save.

**Scene 1: Norman, a walk through the tunnel** (1 badge, world progress
10, day 57). The tunnel is open, and its draw falls on Norman (9 of 22).
His TR is 34, so his fame threshold, `min(80, 34 - 10) = 24`, is above
the player's TR 10, and he introduces himself:

```text
NORMAN: I'm NORMAN. A GYM LEADER, but a father first.         MEET
NORMAN: Ahem. Might I have a word?                            ASK
NORMAN: Walk it with me, out to the north side?               quest line
> Yes
NORMAN: Thank you. I knew you had it in you.                  YES
```

Norman follows the player north through the tunnel to the door at (26,
4):

```text
  (wild pairs, such as NUMEL and TIMBURR, are tag battles,
   with NORMAN's team beside the player's first three; at TR
   34 his team is three: SPINDA Lv 19, ZIGZAGOON Lv 19, and
   VIGOROTH Lv 21)
```

His signature SLAKING is stepped down to VIGOROTH, and his LINOONE to
ZIGZAGOON. At the north door:

```text
NORMAN: That's the north side. Thanks for the company.        done line
NORMAN: Well done! You've grown. I can see it.                PRAISE
NORMAN: Take this SILK SCARF. Use it wisely.                  GIFT
NORMAN: Take care. And keep training hard.                    BYE
```

SILK SCARF is the first entry of his
[pool](notable-haunt-reward-pools.md#norman), and the walk makes him Met
(10 points). He is back at his standing tile by the south door; the next
talk there is `AGAIN`, `QUIRK`, and `BYE`.

**Scene 2: Blue, a walk that is given up** (2 badges, world progress 20,
day 19). The tunnel's draw falls on Blue (9 of 22). His TR is 26, so his
fame threshold, `min(80, 26 - 10) = 16`, is at or below the player's TR
20: he has heard of them.

```text
BLUE: You're {PLAYER}? Everyone's talking about you. Not me,  HEARD
      though.
BLUE: Hey, {PLAYER}. A second?                                ASK
BLUE: Walk it with me, out to the north side?                 quest line
> Yes
BLUE: Heh, knew you'd say yes!                                YES
```

His team is two, beside the player's first three. After a hard fight
with a wild pair in the first chamber, the player turns back toward the
south door, and its trigger at (26, 36) stops them:

```text
Giving up on the walk?                                        system line
> Yes
BLUE: Pfft. Whatever. Your loss!                              NO
```

The walk ends with no reward, and Blue is back at his standing tile with
the quest still open. The wrong exit costs nothing, and the next talk
proposes the same walk again.

**Scene 3: Flannery, a talk without a walk** (4 badges, world progress
40, day 33). Flannery is no longer kept off: the player beat her at
Lavaridge for their fourth badge (+10), so she is Met. The tunnel is
open, and its draw falls on her (16 of 34). Her sheet is face-only, so
the walk can't start, and the haunt behaves as if its quest were
completed for the talk: the greeting, `QUIRK`, and `BYE`, with the claim
bit clear:

```text
FLANNERY: Oh, hi again! I'm starting to get to know you!      AGAIN
FLANNERY: I was trying to act all cool... That's not really   QUIRK
          me, is it?
FLANNERY: See you! Stay fired up!                             BYE
```

No walk is proposed when it can't be done ([design rule
5](#design-rules)). When Flannery's sheet is drawn, the same placement
will offer the walk, with the claim bit still clear.

**What this example shows.** A tunnel through a ridge is better with
company, and the ask is an invitation that reads the same from a Gym
Leader at the player's own level and from one well ahead of them. The
reward is the crossing itself: the exit is the far door, the wrong exit
is the near one, and a walk given up can be started again. The hosts are
a regular and a rotation: Norman through 3 badges, with Giovanni, Blue,
and the small fry steady, and Giovanni, Flannery, Drake, Sidney, and
Bruno arriving as they come within reach. Flannery's Gym is a short walk
down Route 112, so she is kept off until she has been beaten, and the
face-only hosts show that a walk is offered only by a trainer who can
walk.
## Worked example: Lavaridge hot springs

**Tags.** Region Hoenn; themes Fire and Ground; not elite; no hometown;
activities relax and sightsee (trainers come to soak, and to look at the
town's steam and ash); setting public; capacity 1; quest Bring me, kind
drink. The haunt's name is `HOT SPRINGS`, which Courier's lines use for
it. Map `LavaridgeTown`, the town, 20 by 20 tiles, whose one open edge
is on the east, onto Route 112. The springs are a nook in the north-west
corner, x 3-6 on rows 3-5, and its one way in is the Pokémon Center's
back door at (9, 2): a corridor along row 1 leads west to (6, 1), and
(6, 2) and then (6, 3) lead down into the springs. The two old women who
tend them stand at (4, 4) and (5, 4), the expert at (5, 1), and a hidden
ICE HEAL lies at (4, 5). The standing tile is (6, 4), just inside the
springs, and the buddy stands beside it, derived, at (6, 5). Both tiles
are free of collision and of the map's objects and background events.
The springs' own trigger is the tile at (6, 3), directly north of the
standing tile and the only tile joining the corridor to the nook, so a
player crosses it on the way in, and the haunt neither reads nor moves
it. Flannery's Gym door is at (5, 15) and the rival's scene starts at
(6, 16) and (12, 15), all in the south of the town, far from the pair,
and the haunt's lines speak of neither ([design rule 2](#design-rules)).

**Quest.** A soak in the springs makes a trainer thirsty, and the ask is
one cheap item from the player's own Bag. The haunt uses the [Bring
me](#bring-me) proposal and authors its done line:

| Line | Text |
| --- | --- |
| Quest line | "Got a drink on you? Bring me one." |
| Done line | "Thanks. Just the thing after a soak in the springs." |

The kind is drink, a list of five items in the Medicine pocket: FRESH
WATER, SODA POP, LEMONADE, MOOMOO MILK, and BERRY JUICE. It is a list
because the drinks share their sort type with the potions, so the Bag
screen refuses a POTION, a REVIVE, or any other medicine with the system
line "That's not a drink." and stays open. With no drink in the Bag,
`YES` is followed by `NOT_READY` and `BYE`, and the Bag doesn't open.
Cancelling the Bag screen ends the talk with `BYE` and costs nothing.
The ask is small enough for a beginner to meet and fits a trainer of any
strength ([design rule 1](#design-rules)), and it needs nothing but the
Bag ([design rule 5](#design-rules)).

**Who's likely, and why.** Scores at 2 badges (world progress 20;
placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Brock | 4 (Steelix, Ground) | 2 (Field marshal: sightsee) | 0 (rising) | 6 | 36 |
| Giovanni | 4 (Rhyperior, Ground) | 0 | 1 (settled: relax) | 5 | 25 |
| Misty | 0 | 2 (Field marshal) | 1 (settled) | 3 | 9 |
| Blue | 2 (Arcanine, Fire) | 0 | 0 (rising) | 2 | 4 |
| Roxanne | 0 | 2 (Turtle: relax) | 0 (rising) | 2 | 4 |
| Flannery | 4 (Torkoal, Fire) | 0 | 1 (settled) | 5 | kept off |
| Will | 0 | 2 (Field marshal) | 0 (rising) | 2 | out of reach |
| Drake | 2 (Flygon, Ground) | 0 | 0 (rising) | 2 | out of reach |

The themes pull the Ground aces, Brock's Steelix and Giovanni's
Rhyperior, and Flannery's Torkoal and Blue's Arcanine for Fire; relax is
the Turtle's activity, sightsee the Field marshal's, and a settled
trainer scores one more. Lance, Steven, Wallace, and Glacia would score
too, but they are aloof, and a public haunt never draws them
([candidates](#candidates)); Tate & Liza are never placed. Will's TR 58
and Drake's 59 are more than 30 above the player's 20, so both are out
of reach at 2 badges. The springs are in Flannery's own town, so
qualifier 5 keeps her off until her badge. The springs are open on about
19% of days (17% from 8 badges) ([days](#days-badges-and-placement)); on
its open days:

- **Roxanne** holds it most often through 3 badges, on 28% to 45%, with
  **Giovanni** on 19% to 27%, **Blue** on 15% to 23%, and **Brock** on
  8% to 16%. Her Gym is in Rustboro, far from Lavaridge, so she comes
  before her badge.
- **Flannery** joins at 4 badges, her own, and holds it most often from
  then on: 55% at 4 badges, and 29% to 44% after. The springs are her
  town's, as the Cianwood shore is Chuck's.
- After that **Giovanni** takes 13% to 22%, **Brock** 11% to 19%, and
  **Roxanne** 6% to 11%.
- **Drake** joins at 5 badges, once within reach, with 7% to 14%, and
  **Will** at 6 with 2% to 4%. **Misty** takes 1% to 4% throughout, and
  through 3 badges the springs stand empty on 1% to 2% of open days.

The scenes below each follow a different save.

**Scene 1: Roxanne, a bad pick first** (0 badges, world progress 0, day
13). The springs are open, and the draw falls on Roxanne (9 of 18). Her
TR is 24, so her fame threshold, `min(80, 24 - 10) = 14`, is above the
player's TR 0, and she introduces herself. The player carries a POTION
and a FRESH WATER:

```text
ROXANNE: I'm ROXANNE. I study POKéMON battles, and I love to  MEET
         teach!
ROXANNE: Um... excuse me? Sorry!                              ASK
ROXANNE: Got a drink on you? Bring me one.                    quest line
> Yes
ROXANNE: Excellent! Full marks for you!                       YES
  (the Bag opens on the Medicine pocket; the player tries the
   POTION)
That's not a drink.                                           system line
  (the screen stays open, and the player picks the FRESH
   WATER, which leaves the Bag)
ROXANNE: Thanks. Just the thing after a soak in the springs.  done line
ROXANNE: Wonderful! That was textbook-perfect!                PRAISE
ROXANNE: Take this HARD STONE. A reward for such a good       GIFT
         student!
ROXANNE: Goodbye! Don't forget to review your notes!          BYE
```

HARD STONE is the first entry of her
[pool](notable-haunt-reward-pools.md#roxanne), and the quest makes her
Met (10 points). Nothing was lost on the wrong pick: the POTION is still
in the Bag.

**Scene 2: Blue, with nothing to drink** (2 badges, world progress 20,
day 28). The springs are open, and the draw falls on Blue (4 of 8). His
TR is 26, so his fame threshold, `min(80, 26 - 10) = 16`, is at or below
the player's TR 20: he has heard of them. The player's Medicine pocket
holds potions and nothing to drink:

```text
BLUE: You're {PLAYER}? Everyone's talking about you. Not me,  HEARD
      though.
BLUE: Hey, {PLAYER}. A second?                                ASK
BLUE: Got a drink on you? Bring me one.                       quest line
> Yes
BLUE: Heh, knew you'd say yes!                                YES
BLUE: What, that's it? You're not ready. Come back later!     NOT_READY
BLUE: Smell ya later!                                         BYE
```

The Bag doesn't open, and nothing changes; the quest stays open this
placement. The player buys a LEMONADE on the way and comes back the same
day. He has introduced himself, so he greets with `AGAIN`, then proposes
again:

```text
BLUE: Oh, you again. Keep this up and I'll remember you!      AGAIN
  (ASK, the proposal, YES, and the Bag; the player picks the
   LEMONADE, and one leaves the Bag)
BLUE: Thanks. Just the thing after a soak in the springs.     done line
BLUE: Not bad! ...For someone who isn't me, anyway.           PRAISE
BLUE: Take this SILK SCARF. Gramps says I should share. Ugh.  GIFT
BLUE: Smell ya later!                                         BYE
```

SILK SCARF is the first entry of his
[pool](notable-haunt-reward-pools.md#blue), and the quest makes him Met
(10 points); the player has never fought him.

**Scene 3: Flannery, at home** (4 badges, world progress 40, day 22).
With her badge won, Flannery can hold her own town's springs, and today
she does (25 of 33). The player beat her for their fourth badge (+10),
so she is Met. The player has a SODA POP left, the cheapest drink they
hold:

```text
FLANNERY: Oh, hi again! I'm starting to get to know you!      AGAIN
FLANNERY: Oh, um... can I say something?                      ASK
FLANNERY: Got a drink on you? Bring me one.                   quest line
> Yes
FLANNERY: Yes! That's the fiery spirit I like!                YES
  (the Bag opens on the Medicine pocket; the player picks the
   SODA POP)
FLANNERY: Thanks. Just the thing after a soak in the springs. done line
FLANNERY: Wow! That was hot! You really burned bright!        PRAISE
FLANNERY: Take this LAVA COOKIE! Keep that fire burning!      GIFT
FLANNERY: See you! Stay fired up!                             BYE
Registered FLANNERY's number in the POKéGEAR.                 system line
```

LAVA COOKIE is the first entry of her
[pool](notable-haunt-reward-pools.md#flannery), and the quest adds 10
points (10 + 10 = 20), which crosses the Friend threshold, so she hands
over her number. Talking to her again today is `HELLO`, `QUIRK` ("I was
trying to act all cool... That's not really me, is it?"), and `BYE`.

**What this example shows.** A soak in the springs is thirsty work, so
the ask is one cheap drink from the Bag: the cheapest the player holds,
or none at all, in which case the trainer waits and the quest stays
open. Drinks are a list, so a potion is refused with a system line and
nothing is lost. The nook is the town's quiet corner, and the pair
stands inside it without moving the springs' own trigger or touching the
story in the south. The draw follows the place and the story: Ground and
Fire aces and a Turtle's relax give Roxanne and Giovanni the early
springs, and Flannery, whose home it is, comes only after her badge,
then holds it most often.
## Worked example: Fortree City

**Tags.** Region Hoenn; themes Flying and Bug; not elite; hometown
Fortree; activities sightsee and relax (trainers come to look at the
treehouses, and to sit among the birds); setting public; capacity 1;
quest Bring me, kind berry. Map `FortreeCity`, the town in the trees, 40
by 20 tiles, with an open edge on the west, onto Route 119, and one on
the east, onto Route 120. A long walkway runs along row 4 from x 9 to x
33, and the treehouse doors open off it at (10, 3), (17, 3), (25, 3),
and (32, 2); the Pokémon Center's door is at (5, 6), the Mart's at (4,
14), and the decoration shop's at (37, 13). Winona's Gym door is at (22,
11), in a pocket in the south of the town that the walkway reaches only
through the path at x 25, where a Kecleon sleeps at (25, 8) and walls it
off. The standing tile is (19, 4), on the walkway between the doors at
(17, 3) and (25, 3), and the buddy stands beside it, derived, at (20,
4). Both tiles are free of collision and of the map's objects: the
nearest, the Kecleon, is six columns east and four rows south, and the
man at (31, 3) is twelve columns east. The Kecleon counts as solid
wherever the tiles are checked, and the pair is on the walkway side of
it, which reaches both of the town's edges. The haunt's lines say
nothing of the Kecleon or the Gym ([design rule 2](#design-rules)).

**Quest.** A town in the trees is a place where berries are always
wanted, and the ask is one cheap item from the player's own Bag. The
haunt uses the [Bring me](#bring-me) proposal and authors its done line:

| Line | Text |
| --- | --- |
| Quest line | "Got a BERRY on you? Bring me one." |
| Done line | "Thanks. The birds up here will be glad of these." |

The kind is berry, the whole Berries pocket, so any berry the player
holds will do. With no berry in the Bag, `YES` is followed by
`NOT_READY` and `BYE`, and the Bag doesn't open. And since the pocket
holds only berries, there is no wrong pick to refuse; cancelling the Bag
screen ends the talk with `BYE` and costs nothing. The ask is small
enough for a beginner and fits a trainer of any strength ([design rule
1](#design-rules)), and it needs nothing but the Bag ([design rule
5](#design-rules)).

**Who's likely, and why.** Scores at 5 badges (world progress 50;
placeholder weights):

| Trainer | Theme | Style | Momentum | Hometown | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Brock | 2 (Aerodactyl, Flying) | 2 (Field marshal) | 0 (rising) | 0 | 4 | 16 |
| Misty | 2 (Gyarados, Flying) | 2 (Field marshal) | 0 (rising) | 0 | 4 | 16 |
| Bugsy | 4 (Scizor, Bug) | 0 | 0 (rising) | 0 | 4 | 16 |
| Drake | 4 (Salamence, Flying) | 0 | 0 (rising) | 0 | 4 | 16 |
| Roxanne | 0 | 2 (Turtle) | 0 (rising) | 0 | 2 | 4 |
| Winona | 4 (Altaria, Flying) | 0 | 0 (rising) | 3 | 7 | kept off |
| Will | 4 (Xatu, Flying) | 2 (Field marshal) | 0 (rising) | 0 | 6 | out of reach |

The Flying and Bug themes pull Drake's Salamence, Bugsy's Scizor, and
the Flying aces behind Brock's Aerodactyl and Misty's Gyarados; sightsee
is the Field marshal's, relax the Turtle's, and Fortree's own Gym Leader
scores 3 more for her hometown. Lance, Wallace, Steven, and Glacia would
score too, but they are aloof, and a public haunt never draws them
([candidates](#candidates)); Tate & Liza are never placed. Winona's Gym
is in the town, so qualifier 5 keeps her off until her badge. Will's TR
81 is more than 30 above the player's 50, so he is out of reach at 5
badges. The town is open on about 19% of days (17% from 8 badges)
([days](#days-badges-and-placement)); on its open days:

- **Bugsy** holds it most often from 1 badge through 4, on 39% to 47%,
  with **Roxanne** on 30% to 42% through 4 badges. **Brock** takes 8% to
  15% and **Misty** 4% to 8%, and through 4 badges the town stands empty
  on 2% to 7% of open days.
- **Drake** joins at 5 badges, once within reach, and holds it most
  often there, on 31%, with **Bugsy** on 29% and **Roxanne** on 17%.
- **Winona** joins at 6 badges, her own, and holds it most often from
  then on, on 45% to 52%: the town is hers, and the player meets her
  there once she is beaten.
- After that **Drake** takes 12% to 20%, **Bugsy** 10% to 16%, **Will**
  5% to 12% (he joins at 6 badges, once within reach), **Brock** 5% to
  8%, **Misty** 3% to 6%, and **Roxanne** 2% to 6%.

The scenes below each follow a different save.

**Scene 1: Roxanne, an empty Bag of berries** (0 badges, world progress
0, day 37). The town is open, and its draw falls on Roxanne (9 of 59).
Her TR is 24, so her fame threshold, `min(80, 24 - 10) = 14`, is above
the player's TR 0, and she introduces herself. The player has no berry
on them:

```text
ROXANNE: I'm ROXANNE. I study POKéMON battles, and I love to  MEET
         teach!
ROXANNE: Um... excuse me? Sorry!                              ASK
ROXANNE: Got a BERRY on you? Bring me one.                    quest line
> Yes
ROXANNE: Excellent! Full marks for you!                       YES
ROXANNE: Not quite. You still need to study a little more.    NOT_READY
ROXANNE: Goodbye! Don't forget to review your notes!          BYE
```

The Bag doesn't open, and nothing changes; the quest stays open this
placement. A berry picked up on the way and a second talk the same day
would complete it: she has introduced herself, so she would greet with
`AGAIN` and propose again.

**Scene 2: Drake, a Stranger in the trees** (5 badges, world progress
50, day 11). Drake holds the town (16 of 20). His TR is 79, so his fame
threshold, `min(80, 79 - 10) = 69`, is above the player's TR 50. The
player gives an ORAN BERRY, the cheapest berry they hold:

```text
DRAKE: I am DRAKE. I raise dragons. Do you know what that     MEET
       takes?
DRAKE: Hmph. Listen.                                          ASK
DRAKE: Got a BERRY on you? Bring me one.                      quest line
> Yes
DRAKE: Good. That took virtue.                                YES
  (the Bag opens on the Berries pocket; the player picks an
   ORAN BERRY, and one leaves the Bag)
DRAKE: Thanks. The birds up here will be glad of these.       done line
DRAKE: Superb! You have earned my respect.                    PRAISE
DRAKE: Take this DRAGON FANG. A worthy trainer should have    GIFT
       it.
DRAKE: Go. And keep your heart strong.                        BYE
```

DRAGON FANG is the first entry of his
[pool](notable-haunt-reward-pools.md#drake), and the quest makes him Met
(10 points). Talking to him again today is `AGAIN`, `QUIRK` ("Dragons
heed only those with true virtue. Remember that."), and `BYE`.

**Scene 3: Winona, in her own town** (6 badges, world progress 60, day
37). With her badge won, Winona can hold her own town, and today she
does (49 of 101). The player beat her for their sixth badge (+10), so
she is Met:

```text
WINONA: Ah, hello again. I remember you well.                 AGAIN
WINONA: Hmm. Listen carefully.                                ASK
WINONA: Got a BERRY on you? Bring me one.                     quest line
> Yes
WINONA: Thank you. That was graceful of you.                  YES
  (the Bag opens on the Berries pocket; the player cancels)
WINONA: Farewell. May you soar ever higher.                   BYE
```

Nothing changes, and the quest stays open. The player has made up their
mind and talks to her again:

```text
WINONA: Ah, hello again. I remember you well.                 AGAIN
  (ASK, the proposal, YES, and the Bag; the player picks a
   PECHA BERRY, and one leaves the Bag)
WINONA: Thanks. The birds up here will be glad of these.      done line
WINONA: Splendid! You soared beautifully.                     PRAISE
WINONA: Please take this SHARP BEAK. May it lift your         GIFT
        spirits.
WINONA: Farewell. May you soar ever higher.                   BYE
Registered WINONA's number in the POKéGEAR.                   system line
```

SHARP BEAK is the first entry of her
[pool](notable-haunt-reward-pools.md#winona), and the quest adds 10
points (10 + 10 = 20), which crosses the Friend threshold, so she hands
over her number. Talking to her again today is `HELLO`, `QUIRK`, and
`BYE`.

**What this example shows.** A town in the trees wants berries, and the
ask costs the player one: the cheapest they hold, or none at all, in
which case the trainer waits and the quest stays open. The place has its
own business, the Kecleon at (25, 8) and the Gym behind it, and the
haunt keeps clear of it: the pair stands on the walkway side, the lines
are about the birds, and the walk to either edge is open. The draw
follows the place and the story: Bug and Flying aces make Bugsy and then
Drake the town's regulars, and Winona, whose home it is, is kept off
until her badge, then holds it most often.

## Worked example: Mt. Pyre

**Tags.** Region Hoenn; themes Ghost and Psychic; not elite; no
hometown; activities lie low and sightsee (trainers come to the mountain
for quiet and to walk among its graves); setting remote; capacity 1;
quest Lost something. Map `MtPyre_1F`, the mountain's ground floor, 22
tiles wide and 19 high, the one map the catalog lists. It has six warps:
the two south doors at (17, 18) and (18, 18) to Route 122, the two west
doors at (3, 6) and (4, 6) to the mountain's outer slope, and the stairs
up to 2F at (11, 1) in the north and (20, 9) in the east. The player
comes in from Route 122 by Surf and the south doors, up a two-wide
passage (x 17 and 18, y 13 to 17) into the hall. The standing tile is
(15, 11), in the hall's south-west corner, with the buddy at (16, 11),
clear of the path from the south passage to the stairs. Both tiles are
free of collision and of the map's objects and warps: the nearest are
the man at (13, 10), two columns west, and the Pokéfan at (17, 8), three
rows up, and the old woman at (21, 2) is at the far corner. The summit,
where the orbs are taken, and everything above 1F are the story's, so
every spot and the stand are on 1F and the haunt's lines speak only of
the hall's floor and its doors ([design rule 2](#design-rules)). Mt.
Pyre needs Surf: before the player has it, a trainer drawn here is out
of reach and meets nobody, as at the Seafoam Islands.

**Lost spots**, in authored order, each checked against the map's
collision:

| # | Spot | Tile | Found from | Hint |
| ---: | --- | --- | --- | --- |
| 0 | The floor of the north alcove, below the stairs at (11, 1) | (10, 3), walkable | (9, 3), (11, 3), (10, 2), or (10, 4) | "by the north graves" |
| 1 | The floor at the east end of the hall's row y 8, beside the east stairs' door | (21, 8), walkable | (20, 8) or (21, 9) | "near the east stairs" |
| 2 | The floor just north of the west doors | (4, 5), walkable | (3, 5) or (5, 5) | "by the west door" |

The active spot is the placed trainer's catalog position mod 3 ([Lost
something](#lost-something)): Brock (position 0) and Phoebe (33) look by
the north graves, Misty (1), Will (22), Brawly (25), and Juan (31) near
the east stairs, and Blue (8) by the west door. The Dowsing Machine is
given on Route 110, so most players arrive with it.

**Quest.** The haunt authors:

| Line | Text |
| --- | --- |
| Quest line | "Something valuable went missing around here, {HINT}. Find it?" |
| Done line | "That's the one. I must have dropped it looking around." |

It is a small favour any trainer might ask, strong or weak, and it walks
the player round a quiet hall with no battle ([design rule
1](#design-rules)). `YES` gives the trainer's `YES` and `BYE` and arms
the active spot; facing it and pressing A finds the keepsake; the next
talk is the greeting, the done line, `PRAISE`, the next pool entry
through `GIFT`, and `BYE`, worth +10 friendship.

**Who's likely, and why.** Scores at 3 badges (world progress 30;
placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Misty | 4 (Starmie, Psychic) | 2 (Field marshal) | 1 (settled) | 7 | 49 |
| Brawly | 2 (Medicham, Psychic) | 0 | 1 (settled) | 3 | 9 |
| Brock | 0 | 2 (Field marshal) | 0 (rising) | 2 | 4 |
| Blue | 2 (Alakazam, Psychic) | 0 | 0 (rising) | 2 | 4 |
| Juan | 0 | 2 (Hexer) | 0 (rising) | 2 | 4 |
| Phoebe | 4 (Dusknoir, Ghost) | 2 (Hexer) | 0 (rising) | 6 | out of reach |
| Will | 4 (Xatu, Psychic) | 2 (Field marshal) | 0 (rising) | 6 | out of reach |

Lying low is the Hexer's activity and sightsee the Field marshal's, and
the two themes pull Phoebe (Dusknoir), Misty (Starmie), and Will (Xatu).
Steven, whose Metagross is Psychic too, is aloof: the mountain is remote
but not elite, so no aloof trainer is a candidate
([candidates](#candidates)), and Tate & Liza are never placed. Phoebe's
TR is 63 at this badge count, more than 30 above the player's 30, so she
is out of reach until 4 badges, and Will until 6. A trainer already
seated at a Kanto or Johto haunt that day is not in the pool, so Misty's
weight of 49 buys her only part of the days. The mountain is open on 17%
to 19% of days ([days](#days-badges-and-placement)); on its open days:

- **Juan** holds it most often through 3 badges, on 33% to 49%, with
  **Brawly** on 24% to 31%, **Blue** on 18% to 24%, **Misty** on 5% to
  8%, and **Brock** on 3% to 6%. On up to 1% of open days it stands
  empty.
- **Phoebe** joins at 4 badges, once within reach, and from then on
  holds it most often, on 50% to 75%: the mountain is where she trained,
  and she is a regular there.
- After that **Misty** takes 7% to 13%, **Juan** 4% to 7%, **Brawly** 2%
  to 9%, **Blue** 2% to 5%, and **Brock** 1% to 4%. **Will** joins at 6
  badges, once within reach, with 9% to 16%.

The scenes below each follow a different save.

**Scene 1: Juan, a search that is found** (3 badges, world progress 30,
day 36). The mountain is open, and its draw falls on Juan (4 of 8):
Brock was drawn first, at the Mt. Moon outside, Misty at Viridian City,
and Brawly at Mt. Mortar, so Blue's 4 is all that is left beside him.
His TR is 36, so his fame threshold, `min(80, 36 - 10) = 26`, is at or
below the player's TR 30: he has heard of them. His position is 31, and
`31 mod 3 = 1`, so his spot is near the east stairs:

```text
JUAN: Ah, you are {PLAYER}! Your fame precedes you.           HEARD
JUAN: Ahem. May I have your attention?                        ASK
JUAN: Something valuable went missing around here, near the   quest line
      east stairs. Find it?
> Yes
JUAN: Magnificent! Such grace in your answer.                 YES
JUAN: Farewell! Go forth with elegance!                       BYE
```

The Dowsing Machine beeps along the hall's east side. The player faces
(21, 8) from (20, 8) and presses A, then talks to him again:

```text
  (the player faces the floor at (21, 8) and presses A)
{PLAYER} found the lost keepsake!                             system line
JUAN: Ah, hello again! Our paths cross gracefully.            AGAIN
JUAN: That's the one. I must have dropped it looking around.  done line
JUAN: Bravo! Truly, that was a work of art!                   PRAISE
JUAN: Accept this MYSTIC WATER, a token of my appreciation.   GIFT
JUAN: Farewell! Go forth with elegance!                       BYE
```

MYSTIC WATER is the first entry of his
[pool](notable-haunt-reward-pools.md#juan), and the quest makes him Met
(10 points); the player has not yet fought him.

**Scene 2: Phoebe, the mountain's regular** (4 badges, world progress
40, day 18). The mountain is open, and its draw falls on Phoebe (36 of
48). Her TR is 70, so her fame threshold, `min(80, 70 - 10) = 60`, is
above the player's TR 40, and she introduces herself. Her position is
33, and `33 mod 3 = 0`, so her spot is by the north graves:

```text
PHOEBE: Ahahaha! I'm PHOEBE! I can commune with Ghost         MEET
        POKéMON!
PHOEBE: Ooh, wait, wait! Listen!                              ASK
PHOEBE: Something valuable went missing around here, by the   quest line
        north graves. Find it?
> Yes
PHOEBE: Ahahaha! Yay! Thank you!                              YES
PHOEBE: Bye-bye! Ahahaha! Watch out for ghosts!               BYE
```

The player walks up the hall, faces (10, 3) from (10, 4), and finds it:

```text
  (the player faces the floor at (10, 3) and presses A)
{PLAYER} found the lost keepsake!                             system line
PHOEBE: Ahahaha! You again! The ghosts remember you, too!     AGAIN
PHOEBE: That's the one. I must have dropped it looking        done line
        around.
PHOEBE: Ahahaha! Amazing! Even my ghosts got goosebumps!      PRAISE
PHOEBE: Take this SPELL TAG! It's not haunted. Probably!      GIFT
        Ahahaha!
PHOEBE: Bye-bye! Ahahaha! Watch out for ghosts!               BYE
```

SPELL TAG is the first entry of her
[pool](notable-haunt-reward-pools.md#phoebe), and the quest makes her Met
(10 points). Her next entry, the CLEANSE TAG, is open from world progress
0, and the one after it, a lesson, from 45, so her third quest anywhere
teaches a move once world progress reaches 45; before that it pays the
[fallback](#rewards-and-claims). Talking to her again today is `AGAIN`,
`QUIRK` ("My grandma taught me to talk with ghosts. She's the best!"), and
`BYE`.

**Scene 3: Blue, a search that waits** (5 badges, world progress 50, day
324). The mountain is open, and its draw falls on Blue (4 of 48). His TR
is 60, so his fame threshold, `min(80, 60 - 10) = 50`, is at or below
the player's TR 50: he has heard of them, though the player has never
fought him. His position is 8, and `8 mod 3 = 2`, so his spot is by the
west door:

```text
BLUE: You're {PLAYER}? Everyone's talking about you. Not me,  HEARD
      though.
BLUE: Hey, {PLAYER}. A second?                                ASK
BLUE: Something valuable went missing around here, by the     quest line
      west door. Find it?
> Yes
BLUE: Heh, knew you'd say yes!                                YES
BLUE: Smell ya later!                                         BYE
```

The player climbs the east stairs to 2F, looks around, and comes back
down. The search stays open through leaving the map, so nothing is lost.
At the west doors the player faces (4, 5) from (5, 5), and talks to him
again:

```text
  (the player faces the floor at (4, 5) and presses A)
{PLAYER} found the lost keepsake!                             system line
BLUE: Oh, you again. Keep this up and I'll remember you!      AGAIN
BLUE: That's the one. I must have dropped it looking around.  done line
BLUE: Not bad! ...For someone who isn't me, anyway.           PRAISE
BLUE: Take this SILK SCARF. Gramps says I should share. Ugh.  GIFT
BLUE: Smell ya later!                                         BYE
```

SILK SCARF is the first entry of his
[pool](notable-haunt-reward-pools.md#blue), and the quest makes him Met
(10 points).

**What this example shows.** A quiet hall is a place to look around in,
so the ask is a search, not a fight: the proposal points at a corner of
the floor, and the Dowsing Machine, given on Route 110, helps. The spot
comes from the placement, so Brock and Phoebe search by the north
graves, Misty, Will, Brawly, and Juan near the east stairs, and Blue by
the west door, and an open search simply waits while the player comes
and goes. Every spot and the stand sit on 1F, below the summit the story
owns, and the lines say nothing of it. The draw follows the place:
before Phoebe is within reach the hall belongs to Juan and Brawly, and
from the fourth badge it is hers.

## Worked example: Hoenn Safari Zone

**Tags.** Region Hoenn; themes Normal and Flying; not elite; no
hometown; activity sightsee; setting public; capacity 1; quest
[Wanted](#wanted). Maps `Route121_SafariZoneEntrance`, the entrance
building, 18 tiles wide and 14 high, and `SafariZone_South`, the zone's
south area, whose tables Wanted reads. The building's doors to Route 121
are the warps at (14, 13) and (15, 13) on the south wall, and the zone's
gate is the pair at (2, 5) and (3, 5) on the west. The counter is in the
north: the attendants at (10, 2) and (8, 2), the entrance trigger at (8,
4), and the welcome attendant at (17, 9). The standing tile is (12, 11),
in the west half of the four-wide passage (x 12 to 15, y 6 to 12) that
runs from the south doors up to the hall, with the buddy at (13, 11):
the two east columns stay open for the player's way in and out. Both
tiles are free of collision and of the map's objects and triggers; the
nearest are the welcome attendant, five columns east, and the counter
trigger, seven rows up and four columns west, so the haunt adds nothing
to the counter ([design rule 2](#design-rules)). Entry to the zone needs
the POKéBLOCK CASE and ¥500, but the haunt is the entrance, which
doesn't: standing inside `SafariZone_South` would cost ¥500 and Safari
steps on every visit, and Wanted only reads the tables.

**Quest.** The zone is where Hoenn's trainers come to look at rarities,
so a trainer asking for a species that lives in it is the one ask that
reads true from everyone: a trade for a POKéMON of the place ([design
rule 1](#design-rules)). The haunt uses the [Wanted](#wanted) proposal,
"I'm looking for {WANTED}. Got one to trade?", and the default done
line, "A fair trade. Look after that one." It is a [Trade](#trade) with
a fixed ask, so the held item rule, the trade scene, the received
filler, the traded slot, and the trade-back are Trade's. The wanted
species is derived, never authored: the strongest species on the zone's
land table that shares a type with the trainer's aces, and the offered
filler is the trainer's best filler worth no more than it. The [Hoenn
Safari south tables](safari-encounter-tables.md#hoenn-safari-south) hold
Kalos species, and their land table, day and night pooled, has these
lines, with each line's value (the best final form's base stat total):

| Line value | Local species |
| ---: | --- |
| 534 | FENNEKIN, BRAIXEN, DELPHOX (slot 11, the rarest) |
| 500 | HONEDGE and DOUBLADE (Aegislash; night), HAWLUCHA (day) |
| 499 | FLETCHLING and FLETCHINDER (Talonflame; day) |
| 494 | PUMPKABOO, in its Large and Super sizes (Gourgeist) |
| 481 | HELIOPTILE (Heliolisk) |
| 470 | KLEFKI |
| 423 | BUNNELBY (Diggersby) |
| 411 | SCATTERBUG and SPEWPA (Vivillon), in its Garden and Monsoon patterns |

**Who's likely, and why.** Scores at 5 badges (world progress 50;
placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Brock | 2 (Aerodactyl, Flying) | 2 (Field marshal) | 0 (rising) | 4 | 16 |
| Misty | 2 (Gyarados, Flying) | 2 (Field marshal) | 0 (rising) | 4 | 16 |
| Norman | 4 (Slaking, Normal) | 0 | 0 (rising) | 4 | 16 |
| Winona | 4 (Altaria, Flying) | 0 | 0 (rising) | 4 | 16 |
| Drake | 4 (Salamence, Flying) | 0 | 0 (rising) | 4 | 16 |
| Giovanni | 2 (Persian, Normal) | 0 | 0 (rising) | 2 | 4 |
| Will | 4 (Xatu, Flying) | 2 (Field marshal) | 0 (rising) | 6 | out of reach |

The zone's two themes pull Norman, Winona, and Drake to the top, with
Brock and Misty a step behind on a Flying ace and the Field marshal's
sightseeing. Lance, Wallace, and Steven are aloof, and a public haunt
never draws them ([candidates](#candidates)); Tate & Liza are never
placed. Will's TR of 81 is more than 30 above the player's 50, so he is
out of reach until 6 badges. Norman is never placed for a player raised
in his household, and these examples assume a player who wasn't. The
zone is open on 17% to 19% of days ([days](#days-badges-and-placement));
on its open days:

- **Norman** and **Winona** hold it between them through 4 badges,
  Norman on 37% to 47% and Winona on 41% to 43%; neither Gym is next
  door to Route 121. They trade the lead through 10 badges.
- After that **Norman** takes 21% to 30% and **Winona** 19% to 30%.
  **Drake** joins at 5 badges, once within reach, with 13% to 28%, and
  **Will** at 6 with 11% to 20%.
- **Brock** takes 2% to 11%, **Misty** 3% to 8%, and **Giovanni** 2% to
  10%.

What each likely host wants and offers, from the land table and the
catalog rosters, with each trainer at a badge count where they can be
drawn here ([days](#days-badges-and-placement)):

| Trainer (ace types) | Wanted | Offer |
| --- | --- | --- |
| Norman (Normal) | FLETCHLING, Normal (499) | Slot 5, SWELLOW's line (455), over LINOONE (420) and SPINDA (360) |
| Winona (Dragon, Flying, Steel) | HONEDGE, Steel (500; ties HAWLUCHA, lower number) | Slot 6, STARAPTOR (485), over TROPIUS (460) |
| Drake (Dragon, Flying, Ground) | HAWLUCHA, Flying (500) | Slot 2, ALTARIA's line (490); KINGDRA and GYARADOS (540) are above |
| Will (Psychic, Flying, Water, Fairy) | DELPHOX, Psychic (534) | Slot 4, EXEGGUTOR (530), over BRONZONG (500) |
| Misty (Water, Psychic, Flying, Dragon) | DELPHOX, Psychic | Slot 4, POLIWRATH's line (510; its POLITOED branch needs a trade), over GOLDUCK (500); LAPRAS (535) is above |
| Brock (Steel, Ground, Rock, Flying) | HONEDGE, Steel | Slot 5, OMASTAR (495), over GOLEM and KABUTOPS; CROBAT (535) is above |
| Giovanni (Ground, Rock, Normal, Poison) | FLETCHLING, Normal | Slot 5, MAROWAK (425), over DUGTRIO; NIDOQUEEN (505) is above |

Every host has a fair offer, so [no fair offer](#no-fair-offer) never
plays here. The scenes below follow one save.

**Scene 1: Norman, FLETCHLING for SWELLOW** (3 badges, world progress
30, day 14). The zone is open, and its draw falls on Norman (16 of 41).
His TR is 52, so his fame threshold, `min(80, 52 - 10) = 42`, is above
the player's TR 30, and he introduces himself. His offered filler is
slot 5, Swellow, at member level 26, so SWELLOW. The party screen opens
with only the player's FLETCHLING lit, and the player picks SWIFT, a Lv
15 FLETCHLING caught in the zone by day:

```text
NORMAN: I'm NORMAN. A GYM LEADER, but a father first.         MEET
NORMAN: Ahem. Might I have a word?                            ASK
NORMAN: I'm looking for FLETCHLING. Got one to trade?         quest line
> Yes
NORMAN: Thank you. I knew you had it in you.                  YES
NORMAN: My SWELLOW for your FLETCHLING, then.                 offer
  (the party screen; the player picks SWIFT, and the trade
   scene plays)
NORMAN: A fair trade. Look after that one.                    done line
NORMAN: Well done! You've grown. I can see it.                PRAISE
NORMAN: Take this SILK SCARF. Use it wisely.                  GIFT
NORMAN: Take care. And keep training hard.                    BYE
```

There is no value check: SWIFT's line value, Talonflame's 499, is at
least Swellow's 455 by construction. The player receives a Lv 15
TAILLOW, SWIFT's level, with OT NORMAN, his fixed personality for that
slot, and Taillow's level-up moves at Lv 15; Swellow needs Lv 22, so the
filler is never built above the stage it is offered at. SILK SCARF is
the first entry of his [pool](notable-haunt-reward-pools.md#norman), and
the quest makes him Met (10 points). SWIFT now holds his slot 5; as a
trained member it evolves forward, so at member level 26 it battles as
FLETCHINDER (Talonflame needs Lv 35).

**Scene 2: Norman again, the trade-back** (4 badges, world progress 40,
day 31). The zone is open and Norman holds it again (16 of 36), in a new
placement. He still holds SWIFT's slot, so his quest is the
[trade-back](#trade-back), whatever the zone's table says. The player's
TAILLOW has grown to Lv 24 and become SWELLOW:

```text
NORMAN: Ah, hello again. I'm glad to see you back.            AGAIN
NORMAN: Ahem. Might I have a word?                            ASK
NORMAN: I'd trade SWIFT back for the one you got from me.     quest line
        Interested?
> Yes
NORMAN: Thank you. I knew you had it in you.                  YES
  (the party screen, with only Norman's SWELLOW lit; the
   trade scene plays)
NORMAN: A fair trade. Look after that one.                    done line
NORMAN: Well done! You've grown. I can see it.                PRAISE
  (the player picks a POKéMON on the storage screen; NORMAN
   teaches it the first move in his pool it can learn and
   doesn't know yet)
NORMAN: Take care. And keep training hard.                    BYE
Registered NORMAN's number in the POKéGEAR.                   system line
```

There is no value check on a trade-back. SWIFT comes home at Lv 24, the
SWELLOW's level, with its nickname, nature, IVs, and ability, and at the
stage it reaches by evolving forward from FLETCHLING: FLETCHINDER. His
slot 5 is his own SWELLOW again. The lesson is the second entry of his
pool, open from world progress 40, so a lesson uses `PRAISE` and no
`GIFT`. The quest adds 10 points (10 + 10 = 20), which crosses the
Friend threshold, so he hands over his number.

**Scene 3: Drake, a flier for a flier** (5 badges, world progress 50,
day 60). The zone is open, and its draw falls on Drake (16 of 48). His
TR is 79, so his fame threshold, `min(80, 79 - 10) = 69`, is above the
player's TR 50, and he introduces himself. He wants HAWLUCHA and offers
his slot 2, Altaria, which at member level 33 is SWABLU (Altaria needs
Lv 35). The player picks MASK, a Lv 27 HAWLUCHA caught in the zone by
day:

```text
DRAKE: I am DRAKE. I raise dragons. Do you know what that     MEET
       takes?
DRAKE: Hmph. Listen.                                          ASK
DRAKE: I'm looking for HAWLUCHA. Got one to trade?            quest line
> Yes
DRAKE: Good. That took virtue.                                YES
DRAKE: My SWABLU for your HAWLUCHA, then.                     offer
  (the party screen; the player picks MASK, and the trade
   scene plays)
DRAKE: A fair trade. Look after that one.                     done line
DRAKE: Superb! You have earned my respect.                    PRAISE
DRAKE: Take this DRAGON FANG. A worthy trainer should have    GIFT
       it.
DRAKE: Go. And keep your heart strong.                        BYE
```

The player receives a Lv 27 SWABLU, MASK's level, with OT DRAKE. DRAGON
FANG is the first entry of his
[pool](notable-haunt-reward-pools.md#drake), and the quest makes him Met
(10 points). MASK takes his slot 2; it has no evolution, so it battles
as HAWLUCHA at every level.

**What this example shows.** Wanted turns what lives in the zone into
the ask: the player catches a POKéMON of the place and trades it for one
of the trainer's fillers, with no list to author and no value check
beyond the derivation. The wanted species follows the trainer's aces, so
Norman and Giovanni want FLETCHLING, Winona and Brock HONEDGE, Drake
HAWLUCHA, and Will and Misty DELPHOX; the table holds the zone's own
Kalos species. The offer is always fair by construction, so no host hits
a dead end. The stand is the entrance, so the haunt costs the player
nothing, and the zone's day and night tables are read together. The
Norman scenes show the second worked [Wanted](#wanted) haunt reusing
Trade's scene and its trade-back, and the Drake scene a filler stepped
down from Altaria.

## Worked example: Lilycove harbour

**Tags.** Region Hoenn; themes Water and Flying; not elite; no hometown;
activities sightsee and relax; setting public; capacity 1; quest [Walk
with me, by sea](#by-sea). Map `LilycoveCity_Harbor`, the harbour and
its berth in one, 24 tiles wide and 15 high. The walkway is the strip at
y 11 to 14 along the south, with the gangway running north from the
attendant at (8, 10) to the ship's object at (8, 9), where the water
begins. By day the berth holds the S.S. Aqua, whose next stop from
Lilycove is Olivine (Johto); by night it holds the S.S. Tidal, whose
next stop is Seven Island (Sevii) ([S.S.
ferries](ss-ferries.md#at-a-dock-port)). The standing tile is (13, 11),
five columns east of the gangway, with the buddy at (14, 11), clear of
the gangway column and of the boarding walk. Both tiles are free of
collision and of the map's objects: the attendant at (8, 10), the sailor
at (3, 13), and the departure board at (9, 10). The wrong exits are the
harbour's two doors, the warps at (11, 14) and (12, 14) to Lilycove
City.

**Quest.** "I'm catching the next boat out. Come along?" An invitation,
which reads true from a trainer on shore leave and from one heading home
([design rule 1](#design-rules)). The haunt authors the by-sea proposal
and the done line:

| Line | Text |
| --- | --- |
| Quest line | "I'm catching the next boat out. Come along?" |
| Done line | "Here we are! Thanks for the company. Go on, have a look around." |

The walk ends at whichever port the boarded ship reaches next, so the
player lands in Johto with a friend beside them by day, or in the Sevii
Islands by night. It is offered only while a ship in service is at the
berth and the player holds the S.S. Ticket ([design rule
5](#design-rules), [service](ss-ferries.md#service)); otherwise the talk
is the greeting, `QUIRK`, and `BYE`, and the claim bit stays clear.
While a Johto start's maiden voyage is pending, the Aqua is not in
service and does not berth here at all, so the harbour offers nothing by
day; the Tidal, always in service, comes in at night. While a walk
lasts, the attendant boards the player with no menu: every Lilycove
charter is shut. The harbour's buildings, the Aqua's and Tidal's decks,
and the story's own scenes at the dock are untouched, and the lines say
nothing of any of them ([design rule 2](#design-rules)).

**Who's likely, and why.** Scores at 5 badges (world progress 50;
placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Misty | 4 (Starmie, Water) | 2 (Field marshal) | 0 (rising) | 6 | 36 |
| Brock | 2 (Aerodactyl, Flying) | 2 (Field marshal) | 0 (rising) | 4 | 16 |
| Winona | 4 (Altaria, Flying) | 0 | 0 (rising) | 4 | 16 |
| Juan | 4 (Kingdra, Water) | 0 | 0 (rising) | 4 | 16 |
| Drake | 4 (Salamence, Flying) | 0 | 0 (rising) | 4 | 16 |
| Roxanne | 0 | 2 (Turtle) | 0 (rising) | 2 | 4 |
| Sidney | 2 (Sharpedo, Water) | 0 | 0 (rising) | 2 | 4 |
| Will | 4 (Xatu, Flying) | 2 (Field marshal) | 0 (rising) | 6 | out of reach |

Water and Flying pull hardest. Glacia and Wallace, whose Water aces fit,
and Lance, whose Dragonite flies, are aloof, and a public haunt never
draws them ([candidates](#candidates)); Steven is aloof too, and Tate &
Liza are never placed. Will's TR of 81 is more than 30 above the
player's 50, so he is out of reach until 6 badges. No Hoenn Gym is next
door to the harbour. The harbour is open on 16% to 19% of days
([days](#days-badges-and-placement)); on its open days:

- **Juan** and **Winona** trade the lead from a new save through 17
  badges: through 4 badges Juan holds it on 36% to 41% and Winona on 37%
  to 41%, and after that Juan on 18% to 30% and Winona on 16% to 28%.
- **Roxanne** takes 10% to 17% through 4 badges and 3% to 7% after,
  **Misty** 4% to 7% and then 8% to 15%, and **Brock** 3% to 6% and then
  5% to 8%.
- **Drake** joins at 5 badges, once within reach, with 15% to 22%,
  **Sidney** at 5 with 4% to 12%, and **Will** at 6 with 9% to 17%.
- Winona, Drake, Roxanne, and Sidney are face-only, with no walking
  frames, so they give `QUIRK` here until their sheets are drawn, as
  Drake does at Union Cave; placement and the shares above don't change.

The scenes below follow one save.

**Scene 1: Juan, by day to Olivine** (2 badges, world progress 20, day
15). The harbour is open, and its draw falls on Juan (16 of 20). His TR
is 31, so his fame threshold, `min(80, 31 - 10) = 21`, is above the
player's TR 20, and he introduces himself. The voyage is long over and
the player holds the Ticket. The S.S. Aqua is at the berth:

```text
JUAN: I am JUAN. It was I who taught WALLACE all he knows.    MEET
JUAN: Ahem. May I have your attention?                        ASK
JUAN: I'm catching the next boat out. Come along?             quest line
> Yes
JUAN: Magnificent! Such grace in your answer.                 YES
```

Juan follows the player along the walkway. Near the doors the player has
second thoughts and heads for Lilycove City:

```text
Giving up on the walk?                                        system line
> No
```

The player is stepped back a tile and walks on, to the attendant. With
no charter menu, she says "Welcome aboard the S.S. Aqua, next stop
Olivine.", and both walk aboard. The Aqua casts off, and six hours later
it arrives. Stepping off at Olivine ends the walk:

```text
JUAN: Here we are! Thanks for the company. Go on, have a look done line
      around.
JUAN: Bravo! Truly, that was a work of art!                   PRAISE
JUAN: Accept this MYSTIC WATER, a token of my appreciation.   GIFT
JUAN: Farewell! Go forth with elegance!                       BYE
```

MYSTIC WATER is the first entry of his
[pool](notable-haunt-reward-pools.md#juan), and the quest makes him Met
(10 points). The player is in Johto, free to look around or sail
straight back; Juan is back on the walkway.

**Scene 2: Winona, a talk without a walk** (3 badges, world progress 30,
day 25). The harbour is open, and its draw falls on Winona (16 of 32).
Her TR is 30, so her fame threshold, `min(80, 30 - 10) = 20`, is at or
below the player's TR 30: she has heard of them. Her sheet is face-only,
so the walk can't start, and the haunt behaves as if its quest were
completed for the talk: the greeting, `QUIRK`, and `BYE`, with the claim
bit clear. Her buddy, ALTARIA, is SWABLU at member level 19:

```text
WINONA: You are {PLAYER}? Word of you has travelled far.      HEARD
WINONA: SWABLU hums when it's happy. Listen closely sometime. QUIRK
WINONA: Farewell. May you soar ever higher.                   BYE
```

No walk is proposed when it can't be done ([design rule
5](#design-rules)). When Winona's sheet is drawn, the same placement
will offer the walk, with the claim bit still clear.

**Scene 3: Misty, by night to Seven Island** (6 badges, world progress
60, day 146). The harbour is open, and its draw falls on Misty (36 of
76). The player beat her at Cerulean, so she is Met. It is night, and
the S.S. Tidal is at the berth:

```text
MISTY: Oh, it's you again. Fine, I guess I'm getting used to  AGAIN
       you.
MISTY: Okay, listen up!                                       ASK
MISTY: I'm catching the next boat out. Come along?            quest line
> Yes
MISTY: Now that's what I like to hear!                        YES
```

The attendant says "Welcome aboard the S.S. Tidal, next stop Seven
Island.", and both walk aboard. Once the Tidal casts off, the player
talks to Misty, who offers her cabin: "Sleep until we reach Seven
Island?" They sleep. The leg takes six hours and crosses midnight, but
aboard the day stays the boarding day, and the saved placement holds
Misty until the walk ends, so she stays beside the player. Stepping off
at Seven Island ends the walk. Her buddy, GOLDUCK, is PSYDUCK at member
level 26:

```text
MISTY: Here we are! Thanks for the company. Go on, have a     done line
       look around.
MISTY: Wow, not bad! You'd almost make a decent Water         PRAISE
       trainer!
MISTY: Take this MYSTIC WATER! Don't say I never gave you     GIFT
       anything!
MISTY: See ya! ...PSYDUCK, get back in your ball! Not again!  BYE
Registered MISTY's number in the POKéGEAR.                    system line
```

MYSTIC WATER is the first entry of her
[pool](notable-haunt-reward-pools.md#misty), and the quest adds 10
points (10 + 10 = 20), which crosses the Friend threshold, so she hands
over her number. The player is in the Sevii Islands.

**What this example shows.** A harbour is the one place that can send
the player abroad, and the quest does it with a friend beside them. The
ship decides the destination: the Aqua goes to Johto by day, the Tidal
to the Sevii Islands by night. The ask is made only when it can be done,
so a trainer without walking frames, or a player without a Ticket or a
ship in service, hears only `QUIRK`, and the wrong exit, the harbour's
two doors, asks "Giving up on the walk?" before it lets the player go.
Winona and Juan, then Drake and Misty as they come within reach, are the
harbour's regulars, with Roxanne and Brock in the gaps.

## Worked example: Shoal Cave

**Tags.** Region Hoenn; themes Ice and Water; not elite; no hometown;
activity train; setting remote; capacity 1; quest One on one. Map
`ShoalCave_LowTideEntranceRoom`, the cave's entrance room, 35 tiles wide
and 35 high, the one map the catalog lists. High tide is not a second
map but a layout swap on this one (`setmaplayoutindex`, set when the map
loads): the map named `ShoalCave_HighTideEntranceRoom` has no objects
and no warps, so it holds no haunt. The south door at (20, 30) leads to
Route 125, and three warps, at (19, 5), (6, 2), and (27, 2), go on to
the inner room. The Shell Bell's expert stands at (18, 15) and an item
ball at (30, 3). The standing tile is (18, 29), in the cave's south hall
(x 14 to 25), two steps from the door, with the buddy at (19, 29). Both
tiles are free of collision and of the map's objects and warps, and both
are dry and reached on foot from the door in both layouts: at high tide
the water takes the middle of the room and the part of the cave the door
opens on shrinks from 315 tiles to 181, but the south hall stays. The
haunt adds nothing to the expert, and its lines say nothing of the
cave's tides or its inner rooms ([design rule 2](#design-rules)). Shoal
Cave needs Surf, from Route 125: before the player has it, a trainer
drawn here is out of reach and meets nobody, as at the Seafoam Islands.

**Quest.** "Your best POKéMON against {ACE}. Up for it?" A cave of ice
and water is where a trainer comes to train, and a one-on-one bout is
what training asks for ([design rule 1](#design-rules)). The haunt
authors no done line and no loss line, so a win goes straight to
`PRAISE` and a loss uses `NOT_READY` ([One on one](#one-on-one)). The
cave's land and surfing tables exist only at low tide, so a quest that
needs a wild POKéMON, such as Catch me one or Wanted, would vanish and
return with the tide; One on one needs only one POKéMON of the player's
own, so it can be done at every tide ([design rule 5](#design-rules)).
The chosen POKéMON keeps its damage.

**Who's likely, and why.** Scores at 5 badges (world progress 50;
placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Misty | 4 (Starmie, Water) | 0 | 1 (rising) | 5 | 25 |
| Juan | 4 (Kingdra, Water) | 0 | 1 (rising) | 5 | 25 |
| Sidney | 2 (Sharpedo, Water) | 2 (Sweeper) | 1 (rising) | 5 | 25 |
| Giovanni | 0 | 2 (Brawler) | 1 (rising) | 3 | 9 |
| Bruno | 0 | 2 (Brawler) | 1 (rising) | 3 | 9 |
| Bugsy | 0 | 2 (Sweeper) | 1 (rising) | 3 | 9 |
| Brawly | 0 | 2 (Brawler) | 1 (rising) | 3 | 9 |
| Norman | 0 | 2 (Sweeper) | 1 (rising) | 3 | 9 |
| Drake | 0 | 2 (Sweeper) | 1 (rising) | 3 | 9 |
| Will | 2 (Slowbro, Water) | 0 | 1 (rising) | 3 | out of reach |

Training is the Brawler's and the Sweeper's activity, and the Water
theme pulls Misty, Juan, and Sidney (Sharpedo) to the top. Glacia and
Wallace, whose Walrein and Milotic fit the cave best, are aloof: it is
remote but not elite, so no aloof trainer is a candidate
([candidates](#candidates)). The cave is next door to Mossdeep, which
changes nothing, since Tate & Liza are never placed. Will's TR of 81 is
more than 30 above the player's 50, so he is out of reach until 6
badges. Norman is never placed for a player raised in his household, and
these examples assume a player who wasn't. The cave is open on 17% to
19% of days ([days](#days-badges-and-placement)); on its open days:

- **Juan** holds it most often through 4 badges: on 59% to 62% through 3
  badges, and on 46% at 4. Sootopolis is not next door to the cave.
- Through 3 badges **Norman** takes 17% to 24%, **Bugsy** 7% to 9%,
  **Brawly** 6% to 7%, **Misty** 1% to 5%, and **Giovanni** 1% to 4%.
- **Sidney** joins at 5 badges, once within reach, and from then on he
  and Juan trade the lead: Juan on 24% to 38% and Sidney on 21% to 30%.
- **Bruno** joins at 4 badges with 3% to 11%, **Drake** at 5 with 1% to
  8%, and **Will** at 6 with 1% to 6%. Over the same range **Norman**
  holds 9% to 15%, **Brawly** 2% to 12%, **Misty** 3% to 9%, **Bugsy**
  2% to 8%, and **Giovanni** 1% to 7%.

The scenes below each follow a different save.

**Scene 1: Juan, a bad match first** (2 badges, world progress 20, day
47, at high tide). The cave is open, and its draw falls on Juan (25 of
25): everyone else the cave could draw had gone elsewhere first. His TR
is 31, so his fame threshold, `min(80, 31 - 10) = 21`, is above the
player's TR 20, and he introduces himself. His lead ace, KINGDRA, is
HORSEA at Lv 20 (Seadra needs Lv 32); the player's cap is 20. The player
reaches him from Route 125 by the south door, over the dry hall. They
send a Lv 20 SQUIRTLE, which HORSEA resists, and lose:

```text
JUAN: I am JUAN. It was I who taught WALLACE all he knows.    MEET
JUAN: Ahem. May I have your attention?                        ASK
JUAN: Your best POKéMON against HORSEA. Up for it?            quest line
> Yes
JUAN: Magnificent! Such grace in your answer.                 YES
  (the choose-one screen; the player picks SQUIRTLE, which
   faints)
JUAN: Not yet. True artistry requires more polish.            NOT_READY
JUAN: Farewell! Go forth with elegance!                       BYE
```

The loss costs nothing but the fainted POKéMON's health: the claim bit
stays clear, and the next talk proposes again. The player picks a Lv 20
MAREEP with an Electric move, which HORSEA's Water takes double, and
wins:

```text
JUAN: Ah, hello again! Our paths cross gracefully.            AGAIN
  (proposal, yes, the pick, and the win)
JUAN: Bravo! Truly, that was a work of art!                   PRAISE
JUAN: Accept this MYSTIC WATER, a token of my appreciation.   GIFT
JUAN: Farewell! Go forth with elegance!                       BYE
```

MYSTIC WATER is the first entry of his
[pool](notable-haunt-reward-pools.md#juan), and the quest makes him Met
(10 points). A fainted pick comes back with 1 HP.

**Scene 2: Norman, a Normal lead** (4 badges, world progress 40, day 38,
at low tide). The cave is open, and its draw falls on Norman (9 of 65).
His TR is 61, so his fame threshold, `min(80, 61 - 10) = 51`, is above
the player's TR 40, and he introduces himself. His lead ace, SLAKING, is
VIGOROTH at Lv 30 (Slaking needs Lv 36), five levels over the player's
cap of 25. The player sends a Lv 25 GASTLY, whose Ghost moves a
Normal-type is immune to, and loses; the next pick, a Lv 25 MACHOP with
a Fighting move, which VIGOROTH takes double, wins:

```text
NORMAN: I'm NORMAN. A GYM LEADER, but a father first.         MEET
NORMAN: Ahem. Might I have a word?                            ASK
NORMAN: Your best POKéMON against VIGOROTH. Up for it?        quest line
> Yes
NORMAN: Thank you. I knew you had it in you.                  YES
  (the choose-one screen; the player picks GASTLY, which
   faints)
NORMAN: Not yet. Strength comes from steady effort.           NOT_READY
NORMAN: Take care. And keep training hard.                    BYE
NORMAN: Ah, hello again. I'm glad to see you back.            AGAIN
  (proposal, yes, the pick, and the win)
NORMAN: Well done! You've grown. I can see it.                PRAISE
NORMAN: Take this SILK SCARF. Use it wisely.                  GIFT
NORMAN: Take care. And keep training hard.                    BYE
```

SILK SCARF is the first entry of his
[pool](notable-haunt-reward-pools.md#norman), and he is Met (10 points).

**Scene 3: Sidney, a Dark lead** (8 badges, world progress 80, day 29,
at low tide). The cave is open, and its draw falls on Sidney (25 of 90).
At TR 92 his fame threshold, `min(80, 92 - 10) = 80`, is at or below the
player's TR 80, so he has heard of them. His lead ace is ABSOL, Lv 40;
the player's level cap at this progress is 35:

```text
SIDNEY: Hey, you're {PLAYER}? I've heard you're a blast!      HEARD
SIDNEY: Hey, hey, ooh, listen!                                ASK
SIDNEY: Your best POKéMON against ABSOL. Up for it?           quest line
> Yes
SIDNEY: That's good! Looking real good!                       YES
  (the choose-one screen; the player picks a Lv 35 MACHAMP
   with a Fighting move, which ABSOL's Dark typing takes
   double, and it wins)
SIDNEY: How do you like that? Eh, it was fun, so it's all     PRAISE
        good!
SIDNEY: Catch! One BLACK GLASSES for you. Don't mention it.   GIFT
SIDNEY: Later! Let's have another blast sometime!             BYE
```

BLACK GLASSES is the first entry of his
[pool](notable-haunt-reward-pools.md#sidney), and he is Met (10 points).
Had the pick lost, the line would have been "Nah, not yet. Come back
with more guts."

**What this example shows.** A cave of ice and water is a place to
train, so the ask is a bout: one POKéMON, one fight, and no framing
beyond the place. `{ACE}` names the lead before the pick, so the player
can choose the counter: Electric against HORSEA, Fighting against
VIGOROTH and ABSOL. The quest needs no wild POKéMON, so the tide, which
takes the cave's wild tables away at high water, changes nothing: the
stand and the way to it stay dry in both layouts. The cave belongs to
the Water trainers, with Juan at the front on a new save and Sidney
beside him from the fifth badge, and Mossdeep's own leaders never stand
here.

## Worked example: Hoenn Victory Road

**Tags.** Region Hoenn; themes Fighting, Dragon, and Steel; elite, gate TR
80; no hometown; activity train; setting remote; capacity 1; quest One on
one. Map `VictoryRoad_1F`, the road's ground floor, 46 tiles wide and 45
high, the one map the catalog lists. It has five warps: the south door at
(15, 40) and the north door at (39, 5), both to Ever Grande City, and
three down to B1F at (21, 32), (42, 38), and (9, 14). The standing tile is
(15, 36), in the passage (x 14 to 16, y 36 and 37) that leads down to the
south door, with the buddy at (16, 36). Both tiles are free of collision
and of the map's objects and triggers: the nearest are the trainer Albert
at (27, 34), twelve columns east, and the Wally who stands at the entrance
at (12, 25), as far to the north-west. That Wally and his two battle
triggers at (2, 23) and (3, 23) are the story's ([design rule
2](#design-rules)). The road needs Waterfall: before the player has it, a
trainer drawn here is out of reach and meets nobody, as at the Seafoam
Islands. Kanto has a Victory Road of its own and Courier names the haunt,
so the haunt's name is "HOENN VICTORY ROAD".

**Quest.** "Your best POKéMON against {ACE}. Up for it?" The road is
where the strongest trainers train, and a one-on-one bout is what
training asks for ([design rule 1](#design-rules)). The haunt authors no
done line and no loss line, so a win goes straight to `PRAISE` and a
loss uses `NOT_READY` ([One on one](#one-on-one)). The road opens only
from world progress 80, and every trainer drawn there is strong: the
player's level cap at world progress 80 is 35, and the lead aces run
from the low 30s up. The chosen POKéMON keeps its damage, and the
nearest Center is in Ever Grande City, a short walk from the south door.

**Who's likely, and why.** It is remote and elite, so the aloof may come
([candidates](#candidates)), but only one of them fits. Scores at 12
badges (world progress 100; placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Bugsy | 4 (Scizor, Steel) | 2 (Sweeper) | 1 (rising) | 7 | 49 |
| Bruno | 4 (Machamp, Fighting) | 2 (Brawler) | 0 (settled) | 6 | 36 |
| Brawly | 4 (Hariyama, Fighting) | 2 (Brawler) | 0 (settled) | 6 | 36 |
| Drake | 4 (Salamence, Dragon) | 2 (Sweeper) | 0 (settled) | 6 | 36 |
| Brock | 4 (Steelix, Steel) | 0 | 1 (rising) | 5 | 25 |
| Roxanne | 4 (Probopass, Steel) | 0 | 1 (rising) | 5 | 25 |
| Winona | 4 (Altaria, Dragon) | 0 | 1 (rising) | 5 | 25 |
| Juan | 4 (Kingdra, Dragon) | 0 | 1 (rising) | 5 | 25 |
| Steven | 4 (Metagross, Steel) | 0 | 0 (settled) | 4 | 16 |
| Misty | 2 (Kingdra, Dragon) | 0 | 1 (rising) | 3 | 9 |
| Norman | 0 | 2 (Sweeper) | 1 (rising) | 3 | 9 |
| Sidney | 0 | 2 (Sweeper) | 1 (rising) | 3 | 9 |
| Giovanni | 0 | 2 (Brawler) | 0 (settled) | 2 | 4 |
| Wattson | 2 (Magnezone, Steel) | 0 | 0 (settled) | 2 | 4 |
| Lance | 4 (Dragonite, Dragon) | 0 | 0 (settled) | 4 | out of reach |

Steven is the one aloof trainer the road can draw, with Metagross for
Steel. Wallace and Glacia never come: no ace of theirs is Fighting,
Dragon, or Steel. Lance, whose Dragonite fits, has a TR of 200, far more
than 30 above the player's 100, so he is out of reach. Tate & Liza are
never placed. Norman is never placed for a player raised in his
household, and these examples assume a player who wasn't. The road is
closed below 8 badges, and from then on it is open on 18% of days
([days](#days-badges-and-placement)); with fourteen trainers in the
pool, the draw is spread, and on its open days:

- Every trainer holds it on 17% or less of its open days.
- **Bugsy**, **Drake**, **Juan**, **Bruno**, and **Winona** each take 8%
  to 15%, and **Brawly** and **Roxanne** 9% to 17%.
- **Norman** and **Brock** take 3% to 5%, **Sidney** and **Wattson** 1%
  to 5%, and **Giovanni** and **Misty** 0% to 3%.
- **Steven** is within reach at 11 to 15 badges and again at 18 to 23,
  when his TR is no more than 30 above the player's, and holds it on 5%
  to 9% then. At 16, 17, and 24 badges his TR jumps out of reach.

The scenes below follow one save.

**Scene 1: the road shut** (7 badges, world progress 70, day 40). The
gate is world progress 80, one badge more, so the road is closed on
every day, day 40 included. Nobody stands in the passage.

**Scene 2: Bugsy, a bug against a rock** (8 badges, world progress 80,
day 51). The road is open, and its draw falls on Bugsy (49 of 209). The
player beat him at Azalea, so he is Met. His TR is 62 and his team level
31, so his lead ace, SCIZOR, is SCYTHER at Lv 31 (Scizor needs a trade
holding the right item, so it steps down); the player's cap is 35:

```text
BUGSY: Hi again! I'm starting to learn your habits. For       AGAIN
       research!
BUGSY: Oh! Hey, hey, wait a second!                           ASK
BUGSY: Your best POKéMON against SCYTHER. Up for it?          quest line
> Yes
BUGSY: Yes! Science thanks you! I do, too!                    YES
  (the choose-one screen; the player picks a Lv 35 GOLEM with
   a Rock move, which SCYTHER's Bug and Flying both take
   double, and it wins)
BUGSY: Wow! That was amazing! Can I write it down?            PRAISE
BUGSY: Take this SILVER POWDER! I found it during my          GIFT
       research.
BUGSY: Bye! If you spot a rare bug, tell me first!            BYE
Registered BUGSY's number in the POKéGEAR.                    system line
```

SILVER POWDER is the first entry of his
[pool](notable-haunt-reward-pools.md#bugsy), and with the badge's 10 the
quest takes him to 20, a Friend.

**Scene 3: Steven, a bad match first** (12 badges, world progress 100,
day 330). The road is open, and its draw falls on Steven (16 of 185). He
is aloof, so only an elite remote haunt draws him. At TR 123 his fame
threshold is capped at 80, which the player's TR 100 meets, so he has
heard of them. His lead ace, METAGROSS, is Lv 52, nine above the
player's cap of 43. The player sends a Lv 43 Psychic-type, which
METAGROSS's Steel and Psychic typing both resist, and loses:

```text
STEVEN: You're {PLAYER}? I've heard of you! Like a rare gem!  HEARD
STEVEN: Oh, pardon me. Something just occurred to me.         ASK
STEVEN: Your best POKéMON against METAGROSS. Up for it?       quest line
> Yes
STEVEN: Splendid. I'm glad you're in.                         YES
  (the choose-one screen; the player's Psychic-type faints)
STEVEN: Not yet. Give it more time, then come find me.        NOT_READY
STEVEN: I'll see you around. Take care.                       BYE
```

The loss costs nothing but the fainted POKéMON's health: the claim bit
stays clear, and the next talk proposes again. The player picks a Lv 43
POKéMON with a Ground move, which METAGROSS's Steel takes double, and
wins:

```text
STEVEN: Oh, hello again! Good to see you back.                AGAIN
  (proposal, yes, the pick, and the win)
STEVEN: Impressive. You and your POKéMON really shine.        PRAISE
STEVEN: Take this HARD STONE. Think of it as a token of       GIFT
        friendship.
STEVEN: I'll see you around. Take care.                       BYE
```

HARD STONE is the first entry of his
[pool](notable-haunt-reward-pools.md#steven), and he is Met (10 points).

**What this example shows.** An elite remote haunt is the only place in
Hoenn where Steven stands in the open, and the gate keeps the road from
a player who isn't ready for it: below 8 badges it is shut on every day.
One on one needs no framing: the cap puts the player's best in the mid
30s against aces at the low 30s and up, so a wrong pick loses and a
counter wins, and `{ACE}` names the lead before the pick so the player
can choose. The road belongs to the fighters, dragons, and steel users,
with no trainer holding more than a sixth of its open days, and its
aloof guest comes only when his TR is in reach.

## Worked example: Battle Frontier

**Tags.** Region Hoenn; no theme types; elite, gate TR 80; no hometown;
activities train and study (trainers come to the Frontier to test
themselves and to watch the others); setting public; capacity 1; quest
Swap battle. Map `BattleFrontier_OutsideWest`, the Frontier's western
grounds, 56 tiles wide and 72 high, the one map the catalog lists; its
east edge meets `BattleFrontier_OutsideEast`, which the haunt doesn't
use. The player arrives by ship at the quay in the south, where the S.S.
Tidal's object stands at (20, 70) and the ferry attendant at (19, 68),
and walks through the Reception Gate (the warps at (26, 65) and (26,
61)) onto the causeway that runs north between the water. The standing
tile is (27, 56), on the causeway five rows north of the gate, with the
buddy at (28, 56); the causeway is five tiles wide there (x 24 to 28), so
its three west columns stay open. Both tiles are free of collision and of
the map's objects, warps, and signs: the nearest person is a man at (23,
47), nine rows up, and the facilities' doors, the Battle Dome's at (19,
17), the Battle Factory's at (11, 38), and the Battle Pike's at (42,
27), are far off. The Frontier's own lounges, shops, and facilities are
the story's, and the haunt's lines say nothing of them ([design rule
2](#design-rules)). The Frontier is reached only by the Lilycove
charter, which the attendant offers once Scott's invitation has been
given, after Hoenn's League. A player at TR 80 who hasn't been invited
can't reach it, and a trainer drawn here is out of reach and meets
nobody, as at the Seafoam Islands.

**Quest.** "One POKéMON each. Pick your best?" The Battle Factory's
rental battles are the Frontier's own game, so a twist where the two
sides trade POKéMON is the place's: the player fights with the trainer's
signature ace, and the trainer with a copy of the player's pick ([design
rule 1](#design-rules), [design rule 5](#design-rules)). It is a stunt
any trainer might pull, strong or weak, and it can always be done: every
player has a POKéMON to pick, and nothing can be lost. The haunt uses
the [Swap battle](#swap-battle) default lines:

| Line | Text |
| --- | --- |
| Quest line | "One POKéMON each. Pick your best?" |
| Reveal | "Here's the twist: you take {ACE}, and I'll take yours!" |
| Done line | "You made it listen. Not bad at all." |
| Loss line | "It had a mind of its own. Try again?" |

**Who's likely, and why.** The Frontier is public, so no aloof trainer
is a candidate, however high the gate. With no theme, only the
activities score. Scores at 8 badges (world progress 80; placeholder
weights):

| Trainer | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: |
| Brock | 2 (Field marshal) | 1 (rising) | 3 | 9 |
| Misty | 2 (Field marshal) | 1 (rising) | 3 | 9 |
| Giovanni | 2 (Brawler) | 1 (rising) | 3 | 9 |
| Blue | 2 (Tactician) | 1 (rising) | 3 | 9 |
| Bugsy | 2 (Sweeper) | 1 (rising) | 3 | 9 |
| Will | 2 (Field marshal) | 1 (rising) | 3 | 9 |
| Brawly | 2 (Brawler) | 1 (rising) | 3 | 9 |
| Wattson | 2 (Bomber) | 1 (rising) | 3 | 9 |
| Norman | 2 (Sweeper) | 1 (rising) | 3 | 9 |
| Sidney | 2 (Sweeper) | 1 (rising) | 3 | 9 |
| Drake | 2 (Sweeper) | 1 (rising) | 3 | 9 |
| Bruno | 2 (Brawler) | 0 (settled) | 2 | 4 |

Training is the Brawler's and the Sweeper's activity, study is the Field
marshal's, the Bomber's, and the Tactician's, and a rising trainer
trains too, so nearly everyone scores alike and the draw is nearly flat.
Steven and Lance are aloof, and a public haunt never draws them
([candidates](#candidates)); Tate & Liza are never placed. Norman is
never placed for a player raised in his household, and these examples
assume a player who wasn't; Wattson's Mauville haunts are not next door
to the Frontier. The Frontier is closed below 8 badges, and from then on
it is open on 15% of days ([days](#days-badges-and-placement)); on its
open days:

- **Norman** and **Sidney** trade the lead from 8 badges on: Norman
  holds it on 14% to 20% and Sidney on 7% to 18%.
- **Blue** holds it on 10% to 15%.
- **Bugsy**, **Drake**, **Wattson**, **Bruno**, and **Brawly** take 4%
  to 14%, and **Giovanni**, **Brock**, **Misty**, and **Will** 1% to 9%.

The scenes below follow one save.

**Scene 1: the Frontier shut** (7 badges, world progress 70, day 63).
The gate is world progress 80, one badge more, so the Frontier is closed
on every day, day 63 included. Nobody stands on the causeway. From 8
badges the haunt opens on some days, and on those days a player who has
no invitation and so no charter still can't reach it.

**Scene 2: Norman, a drowsy ace** (8 badges, world progress 80, day 96).
The Frontier is open, the player has Scott's invitation, and the draw
falls on Norman (9 of 67). At TR 95 his fame threshold is capped at 80,
which the player's TR 80 meets, so he has heard of them. His team level is
41, and `{ACE}` says SLAKING, Lv 41. The player's level cap at TR 80 is
35, so it stands six levels above the cap and may disobey, and its ability
is Truant, so it loafs every other turn besides:

```text
NORMAN: So you're {PLAYER}. I've heard a lot about you.       HEARD
NORMAN: Ahem. Might I have a word?                            ASK
NORMAN: One POKéMON each. Pick your best?                     quest line
> Yes
NORMAN: Thank you. I knew you had it in you.                  YES
  (the choose-one screen; the player picks their strongest,
   Lv 35)
NORMAN: Here's the twist: you take SLAKING, and I'll take     reveal
        yours!
  (SLAKING loafs around twice, and the copy wins)
NORMAN: It had a mind of its own. Try again?                  loss line
NORMAN: Take care. And keep training hard.                    BYE
```

A loss costs nothing: the claim bit stays clear, and the next talk
proposes again. Knowing the twist now, the player picks a Lv 31 POKéMON
that SLAKING outclasses, a frail one with no Rock or Steel type to blunt
its Normal moves, and wins despite one more loafing turn:

```text
NORMAN: Ah, hello again. I'm glad to see you back.            AGAIN
  (proposal, yes, the pick, the reveal, and the battle)
NORMAN: You made it listen. Not bad at all.                   done line
NORMAN: Well done! You've grown. I can see it.                PRAISE
NORMAN: Take this SILK SCARF. Use it wisely.                  GIFT
NORMAN: Take care. And keep training hard.                    BYE
```

SILK SCARF is the first entry of his
[pool](notable-haunt-reward-pools.md#norman). The win is the quest
(+10), and the loss added nothing: he is Met.

**Scene 3: Sidney, a drill that obeys** (16 badges, world progress 120,
day 111). The Frontier is open, and its draw falls on Sidney (9 of 48).
At TR 102 his fame threshold, `min(80, 102 - 10) = 80`, is at or below
the player's TR 120: he has heard of them. His team level is 43, and
`{ACE}` says ABSOL, Lv 43, which is under the player's cap of 50 and
always obeys:

```text
SIDNEY: Hey, you're {PLAYER}? I've heard you're a blast!      HEARD
SIDNEY: Hey, hey, ooh, listen!                                ASK
SIDNEY: One POKéMON each. Pick your best?                     quest line
> Yes
SIDNEY: That's good! Looking real good!                       YES
  (the choose-one screen; the player picks their strongest,
   Lv 50)
SIDNEY: Here's the twist: you take ABSOL, and I'll take       reveal
        yours!
  (a singles battle: the player's ABSOL against a copy of
   their own pick; the player wins)
SIDNEY: You made it listen. Not bad at all.                   done line
SIDNEY: How do you like that? Eh, it was fun, so it's all     PRAISE
        good!
SIDNEY: Catch! One BLACK GLASSES for you. Don't mention it.   GIFT
SIDNEY: Later! Let's have another blast sometime!             BYE
```

The real party comes back untouched, and the player gains no experience.
BLACK GLASSES is the first entry of his
[pool](notable-haunt-reward-pools.md#sidney), and he is Met (10 points).

**What this example shows.** The Frontier's own game is rental battles,
so a swap, where the player's own best is turned against them, is the
place's twist: a stunt, not a test, and free to retry. The same quest is
a real puzzle with Norman and an easy win with Sidney, because the ace
obeys only up to the player's cap: Norman's SLAKING is six levels over
it, Sidney's ABSOL seven under. No aloof trainer goes to a public haunt,
however elite, so the Frontier is the sparring ground of Norman, Sidney,
Blue, and the rest of the trainers who train. And it is out of reach to
anyone Scott hasn't invited: the gate opens the haunt at 8 badges, but
the Lilycove charter opens the way.

## Worked example: Ember Spa

**Tags.** Region Sevii (which counts as Kanto, so the spa draws Kanto's
trainers and the travellers: [candidates](#candidates)); themes Fire and
Rock; not elite; no hometown; activities relax and sightsee (trainers come
to soak in the hot spring and to look round its cave); setting public;
capacity 1; quest Egg sitting. Map `OneIsland_KindleRoad_EmberSpa_Frlg`,
the spa's cave off Kindle Road, 27 by 39 tiles, with one warp, at (13,
36), onto Kindle Road's spa door at (15, 58). A passage one tile wide runs
north from the door into the cave's halls, and off the hall at (13, 10)
lies the spring room, five tiles wide on rows 11 to 14, with the spa's
heal trigger at (13, 13). The standing tile is (14, 14), in the room's
bottom row, and the buddy stands beside it at (15, 14), in the corner.
Both tiles are free of collision and of the map's objects, warps, and
triggers: the old man at (11, 13) sits three columns west, the balding man
at (15, 11) three rows above the buddy, and the heal trigger one tile up
and to the left of the standing tile, where the player still steps freely.
The room is a dead end and the pair stand in its corner, so the spring,
the room's two people, and the halls beyond, with the Rock Smash man at
(10, 5), all stay in reach. The spa's own heal and the Rock Smash man's
gift are its story's and its service's, and the haunt's lines never speak
of them ([design rule 2](#design-rules)).

**Reaching it.** One Island is a Seagallop trip from Vermilion's dock,
which asks for no ticket and no badge
([ferry](sevii-exploration-map-port.md#ferry-and-recovery)), or a ride on
the S.S. Anne, which calls there with the S.S. Ticket once she is in
service ([service](ss-ferries.md#service)). The spa then needs Surf: the
strip of Kindle Road beside One Island's east edge and the trail that
climbs to the spa door are separate pockets, so the player crosses the
water between them and walks the trail north, some 65 rows, to the door at
(15, 58). Before the player has Surf, a trainer drawn here is out of reach
and meets nobody, as at the Seafoam Islands.

**Quest.** A trainer soaking in a hot spring asks the player to hold on to
an egg: a favour of trust, in a place of warmth and rest, where an egg is
a thing to keep warm. The haunt uses the [Egg sitting](#egg-sitting)
proposal, "Could you hold on to this egg for a while?", which mentions no
hatching and no keeping and needs no line of its own. Egg sitting asks a
favour by design, so every trainer the spa can draw can voice it ([design
rule 1](#design-rules)), and it can be done whenever the spa is open: the
egg goes to the party, or to the PC when the party is full ([design rule
5](#design-rules)).

**Who's likely, and why.** Scores at 3 badges (world progress 30):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Giovanni | 4 (Rhyperior, Rock) | 0 | 1 (settled) | 5 | 25 |
| Brock | 2 (Aerodactyl, Rock) | 2 (Field marshal) | 0 (rising) | 4 | 16 |
| Blaine | 4 (Magmortar, Fire) | 0 | 0 (rising) | 4 | 16 |
| Misty | 0 | 2 (Field marshal) | 1 (settled) | 3 | 9 |
| Blue | 2 (Arcanine, Fire) | 0 | 0 (rising) | 2 | 4 |
| Will | 0 | 2 (Field marshal) | 0 (rising) | 2 | out of reach |

Fire and Rock pull Blaine (Magmortar) and Giovanni (Rhyperior) on their
signature POKéMON, and Brock (Aerodactyl) and Blue (Arcanine) on a second
ace. Sightsee is the Field marshal's, so Brock, Misty, and Will add 2, and
a settled trainer adds 1 more. Steven would score 5, but he, Lance,
Glacia, and Wallace are aloof, and a public haunt never draws one
([candidates](#candidates)); Tate & Liza are never placed. Blaine's TR is
37 on a new save and 43 at 1 badge, more than 30 above the player's 0 and
10, so he is out of reach until 2 badges, and Will's TR 67 is more than 30
above the player's 30, so he is out of reach until 6. The spa is open on
about 24% of days ([days](#days-badges-and-placement)), two of the
islands' eight haunts a day, and the islands fill last: most of Kanto's,
Johto's, and Hoenn's trainers are seated elsewhere by then. On its open
days:

- With Blaine out of reach, **Blue** holds it on 29% to 38% of its open
  days through 1 badge, **Giovanni** on 13% to 16%, **Brock** on 2% to 5%,
  and **Misty** on 1%, and the rest it stands empty: on 54% of its open
  days on a new save, and on 39% at 1 badge.
- **Blaine** joins at 2 badges, once within reach, and from then on holds
  it most often: on 59% to 69% through 5 badges, and on 46% to 57% after.
- **Giovanni** takes 11% to 23% of its open days from 2 badges, **Blue**
  10% to 15%, **Brock** 3% to 9%, and **Misty** 1% to 4%. **Will** joins
  at 6 badges, once within reach, with 3% to 6%.
- On 1% to 4% of its open days the spa stands empty from 2 badges on, when
  everyone drawable was drawn elsewhere first.

**The eggs.** Each trainer's egg is their highest-numbered filler slot,
walked back to what breeding would give ([the egg](#the-egg)):

| Trainer | Filler slot | Egg | Egg cycles | Steps to hatch | Egg move from the pool |
| --- | --- | --- | ---: | ---: | --- |
| Blaine | 6, Flareon | EEVEE | 35 | about 9,200 | none: no move in his pool is an Eevee egg move |
| Giovanni | 5, Marowak | CUBONE | 20 | about 5,400 | none: no move in his pool is a Cubone egg move |
| Misty | 5, Lapras | LAPRAS | 40 | about 10,500 | DRAGON DANCE (her pool's first Lapras egg move) |

Blaine's slot 6 is a filler, Flareon, so his egg is its line's base,
Eevee. Giovanni's slot 6 is Nidoking, an ace, and Misty's is Kingdra, so
each takes slot 5. Lapras has no earlier stage, so Misty's egg is LAPRAS
itself. The scenes below follow one save.

**Scene 1: Blaine, an egg in the cave** (2 badges, world progress 20, day
3). The spa is open, and its draw falls on Blaine (16 of 16): every other
trainer who suits it is seated elsewhere, so Blaine's 16 is the whole
pool. His TR is 49, so his fame threshold, `min(80, 49 - 10) = 39`, is
above the player's TR 20 (world progress), and he introduces himself:

```text
BLAINE: Hah! I am BLAINE! Quizmaster and red-hot Fire         MEET
        trainer!
BLAINE: Hey, kid, hear me out.                                ASK
BLAINE: Could you hold on to this egg for a while?            quest line
> Yes
BLAINE: Hah! Now you're talking! Hah!                         YES
{PLAYER} received an EGG.                                     system line
BLAINE: Hah! Better have BURN HEAL next time!                 BYE
```

The claim bit is set, with no reward and no friendship yet: both wait for
the hatching. Blaine now has an outstanding egg, an EEVEE with no move
from his pool, and the spa's follow-up bit is set, so this meeting never
asks after it. He is a Stranger still, and talking to him again today is
`AGAIN`, `QUIRK` ("What burns hot but never melts? My fighting spirit!
Hah!"), and `BYE`.

**Scene 2: the hatching** (3 badges, world progress 30, day 12). The
player has walked about 9,300 steps with the egg in the party, and it has
hatched into EEVEE, Lv 1. Blaine holds the spa again (16 of 20), a new
placement, with only Blue's 4 left beside him. The hatched follow-up takes
the place of the proposal. He introduced himself in Scene 1, so he greets
with `AGAIN`:

```text
BLAINE: Hah! Back again! You're getting to be a familiar      AGAIN
        face!
BLAINE: Still holding on to my egg?                           follow-up
BLAINE: It hatched?! ...It's already attached to you. Keep    hatched
        it. It belongs with you now.
BLAINE: Hah! You've got fire! Now that's hot stuff!           PRAISE
BLAINE: Your prize for a correct answer: BURN HEAL! Hah!      GIFT
BLAINE: Hah! Better have BURN HEAL next time!                 BYE
```

This is the first line that says the player keeps the hatchling. BURN HEAL
is the first entry of his [pool](notable-haunt-reward-pools.md#blaine),
and the quest makes him Met (10 points). The follow-up never touched the
claim bit, so the spa's own quest is still open: the next talk proposes
another egg, his second.

**Scene 3: Misty, an egg with no room** (4 badges, world progress 40, day
235). Misty holds the spa (9 of 13), with only Blue's 4 beside her. She is
Met, and her buddy at 4 badges, where her TR is 34, is PSYDUCK. The
player's party is full:

```text
MISTY: Oh, it's you again. Fine, I guess I'm getting used to  AGAIN
       you.
MISTY: Okay, listen up!                                       ASK
MISTY: Could you hold on to this egg for a while?             quest line
> Yes
MISTY: Now that's what I like to hear!                        YES
{PLAYER} received an EGG.                                     system line
There's no room in the party. The EGG was sent to the PC.     system line
MISTY: See ya! ...PSYDUCK, get back in your ball! Not again!  BYE
```

The egg is a LAPRAS that knows DRAGON DANCE, and it sits in a box. A boxed
egg doesn't progress, so it hatches only after the player moves it into
the party and walks about 10,500 steps. Misty's outstanding bit is set,
and talking to her again today is `AGAIN`, `QUIRK` ("Just keep Bug POKéMON
away from me. Seriously. Ugh!"), and `BYE`. Her next placement anywhere
asks "Still holding on to my egg?" first.

**What this example shows.** The ask suits the place: in a hot spring,
holding an egg is a small favour of trust, not a test. Egg sitting spans
meetings, so the egg is given on one day and settled on another, wherever
the trainer is placed, and a full party only moves the egg to the PC. The
trainer's touch is small: Misty's LAPRAS knows DRAGON DANCE, and Blaine's
EEVEE no move at all. And the draw follows the islands' place in the fill:
Blaine, who suits the spa best, is out of reach until 2 badges, so before
then the spa is often empty and otherwise mostly Blue's and Giovanni's;
from 2 badges it is Blaine's, and the others take what is left.

## Worked example: Treasure Beach

**Tags.** Region Sevii; themes Water and Ground; not elite; no hometown;
activities sightsee and relax (trainers come to comb the sand and to look
out to sea); setting remote; capacity 1; quest Lost something. Map
`OneIsland_TreasureBeach_Frlg`, 24 by 40 tiles, an open beach with no
warps. Its one edge, the north edge, meets One Island across open water,
and the sand runs from y 18 to y 34 and from about x 3 to x 19, one pocket
from the north tip to the south end. The standing tile is (10, 22), on the
sand four rows below the north tip, with the buddy beside it at (11, 22).
Both tiles are free of collision and of the map's objects: the nearest
object is the boy who wanders round (13, 20), three columns east and two
rows up from the standing tile, and the swimmer at (8, 11) stays in the
water, eleven rows north. The beach holds eight hidden items (STARDUST,
PEARL, BIG PEARL, ULTRA BALL, and STAR PIECE), the nearest a STARDUST at
(8, 20), two columns west and two rows up. None is a lost spot, and the
haunt's lines never speak of them.

**Reaching it.** Treasure Beach needs Surf: it has no warps, and its north
edge is water, so the player sails to One Island as for the [Ember
Spa](#worked-example-ember-spa), surfs south from One Island's south shore
across open water, and comes ashore at the north tip. Before the player
has Surf, a trainer drawn here is out of reach and meets nobody, as at the
Seafoam Islands.

**Lost spots**, in authored order, each checked against the map's
collision:

| # | Spot | Tile | Found from | Hint |
| ---: | --- | --- | --- | --- |
| 0 | The sand at the beach's north tip, where the player comes ashore | (9, 18), walkable | (8, 18), (10, 18), or (9, 19) | "at the north tip" |
| 1 | The sand at the foot of the big rocks on the east side | (17, 26), walkable | (16, 26) or (17, 25) | "by the big rocks" |
| 2 | The sand at the south end, in its cove | (12, 34), walkable | (11, 34) or (12, 33) | "at the south end" |

The active spot is the placed trainer's catalog position mod 3 ([Lost
something](#lost-something)): Brock (position 0) and Lorelei (9) look at
the north tip, Misty (1), Giovanni (7), and Will (22) by the big rocks,
and Drake (35) at the south end.

**Quest.** The haunt authors:

| Line | Text |
| --- | --- |
| Quest line | "Something valuable went missing around here, {HINT}. Find it?" |
| Done line | "That's it. I must have dropped it combing the sand." |

It is a small favour any trainer might ask, strong or weak, and it walks
the player along a quiet shore with no battle ([design rule
1](#design-rules)). `YES` gives the trainer's `YES` and `BYE` and arms the
active spot; facing it and pressing A finds the keepsake; the next talk is
the greeting, the done line, `PRAISE`, the next pool entry through `GIFT`,
and `BYE`, worth +10 friendship. The Dowsing Machine beeps near the active
spot as it does near a hidden item, and the beach's eight hidden items
make it beep along the whole sand.

**Who's likely, and why.** Scores at 5 badges (world progress 50):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Brock | 4 (Steelix, Ground) | 2 (Field marshal) | 0 (rising) | 6 | 36 |
| Misty | 4 (Starmie, Water) | 2 (Field marshal) | 0 (rising) | 6 | 36 |
| Giovanni | 4 (Rhyperior, Ground) | 0 | 0 (rising) | 4 | 16 |
| Lorelei | 4 (Lapras, Water) | 0 | 0 (rising) | 4 | 16 |
| Drake | 2 (Flygon, Ground) | 0 | 0 (rising) | 2 | 4 |
| Will | 2 (Slowbro, Water) | 2 (Field marshal) | 0 (rising) | 4 | out of reach |

Water and Ground pull Brock (Steelix), Giovanni (Rhyperior), Misty
(Starmie), and Lorelei (Lapras) on their signature POKéMON, and Drake
(Flygon) and Will (Slowbro) on a second ace. Sightsee is the Field
marshal's, so Brock, Misty, and Will add 2. Glacia and Wallace would score
6, but they are aloof, and the beach is remote but not elite, so no aloof
trainer is a candidate ([candidates](#candidates)); Tate & Liza are never
placed. Lorelei's TR 77 and Drake's 79 are within reach of the player's
50, but at 4 badges, with the player's 40, they are more than 30 above it,
and Will's TR 81 keeps him out until 6. Misty and Brock weigh most, but
they fit the Kanto, Johto, and Hoenn haunts that fill before the islands
as well, and are nearly always seated at one of them first. The beach is
open on about 26% of days ([days](#days-badges-and-placement)), two of the
islands' eight haunts a day; on its open days:

- Through 4 badges the beach is mostly empty: on 84% of its open days on a
  new save, 75% to 78% from 1 to 3 badges, and 60% at 4. **Giovanni**
  holds it on 12% on a new save and 15% to 24% from 1 to 4 badges, with
  **Brock** on 2% to 12% and **Misty** on 1% to 4%.
- **Lorelei** joins at 5 badges, once within reach, and from then on holds
  it most often, on 34% to 49%. **Giovanni** takes 11% to 21%, **Brock**
  9% to 14%, and **Drake**, who joins at 5 badges too, 9% to 14%, with
  **Misty** on 5% to 10%.
- **Will** joins at 6 badges, once within reach, with 4% to 10%. From 5
  badges the beach stands empty on 2% to 5% of its open days.

The scenes below follow one save.

**Scene 1: Giovanni, a search that is found** (2 badges, world progress
20, day 7). The beach is open, and its draw falls on Giovanni (25 of 25):
every other trainer who suits it is seated elsewhere, so his 25 is the
whole pool. His TR is 24, so his fame threshold, `min(80, 24 - 10) = 14`,
is at or below the player's TR 20 (world progress): he has heard of them.
His position is 7, and `7 mod 3 = 1`, so his spot is by the big rocks:

```text
GIOVANNI: So. You are {PLAYER}. I have heard your name.       HEARD
          Often.
GIOVANNI: I have a proposition.                               ASK
GIOVANNI: Something valuable went missing around here, by the quest line
          big rocks. Find it?
> Yes
GIOVANNI: A wise decision.                                    YES
GIOVANNI: Go. We will meet again.                             BYE
```

The Dowsing Machine, if the player has one, beeps along the sand, as at
the STARDUST hidden at (13, 27). The player walks on to the rocks. At (16,
26) the player faces (17, 26) and presses A, then talks to him again:

```text
  (the player faces the sand at (17, 26) and presses A)
{PLAYER} found the lost keepsake!                             system line
GIOVANNI: You again. I am beginning to remember your face.    AGAIN
GIOVANNI: That's it. I must have dropped it combing the sand. done line
GIOVANNI: Impressive. I rarely have cause to say that.        PRAISE
GIOVANNI: Take this NUGGET. Consider it a loan, not a         GIFT
          kindness.
GIOVANNI: Go. We will meet again.                             BYE
```

NUGGET is the first entry of his
[pool](notable-haunt-reward-pools.md#giovanni), and the quest makes him
Met (10 points).

**Scene 2: Lorelei, the beach's regular** (5 badges, world progress 50,
day 38). The beach is open, and now that Lorelei is within reach its draw
falls on her (16 of 20), with only Drake's 4 beside her. Her TR is 77, so
her fame threshold, `min(80, 77 - 10) = 67`, is above the player's TR 50,
and she introduces herself. Her position is 9, and `9 mod 3 = 0`, so her
spot is at the north tip, where the player came ashore:

```text
LORELEI: I am LORELEI. No one can best me with icy POKéMON.   MEET
LORELEI: Hmph. I have something to say.                       ASK
LORELEI: Something valuable went missing around here, at the  quest line
         north tip. Find it?
> Yes
LORELEI: Good. I expected nothing less.                       YES
LORELEI: Come along, LAPRAS. Until next time.                 BYE
```

The player walks four rows north to the tip. From (10, 18) the player
faces (9, 18) and presses A, then talks to her again:

```text
  (the player faces the sand at (9, 18) and presses A)
{PLAYER} found the lost keepsake!                             system line
LORELEI: Ah, you again. I am beginning to know you.           AGAIN
LORELEI: That's it. I must have dropped it combing the sand.  done line
LORELEI: Impressive. You kept your cool. I respect that.      PRAISE
LORELEI: Take this NEVER-MELT ICE. Consider it a cool reward. GIFT
LORELEI: Come along, LAPRAS. Until next time.                 BYE
```

NEVER-MELT ICE is the first entry of her
[pool](notable-haunt-reward-pools.md#lorelei), and the quest makes her Met
(10 points). Her next entry, a lesson, is open from world progress 45, so
her next quest anywhere teaches a move.

**Scene 3: Drake, the far end of the sand** (5 badges, world progress 50,
day 46). The beach is open, and its draw falls on Drake (4 of 4): every
other trainer who suits it is seated elsewhere, so his 4 is the whole
pool. His TR is 79, so his fame threshold, `min(80, 79 - 10) = 69`, is
above the player's TR 50, and he introduces himself. His position is 35,
and `35 mod 3 = 2`, so his spot is at the south end, twelve rows below the
standing tile:

```text
DRAKE: I am DRAKE. I raise dragons. Do you know what that     MEET
       takes?
DRAKE: Hmph. Listen.                                          ASK
DRAKE: Something valuable went missing around here, at the    quest line
       south end. Find it?
> Yes
DRAKE: Good. That took virtue.                                YES
DRAKE: Go. And keep your heart strong.                        BYE
```

At the cove the player faces (12, 34) from (12, 33), and talks to him
again:

```text
  (the player faces the sand at (12, 34) and presses A)
{PLAYER} found the lost keepsake!                             system line
DRAKE: You again. I am beginning to take note of you.         AGAIN
DRAKE: That's it. I must have dropped it combing the sand.    done line
DRAKE: Superb! You have earned my respect.                    PRAISE
DRAKE: Take this DRAGON FANG. A worthy trainer should have    GIFT
       it.
DRAKE: Go. And keep your heart strong.                        BYE
```

DRAGON FANG is the first entry of his
[pool](notable-haunt-reward-pools.md#drake), and the quest makes him Met
(10 points).

**What this example shows.** A beach is a place to comb, so the ask is a
search, not a fight: the proposal points at a corner of the sand, and the
Dowsing Machine helps, though the eight hidden items of the beach beep as
loudly as the keepsake. The spot comes from the placement, so Brock and
Lorelei search at the north tip, Misty, Giovanni, and Will by the big
rocks, and Drake at the south end, and an open search simply waits while
the player comes and goes. The draw follows the fill: the islands fill
last, so the beach stands empty on most of its open days until Lorelei
comes within reach at 5 badges, and from then on it is hers.

## Worked example: Cape Brink

**Tags.** Region Sevii (which counts as Kanto, so the cape draws Kanto's
trainers and the travellers: [candidates](#candidates)); themes Normal,
Grass, and Electric; not elite; no hometown; activities sightsee and relax
(trainers come to look out from the cape and to rest on it); setting
remote; capacity 1; quest Catch me one, with MORPEKO. Map
`TwoIsland_CapeBrink_Frlg`, 24 by 40 tiles, with no objects of its own.
Its one edge, the south edge, joins Two Island, so the player walks north
from the town. The standing tile is (11, 18) and the buddy's (12, 18), on
the open path along the cape's top; the cape house's door, at (12, 16), is
two rows above the pair, and the rows 17 and 18 stay walkable from x 6 to
x 16, so the pair do not block the door or the path past it. The nearest
tall grass is (8, 18), three columns west of the standing tile, and the
nearest pond is the small one at (10 to 14, 19 to 22), just below it. The
cape holds two hidden items, a PP MAX at (16, 28) and a RARE CANDY at (15,
13), and the house is the tutor's, where the starters learn their last
moves: the haunt's lines never speak of it ([design rule
2](#design-rules)).

**Reaching it.** The player sails to One Island from Vermilion's dock
([ferry](sevii-exploration-map-port.md#ferry-and-recovery)), and from the
first visit the sailors on the numbered islands offer Two Island too. The
cape is a walk north of Two Island's town, with no Surf needed: the pair
stand on dry ground, and the tall grass lies along the path.

**Quest.** The haunt authors MORPEKO as `{LOCAL}`:

| Line | Text |
| --- | --- |
| Quest line | "A wild MORPEKO lives around here. Catch one and show me?" |
| Done line | "That's a fine one. Thanks for showing me." |

MORPEKO lives in the cape's tall grass: it is the day table's ninth slot
and the night table's tenth, 4% each, and nothing else of its line is in
the cape's tables, so it is never an earlier or later stage of another
catch and can be caught at every world progress ([design rule
5](#design-rules)). The other slots are stages of evolving lines, and
TOXEL is a 1% slot. The player catches a MORPEKO and shows it; nothing is
handed over, and the player keeps it. Either form counts at the showing,
since the two share their National Dex number.

**Who's likely, and why.** Scores at 2 badges (world progress 20):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Lt. Surge | 4 (Raichu, Electric) | 0 | 0 (rising) | 4 | 16 |
| Erika | 4 (Vileplume, Grass) | 0 | 0 (rising) | 4 | 16 |
| Misty | 0 | 2 (Field marshal) | 1 (settled) | 3 | 9 |
| Giovanni | 2 (Persian, Normal) | 0 | 1 (settled) | 3 | 9 |
| Brock | 0 | 2 (Field marshal) | 0 (rising) | 2 | 4 |

Electric and Grass pull Lt. Surge (Raichu) and Erika (Vileplume) on their
signature POKéMON, and Normal pulls Giovanni (Persian) on a second ace.
Sightsee is the Field marshal's, so Misty and Brock add 2, and a settled
trainer adds 1 more. Steven, Glacia, and Wallace are aloof, and a remote
haunt that isn't elite never draws them ([candidates](#candidates));
Will's TR 58 is more than 30 above the player's 20, so he is out of reach
until 6 badges. The cape is open on about 23% of days
([days](#days-badges-and-placement)), two of the islands' eight haunts a
day, and the islands fill last. On its open days:

- **Erika** holds it most often through 3 badges, on 50% to 53% of its
  open days, with **Lt. Surge** on 37% to 41%. From 4 badges Erika takes
  33% to 43% and Lt. Surge 43% at 4 and 5 badges, then 36% to 48% from 6.
- **Giovanni** takes 3% to 7% through 5 badges and 4% to 14% from 6, with
  **Brock** on 1% to 5% throughout and **Misty** on 0% to 4%. **Will**
  joins at 6 badges, once within reach, with 2% to 5%.
- On 1% to 4% of its open days the cape stands empty.

The scenes below each follow a different save.

**Scene 1: Erika, a first catch** (0 badges, world progress 0, day 7). The
cape is open, and its draw falls on Erika (25 of 50), with Lt. Surge (25)
as the only other trainer in the pool. Her TR is 28, so her fame
threshold, `min(80, 28 - 10) = 18`, is above the player's TR 0, and she
introduces herself:

```text
ERIKA: Pleased to meet you. I am ERIKA. I teach flower        MEET
       arranging.
ERIKA: Might I suggest something?                             ASK
ERIKA: A wild MORPEKO lives around here. Catch one and show   quest line
       me?
> Yes
ERIKA: How kind of you. Thank you ever so much.               YES
ERIKA: Farewell. Oh... I think I'll close my eyes a moment... BYE
```

The asked bit is set. The player walks to the grass at (8, 18), catches a
MORPEKO, and talks to her again. The storage screen opens over the party
and the boxes, with every POKéMON that isn't a MORPEKO dimmed:

```text
ERIKA: Oh, hello again. I remember you. Please, relax a       AGAIN
       while.
  (the storage screen; the player picks MORPEKO)
ERIKA: That's a fine one. Thanks for showing me.              done line
ERIKA: Oh my, how splendid! You have a gardener's patience.   PRAISE
ERIKA: Please accept this ROSE INCENSE. A small gift, but     GIFT
       sincere.
ERIKA: Farewell. Oh... I think I'll close my eyes a moment... BYE
```

MORPEKO stays in the party. ROSE INCENSE is the first entry of her
[pool](notable-haunt-reward-pools.md#erika), and the quest makes her Met
(10 points). Talking to her again today is `AGAIN`, `QUIRK` ("Mm... zzz...
Oh! Pardon me. I must have dozed off."), and `BYE`.

**Scene 2: Lt. Surge, empty-handed first** (4 badges, world progress 40,
day 6). The cape is open, and its draw falls on Lt. Surge (16 of 36). The
player beat him for the third badge, so he is Met, and greets with
`AGAIN`:

```text
LT. SURGE: Hey, kid! You again! Starting to grow on me, ya    AGAIN
           know!
LT. SURGE: Listen up, soldier!                                ASK
LT. SURGE: A wild MORPEKO lives around here. Catch one and    quest line
           show me?
> Yes
LT. SURGE: Now that's a soldier!                              YES
LT. SURGE: Dismissed, kid! Stay sharp!                        BYE
```

The player comes back before catching one. With no MORPEKO in the party or
the boxes, the storage screen doesn't open:

```text
LT. SURGE: Hey, kid! You again! Starting to grow on me, ya    AGAIN
           know!
LT. SURGE: Negative, kid! You won't live long in combat like  NOT_READY
           that!
LT. SURGE: Dismissed, kid! Stay sharp!                        BYE
```

The player catches a MORPEKO in the grass and returns:

```text
LT. SURGE: Hey, kid! You again! Starting to grow on me, ya    AGAIN
           know!
  (the storage screen; the player picks MORPEKO)
LT. SURGE: That's a fine one. Thanks for showing me.          done line
LT. SURGE: Ahaha! You're the real deal, kid! Outstanding!     PRAISE
LT. SURGE: Supply drop, kid: one MAGNET! Use it well!         GIFT
LT. SURGE: Dismissed, kid! Stay sharp!                        BYE
Registered LT. SURGE's number in the POKéGEAR.                system line
```

MAGNET is the first entry of his
[pool](notable-haunt-reward-pools.md#lt-surge), and the quest makes him a
Friend (20 points), so the player's number is registered.

**Scene 3: Giovanni, shown from a box** (6 badges, world progress 60, day
9). The cape is open, and its draw falls on Giovanni (9 of 33). His TR is
60, so his fame threshold, `min(80, 60 - 10) = 50`, is at or below the
player's TR 60: he has heard of them. The player caught a MORPEKO long
ago, and it sits in a box:

```text
GIOVANNI: So. You are {PLAYER}. I have heard your name.       HEARD
          Often.
GIOVANNI: I have a proposition.                               ASK
GIOVANNI: A wild MORPEKO lives around here. Catch one and     quest line
          show me?
> Yes
GIOVANNI: A wise decision.                                    YES
GIOVANNI: Go. We will meet again.                             BYE
```

The player needn't catch another: the storage screen covers the boxes as
well as the party.

```text
GIOVANNI: You again. I am beginning to remember your face.    AGAIN
  (the storage screen; the player picks the MORPEKO in the
   box)
GIOVANNI: That's a fine one. Thanks for showing me.           done line
GIOVANNI: Impressive. I rarely have cause to say that.        PRAISE
GIOVANNI: Take this NUGGET. Consider it a loan, not a         GIFT
          kindness.
GIOVANNI: Go. We will meet again.                             BYE
```

The POKéMON stays in its box. NUGGET is the first entry of his
[pool](notable-haunt-reward-pools.md#giovanni), and the quest makes him
Met (10 points).

**What this example shows.** Catch me one asks for a catch, and the cape's
own table supplies it: a species with no other stage, so it is catchable
at every world progress. The showing takes the party or the boxes and
keeps the POKéMON, so a catch from an earlier day counts, and an empty box
is only `NOT_READY`, which the trainer voices in character. The place fits
Erika and Lt. Surge, whose Grass and Electric aces suit the cape; and,
since the islands fill last, the cape is theirs through most of its open
days, with Giovanni and the field marshals in the gaps.

## Worked example: Resort Gorgeous

**Tags.** Region Sevii (which counts as Kanto, so the resort draws Kanto's
trainers and the travellers: [candidates](#candidates)); theme Water; not
elite; no hometown; activities gamble and sightsee (trainers come to try
their luck at the resort's games and to look at the water); setting
public; capacity 1; quest Trade. Map `FiveIsland_ResortGorgeous_Frlg`, 72
by 20 tiles. Its one edge, the south edge, joins the Water Labyrinth, so
the player arrives by water from Five Island, and a warp at (64, 13) leads
on to the Lost Cave. The standing tile is (29, 11) and the buddy's (30,
11), on the open sand south-west of the resort's houses, with the plaza
around them on every side. The nearest object is the trainer Celina at
(33, 12), three columns east of the buddy and a row down, who faces up
column 33, as Gillian at (33, 8) faces down it; the trainer Jacki at (23,
9) wanders up to two columns and one row from there, so never onto the
pair. Selphy's house, with its door at (39, 8), lies ten columns east of
the standing tile. The resort holds four hidden items, a NEST BALL at (10,
7), two STARDUST at (27, 11) and (27, 5), and a STAR PIECE at (40, 12);
the nearest, at (27, 11), is two columns west of the standing tile, and
the pair leave it free. The trainers on the island, and Selphy's story,
are the map's own, and the haunt's lines never speak of them ([design rule
2](#design-rules)).

**Reaching it.** The sailors on the numbered islands offer Five Island
from the first visit
([ferry](sevii-exploration-map-port.md#ferry-and-recovery)). The resort
then needs Surf: the Water Labyrinth is open water between Five Island and
the resort, and the resort's own pocket is an island. Before the player
has Surf, a trainer drawn here is out of reach and meets nobody, as at the
Seafoam Islands.

**Quest.** A trainer at a resort has time to spare, and a swap is as
casual as an ask gets: "I'd trade {FILLER} for one of yours. Interested?"
The [Trade](#trade) quest offers the trainer's highest-numbered filler,
stepped down to the stage that trainer's team level calls for ([the
pick](#the-pick); [the value check](#the-value-check)). The pick is the
player's party only, limited to the types of the trainer's aces, and a
pick is accepted when its line's best final form totals at least as many
base stats as the offer's.

**Who's likely, and why.** Scores at 5 badges (world progress 50):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Misty | 4 (Starmie, Water) | 2 (Field marshal) | 0 (rising) | 6 | 36 |
| Lorelei | 4 (Lapras, Water) | 0 | 0 (rising) | 4 | 16 |
| Brock | 0 | 2 (Field marshal) | 0 (rising) | 2 | 4 |
| Lt. Surge | 0 | 2 (Gambler) | 0 (rising) | 2 | 4 |
| Blaine | 0 | 2 (Gambler) | 0 (rising) | 2 | 4 |
| Will | 2 (Slowbro, Water) | 2 (Field marshal) | 0 (rising) | 4 | out of reach |

Water pulls Misty (Starmie) and Lorelei (Lapras) on their signature
POKéMON, and Will (Slowbro) on a second ace. Sightsee is the Field
marshal's, so Misty, Brock, and Will add 2, and gamble is the Gambler's,
so Lt. Surge and Blaine add 2. Glacia, Wallace, and Steven are aloof, and
a public haunt never draws one ([candidates](#candidates)); Tate & Liza
are never placed. Will's TR 81 is more than 30 above the player's 50, so
he is out of reach until 6 badges; Lorelei's TR 50 at 1 badge and 72 at 4
are more than 30 above the player's 10 and 40, so she is out of reach
until 5, and Blaine, at TR 37 and 43 before 2 badges, is out of reach
until 2. The resort is open on about 26% of days
([days](#days-badges-and-placement)), two of the islands' eight haunts a
day, and the islands fill last: Misty weighs most, but she is nearly
always seated elsewhere first. On its open days:

- **Lt. Surge** holds it on 69% of its open days on a new save and 70% at
  1 badge, when the resort stands empty on 26% and 24%. From 2 badges the
  resort is rarely empty (1% to 2% through 4 badges, then 0% to 1%), and
  Lt. Surge takes 38% to 45% through 4 badges and 13% to 22% from 5.
- **Blaine** joins at 2 badges, once within reach, with 51% to 52% through
  4 badges and 9% to 26% from 5. **Lorelei** joins at 5 badges and from
  then on holds it most often, on 39% to 53%.
- **Misty** holds it on 1% to 4% through 4 badges and 5% to 13% from 5,
  **Brock** on 2% to 4%, and **Will**, who joins at 6 badges, on 5% to
  10%.

**The offers.** Each trainer's offer is their highest-numbered filler
slot, stepped down by the member level the trainer's TR gives ([the
trainer's team after a trade](#the-trainers-team-after-a-trade)):

| Trainer | Badges | TR | Slot | Member level | Offer | Line value | Pick types |
| --- | ---: | ---: | --- | ---: | --- | ---: | --- |
| Lt. Surge | 1 | 40 | 6, Luxray | 23 | LUXIO | 523 | Electric |
| Blaine | 2 | 49 | 6, Flareon | 25 | EEVEE | 525 | Fire |
| Lorelei | 5 | 77 | 6, Jynx | 32 | JYNX | 455 | Water, Ice |

Luxray needs Lv 30 and Luxio Lv 15, so Lt. Surge's Lv 23 slot is a LUXIO.
The scenes below follow two saves: the first is Lt. Surge's, and the other
two are Lorelei's.

**Scene 1: Lt. Surge, a pick that falls short** (1 badge, world progress
10, day 8; its own save). The resort is open, and its draw falls on Lt.
Surge (4 of 4): every other trainer who suits it is seated elsewhere, so
his 4 is the whole pool. His TR is 40, so his fame threshold, `min(80, 40
- 10) = 30`, is above the player's TR 10, and he introduces himself:

```text
LT. SURGE: Name's LT. SURGE, the Lightning American! Nice to  MEET
           meet ya!
LT. SURGE: Listen up, soldier!                                ASK
LT. SURGE: I'd trade LUXIO for one of yours. Interested?      quest line
> Yes
LT. SURGE: Now that's a soldier!                              YES
  (the party screen; the player picks PIKACHU)
LT. SURGE: That's not a fair trade.                           refused
LT. SURGE: Hah! Chickened out, huh? Suit yourself, kid.       NO
LT. SURGE: Dismissed, kid! Stay sharp!                        BYE
```

PIKACHU is Electric, so it is eligible, but its line value, Raichu's 485,
is under LUXIO's 523: Luxray's line is the dearer, and the [value
check](#the-value-check) refuses it. Nothing is lost, and the quest stays
open. On the next talk the player picks a Lv 14 MAGNEMITE, whose line
value, Magnezone's 535, clears 523:

```text
LT. SURGE: Hey, kid! You again! Starting to grow on me, ya    AGAIN
           know!
  (ASK, the proposal, YES, and the party screen; the player
   picks MAGNEMITE, and the trade scene plays)
LT. SURGE: A fair trade. Look after that one.                 done line
LT. SURGE: Ahaha! You're the real deal, kid! Outstanding!     PRAISE
LT. SURGE: Supply drop, kid: one MAGNET! Use it well!         GIFT
LT. SURGE: Dismissed, kid! Stay sharp!                        BYE
```

The player receives a Lv 14 SHINX, MAGNEMITE's level: it is below Luxio's
Lv 15, so the filler steps down a stage, and never above the stage
offered. Its OT is LT. SUR, his name cut to seven characters, and it holds
nothing. MAGNET is the first entry of his
[pool](notable-haunt-reward-pools.md#lt-surge), and the quest makes him
Met (10 points). His slot 6 is the MAGNEMITE now, a Lv 23 one, below
Magneton's Lv 30.

**Scene 2: Lorelei, a SLOWPOKE for her JYNX** (5 badges, world progress
50, day 8; Lorelei's save). The resort is open, and, now that Lorelei is
within reach, its draw falls on her (16 of 24). Her TR is 77, so her fame
threshold, `min(80, 77 - 10) = 67`, is above the player's TR 50, and she
introduces herself. Her slot 6 is JYNX at Lv 32, which stays JYNX, so her
offer is JYNX. The player picks a Lv 33 SLOWPOKE, Water and Psychic, whose
line value, Slowking's 490, is over JYNX's 455:

```text
LORELEI: I am LORELEI. No one can best me with icy POKéMON.   MEET
LORELEI: Hmph. I have something to say.                       ASK
LORELEI: I'd trade JYNX for one of yours. Interested?         quest line
> Yes
LORELEI: Good. I expected nothing less.                       YES
  (the party screen; the player picks SLOWPOKE, and the trade
   scene plays)
LORELEI: A fair trade. Look after that one.                   done line
LORELEI: Impressive. You kept your cool. I respect that.      PRAISE
LORELEI: Take this NEVER-MELT ICE. Consider it a cool reward. GIFT
LORELEI: Come along, LAPRAS. Until next time.                 BYE
```

The player receives a Lv 33 JYNX, the SLOWPOKE's level, with OT LORELEI.
NEVER-MELT ICE is the first entry of her
[pool](notable-haunt-reward-pools.md#lorelei), and the quest makes her Met
(10 points). Her slot 6 is the SLOWPOKE now: at member level 32 it is
below Slowbro's Lv 37, so it battles as SLOWPOKE.

**Scene 3: Lorelei again, the trade-back** (6 badges, world progress 60,
day 11). Lorelei holds the resort again (16 of 29), in a new placement,
and she still holds the SLOWPOKE, so her quest is the
[trade-back](#trade-back). The player's JYNX has reached Lv 35:

```text
LORELEI: Ah, you again. I am beginning to know you.           AGAIN
LORELEI: Hmph. I have something to say.                       ASK
LORELEI: I'd trade SLOWPOKE back for the one you got from me. quest line
         Interested?
> Yes
LORELEI: Good. I expected nothing less.                       YES
  (the party screen, with only Lorelei's JYNX lit; the trade
   scene plays)
LORELEI: A fair trade. Look after that one.                   done line
LORELEI: Impressive. You kept your cool. I respect that.      PRAISE
  (the player picks a POKéMON on the storage screen; LORELEI
   teaches it the first move in her pool it can learn and
   doesn't know yet)
LORELEI: Come along, LAPRAS. Until next time.                 BYE
Registered LORELEI's number in the POKéGEAR.                  system line
```

There is no value check on a trade-back. SLOWPOKE comes home at Lv 35, the
JYNX's level, with its nature, IVs, and ability, and, below Lv 37, still a
SLOWPOKE. The lesson is the second entry of her pool, open from world
progress 45, so a lesson uses `PRAISE` and no `GIFT`. The quest adds 10
points (10 + 10 = 20), which makes her a Friend, so she hands over her
number. Her slot 6 is her own JYNX again.

**What this example shows.** Trade fits a resort, where trainers have time
to spare: a swap is as casual as an ask gets. The offer is fixed per
trainer and stepped down to the team level of the day, so Lt. Surge's
LUXIO is a young stage of a dear line, and a PIKACHU doesn't match it,
while a MAGNEMITE does. The pick is limited to the trainer's types, so the
choice is the player's, and the trade-back undoes it, with interest. The
resort is a Gambler's place, and the draw is mostly Lt. Surge's and
Blaine's early on, when Brock and Misty are usually seated elsewhere
first, and Lorelei's from 5 badges.

## Worked example: Trainer Tower

**Tags.** Region Sevii; no theme; not elite; no hometown; activity train
(trainers come to work their teams on the island outside the tower);
setting public; capacity 1; quest Courier. Map
`SevenIsland_TrainerTower_Frlg`, 120 by 40 tiles: the tower's island fills
its top rows, a sand spit under the tower's door at (58, 7), and Seven
Island's north shore fills the bottom rows, with nine rows of water
between them (rows 17 to 25). The standing tile is (58, 9), two tiles
south of the door with (58, 8) clear between; the buddy's, derived, is
(59, 9). Both are free of collision and of the map's objects and
background events: the island holds nothing but the tower's sign at (56,
8), and the nearest objects stand across the water, the two trainers on
Seven Island's shore, Dario at (56, 26) and Rodette at (56, 29), seventeen
and twenty tiles south. The haunt is the island outside the tower. The
lobby and the floors, the Masters club under Seven Island's battle house,
and the story of the other islands (Blue's rival scenes, Lorelei's rescue,
the Rockets' work) are none of its business, and its lines never speak of
them ([design rule 2](#design-rules)).

**Reach.** Seven Island's harbour is a stop of both the S.S. Anne and the
S.S. Tidal, and the Seagallop from Vermilion needs no Ticket. The tower's
island is cut off from Seven Island's north shore by the water, so the
player needs Surf to reach it. Nothing on the island needs a field move,
so the quest can be done on any day the player can get there ([design rule
5](#design-rules)).

**No theme, no hometown.** The tower has no Gym and no type of its own, so
a trainer scores here on style and momentum alone: train is the Brawler's
and the Sweeper's activity, and a rising trainer trains too.

**Quest.** Seven Island is where the ships meet, and a trainer passing
through to the tower may ask anyone heading on to carry a parcel: an
errand by design, never a call for help ([design rule 1](#design-rules)).
The haunt uses the [Courier](#courier) proposal, which names the recipient
and their current haunt; the recipient pays when the player meets them,
anywhere. Whom it names depends on where the sender is from. Sevii counts
as Kanto, so Giovanni, Lorelei, and Bruno are at home here and name a
Kanto trainer placed today, and Bugsy, Brawly, and Drake, travellers, are
away from home: they name a trainer of their own region who is placed
today and, once the player holds the S.S. Ticket, may also name a Gym
Leader of that region at home whom the player has met ([home
Gyms](#the-recipient)).

**Who's likely, and why.** The setting is public, so no aloof trainer is a
candidate. Scores at 5 badges (world progress 50; placeholder weights):

| Trainer | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: |
| Giovanni | 2 (Brawler: train) | 1 (rising: train) | 3 | 9 |
| Lorelei | 2 (Sweeper: train) | 1 (rising) | 3 | 9 |
| Bruno | 2 (Brawler) | 1 (rising) | 3 | 9 |
| Bugsy | 2 (Sweeper) | 1 (rising) | 3 | 9 |
| Brawly | 2 (Brawler) | 1 (rising) | 3 | 9 |
| Drake | 2 (Sweeper) | 1 (rising) | 3 | 9 |

Every other candidate scores 1 at most, on a rising trainer's training,
under the 2 a draw takes. Bruno is more than 30 above the player's TR
until 4 badges, and Lorelei and Drake until 5 ([candidates](#candidates)).
The six score alike, so the shares come from the fill: Kanto's, Johto's,
and Hoenn's haunts fill first and often take Giovanni, Bugsy, and Brawly
for their own, and the islands, two of their eight haunts a day, fill
last. The island is open on about 25% of days
([days](#days-badges-and-placement)); on its open days:

- **Brawly** holds it most often through 3 badges, on 26% to 28%, with
  **Bugsy** on 20% to 26% and **Giovanni** on 8% to 12%: they are the only
  three within reach.
- Through 3 badges the island stands empty on 35% to 43% of its open days,
  since an earlier haunt has drawn all three, and there is no parcel to
  give.
- **Bruno** joins at 4 badges, once within reach, and holds it most often
  there, on 32%, with **Brawly** on 27%; the island is empty on 13%.
- **Lorelei** and **Drake** join at 5 badges, once within reach. Lorelei
  holds it most often from 5 to 10 badges, on 24% to 34%, and Drake takes
  9% to 19% over the rest of the journey. Bruno takes 12% to 25% from 5
  badges, and the island is empty on 1% or less of its open days.

The scenes below each follow a different save.

**Scene 1: Giovanni, a parcel that stays on the islands** (2 badges, world
progress 20, day 11). The island is open today, and Giovanni holds it (4
of 4), the only candidate left: Brawly and Bugsy were drawn first, at the
Cianwood shore and Viridian Forest, and Lorelei, Bruno, and Drake are out
of reach. His TR is 24, so his fame threshold, `min(80, 24 − 10) = 14`, is
at or below the player's TR 20: he has heard of them. He is at home on a
Sevii haunt. The day's other trainers from Kanto are Brock, Misty, and
Blaine, so the region list, counting from the first trainer after Giovanni
in catalog order and wrapping, is Brock, Misty, and Blaine, and its entry
`20 mod 3 = 2` is Blaine, at Resort Gorgeous:

```text
GIOVANNI: So. You are {PLAYER}. I have heard your name.       HEARD
          Often.
GIOVANNI: I have a proposition.                               ASK
GIOVANNI: Could you take this to BLAINE? Last I heard, they   quest line
          were around RESORT GORGEOUS.
> Yes
GIOVANNI: A wise decision.                                    YES
{PLAYER} received the PARCEL.                                 system line
GIOVANNI: Go. We will meet again.                             BYE
```

The haunt's claim bit is set, with no reward and no friendship yet: both
wait for the delivery. Blaine is a Kanto trainer, so the parcel stays in
Kanto and its islands. Talking to Giovanni again today, the parcel is
active, so there is no parcel to give: `AGAIN`, `QUIRK`, and `BYE`.

**Scene 2: Brawly, a parcel to Hoenn** (1 badge, world progress 10, day
63). The island is open, and Brawly holds it (4 of 4), the only candidate
left: Giovanni and Bugsy were drawn first, at Mt. Moon outside and the
National Park. He is a Stranger: his TR is 24, so his fame threshold, 14,
is above the player's TR 10, and he introduces himself. He is a Hoenn
traveller, away from home. This player holds the S.S. Ticket, since their
Hoenn badge took a ship, and has met one Hoenn leader, Roxanne. Two other
Hoenn trainers are placed today, Norman at Oldale Town and Roxanne at
Petalburg Woods, and the home Gyms add only a leader the player has met
who isn't placed, so they add no one: Roxanne is placed already. The
region list, counting from the first trainer after Brawly, is Norman and
Roxanne, and its entry `10 mod 2 = 0` is Norman:

```text
BRAWLY: I'm BRAWLY! Fighting and surfing, that's my whole     MEET
        deal!
BRAWLY: Hey! Quick question!                                  ASK
BRAWLY: Could you take this to NORMAN? Last I heard, they     quest line
        were around OLDALE TOWN.
> Yes
BRAWLY: Awesome! Totally righteous, dude!                     YES
{PLAYER} received the PARCEL.                                 system line
BRAWLY: Later! Stay stoked!                                   BYE
```

Oldale Town is in Hoenn, and the S.S. Tidal calls at Seven Island's
harbour on its loop from Lilycove to Olivine, then back to Slateport.
Nothing expires: the PARCEL waits in the Key Items pocket.

**Scene 3: Lorelei, a delivery** (5 badges, world progress 50, day 92).
Earlier today Brock held Viridian City (36 of 44) and, as the player holds
the S.S. Ticket, from the Kanto trainers placed today (Misty at Tohjo
Falls, Giovanni at Diglett's Cave, and Lorelei, counting from the first
after Brock), named the third: `50 mod 3 = 2` is Lorelei, at Trainer
Tower. The player beat Brock at Pewter for their first badge (+10), so he
is Met and greets with `AGAIN`:

```text
BROCK: Oh, hi again! Still getting to know each other, huh?   AGAIN
BROCK: Hey, I've got an idea.                                 ASK
BROCK: Could you take this to LORELEI? Last I heard, they     quest line
       were around TRAINER TOWER.
> Yes
BROCK: Great! That's the spirit!                              YES
{PLAYER} received the PARCEL.                                 system line
BROCK: Take care! And keep your POKéMON well fed!             BYE
```

The player surfs to the island, where Lorelei holds it (9 of 18) against
Bruno's 9; Brawly, Bugsy, Giovanni, and Drake were drawn first, at Akala
Forest, Viridian Forest, Diglett's Cave, and the Lavaridge hot springs.
She is a Stranger: her TR is 77, so her fame threshold, `min(80, 77 − 10)
= 67`, is above the player's TR 50, and she introduces herself before the
delivery takes the place of the island's own proposal:

```text
LORELEI: I am LORELEI. No one can best me with icy POKéMON.   MEET
LORELEI: A parcel from BROCK? For me? Thank you!              delivery
LORELEI: Impressive. You kept your cool. I respect that.      PRAISE
LORELEI: Take this NEVER-MELT ICE. Consider it a cool reward. GIFT
LORELEI: Come along, LAPRAS. Until next time.                 BYE
Registered BROCK's number in the POKéGEAR.                    system line
```

NEVER-MELT ICE is the first entry of her
[pool](notable-haunt-reward-pools.md#lorelei); her reward counter moves,
Brock's doesn't. The delivery adds 10 points to each: Lorelei is Met (10),
and Brock reaches 20 (10 + 10), a Friend, so his number is registered on
the spot, though he is at Viridian City. The PARCEL is gone and the
courier is settled. Talking to Lorelei again, the island's own Courier
quest is open: the delivery never touches her haunt's claim bit.

**What this example shows.** The tower's island is where the errands of
the islands change hands: the ships meet at the harbour, the tower draws
trainers through, and a parcel is the favour they ask of a player heading
on. A Kanto trainer is at home here, so the parcel goes to a Kanto trainer;
a Hoenn or Johto traveller names their own region's trainers instead, and
with the Ticket, their Gym Leaders, which gives the player a reason to
sail. On the rare day no one from the sender's region is placed and no
home Gym is open to them, the parcel goes to anyone placed (the [fallback
list](#the-recipient)). Nobody is ever pinned: the
recipient is whoever the day's placement gives, and the sender's trail
tells the player when it changes. The island also shows how late the
islands fill: until 4 badges only Brawly, Bugsy, and Giovanni can come,
and on two open days in five an earlier haunt has taken all three, so the
island is empty and no parcel is offered. It is the islands' only
[Courier](#courier) haunt.

## Worked example: Tanoby Ruins

**Tags.** Region Sevii; themes Rock and Psychic; not elite; no hometown;
activity study (trainers come to look at the old stone chambers and to
puzzle over them); setting remote; capacity 1; quest Quiz. Map
`SevenIsland_TanobyRuins_Frlg`, 144 by 20 tiles, a chain of islets in the
sea with seven chamber warps and one connection, the north edge, onto
Sevault Canyon's south end. The standing tile is (66, 3), at the east tip
of the one pocket the canyon reaches on foot: a patch of sand at x 62 to
66 on rows 2 and 3 and x 61 to 66 on row 4, narrowing to x 62 to 64 on row
1 and x 63 and 64 on row 0, where it meets the canyon. The buddy stands
beside it, derived, at (65, 3). Both are free of collision and of the
map's objects and background events: the nearest object is the gentleman
Clifford at (85, 5), nineteen tiles east across the water, and the nearest
warp more than twenty tiles away. The chambers, with their puzzle, are on
the other islets and are reached by Surf; nobody stands there, and the
haunt's lines never speak of them or of the Tanoby Key ([design rule
2](#design-rules)).

**Reach.** The pocket is on foot from Seven Island: through the Sevault
Canyon, whose south end meets the ruins' north edge at x 63 and 64. A
trainer drawn here needs no field move of the player's, so the quiz can be
done on any day the player gets there ([design rule 5](#design-rules)).
The remote setting keeps the ruins out of the way, and the stone is why
trainers come.

**Quest.** The ruins use the shared [Quiz](#quiz) lines:

| Line | Text |
| --- | --- |
| Quest line | "Three questions on type matchups. Think you can answer them?" |
| Done line | "All correct. You really know your stuff." |
| Loss line | "Not quite. Brush up and try again." |

`YES` gives the trainer's `YES` and three questions on their aces at their
current stages. All three right is the done line, `PRAISE`, the next
reward-pool entry through `GIFT`, and `BYE`, worth +10 friendship; a wrong
answer is the loss line and `BYE`, with no penalty, and the quiz stays
open this placement. A test is the plainest thing to ask of a trainer who
has come to study, of the strongest and the weakest alike ([design rule
1](#design-rules)), and every trainer the ruins can draw has a team to be
asked about.

**Who's likely, and why.** The setting is remote and the ruins are not
elite, so no aloof trainer is a candidate: Steven, Sabrina, and Lance
would score here, but never come. Study is the Bomber's, the Field
marshal's, and the Tactician's activity only. Scores at 2 badges (world
progress 20; placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Misty | 4 (Starmie, Psychic) | 2 (Field marshal: study) | 0 (settled) | 6 | 36 |
| Brock | 2 (Aerodactyl, Rock) | 2 (Field marshal) | 0 (rising) | 4 | 16 |
| Giovanni | 4 (Rhyperior, Rock) | 0 | 0 (settled) | 4 | 16 |
| Blue | 2 (Alakazam, Psychic) | 2 (Tactician: study) | 0 (rising) | 4 | 16 |
| Brawly | 2 (Medicham, Psychic) | 0 | 0 (settled) | 2 | 4 |
| Will | 4 (Xatu, Psychic) | 2 (Field marshal) | 0 (rising) | 6 | out of reach |

Will's TR is 58 at 2 badges, more than 30 above the player's 20, until 6
badges. Misty scores highest, but Kanto's haunts fill first and nearly
always take her for their own, while Blue, Giovanni, and Brawly are drawn
nowhere else so often: the ruins are open on about 25% of days
([days](#days-badges-and-placement)), two of the islands' eight haunts a
day, and on its open days:

- **Blue** holds it most often from 1 badge on, on 35% to 50%: a Tactician
  studies, and his Alakazam is Psychic. On a new save haunts that fill
  earlier often take him first, so he holds it on 27%, with the ruins empty
  on 40%.
- **Giovanni** takes 9% to 19% over the journey, **Brawly** 17% to 22%
  through 4 badges and 10% to 19% after, and **Brock** 1% to 11%.
- **Misty** takes 2% to 3% through 4 badges and 5% to 11% after, once the
  rest of Kanto's haunts leave her free more often.
- **Will** joins at 6 badges, once within reach, with 7% to 16%.
- Through 3 badges the ruins stand empty on 22% to 40% of their open days,
  when an earlier haunt has drawn every candidate.

The scenes below each follow a different save.

**Scene 1: Blue, a lone EEVEE** (2 badges, world progress 20, day 13). The
ruins are open, and the draw falls on Blue (16 of 16), the only candidate
left: Misty, Brock, Giovanni, and Brawly were drawn first, at the
Vermilion harbour, Cherrygrove City, the Lavaridge hot springs, and the
Fiery Path. His TR is 26, so his fame threshold, `min(80, 26 − 10) = 16`,
is at or below the player's TR 20: he has heard of them. His team of two
is EEVEE (Lv 17; his signature UMBREON steps down to it) and PIDGEY, and
the only ace is the EEVEE, a pure Normal type with one weakness, one
immunity, and no resistance. Question 1 takes the weakness, FIGHTING.
Question 2 prefers resistance, has no answer, and takes the first template
in order that is unused, immunity, GHOST. Question 3 prefers immunity,
which is used, and every template with an answer is used: it repeats
question 1.

| # | Template | Correct | Options (multiplier against EEVEE) |
| ---: | --- | --- | --- |
| 1 | weakness | FIGHTING | NORMAL (1), FIGHTING (2), FLYING (1), GHOST (0) |
| 2 | immunity | GHOST | NORMAL (1), FIGHTING (2), FLYING (1), GHOST (0) |
| 3 | weakness (a repeat) | FIGHTING | NORMAL (1), FIGHTING (2), FLYING (1), GHOST (0) |

Nothing resists Normal, so the wrong options on question 1 are Ghost, the
one type that can't hit it, and the first two neutral types; the ones on
question 2 are Fighting, the one type that hits it hard, and the same
neutral two:

```text
BLUE: You're {PLAYER}? Everyone's talking about you. Not me,  HEARD
      though.
BLUE: Hey, {PLAYER}. A second?                                ASK
BLUE: Three questions on type matchups. Think you can answer  quest line
      them?
> Yes
BLUE: Heh, knew you'd say yes!                                YES
BLUE: What type hits EEVEE super effectively?                 question 1
  [NORMAL / FIGHTING / FLYING / GHOST]
> FIGHTING
BLUE: Which move type can't touch EEVEE?                      question 2
  [NORMAL / FIGHTING / FLYING / GHOST]
> GHOST
BLUE: What type hits EEVEE super effectively?                 question 3
  [NORMAL / FIGHTING / FLYING / GHOST]
> FIGHTING
BLUE: All correct. You really know your stuff.                done line
BLUE: Not bad! ...For someone who isn't me, anyway.           PRAISE
BLUE: Take this SILK SCARF. Gramps says I should share. Ugh.  GIFT
BLUE: Smell ya later!                                         BYE
```

SILK SCARF is the first entry of his
[pool](notable-haunt-reward-pools.md#blue), and the quest makes him Met
(10 points); the player has never fought him.

**Scene 2: Will, three aces and a wrong answer** (6 badges, world progress
60, day 51). The ruins are open, and the draw falls on Will (36 of 68),
against Brock's 16 and Giovanni's 16: Misty, Brawly, and Blue were drawn
first, at Tohjo Falls, Granite Cave, and the Route 117 Day-Care. His TR is
86, so his fame threshold, `min(80, 86 − 10) = 76`, is above the player's
TR 60, and he introduces himself. His team of six has three aces, the XATU
(slot 1), the SLOWBRO (slot 3), and the GARDEVOIR (slot 6), all Lv 37. In
battle order, aces last in reverse slot order, they are GARDEVOIR,
SLOWBRO, and XATU, so each gets one question:

| # | Ace | Template | Correct | Options (multiplier) |
| ---: | --- | --- | --- | --- |
| 1 | GARDEVOIR (Psychic/Fairy) | weakness | POISON | FIGHTING (0.25), POISON (2), PSYCHIC (0.5), DRAGON (0) |
| 2 | SLOWBRO (Water/Psychic) | resistance | FIGHTING | FIGHTING (0.5), BUG (2), GHOST (2), GRASS (2) |
| 3 | XATU (Psychic/Flying) | immunity | GROUND | GROUND (0), ROCK (2), GHOST (2), ELECTRIC (2) |

The player misses question 3, taking ROCK for the type XATU's Flying half
turns away. A wrong answer ends the attempt at once:

```text
WILL: I am WILL. I have trained all around the world.         MEET
WILL: Hmm. I have something to say.                           ASK
WILL: Three questions on type matchups. Think you can answer  quest line
      them?
> Yes
WILL: Very good.                                              YES
WILL: What type hits GARDEVOIR super effectively?             question 1
  [FIGHTING / POISON / PSYCHIC / DRAGON]
> POISON
WILL: What does SLOWBRO's type resist?                        question 2
  [FIGHTING / BUG / GHOST / GRASS]
> FIGHTING
WILL: Which move type can't touch XATU?                       question 3
  [GROUND / ROCK / GHOST / ELECTRIC]
> ROCK
WILL: Not quite. Brush up and try again.                      loss line
WILL: Farewell. Do not keep me waiting next time.             BYE
```

Nothing is saved: the claim bit stays clear, no friendship moves, and the
same questions come at the next talk, since the aces' stages haven't
changed. Will has introduced himself, so he greets with `AGAIN`:

```text
WILL: We meet again. I am beginning to know you.              AGAIN
WILL: Hmm. I have something to say.                           ASK
WILL: Three questions on type matchups. Think you can answer  quest line
      them?
> Yes
WILL: Very good.                                              YES
  (the same three questions; the player answers POISON,
   FIGHTING, and GROUND)
WILL: All correct. You really know your stuff.                done line
WILL: ...Impressive. The mask hides a great deal, but not     PRAISE
      that.
WILL: Take this STRANGE SOUVENIR. Consider it a courtesy.     GIFT
WILL: Farewell. Do not keep me waiting next time.             BYE
```

STRANGE SOUVENIR is the first entry of his
[pool](notable-haunt-reward-pools.md#will), and the quest makes him Met
(10 points).

**Scene 3: an empty ruins** (0 badges, world progress 0, day 22). The
ruins are open today, but no one stands at the standing tile. The five
candidates, Misty, Brock, Giovanni, Blue, and Brawly, were drawn first, at
the Vermilion harbour, Viridian City, Route 1, the Burned Tower, and the
Cianwood shore, so the pool is empty and the haunt stays empty. The
buddy's tile is empty too. The empty ruins are the state of a new save,
not of the haunt: they stand empty on 40% of their open days at 0 badges.

**What this example shows.** Knowledge is the challenge, and the quiz
follows the team the trainer fields now: Blue's early ruins are all EEVEE,
the one ace that runs out of templates and repeats, and Will's later ones
cover three aces, one question each, with a wrong answer costing nothing
but the attempt. The ruins are the Rock and Psychic place, and a Tactician
or a Field marshal studies, so Blue holds them most often once he is
within reach, and Misty, whose Starmie scores highest, rarely gets here,
since the Kanto haunts fill first and take her. Study is a routine step
drawn from play style, and a remote setting keeps every aloof trainer out
before a score is read. It is the islands' only [Quiz](#quiz) haunt, and
the Sevii counterpart of the [Pokémon
School](#worked-example-pokémon-school)'s lesson.

## Worked example: Melemele beach

**Tags.** Region Alola; themes Water and Normal; not elite; no hometown;
activities relax and train (trainers come to rest on the sand and to work
their teams on it); setting public; capacity 1; quest Bring me, kind
drink. The haunt's name is `MELEMELE BEACH`. Map `MelemeleIsle_hns`, 57 by
38 tiles, the island's one map; its east, south, and Alola-sea edges all
meet water. The standing tile is (46, 34), at the south end of the east
beach, a strip of sand at x 44 to 48 on row 29 that widens to x 42 to 48
by row 34, with the sea on the next row; the buddy stands beside it,
derived, at (47, 34). Both are free of collision and of the map's objects,
warps, and triggers: the nearest object is the swimmer who loops through
the water at (50, 32), four columns east and two rows up from the standing
tile, and her sight runs along her own rows and columns, never along
row 34. The way in from the town is the two-tile gap at x 45 and 46, rows
27 to 29; the other, a sandy path west along rows 29 to 31, leads only to
the totem's pocket, where the Tapu sign's fast travel lands. The gap
carries two of the story's triggers, the Samson Oak reminder at (45, 27)
and (46, 27) and the Tapu Koko flyover at (45, 29) and (46, 29), five rows
above the standing tile, and the haunt neither reads nor moves them. The
rest of the island's story lies elsewhere on the map: Samson Oak's first
trigger at (20, 31), the totem at (34, 26) with its triggers at (34, 27)
and (35, 27), and the launch pier with the captain at (24, 33) and the
boat at (25, 35), twenty-two columns west. The haunt's lines speak of none
of it ([design rule 2](#design-rules)).

**Reach.** Alola is nobody's home, so the beach draws travellers only. The
S.S. Anne, with the S.S. Ticket, and the Route 13 boat, which takes only a
player carrying a STRANGE SOUVENIR, both call at Melemele ([S.S.
ferries](ss-ferries.md)). The player lands at the launch pier and walks
east, with no field move: the beach is on foot from the pier, so a player
who can reach Alola can do the quest on any day it is open ([design rule
5](#design-rules)).

**Quest.** A hot beach makes a trainer thirsty, and the ask is one cheap
item from the player's own Bag. The haunt uses the [Bring me](#bring-me)
proposal and authors its done line:

| Line | Text |
| --- | --- |
| Quest line | "Got a drink on you? Bring me one." |
| Done line | "Thanks. Just the thing on a hot beach." |

The kind is drink, the list of five in the Medicine pocket, as at the
[Lavaridge hot springs](#worked-example-lavaridge-hot-springs): FRESH
WATER, SODA POP, LEMONADE, MOOMOO MILK, and BERRY JUICE. A POTION or any
other medicine is refused with "That's not a drink."; with no drink in the
Bag, `YES` is followed by `NOT_READY` and `BYE`, and cancelling the Bag
screen ends the talk with `BYE`. The ask is small enough for a beginner to
meet and fits a trainer of any strength ([design rule 1](#design-rules)).

**Who's likely, and why.** The setting is public, so no aloof trainer is a
candidate: Glacia and Wallace, both Turtles with Water aces, would score 7
here, but never come. Scores at 5 badges (world progress 50; placeholder
weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Misty | 4 (Starmie, Water) | 0 | 1 (rising: train) | 5 | 25 |
| Giovanni | 2 (Persian, Normal) | 2 (Brawler: train) | 1 (rising) | 5 | 25 |
| Bruno | 0 | 2 (Brawler) | 1 (rising) | 3 | 9 |
| Bugsy | 0 | 2 (Sweeper: train) | 1 (rising) | 3 | 9 |
| Brawly | 0 | 2 (Brawler) | 1 (rising) | 3 | 9 |
| Drake | 0 | 2 (Sweeper) | 1 (rising) | 3 | 9 |
| Will | 2 (Slowbro, Water) | 0 | 1 (rising) | 3 | out of reach |

Will's TR is 81, one over the band's 80, until 6 badges, and Bruno and
Drake are out of reach at 0 to 3 badges and at 0 to 4. Misty's and
Giovanni's scores are the highest, but Kanto's haunts fill first and
nearly always take them: the beach is open on about 25% of days
([days](#days-badges-and-placement)), two of the islands' eight haunts a
day, and on its open days:

- **Brawly** holds it most often through 3 badges, on 24% to 26%, with
  **Bugsy** on 19% to 24% and **Giovanni** on 10% to 15%.
- Through 3 badges the beach stands empty on 36% to 44% of its open days,
  and on 12% at 4 badges.
- **Bruno** joins at 4 badges, once within reach, and holds it most often
  there, on 28%; **Drake** joins at 5 badges with 14% to 18%, and **Will**
  at 6 with 3% to 8%.
- From 5 badges the beach is a mix: **Giovanni** holds it on 16% to 21%,
  **Bruno** on 16% to 21%, **Brawly** on 15% to 20%, **Bugsy** on 11% to
  18%, and **Misty** on 6% to 10%.

The scenes below each follow a different save.

**Scene 1: Brawly, a SODA POP** (1 badge, world progress 10, day 78). The
beach is open, and the draw falls on Brawly (9 of 9), the only candidate
left: Misty, Giovanni, and Bugsy were drawn first, at the Cerulean Cape,
the Johto Safari Zone, and the Fighting Dojo. He is a Stranger: his TR is
24, so his fame threshold, `min(80, 24 − 10) = 14`, is above the player's
TR 10, and he introduces himself. The player's Bag holds a SODA POP, the
cheapest drink they have, and a POTION:

```text
BRAWLY: I'm BRAWLY! Fighting and surfing, that's my whole     MEET
        deal!
BRAWLY: Hey! Quick question!                                  ASK
BRAWLY: Got a drink on you? Bring me one.                     quest line
> Yes
BRAWLY: Awesome! Totally righteous, dude!                     YES
  (the Bag opens on the Medicine pocket; the player picks the
   SODA POP, which leaves the Bag)
BRAWLY: Thanks. Just the thing on a hot beach.                done line
BRAWLY: Whoa! You made a much bigger splash than I expected!  PRAISE
BRAWLY: Take this BLACK BELT! Keep riding high!               GIFT
BRAWLY: Later! Stay stoked!                                   BYE
```

BLACK BELT is the first entry of his
[pool](notable-haunt-reward-pools.md#brawly), and the quest makes him Met
(10 points). The POTION stays in the Bag.

**Scene 2: Giovanni, a cancelled Bag** (5 badges, world progress 50, day
15). The beach is open, and the draw falls on Giovanni (25 of 43), against
Bruno's 9 and Brawly's 9: Misty, Bugsy, and Drake were drawn first, at the
Lake of Rage, Viridian Forest, and the Lilycove harbour. His TR is 60, so
his fame threshold, `min(80, 60 − 10) = 50`, is at or below the player's
TR 50: he has heard of them. The player carries a LEMONADE and opens the
Bag, then thinks better of it:

```text
GIOVANNI: So. You are {PLAYER}. I have heard your name.       HEARD
          Often.
GIOVANNI: I have a proposition.                               ASK
GIOVANNI: Got a drink on you? Bring me one.                   quest line
> Yes
GIOVANNI: A wise decision.                                    YES
  (the Bag opens on the Medicine pocket; the player cancels)
GIOVANNI: Go. We will meet again.                             BYE
```

Nothing is lost, and the quest stays open this placement. He has
introduced himself, so on the next talk he greets with `AGAIN`, then
proposes again:

```text
GIOVANNI: You again. I am beginning to remember your face.    AGAIN
  (ASK, the proposal, YES, and the Bag; the player picks the
   LEMONADE, which leaves the Bag)
GIOVANNI: Thanks. Just the thing on a hot beach.              done line
GIOVANNI: Impressive. I rarely have cause to say that.        PRAISE
GIOVANNI: Take this NUGGET. Consider it a loan, not a         GIFT
          kindness.
GIOVANNI: Go. We will meet again.                             BYE
```

NUGGET is the first entry of his
[pool](notable-haunt-reward-pools.md#giovanni), and the quest makes him
Met (10 points).

**Scene 3: an empty beach** (1 badge, world progress 10, day 21). The
beach is open today, but no one stands at the standing tile. Misty,
Giovanni, Bugsy, and Brawly were drawn first, at the Vermilion harbour,
Mt. Mortar, Oldale Town, and Shoal Cave, so the pool is empty and the
haunt stays empty. The buddy's tile is empty too. No other trainer is a
candidate on the beach at 1 badge, since Bruno, Drake, and Will are not
yet within reach.

**What this example shows.** A hot beach is thirsty work, so the ask is
one cheap drink from the Bag: the cheapest the player holds, handed over
in one talk, or cancelled with nothing lost. Alola draws travellers only,
so every trainer on the beach is a long way from home, and the islands
fill last, so the beach is empty on two open days in five before 4 badges.
The pair stands off the story's paths on the east beach, past the gap that
carries the Oak and Tapu Koko triggers, and the lines never mention the
island's own tale. The draw follows play style: training is the Brawler's
and the Sweeper's activity, so the early beach is Brawly's and Bugsy's,
then Bruno's and Giovanni's, with Drake coming at 5 badges.

## Worked example: Akala Forest

**Tags.** Region Alola; themes Grass and Bug; not elite; no hometown;
activities sightsee and train (trainers wander the forest, and work their
teams on its wild Pokémon); setting remote; capacity 1; quest Catch me
one, `{LOCAL}` ORICORIO. Map `Akala_Forest_hns`, 31 by 24 tiles, a forest
of Akala Isle: a route-type map with no edges of its own, whose four warps
all lead back to Akala Isle, two at the south, (2, 22) and (3, 22), and
two at the north-east, (29, 3) and (29, 4). The standing tile is (4, 19),
in the south-west chamber, three rows above the south warps; the buddy
stands beside it, derived, at (5, 19). Both are free of collision and of
the map's objects: the nearest are the Pichu at (2, 15), four rows up, and
the bug catcher at (8, 16), three rows up and three columns across from
the buddy's tile. Neither tile shares a row or a column with the bug
catcher, so neither is on his line of sight. The haunt's lines never speak
of the island's story ([design rule 2](#design-rules)).

**Reach.** Alola is nobody's home, so the forest draws travellers only.
The islands are linked only by Surf until the Tapu signs open fast travel
([Alola encounters](alola-encounters.md)), so the player surfs from
Melemele to Akala Isle and enters the forest by its south door: the forest
is a Surf away. The catch itself needs no field move: ORICORIO lives in
the forest's grass.

**Quest.** The catch species is one the player can show at any world
progress, so it is a slot's own cap ([design rule 5](#design-rules)): not
FOMANTIS, whose slot is capped at LURANTIS, and not PASSIMIAN or
EXEGGCUTE, each found by day only. ORICORIO is on the forest's own [land
table](alola-encounter-tables.md) as a slot of its own, slot 10, the
Pom-Pom form alone, by day and by night, at 4% of land encounters, and it
never evolves, so it can be caught at every stage. It is a one-in-25 find,
a short wait in the grass. The haunt authors:

| Line | Text |
| --- | --- |
| Quest line | "A wild ORICORIO lives around here. Catch one and show me?" |
| Done line | "That's a fine one. Thanks for showing me." |

`YES` gives the trainer's `YES` and `BYE`. The next talk with an ORICORIO
in the party or the boxes opens the storage screen with everything else
dimmed; showing it plays the done line, `PRAISE`, the next reward-pool
entry through `GIFT`, and `BYE`, worth +10 friendship, and the player
keeps the ORICORIO. Any form counts: the four styles share one Pokédex
number, so the Pa'u ORICORIO that lives on Akala Isle answers as well as
the Pom-Pom one in the forest. With none to show, it is `NOT_READY` and
`BYE`.

**Who's likely, and why.** The setting is remote and the forest is not
elite, so no aloof trainer is a candidate. Scores at 5 badges (world
progress 50; placeholder weights):

| Trainer | Theme | Style | Momentum | Score | Weight |
| --- | ---: | ---: | ---: | ---: | ---: |
| Bugsy | 4 (Scizor, Bug) | 2 (Sweeper: train) | 1 (rising: train) | 7 | 49 |
| Brock | 0 | 2 (Field marshal: sightsee) | 1 (rising) | 3 | 9 |
| Misty | 0 | 2 (Field marshal) | 1 (rising) | 3 | 9 |
| Giovanni | 0 | 2 (Brawler: train) | 1 (rising) | 3 | 9 |
| Bruno | 0 | 2 (Brawler) | 1 (rising) | 3 | 9 |
| Brawly | 0 | 2 (Brawler) | 1 (rising) | 3 | 9 |
| Drake | 0 | 2 (Sweeper) | 1 (rising) | 3 | 9 |
| Will | 0 | 2 (Field marshal) | 1 (rising) | 3 | out of reach |

Will's TR is 81, one over the band's 80, until 6 badges, and Bruno and
Drake are out of reach until 4 and 5 badges. Bugsy's signature SCIZOR
makes the forest his, and the rest score alike: the forest is open on
about 26% of days ([days](#days-badges-and-placement)), two of the
islands' eight haunts a day, and on its open days:

- **Bugsy** holds it most often from 4 badges, on 27% to 36%, and through
  3 badges he leads too, on 22% to 26%, with **Brawly** close behind on
  21% to 23%, with the forest empty on 36% to 45% of its open days.
- **Bruno** joins at 4 badges, once within reach, with 13% to 21%, and
  **Drake** at 5, with 12% to 16%.
- **Giovanni** takes 7% to 12% over the journey, **Brock** 2% to 7%, and
  **Misty** 1% to 5%; **Will** joins at 6 badges with 3% to 7%.
- From 5 badges the forest stands empty on 3% or less of its open days.

The scenes below each follow a different save.

**Scene 1: Bugsy, a catch for the researcher** (1 badge, world progress
10, day 4). The forest is open, and the draw falls on Bugsy (49 of 49),
the only candidate left: Brawly, Brock, Misty, and Giovanni were drawn
first, at Route 1, the Celadon rooftop, the Burned Tower, and the Hoenn
Safari Zone. He is a Stranger: his TR is 26, so his fame threshold,
`min(80, 26 − 10) = 16`, is above the player's TR 10, and he introduces
himself:

```text
BUGSY: I'm BUGSY! I never lose when it comes to Bug POKéMON!  MEET
BUGSY: Oh! Hey, hey, wait a second!                           ASK
BUGSY: A wild ORICORIO lives around here. Catch one and show  quest line
       me?
> Yes
BUGSY: Yes! Science thanks you! I do, too!                    YES
BUGSY: Bye! If you spot a rare bug, tell me first!            BYE
```

The player has no ORICORIO yet, so the next talk finds none to show: the
storage screen doesn't open.

```text
BUGSY: Hi again! I'm starting to learn your habits. For       AGAIN
       research!
BUGSY: Not yet! Every bug has to molt before it grows.        NOT_READY
BUGSY: Bye! If you spot a rare bug, tell me first!            BYE
```

The player walks into the grass round the forest, and after a short while
(the ORICORIO's own slot is one encounter in 25) catches one. Back at the
standing tile:

```text
BUGSY: Hi again! I'm starting to learn your habits. For       AGAIN
       research!
  (the storage screen opens over the party and boxes, with
   everything but ORICORIO dimmed; the player picks the
   ORICORIO, which stays in the party)
BUGSY: That's a fine one. Thanks for showing me.              done line
BUGSY: Wow! That was amazing! Can I write it down?            PRAISE
BUGSY: Take this SILVER POWDER! I found it during my          GIFT
       research.
BUGSY: Bye! If you spot a rare bug, tell me first!            BYE
```

SILVER POWDER is the first entry of his
[pool](notable-haunt-reward-pools.md#bugsy), and the quest makes him Met
(10 points).

**Scene 2: Drake, a different form** (5 badges, world progress 50, day
17). The forest is open, and the draw falls on Drake (9 of 18), against
Bruno's 9: Bugsy, Brock, Misty, Giovanni, and Brawly were drawn first, at
Petalburg Woods, the Goldenrod Game Corner, the Cerulean Cape, Mt. Moon
outside, and Tanoby Ruins. The roll lands on the second 9. His TR is 79,
so his fame threshold, `min(80, 79 − 10) = 69`, is above the player's TR
50, and he introduces himself. The player already holds a Pa'u ORICORIO,
caught on Akala Isle on the way:

```text
DRAKE: I am DRAKE. I raise dragons. Do you know what that     MEET
       takes?
DRAKE: Hmph. Listen.                                          ASK
DRAKE: A wild ORICORIO lives around here. Catch one and show  quest line
       me?
> Yes
DRAKE: Good. That took virtue.                                YES
DRAKE: Go. And keep your heart strong.                        BYE
```

The asked bit is set, so the next talk opens the storage screen at once:

```text
DRAKE: You again. I am beginning to take note of you.         AGAIN
  (the storage screen opens; the player picks the Pa'u
   ORICORIO in the box, which stays there)
DRAKE: That's a fine one. Thanks for showing me.              done line
DRAKE: Superb! You have earned my respect.                    PRAISE
DRAKE: Take this DRAGON FANG. A worthy trainer should have    GIFT
       it.
DRAKE: Go. And keep your heart strong.                        BYE
```

DRAGON FANG is the first entry of his
[pool](notable-haunt-reward-pools.md#drake), and the quest makes him Met
(10 points). The forest's own Pom-Pom form was never needed: the form
doesn't matter, the species does.

**Scene 3: an empty forest** (0 badges, world progress 0, day 9). The
forest is open today, but no one stands at the standing tile. The five
candidates, Brawly, Giovanni, Misty, Bugsy, and Brock, were drawn first,
at the Fighting Dojo, the Safari Zone, the Olivine Café, Mt. Mortar, and
the Lavaridge hot springs, so the pool is empty and the haunt stays empty.
The buddy's tile is empty too. The empty forest is the state of a new
save, not of the haunt: it stands empty on 45% of its open days at 0
badges.

**What this example shows.** Catching is the challenge, and the ask sends
the player into the grass for a Pom-Pom ORICORIO: a slot of its own, found
by day and by night, that never evolves, so it can be shown at every
stage. The player keeps the POKéMON, so one can show for any trainer who
asks, and any form counts, so a Pa'u from the island answers too. The
forest is the Grass and Bug place and Bugsy's by fit, with the others
drawn on sightsee and train, but it is Alola, which draws travellers only,
and the islands fill last, so before 4 badges it stands empty on more than
a third of its open days. On a new save Bugsy and Brawly hold it about as
often as each other; from 4 badges it is Bugsy's on about a third of its
open days.

## Kanto haunts

The v0 Kanto list, in catalog order, as the catalog holds it. Every map exists under
`game/data/maps/`; Seafoam and Cinnabar use the FRLG port's maps, since
Wayfarer has no HNS versions of them
([retirement](frlg-cinnabar-seafoam-hns-retirement.md)). Every haunt's
worked example gives its standing tile, and its exits or lost spots where
the quest has them, checked against collision and the map's objects; the
catalog generator rechecks them.
Every haunt has capacity 1.

| # | Haunt | Maps | Themes | Elite | Hometown | Activities | Setting | Quest |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | Route 1 | `Route1_hns` | Normal, Flying | – | – | train | public | Bring me: a healing item |
| 2 | Viridian City | `ViridianCity_hns` | Ground | – | – | sightsee | public | Courier |
| 3 | Viridian Forest | `ViridianForest_hns` | Bug, Grass | – | – | study, sightsee | remote | Catch me one: Pikachu |
| 4 | Pewter Museum | `PewterCity_Museum_1F_hns` | Rock | – | Pewter | study, sightsee | public | Quiz |
| 5 | Mt. Moon outside | `MtMoon_Outside_hns` | Rock, Fairy | – | – | sightsee | remote | Lost something: by the white rock, by the boulders |
| 6 | Cerulean Cape | `Route25_hns` | Water | – | Cerulean | relax, sightsee | remote | Lost something: near the fence, by the rocks, by the pond |
| 7 | Rock Tunnel | `RockTunnel_B1F_hns`, `RockTunnel_1F_hns` | Rock, Fighting | – | – | train | remote | Walk with me: from the north Route 10 entrance to the south one |
| 8 | Power Plant | `Route10_PowerPlantEntrance_hns`, `PowerPlant_Frlg` | Electric | – | – | study | remote | Catch me one: Voltorb |
| 9 | Lavender Soul House | `LavenderTown_SoulHouse_hns` | Ghost | – | – | lie low | public | Egg sitting |
| 10 | Vermilion harbour | `VermilionCity_PortOutside_hns`, `VermilionCity_PortInside_hns` | Water, Electric | – | Vermilion | sightsee | public | Walk with me, by sea |
| 11 | Celadon Game Corner | `CeladonCity_GameCorner_hns` | – | – | – | gamble | public | One on one |
| 12 | Celadon rooftop | `CeladonCity_DepartmentStore_RoofDay_hns`, `CeladonCity_DepartmentStore_RoofNight_hns` | Grass | – | Celadon | sightsee | public | Bring me: a drink |
| 13 | Saffron Fighting Dojo | `SaffronCity_FightingDojo_hns` | Fighting | – | Saffron | train | public | Swap battle |
| 14 | Dojo back room | `SaffronCity_FightingDojoVIP_hns` | Psychic | TR 80 | Saffron | study | remote | Quiz |
| 15 | Diglett's Cave | `DiglettsCave_EntranceNorth_hns`, `DiglettsCave_Tunnel_hns`, `DiglettsCave_EntranceSouth_hns` | Ground | – | – | train, lie low | remote | Walk with me: from the Route 2 entrance to the Vermilion exit |
| 16 | Safari Zone | `FuchsiaCity_SafariZoneEntrance_hns` and its Beach, Brush, Cave, and Mountain areas | Normal, Poison | – | Fuchsia | sightsee | public | Catch me one: Furfrou |
| 17 | Seafoam Islands | `SeafoamIslands_1F_Frlg` | Ice, Water | – | – | train | remote | One on one |
| 18 | Cinnabar shore | `CinnabarIsland_Frlg` | Fire | – | Cinnabar | relax, sightsee | public | Trade |
| 19 | Victory Road | `VictoryRoadKanto_1F_hns`, `VictoryRoadKanto_B1F_hns`, `VictoryRoadKanto_B2F_hns` | Rock, Fighting, Dragon | TR 80 | – | train | remote | Walk with me: from the Reception Gate entrance to the Route 23 exit |
| 20 | Cerulean Cave | `CeruleanCave_1F_hns`, `CeruleanCave_B1F_hns`, `CeruleanCave_B2F_hns` | Psychic | TR 80 | – | train | remote | Catch me one: Ditto |
| 21 | Indigo Plateau Pokémon Center | `IndigoPlateau_PokemonCenter_hns` | – | TR 80 | – | relax, study | public | Quiz |
| 22 | League plaza | `Route23_hns` | Dragon, Water | TR 80 | – | train, sightsee | remote | Handicap |

Notes:

- **Names.** The Haunt column is each haunt's `Name` tag, in capitals in
  game ("CERULEAN CAPE"). Two exceed 20 characters and shorten: Saffron
  Fighting Dojo to "FIGHTING DOJO", and Indigo Plateau Pokémon Center to
  "INDIGO PLATEAU". The League plaza is "LEAGUE PLAZA", since the
  Plateau's name is taken.
- **Sabrina's haunt.** Sabrina is aloof, so she can only be placed at a
  remote elite haunt. The Dojo back room (the Dojo's rematch room today) is
  Saffron's: its Psychic theme and Saffron hometown make her its best fit
  from TR 80, and it absorbs the rematch room.
- **Aloof trainers in Kanto** can only reach the Dojo back room, Victory
  Road, Cerulean Cave, and the League plaza. Cerulean Cave's Catch me one
  is open to all of them (Agatha, Sabrina, Lance, Glacia, Wallace, and
  Steven), though only Sabrina and Steven score enough to be drawn there,
  and the Indigo Plateau Pokémon Center is public, so no aloof trainer
  goes there. The League plaza's Handicap gate admits only Steven,
  Wallace, and Lance ([worked example](#worked-example-league-plaza)).
- **Catch species** come from each haunt's v2 wild table: Pikachu,
  Voltorb (the old generating hall), Furfrou, and Ditto.
  Under [wild encounters v2](../prds/wild-encounters-v2.md) the Kanto Safari
  Zone holds a third of Kalos, so its catch is Furfrou from the
  [Safari tables](safari-encounter-tables.md); the other three are in the
  [Kanto tables](kanto-encounter-tables.md).
- **No Pallet Town haunt** for now. A Catch me one for Krabby there
  can't be done early (Krabby lives only in Pallet's water, so it needs
  Surf or a rod), yet the haunt could open on a new save.
- **Retired cameos.** The HNS cameos at Diglett's Cave (Brock), Route 25
  (Misty), Route 10 (Lt. Surge), Celadon City (Erika), and the Reception
  Gate (Janine) fell inside or next to these haunts, and are retired
  ([cameos](#cameos-and-the-dojo)); Blaine's stood on HNS Cinnabar, which
  Wayfarer doesn't load.

## Johto haunts

The Johto list, in catalog order after Kanto's, as the catalog holds it.
Every map exists under `game/data/maps/`. Every haunt's worked example gives
its standing tile, and its exits or lost spots where the quest has them,
checked against collision and the map's objects; the catalog generator
rechecks them. Every haunt has capacity 1.

| # | Haunt | Maps | Themes | Elite | Hometown | Activities | Setting | Quest |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 23 | Cherrygrove City | `CherrygroveCity_hns` | – | – | – | sightsee, relax | public | Courier |
| 24 | Trainer School | `VioletCity_TrainerSchool_hns` | – | – | Violet | study | public | Quiz |
| 25 | Sprout Tower | `SproutTower_1F_hns` | Grass, Flying | – | – | train | public | Handicap |
| 26 | Ruins of Alph | `RuinsOfAlph_Outside_hns` | Psychic, Rock | – | – | study, sightsee | remote | Catch me one: Smeargle |
| 27 | Union Cave | `UnionCave_1F_hns` | Rock, Ground, Water | – | – | train | remote | Walk with me: from the Route 32 entrance to the Route 33 exit |
| 28 | Ilex Forest | `IlexForest_hns` | Grass, Bug | – | – | sightsee, lie low | remote | Catch me one: Pichu |
| 29 | Route 34 Day-Care | `Route34_DayCare_hns` | – | – | – | relax, sightsee | public | Egg sitting |
| 30 | Goldenrod Game Corner | `GoldenrodCity_GameCorner_hns` | – | – | Goldenrod | gamble, sightsee | public | Swap battle |
| 31 | National Park | `NationalPark_Normal_hns` | Bug, Normal | – | – | relax, sightsee | public | Wanted |
| 32 | Burned Tower | `BurnedTower_1F_hns` | Ghost, Fire | – | – | lie low, sightsee | remote | Lost something: near the west wall, by the stone statue, in the east passage |
| 33 | Moomoo Farm | `Route39_Barn_hns` | Normal | – | – | relax | public | Bring me: a berry |
| 34 | Olivine harbour | `OlivineCity_PortOutside_hns`, `OlivineCity_PortInside_hns` | Water | – | Olivine | sightsee | public | Walk with me, by sea |
| 35 | Olivine Café | `OlivineCity_Cafe_hns` | Water | – | Olivine | relax, sightsee | public | Trade |
| 36 | Cianwood shore | `CianwoodCity_hns` | Fighting | – | Cianwood | train | public | Bring me: a healing item |
| 37 | Johto Safari Zone | `SafariZone_Low_Left_hns` | Normal, Ground | – | – | sightsee | public | Catch me one: Dedenne |
| 38 | Mt. Mortar | `MtMortar_1F_South_hns` | Fighting, Rock | – | – | train | remote | Catch me one: Tyrogue |
| 39 | Lake of Rage | `LakeOfRage_hns` | Water, Dragon | – | – | sightsee, relax | remote | Lost something: on the west shore, by the lakeside sign, near the cottage |
| 40 | Tohjo Falls | `TohjoFalls_Cavern_hns` | Water, Rock | – | – | train, sightsee | remote | One on one |
| 41 | Mt. Silver | `MtSilver_Outside_hns` | Ice, Dark, Dragon | TR 120 | – | train | remote | One on one |

**Who's likely.** On its open days, from the host mirror over days 2 to
3000, with badges as the Johto worked examples count them
([days](#days-badges-and-placement)). Each haunt's worked example quotes
its own numbers, held to the mirror by test; this table is the overview.
A range from 0% means the trainer is out of reach, or kept from the haunt,
at first.

| Haunt | Open | Before 8 badges | From 8 badges |
| --- | ---: | --- | --- |
| Cherrygrove City | 16–21% | Whitney 16–49%, Jasmine 13–34%, Falkner 12–21% | Pryce 12–33%, Falkner 12–26%, Whitney 11–28% |
| Trainer School | 17–22% | Falkner 0–70%, Blue 12–57%, Brock 5–20% | Falkner 55–66%, Blue 12–19%, Will 7–11% |
| Sprout Tower | 17–22% | Drake 0–49%, Will 0–25%, Koga 0–24% at 0 and 1 badges; empty after | empty |
| Ruins of Alph | 17–22% | Blue 15–35%, Giovanni 16–24%, Misty 13–26% | Will 19–28%, Misty 16–21%, Blue 16–21% |
| Union Cave | 17–22% | Chuck 0–36%, Jasmine 11–41%, Giovanni 12–28% | Chuck 17–28%, Jasmine 12–20%, Giovanni 11–18% |
| Ilex Forest | 17–22% | Bugsy 0–59%, Morty 14–64%, Falkner 11–32% | Bugsy 29–43%, Falkner 11–21%, Koga 10–15% |
| Route 34 Day-Care | 17–21% | Jasmine 16–47%, Falkner 13–34%, Pryce 0–32% | Pryce 11–35%, Falkner 12–26%, Whitney 10–25% |
| Goldenrod Game Corner | 17–21% | Falkner 19–57%, Whitney 0–58%, Brock 9–19% | Whitney 35–46%, Falkner 17–31%, Will 10–20% |
| National Park | 17–20% | Whitney 31–45%, Falkner 27–33%, Bugsy 14–19% | Whitney 28–38%, Falkner 26–37%, Bugsy 9–19% |
| Burned Tower | 16–21% | Morty 0–75%, Blue 6–44%, Falkner 7–36% | Morty 60–69%, Falkner 7–13%, Koga 5–11% |
| Moomoo Farm | 16–21% | Whitney 47–68%, Falkner 21–30%, Giovanni 6–11% | Whitney 42–57%, Falkner 20–31%, Pryce 6–17% |
| Olivine harbour | 16–21% | Chuck 0–63%, Misty 16–32%, Falkner 6–50% | Chuck 25–38%, Misty 21–27%, Jasmine 13–18% |
| Olivine Café | 17–21% | Chuck 0–47%, Misty 15–32%, Whitney 5–35% | Jasmine 25–30%, Chuck 17–23%, Misty 15–20% |
| Cianwood shore | 16–20% | Brawly 20–58%, Bugsy 11–35%, Chuck 0–45% | Chuck 42–50%, Bruno 14–24%, Brawly 15–21% |
| Johto Safari Zone | 16–20% | Falkner 24–32%, Whitney 12–29%, Jasmine 11–23% | Falkner 24–33%, Pryce 11–20%, Brock 9–15% |
| Mt. Mortar | 17–22% | Brawly 21–40%, Chuck 0–33%, Giovanni 13–26% | Chuck 22–28%, Bruno 17–24%, Brawly 16–25% |
| Lake of Rage | 17–21% | Chuck 0–49%, Misty 9–22%, Whitney 5–29% | Drake 17–27%, Chuck 16–26%, Misty 13–24% |
| Tohjo Falls | 16–21% | Chuck 0–49%, Misty 9–18%, Brock 10–20% | Chuck 30–36%, Misty 12–18%, Brock 9–14% |
| Mt. Silver | 20% from 16 badges | – | Clair 24–27%, Drake 13–17%, Karen 12–16% (from 16 badges) |

Notes:

- **Names.** Two exceed 20 characters and shorten: the Violet Trainer
  School to "TRAINER SCHOOL", and the Goldenrod Game Corner to "GAME
  CORNER". The café is "OLIVINE CAFE", as the game spells it.
- **One map each.** Sprout Tower, the Burned Tower, and Mt. Mortar list
  only the floor their quest uses; their upper and lower floors serve no
  part of it. The National Park lists only its everyday map: a
  player who enters the Bug-Catching Contest is taken to its contest copy,
  where no trainer stands.
- **Regulars.** Falkner holds the Trainer School, Morty the Burned Tower,
  and Whitney Moomoo Farm on about half to three quarters of their open
  days once they can, as Erika holds the Celadon rooftop: each is still a
  draw, with others most days ([design rule 4](#design-rules)).
- **Handicap at Sprout Tower.** Its pool holds only trainers who pass the
  gate ([fill](#fill)): at 0 and 1 badges, Drake, Will, Koga, and Bruno,
  40 to 45 TR ahead. From 2 badges nobody within reach is far enough
  ahead, and the tower is empty on its open days
  ([worked example](#worked-example-sprout-tower)).
- **Catch species** are each a slot's own cap, so they can be caught at
  every world progress: Smeargle outside the Ruins of Alph, Pichu in Ilex
  Forest (not Paras, whose slot is PARASECT-capped and late in the game
  rolls only Parasect), Dedenne in the Johto Safari Zone's low-left
  area ([Safari tables](safari-encounter-tables.md#johto-safari-low-left)),
  and Tyrogue on Mt. Mortar's 1F south.
- **Mt. Silver** is Johto's elite haunt, from TR 120. Its themes are Ice,
  Dark, and Dragon, for the mountain's snow and dark and its dragon
  masters.
- **Reach.** Cianwood needs Surf or Fly, and the Johto Safari Zone is
  past Cianwood through the Cliff Edge Gate; Mt. Silver needs its own
  approach. Before that, a trainer drawn there is out of the player's
  reach, as at the Seafoam Islands. Tohjo Falls's standing tile is on
  the east shelf, (64, 22), inside the door from Route 27's eastern end;
  the west door's ledge isn't reached on foot.
- **Story.** Bugsy stays out of Ilex Forest until his badge, Whitney out
  of Goldenrod's haunts until the Radio Tower quiz is solved, Jasmine out
  of Olivine's while she tends AMPHY, and Giovanni away from Tohjo Falls
  ([qualifier 4](#candidates)). Lance at the Lake of Rage is aloof and
  never placed there; his story copy stands on the Lake while the
  Mahogany adventure runs. No haunt stands in the Radio Tower, whose
  takeover the story owns. The Burned Tower's lines never speak of the
  beasts or Eusine ([design rule 2](#design-rules)).
- **Retired cameos.** The HNS Johto leader cameos are retired with the
  Kanto ones ([cameos](#cameos-and-the-dojo)).

## Hoenn haunts

The Hoenn list, in catalog order after Johto's, as the catalog holds it.
Every map exists under `game/data/maps/`. Every haunt's worked example gives
its standing tile, and its exits or lost spots where the quest has them,
checked against collision and the map's objects; the catalog generator
rechecks them. Every haunt has capacity 1.

| # | Haunt | Maps | Themes | Elite | Hometown | Activities | Setting | Quest |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 42 | Oldale Town | `OldaleTown` | – | – | – | sightsee, train | public | Courier |
| 43 | Petalburg Woods | `PetalburgWoods` | Bug, Grass | – | – | sightsee, relax | remote | Catch me one: Wurmple |
| 44 | Pokémon School | `RustboroCity_PokemonSchool` | – | – | Rustboro | study, sightsee | public | Quiz |
| 45 | Granite Cave | `GraniteCave_1F` | Rock, Steel, Fighting | – | – | train | remote | Catch me one: Mawile |
| 46 | Seashore House | `Route109_SeashoreHouse` | – | – | – | relax, train | public | Swap battle |
| 47 | Slateport market | `SlateportCity` | – | – | – | sightsee, gamble | public | Trade |
| 48 | Mauville Game Corner | `MauvilleCity_GameCorner` | – | – | Mauville | gamble | public | Lost something: by the slots, by the roulette, in the east corner |
| 49 | Route 117 Day-Care | `Route117_PokemonDayCare` | – | – | – | study, relax | public | Egg sitting |
| 50 | Trainer Hill | `TrainerHill_Entrance` | – | – | – | train | public | Handicap |
| 51 | Fiery Path | `FieryPath` | Fire, Ground | – | – | train | remote | Walk with me: from the south Route 112 entrance to the north one |
| 52 | Lavaridge hot springs | `LavaridgeTown` | Fire, Ground | – | – | relax, sightsee | public | Bring me: a drink |
| 53 | Fortree City | `FortreeCity` | Flying, Bug | – | Fortree | sightsee, relax | public | Bring me: a berry |
| 54 | Mt. Pyre | `MtPyre_1F` | Ghost, Psychic | – | – | lie low, sightsee | remote | Lost something: by the north graves, near the east stairs, by the west door |
| 55 | Hoenn Safari Zone | `Route121_SafariZoneEntrance`, `SafariZone_South` | Normal, Flying | – | – | sightsee | public | Wanted |
| 56 | Lilycove harbour | `LilycoveCity_Harbor` | Water, Flying | – | – | sightsee, relax | public | Walk with me, by sea |
| 57 | Shoal Cave | `ShoalCave_LowTideEntranceRoom` | Ice, Water | – | – | train | remote | One on one |
| 58 | Hoenn Victory Road | `VictoryRoad_1F` | Fighting, Dragon, Steel | TR 80 | – | train | remote | One on one |
| 59 | Battle Frontier | `BattleFrontier_OutsideWest` | – | TR 80 | – | train, study | public | Swap battle |

**Who's likely.** On its open days, from the host mirror over days 2 to
3000, with badges as the Johto and Hoenn worked examples count them
([days](#days-badges-and-placement)). Each haunt's worked example quotes
its own numbers, held to the mirror by test; this table is the overview.
A range from 0% means the trainer is out of reach, or kept from the haunt,
at first.

| Haunt | Open | Before 8 badges | From 8 badges |
| --- | ---: | --- | --- |
| Oldale Town | 17–19% | Norman 16–41%, Bugsy 9–23%, Brawly 11–20% | Norman 13–20%, Sidney 15–19%, Bruno 8–13% |
| Petalburg Woods | 16–18% | Bugsy 43–49%, Roxanne 0–42%, Brock 4–9% | Bugsy 39–50%, Roxanne 25–35%, Brock 6–11% |
| Pokémon School | 16–18% | Roxanne 0–58%, Blue 14–53%, Wattson 0–28% | Roxanne 31–47%, Wattson 21–37%, Blue 12–15% |
| Granite Cave | 17–19% | Bugsy 13–31%, Roxanne 8–33%, Brawly 0–20% | Bruno 15–18%, Brawly 15–19%, Bugsy 13–19% |
| Seashore House | 18–20% | Norman 13–30%, Roxanne 16–30%, Brawly 11–17% | Sidney 14–19%, Roxanne 13–19%, Norman 13–19% |
| Slateport market | 18–20% | Flannery 31–67%, Winona 27–46%, Brock 3–12% | Flannery 33–56%, Winona 22–35%, Will 10–13% |
| Mauville Game Corner | 15–17% | Flannery 24–53%, Wattson 0–55%, Winona 21–48% | Wattson 48–52%, Flannery 25–29%, Winona 22–24% |
| Route 117 Day-Care | 17–19% | Roxanne 26–60%, Blue 22–35%, Wattson 0–33% | Wattson 26–51%, Roxanne 16–27%, Blue 14–23% |
| Trainer Hill | 16–18% | Bruno 36–57%, Drake 29–43%, Sidney 0–35% at 0 and 1 badges; empty after | empty |
| Fiery Path | 17–19% | Giovanni 19–24%, Norman 6–34%, Blue 5–23% | Flannery 19–27%, Giovanni 13–25%, Drake 10–15% |
| Lavaridge hot springs | 17–19% | Roxanne 8–45%, Giovanni 14–27%, Flannery 0–55% | Flannery 29–44%, Giovanni 13–21%, Brock 12–19% |
| Fortree City | 17–19% | Bugsy 11–47%, Roxanne 4–42%, Winona 0–46% | Winona 45–52%, Drake 12–20%, Bugsy 10–16% |
| Mt. Pyre | 17–19% | Phoebe 0–75%, Juan 7–49%, Brawly 4–31% | Phoebe 55–68%, Will 9–16%, Misty 8–13% |
| Hoenn Safari Zone | 17–19% | Winona 24–43%, Norman 21–47%, Brock 2–11% | Norman 21–27%, Drake 15–28%, Winona 19–24% |
| Lilycove harbour | 16–19% | Winona 18–41%, Juan 18–41%, Roxanne 5–17% | Juan 21–26%, Winona 16–23%, Drake 15–22% |
| Shoal Cave | 17–19% | Juan 28–62%, Norman 9–24%, Sidney 0–25% | Juan 24–38%, Sidney 21–30%, Norman 9–14% |
| Hoenn Victory Road | 18% from 8 badges | – | Brawly 10–17%, Bugsy 9–15%, Juan 9–15% (from 8 badges) |
| Battle Frontier | 15% from 8 badges | – | Norman 14–20%, Blue 10–15%, Sidney 7–18% (from 8 badges) |

Notes:

- **Names.** Two exceed 20 characters and shorten: Rustboro's Pokémon
  School to "POKéMON SCHOOL", and Lavaridge's hot springs to "HOT
  SPRINGS". "MAUVILLE GAME CORNER" fits at exactly 20. Two take the
  region's name, since Kanto has a place of the same name and Courier
  names the haunt: "HOENN SAFARI ZONE" and "HOENN VICTORY ROAD".
- **One map each,** but for the Safari Zone. Mt. Pyre and the Hoenn
  Victory Road list only the floor their quest uses. Shoal Cave lists only
  its low-tide entrance room: high tide is a layout of the same room, and
  the haunt's tiles are dry at both. The Hoenn Safari Zone's trainer stands
  in the Route 121 entrance, which needs no POKéBLOCK CASE or fee, and its
  Wanted reads the zone's south area
  ([Safari tables](safari-encounter-tables.md#hoenn-safari-south)), whose
  Kalos species are pooled day and night.
- **Regulars.** Phoebe holds Mt. Pyre, where she trained, on 50% to 75%
  of its open days from 4 badges, when she is in reach; Flannery the Slateport market and
  Juan Shoal Cave on up to about two thirds early on; and Wattson the Game
  Corner and Winona Fortree on about half once they can, as Morty holds the
  Burned Tower. Each is still a draw, with others most days
  ([design rule 4](#design-rules)).
- **Handicap at Trainer Hill.** A training tower is where "Your whole team
  against my {ACE}" belongs ([design rule 1](#design-rules)). As at Sprout
  Tower, its pool holds only trainers who pass the gate ([fill](#fill)):
  Bruno, Sidney, and Drake at 0 badges, Bruno and Drake at 1. From 2 badges
  nobody within reach is far enough ahead, and the hill is empty on its
  open days ([worked example](#worked-example-trainer-hill)).
- **Swap battle at the Battle Frontier.** The Battle Factory's rental
  battles are the Frontier's own game, so the trainer's twist, the two
  trading POKéMON, is the place's. It is elite (TR 80), as the Frontier
  opens to league-level players, and public, so no aloof trainer goes
  there.
- **Catch species** are each a slot's own cap, so they can be caught at
  every world progress: Wurmple in Petalburg Woods (day slot 1, Wurmple
  alone; at night only early, before its slot reaches Cascoon), and Mawile
  on Granite Cave 1F (day slot 9, night slot 10)
  ([Hoenn tables](hoenn-encounter-tables.md#petalburg-woods)). Shoal Cave's
  land and surf tables exist only at low tide, so its quest is One on one,
  which needs no wild POKéMON ([design rule 5](#design-rules)).
- **The Hoenn Victory Road** is Hoenn's elite haunt from TR 80, with
  Fighting, Dragon, and Steel for its Hariyama and Medicham, Druddigon,
  and Aggron and Mawile. Steven, Wallace, and Glacia are aloof, so in Hoenn
  only this haunt can draw them: Steven, whose ace is Steel, on up to 9% of
  its open days at 11 to 15 and 18 to 23 badges, when his TR is in reach;
  Wallace and Glacia never, since no ace of theirs fits its themes.
- **Reach.** Mt. Pyre and Shoal Cave need Surf, and the Hoenn Victory
  Road Waterfall; the Battle Frontier is reached on Scott's invitation,
  after Hoenn's League. Before that, a trainer drawn there is out of the
  player's reach, as at the Seafoam Islands. Fiery Path's walk runs between
  its two Route 112 doors, (26, 36) and (26, 4); its Strength boulders
  close only the west item pockets.
- **Empty early.** At 0 badges Petalburg Woods is empty on 40% of its
  open days and the Pokémon School on 34%: Roxanne and Norman are kept
  away until their badges, and few others are in reach yet.
- **Story.** Norman is never placed for a player who grew up in his
  household, and Wattson stays out of Mauville's haunts while his New
  Mauville request stands ([qualifier 4](#candidates)). No haunt stands
  in Sootopolis, whose weather crisis the story owns, or in Meteor Falls,
  whose first room holds the Team Magma scene; Mt. Pyre's haunt is 1F,
  below the summit where the orbs are taken. Steven's rooms in Granite
  Cave and Meteor Falls and his Space Center scene are his story's. Tate
  & Liza are not placed at haunts. No haunt's lines speak of the story
  beats around it ([design rule 2](#design-rules)).

## Sevii and Alola haunts

The islands' list, in catalog order after Hoenn's: six Sevii haunts, then
two in Alola. Every map exists under `game/data/maps/`; Sevii uses the FRLG
port's maps. Every haunt's worked example gives its standing tile, and its
lost spots where the quest has them, checked against collision and the
map's objects; the catalog generator rechecks them. Every haunt has
capacity 1.

Nobody's home region is Sevii or Alola. Sevii's haunts draw Kanto's
trainers as well as the travellers, since the islands are Kanto's
([qualifier 2](#candidates)); Alola's draw travellers only. Both are
reached by ship, and they open as one group, 2 of their 8 a day, with no
elite haunt ([open haunts](#open-haunts)).

| # | Haunt | Maps | Themes | Elite | Hometown | Activities | Setting | Quest |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 60 | Ember Spa | `OneIsland_KindleRoad_EmberSpa_Frlg` | Fire, Rock | – | – | relax, sightsee | public | Egg sitting |
| 61 | Treasure Beach | `OneIsland_TreasureBeach_Frlg` | Water, Ground | – | – | sightsee, relax | remote | Lost something: at the north tip, by the big rocks, at the south end |
| 62 | Cape Brink | `TwoIsland_CapeBrink_Frlg` | Normal, Grass, Electric | – | – | sightsee, relax | remote | Catch me one: Morpeko |
| 63 | Resort Gorgeous | `FiveIsland_ResortGorgeous_Frlg` | Water | – | – | gamble, sightsee | public | Trade |
| 64 | Trainer Tower | `SevenIsland_TrainerTower_Frlg` | – | – | – | train | public | Courier |
| 65 | Tanoby Ruins | `SevenIsland_TanobyRuins_Frlg` | Rock, Psychic | – | – | study | remote | Quiz |
| 66 | Melemele beach | `MelemeleIsle_hns` | Water, Normal | – | – | relax, train | public | Bring me: a drink |
| 67 | Akala Forest | `Akala_Forest_hns` | Grass, Bug | – | – | sightsee, train | remote | Catch me one: Oricorio |

**Who's likely.** On its open days, from the host mirror over days 2 to
3000, with badges as the Johto, Hoenn, and islands' worked examples count
them ([days](#days-badges-and-placement)). Each haunt's worked example
quotes its own numbers, held to the mirror by test; this table is the
overview. A range from 0% means the trainer is out of reach at first. The
islands fill last, so the last column gives how often an open haunt has
nobody to draw.

| Haunt | Open | Before 8 badges | From 8 badges | Empty |
| --- | ---: | --- | --- | --- |
| Ember Spa | 24% | Blaine 0–69%, Blue 10–38%, Giovanni 11–21% | Blaine 46–54%, Giovanni 14–23%, Blue 12–15% | 2–54% before 5 badges, 1–3% from 5 |
| Treasure Beach | 26% | Giovanni 12–24%, Lorelei 0–47%, Brock 2–14% | Lorelei 42–49%, Giovanni 11–18%, Drake 9–14% | 60–84% before 5 badges, 2–5% from 5 |
| Cape Brink | 23% | Erika 39–53%, Lt. Surge 36–43%, Giovanni 3–14% | Lt. Surge 39–48%, Erika 33–43%, Giovanni 4–11% | 2–4% before 5 badges, 1–2% from 5 |
| Resort Gorgeous | 26% | Lt. Surge 13–70%, Blaine 0–52%, Lorelei 0–50% | Lorelei 40–53%, Lt. Surge 13–22%, Blaine 9–23% | 1–26% before 5 badges, 0–1% from 5 |
| Trainer Tower | 25% | Brawly 12–28%, Bugsy 14–26%, Lorelei 0–34% | Lorelei 20–25%, Bruno 12–25%, Brawly 15–20% | 13–43% before 5 badges, 0–1% from 5 |
| Tanoby Ruins | 25% | Blue 27–50%, Brawly 12–22%, Giovanni 9–19% | Blue 35–42%, Giovanni 13–18%, Brawly 10–14% | 11–40% before 5 badges, 2–9% from 5 |
| Melemele beach | 25% | Brawly 17–26%, Bugsy 13–24%, Giovanni 10–21% | Bruno 16–21%, Giovanni 16–20%, Brawly 15–20% | 12–44% before 5 badges, 0–4% from 5 |
| Akala Forest | 26% | Bugsy 22–35%, Brawly 15–23%, Giovanni 7–12% | Bugsy 27–36%, Bruno 13–19%, Brawly 13–17% | 12–45% before 5 badges, 0–3% from 5 |

Notes:

- **Names.** All fit in 20 characters: "EMBER SPA", "TREASURE BEACH",
  "CAPE BRINK", "RESORT GORGEOUS", "TRAINER TOWER", "TANOBY RUINS",
  "MELEMELE BEACH", and "AKALA FOREST".
- **Open more often.** The islands open 2 of their 8 haunts a day, so each
  is open on about a quarter of days, more than a mainland haunt; a ship
  ride away, they are still seldom where the player is.
- **Empty early.** The islands fill after every other region, when most
  trainers in reach are already placed, so before 5 badges their haunts
  are often empty on their open days: Treasure Beach on 60% to 84%, the
  Ember Spa on up to 54%, and the two Alola haunts, Trainer Tower, and
  Tanoby Ruins on 11% to 45%. Alola draws travellers only, and few are in
  reach yet. From 5 badges, when Lorelei, Drake, and others come within
  reach, every island haunt is empty on 9% or less
  ([design rule 4](#design-rules)).
- **Regulars.** Blaine holds the Ember Spa on 46% to 69% of its open days
  from 2 badges, and Lorelei Treasure Beach and Resort Gorgeous on 34% to
  53% from 5, when her TR comes within reach; Erika and Lt. Surge share
  Cape Brink at every badge count, Blue holds Tanoby Ruins, and Bugsy
  Akala Forest. Each is still a draw, with others most days
  ([design rule 4](#design-rules)).
- **Catch species** are each a slot of their own that never evolves, so
  they can be caught at every world progress: Morpeko at Cape Brink (day
  slot 9, night slot 10, in its
  [Sevii table](sevii-encounter-tables.md#cape-brink)), and Oricorio in
  Akala Forest (the Pom-Pom form, slot 10 by day and night, in the
  [Alola tables](alola-encounter-tables.md#akala-forest); any form counts
  at the showing). Tanoby Ruins has only Surf and fishing tables, so its
  quest is a Quiz ([design rule 5](#design-rules)).
- **Courier at Trainer Tower.** Sevii counts as Kanto, so a Kanto trainer
  at a Sevii haunt is at home for [Courier](#courier) and sends the parcel
  to a Kanto trainer placed right now, or, with none placed, to anyone who
  is; without the S.S. Ticket, only to one placed in Kanto or on Sevii.
  The tower draws Brawly, Bugsy, and Drake, travellers from Johto and
  Hoenn, on 41% to 54% of its open days. They are away from home, so once
  the player holds the S.S. Ticket their parcel can also go to a Gym
  Leader of their region whom the player has met, and the islands send the
  player abroad too.
- **Reach.** Vermilion's sailor runs the Seagallop to the Sevii Islands,
  and the S.S. Anne calls at One Island, Melemele, and Seven Island ([S.S.
  ferries](ss-ferries.md)); Alola is reached on the Anne, with the S.S.
  Ticket, or by the Route 13 boat, which takes only a player carrying a
  STRANGE SOUVENIR, both landing at Melemele. Cape Brink, Tanoby Ruins,
  and Melemele beach are reached on foot from their islands. The Ember
  Spa, Treasure Beach, Resort Gorgeous, Trainer Tower, and Akala Forest
  need Surf: the spa's Kindle Road door is cut off from One Island by
  water, Treasure Beach has no door and is reached by landing on its sand,
  Resort Gorgeous lies past the Water Labyrinth, the tower's island is cut
  off from Seven Island's north shore, and Akala is linked to Melemele
  only by sea until the Tapu signs open ([Alola
  encounters](alola-encounters.md)). Before Surf, a trainer drawn there is
  out of the player's reach and meets nobody, as at the Seafoam Islands.
- **Story.** No haunt stands on Four or Six Island, where Blue's rival
  scene plays; in Icefall Cave, Lorelei's rescue; on Mt. Ember, Moltres's;
  in Berry Forest, where Lostelle is lost; in Lost Cave, Selphy's; or on
  Five Isle Meadow, where Rockets stand outside the Warehouse until it is
  cleared. Resort Gorgeous's Trade is the trainer's own; Selphy's showing
  requests stay hers. Trainer Tower's haunt is the island outside the
  tower, not the Masters club under the battle house, where partners never
  appear at a haunt. Melemele's beach haunt stands on the east beach, clear
  of the Samson Oak trigger, the totem battle, the Tapu Koko flyover, and
  the launch pier. No haunt's lines speak of the story beats around it
  ([design rule 2](#design-rules)).

## Engine notes

Facts about the current build that the design depends on.

### Travel and on-map walking

The [world simulation](notable-world-simulation.md) travels
notable trainers between maps: a small AI with a bounded breadth-first search
over the engine's collision checks walks one map, and a saved world record per
trainer, advanced by a roamer-style heartbeat on map changes, lets them
really travel between maps. Its constraints shape any travel built on haunts:

- the travel graph needs walkable regions within maps, not whole maps
  (Route 2 is split and gated by Cut);
- heartbeat time only moves on map changes, so dwelling and interiors need a
  gameplay timer;
- about 0.6 of a frame per search slice and a 16-slot object pool fit two or
  three walkers per map, with a shared search schedule;
- doors need one collision exception;
- the walkers' follower rule hides the player's following POKéMON while object
  slots are tight.

The world simulation builds this travel on spots; haunts join it later as a
destination kind.

### Follower NPCs

- Follower NPCs are on: `FNPC_ENABLE_NPC_FOLLOWERS` is `TRUE` in
  [follower_npc.h](../../game/include/config/follower_npc.h), so
  `struct NPCFollower` (24 bytes) is already in SaveBlock3
  ([global.h](../../game/include/global.h)). The
  [Notable interactions walk](notable-interactions.md#walk-with-me) uses it with battle partner
  `PARTNER_NOTABLE` ([notable_interactions.c](../../game/src/notable_interactions.c)),
  and a haunt walk starts the same follower.
- Wild partner battles are always on: `FNPC_FLAG_PARTNER_WILD_BATTLES` is
  `FNPC_ALWAYS`, and with `FNPC_NPC_FOLLOWER_WILD_BATTLE_VS_2` `TRUE` a
  follower partner brings two wild POKéMON (`TryDoDoubleWildBattle` in
  [wild_encounter.c](../../game/src/wild_encounter.c)). A walk sets
  nothing for this.
- `PrepareForFollowerNPCBattle` in
  [follower_npc.c](../../game/src/follower_npc.c) saves the party, takes the
  player's first three able POKéMON, and fills the partner party from
  `TRAINER_PARTNER(battlePartner)`; `RestorePartyAfterFollowerNPCBattle`
  restores it.
- Follower flags in
  [constants/follower_npc.h](../../game/include/constants/follower_npc.h)
  gate the player: without `FOLLOWER_NPC_FLAG_CAN_LEAVE_ROUTE` the player
  cannot use Fly, Teleport, or an Escape Rope. With
  `FOLLOWER_NPC_FLAG_CLEAR_ON_WHITE_OUT`, a whiteout clears the follower
  (`FollowerNPC_TryRemoveFollowerOnWhiteOut`, called from
  [overworld.c](../../game/src/overworld.c)); without it, the follower
  reappears after the warp. The Notable interactions walk sets every land
  and water flag and not the whiteout one. A haunt walk sets the Bike and
  water flags and `FOLLOWER_NPC_FLAG_CLEAR_ON_WHITE_OUT`, and leaves out
  `FOLLOWER_NPC_FLAG_CAN_LEAVE_ROUTE`.
- **One follower at a time.** The engine holds one NPC follower
  (`PlayerHasFollowerNPC()`), so a haunt walk isn't offered while the player
  walks with someone ([walk](#walk-with-me)).
- **World record.** While the Notable interactions walk's follower exists,
  `WayfarerWorld_BuildContext`
  ([wayfarer_world.c](../../game/src/wayfarer_world.c)) marks the trainer
  Away: partner, and they go home when it ends. A haunt walk's trainer stays
  Pinned at their haunt instead, so the pin outranks Away: partner there,
  and the trainer is back at the haunt when the walk ends. Both followers
  are `PARTNER_NOTABLE`; the haunt walk is told apart by its
  walk in progress (`questInProgress.kind` is the walk): then
  `NotableInteractions_PartnerSlot` names no partner, so neither the context
  nor placement's qualifier 1 nor the phone treats its trainer as walking
  with the player. The battle partner reads the follower itself, so the
  haunt walk's trainer fights beside the player all the same.
- **Walking frames.** Every notable trainer has an overworld graphic
  (`OBJ_EVENT_GFX_*` in
  [event_objects.h](../../game/include/constants/event_objects.h)), but
  thirteen have face-only sheets with no walking frames
  ([walking sprites](notable-world-simulation.md#known-limitation-walking-sprites)):
  Roxanne, Brawly, Wattson, Flannery, Winona, Tate & Liza, Sidney, Phoebe,
  Glacia, Drake, Agatha, Bruno, and Koga. A follower needs walking frames,
  so those trainers can stand at any haunt but can't walk
  ([walk](#walk-with-me)) until their sheets are drawn.
- **Ferries.** The ferry code
  ([wayfarer_ferry.c](../../game/src/wayfarer_ferry.c),
  [wayfarer_ferry_cabins.c](../../game/src/wayfarer_ferry_cabins.c),
  [wayfarer_sevii_ferry.c](../../game/src/wayfarer_sevii_ferry.c)) has no
  follower handling of its own, and needs none: a prototype rode the S.S.
  Aqua from Vermilion with a haunt walk's follower through the boarding walk,
  a cabin's sleep, the arrival, going ashore at Slateport, and a save at sea,
  and the follower stayed; a whiteout aboard cleared it and the voyage. The
  Vermilion sailor's menu is drawn by `DrawWayfarerVermilionPortMenu`, where
  the Seagallop row is left out during a walk by sea.

### Partner team

A walk's partner is the built `PARTNER_NOTABLE`
([battles beside the partner](notable-interactions.md#battles-beside-the-partner)):
`TRAINER_PARTNER(PARTNER_NOTABLE)` resolves to a trainer built from the
trainer's first encounter alias, and `FillPartnerParty` fills it from their
battle snapshot, roster slots 1 to 3 in battle order. Nothing from
[Sevii Masters](../roadmap/specs/sevii-masters.md) is needed.

### Storage-screen modes

The storage-screen selection modes are the `sPcMonSelectionTypes` table in
[chooseboxmon.c](../../game/src/chooseboxmon.c), named by `SELECT_PC_MON_*`
in [party_menu.h](../../game/include/constants/party_menu.h). The storage
screen draws every excluded POKéMON transparent
(`ShouldBoxmonSpriteBeTransparent` in
[pokemon_storage_system.c](../../game/src/pokemon_storage_system.c)), which
is the dimming. `SELECT_PC_MON_TRADE` compares exact species and
`SELECT_PC_MON_MOVE_TUTOR` filters by one move (`gSpecialVar_0x8005`), so
haunts have two Wayfarer-only variants of their own, called by Catch me one
and the lesson ([quests and rewards](#quests-and-rewards)):

- **`SELECT_PC_MON_SPECIES_ANY_FORM`** (Catch me one). Matches the species
  in `VAR_0x8009` by National Dex number, so cosmetic and battle forms count
  and a regional form, its own dex entry under `P_SEPARATE_REGIONAL_FORMS`,
  doesn't; an Egg never matches. Not strict: picking a dimmed POKéMON closes
  the screen with `VAR_RESULT` `FALSE`, as a cancel does. Scripts branch on
  `VAR_RESULT` only: after a dimmed pick `VAR_0x8004` still holds the slot.
  A match leaves `VAR_RESULT` `TRUE`, and the POKéMON stays where it was.
- **`SELECT_PC_MON_HAUNT_LESSON`** (a lesson). Reads the notable trainer
  from `VAR_0x8006` and passes a POKéMON only when their move pool holds a
  move it can learn and doesn't know, by the
  [lesson](#rewards-and-claims) eligibility
  (`CanSpeciesLearnNotableLessonMove` in
  [notable_moves.c](../../game/src/notable_moves.c)). Strict: a dimmed
  POKéMON can't be picked. After the pick, `Haunt_AfterChooseLessonMon`
  ([wayfarer_haunt_picks.inc](../../game/data/scripts/wayfarer_haunt_picks.inc))
  puts the first such move in `VAR_0x8005` (`GetNotableLessonMove`) and runs
  the move tutor's learn-move prompts (`CanTeachMoveBoxMon`). `VAR_RESULT`
  is `TRUE` once the move is learned, `FALSE` on a cancel or a refused move.
- **`checkboxmonselectable SELECT_PC_MON_*`** sets `VAR_RESULT` to whether
  any POKéMON in the party or the boxes can be picked in that mode, so a
  script answers `NOT_READY` (none to show, nothing to learn) before the
  screen opens. It reads each slot straight from storage and asks each
  species' learnsets once, so a full PC costs about two frames.

The calling script follows `chooseboxmon` with `waitstate`, as the move
tutor does.

### Bag kind screen

Built and tested, and called by Bring me
([haunt_picks.c](../../game/src/haunt_picks.c)). The kinds are
`HAUNT_ITEM_KIND_*` in
[notable_haunts.h](../../game/include/constants/notable_haunts.h),
the rows of the [kind table](#bring-me).

- **`specialvar VAR_RESULT, HasItemOfKind`** answers the none-owned case
  for the kind in `VAR_0x8005` before the screen opens.
- **`fadescreen FADE_TO_BLACK`, `special Bag_ChooseItemOfKind`**, then
  `waitstate`, as Route 14's `Bag_ChooseBerry` is called, opens the Bag
  (`ITEMMENULOCATION_HAUNT_KIND` in
  [item_menu.h](../../game/include/item_menu.h)) on the kind's pocket
  with pocket switching off. A pick closes the Bag only if the item belongs
  to the kind, leaving it in `VAR_ITEM_ID`; any other pick is refused in
  place with the system line "That's not a {KIND}." and the list stays open,
  the mulch location's pattern (`Task_FadeAndCloseBagMenuIfMulch` in
  [item_menu.c](../../game/src/item_menu.c)). Cancelling closes it with
  `VAR_ITEM_ID` `ITEM_NONE`, and so does an unknown kind, straight back to
  the field.
- The script removes the item with `removeitem VAR_ITEM_ID, 1` only after
  the pick passed and the reward is given, never before, as the Route 14
  Pidgeotto ([scripts](../../game/data/maps/Route14_hns/scripts.inc))
  does with `special Bag_ChooseBerry`.

### Swap battle engine

- **Built.** The engine half exists, and the talk runs it at the Fighting
  Dojo ([quests and rewards](#quests-and-rewards)):
  [notable_swap_battle.c](../../game/src/notable_swap_battle.c). A
  script sets `VAR_0x8004` to the character, `VAR_0x8005` to the
  picked party slot and `VAR_0x8006` to the haunt, then runs
  `special NotableSwap_SetUp`,
  `dotrainerbattle` and `special NotableSwap_End` (`VAR_RESULT` `TRUE` for
  a win) with no save point between them. The battle is a spar of kind
  Swap (`NOTABLE_SPAR_SWAP` in
  [notable_interactions.h](../../game/include/notable_interactions.h)),
  so it already pays no money, sets no beaten flag, counts no win, and
  leaves the walking partner out. SetUp refuses a double-battle trainer, a
  fainted, empty or Egg pick, an unknown haunt, and a second set-up or
  another haunt quest in progress, with nothing changed; it builds the ace
  (`CreateNotableAce` in
  [battle_main.c](../../game/src/battle_main.c)) before it parks the
  party, and marks the haunt's quest in progress
  (`HAUNT_IN_PROGRESS_SWAP_BATTLE`) until End, so a save written between
  them loads with both flags cleared ([load validation](#load-validation)). The trainer's OT name is cut to the OT field's seven characters
  ("GIOVANN"). The battle's end puts the party back before the evolution
  check and skips that check and the Pokérus roll; End puts it back too if
  the battle never ran. A Swap battle also turns off the Mirror challenge
  and the Nuzlocke deletion of a fainted Pokémon (the ace isn't the
  player's). If the battle is aborted before it starts
  (`AbortUnpreparedNotableBattle`, which drops the script before End),
  the abort puts the party back and clears the spar and the mark.
  A save that says a Swap battle was in progress needs nothing from the
  engine: the haunts' [load validation](#load-validation)
  (`NotableHaunts_OnLoad`) clears both flags. The overworld debug menu's
  "Swap battle" entry runs one against Brock with the party's first
  Pokémon, at the Fighting Dojo haunt.
- **Parking.** `SavePlayerParty` in
  [load_save.c](../../game/src/load_save.c) copies the live party and its
  count into the save block's party (`SavePlayerPartyMon` in
  [pokemon.c](../../game/src/pokemon.c) writes
  `gSaveBlock1Ptr->playerParty`), and `LoadPlayerParty` copies them back.
  Tag battles park this way: `PrepareForFollowerNPCBattle` and
  `RestorePartyAfterFollowerNPCBattle` in
  [follower_npc.c](../../game/src/follower_npc.c), and the planned
  Masters flow ([tag matches](../roadmap/specs/sevii-masters.md#tag-matches)).
- **Factory rentals.** The Battle Factory lobby runs
  `special SavePlayerParty` when the attendant starts a challenge, then
  `SetPlayerAndOpponentParties` in
  [battle_factory.c](../../game/src/battle_factory.c) zeroes the party and
  builds the rentals into `gPlayerParty` with `CreateFacilityMon`, under
  `READ_OTID_FROM_SAVE`, so rentals carry the player's ID. After a
  challenge the lobby runs `special LoadPlayerParty` and
  `callnative UpdateFollowingPokemon`
  ([lobby](../../game/data/maps/BattleFrontier_BattleFactoryLobby/scripts.inc)).
  Swap battle copies the park and restore, and refreshes the follower the
  same way, but not the OT: the ace must read as someone else's.
- **Building the ace into the party.** `CreateTrainerPartyForPlayer` in
  [battle_main.c](../../game/src/battle_main.c) already writes a trainer's
  party into `gPlayerParty`. The ace needs the same, from the battle
  snapshot, into slot 0 alone. NPC trainer POKéMON get a random OT ID but
  the player's OT name (`CreateMon` in
  [pokemon.c](../../game/src/pokemon.c) sets `MON_DATA_OT_NAME` to
  `playerName`), so the build sets `MON_DATA_OT_NAME` to the trainer's name
  and `MON_DATA_OT_ID` to a fixed ID per trainer, flipped by one bit if it
  equals the player's.
- **The enemy party from a copy.** `CreateNPCTrainerParty` runs for every
  non-link trainer battle and rewrites `gEnemyParty` from the trainer's
  data (`CB2_InitBattleInternal` in
  [battle_main.c](../../game/src/battle_main.c)); it returns early only for
  `TRAINER_SECRET_BASE`, a partner ID, or an unknown trainer, which is how
  a secret base battle keeps its prebuilt party
  (`CreateSecretBaseEnemyParty` in [pokemon.c](../../game/src/pokemon.c)).
  The union room writes `gEnemyParty[i]` straight from `gPlayerParty`
  copies ([union_room_battle.c](../../game/src/union_room_battle.c)). Swap
  battle needs a flag that skips `CreateNPCTrainerParty` for one battle
  while keeping the notable trainer's identity (name, class, pics, AI
  flags), with `gEnemyParty[0]` set from a `struct Pokemon` copy of the
  lead beforehand.
- **Obedience.** `GetAttackerObedienceForAction` in
  [battle_util.c](../../game/src/battle_util.c): AI battlers always obey,
  and so does any POKéMON in a `BATTLE_TYPE_FRONTIER` battle. Under
  `IS_WAYFARER` the obedience level is `GetTrainerRatingSoftLevelCap()`
  ([trainer_rating.c](../../game/src/trainer_rating.c)), with only Eggs
  exempt. The level checked is the POKéMON's met level when
  `IsOtherTrainer` ([pokemon.c](../../game/src/pokemon.c)) says it is the
  player's own (same OT ID and name), and its current level when it is
  someone else's. A level above the cap then risks disobeying at random,
  more often the further above it is. So the ace, with the trainer's OT,
  is checked at its current level against the player's cap, and the
  trainer's copy of the pick, under AI, always obeys.
- **Experience.** `Cmd_getexp` in
  [battle_script_commands.c](../../game/src/battle_script_commands.c)
  skips experience when `FLAG_DISABLE_EXP_GAIN`
  ([flags.h](../../game/include/constants/flags.h)) is set; the swap sets
  it for the battle and clears it at the restore. The Frontier battle
  type would also stop experience (`BattleTypeAllowsExp`), but it would
  also force obedience, so it is not used.
- **Catching.** A ball thrown in a trainer battle is blocked
  (`BattleScript_TrainerBallBlock` in
  [battle_script_commands.c](../../game/src/battle_script_commands.c)),
  so nothing extra is needed.
- **Pokédex.** At the end of a battle, `battle_main.c` marks every
  sent-out enemy POKéMON as seen (`HandleSetPokedexFlagFromMon` with
  `FLAG_SET_SEEN`), and skips the player's side while
  `B_PARTNER_MONS_MARKED_SEEN` is `FALSE`
  ([config/battle.h](../../game/include/config/battle.h)). The enemy here
  is the player's own species, so nothing new is recorded, and the ace is
  never marked seen through this battle.
- **Risks.**
  - *Gimmicks.* The snapshot may give the ace a gimmick (Mega Evolution,
    Tera) that the trainer's data enables; in the player's hands it would
    depend on the player's key items instead. Neither side uses a gimmick
    in a Swap battle; the ace keeps its held item.
  - *Held items and abilities.* The pick's copy is a whole
    `struct Pokemon` copy, so its ability number, personality, nature,
    IVs, EVs, moves, PP, friendship, and held item carry over exactly; a
    form tied to a held item stays as it is. The ace carries what the
    snapshot resolves.
  - *Names.* The copy keeps its nickname and the player's OT name, so the
    battle shows the trainer sending out the player's nickname ("BROCK
    sent out SPARKY"); this is intended, since it is the player's POKéMON
    on loan. The ace shows its species name.
  - *Post-battle effects.* Anything the engine does to `gPlayerParty` as
    the battle ends (friendship loss on fainting, Pickup, Pokérus spread)
    touches only the ace, which the restore discards. The restore must run
    before any post-battle evolution check; with experience off, none
    triggers.
  - *Whiteout.* A loss must not black out: the party is a lone fainted
    ace. The engine skips the whiteout when `B_FLAG_NO_WHITEOUT` names a
    set flag ([battle_setup.c](../../game/src/battle_setup.c)); it names
    `FLAG_NO_WHITEOUT` ([config/battle.h](../../game/include/config/battle.h)),
    which the spar sets before its battle and clears after, with
    `FLAG_DISABLE_EXP_GAIN` (`NotableInteractions_EndSpar` in
    [notable_interactions.c](../../game/src/notable_interactions.c)).
    The swap does the same, and so do One on one and Handicap.
    `FLAG_DISABLE_EXP_GAIN` is a saved engine flag that the Bug-Catching
    Contest also sets and nothing clears on its own, so the swap clears it
    at the restore, and [load validation](#load-validation) clears it only
    when a Swap battle was in progress.

### Trade engine

- **Built.** The transaction exists, and the haunt talk runs it
  ([Trade](#quests-and-rewards) under quests and rewards):
  [notable_trade.c](../../game/src/notable_trade.c), with the script
  flow in [notable_trade.h](../../game/include/notable_trade.h). A
  script sets `VAR_0x8006` to the character and runs, with no save point
  between them: `specialvar NotableTrade_GetOffer` (`NOTABLE_TRADE_OFFER_*`
  in [constants/notable_trade.h](../../game/include/constants/notable_trade.h);
  it buffers `{FILLER}` or `{TRADED}` in `STR_VAR_2`, as the talk flow does), the proposal, then
  `specialvar NotableTrade_SetUp` (`NOTABLE_TRADE_REFUSAL_*`: no offer, a
  full record pool, or nothing to pick, all before the screen opens),
  `chooseboxmon SELECT_PC_MON_NOTABLE_TRADE`,
  `specialvar NotableTrade_CheckValue` (`NOTABLE_TRADE_PICK_*`: unfair or
  fused), `specialvar NotableTrade_TakeHeldItem` (`NOTABLE_TRADE_ITEM_*`:
  no room in the Bag or the PC mailbox),
  `special NotableTrade_Prepare`, `special DoInGameTradeScene` and
  `special NotableTrade_Finish`. Prepare builds the received filler, or
  the player's POKéMON from its record, into `gEnemyParty[0]` and sets
  `VAR_0x8005` to `NOTABLE_TRADE_SCENE` plus the character, which
  [trade.c](../../game/src/trade.c) reads to name the trainer and the
  two POKéMON in place of an `sIngameTrades` entry. The in-game scene
  (`DoTradeAnim_Wireless`) already swaps the party slot in `VAR_0x8004`. Finish writes the
  record from the POKéMON the scene left in `gEnemyParty[0]`, or frees it
  after a trade-back. The overworld debug menu's "Trade with Brock"
  (Scripts…) runs the whole flow too, with no voice lines, claim or
  reward. `NotableTrade_OfferFor(characterId, name)` answers the offer
  for a character with no script var, for the talk step and the proposal.
- **The scene.** `DoInGameTradeScene` in [trade.c](../../game/src/trade.c)
  starts `CB2_InitInGameTrade`, which shows `gEnemyParty[0]` as the
  partner's POKéMON and takes the partner's name from its OT name. The
  scene's `TradeMons` swaps the player's POKéMON and `gEnemyParty[0]`
  whole, clears the given POKéMON's mail, and sets the received one's
  friendship to 70; then the in-game trade path checks a trade evolution
  (`GetEvolutionTargetSpecies` with `EVO_MODE_TRADE`) on the received
  POKéMON. So the given POKéMON sits in `gEnemyParty[0]` after the scene,
  where the record is read from.
- **Building the filler.** `CreateInGameTradePokemon` builds
  `gEnemyParty[0]` from the static `sIngameTrades` table, so Trade builds
  its own (`NotableTrade_BuildFiller`): `CreateMon` at the picked
  POKéMON's level with the trainer's fixed OT ID, then the OT name, gender
  and shininess as the Swap battle sets them (`NotableSwap_SetAceOwner`),
  the slot's ability as its battles resolve it
  (`GetNotableTrainerSlotAbilityNum` in
  [battle_main.c](../../game/src/battle_main.c)), the slot's nature
  through `MON_DATA_HIDDEN_NATURE`, the IVs from
  [the received filler](#accepted), `GiveMonInitialMoveset`, a POKé BALL,
  and `METLOC_IN_GAME_TRADE`. The trade-back builds the player's POKéMON
  from its record the same way, at the stage `EvolveSpeciesForwardToLevel`
  ([notable_moves.c](../../game/src/notable_moves.c)) gives; a
  POKéMON whose nickname was its species name takes its new species'
  name. `MON_DATA_OT_NAME` holds `PLAYER_NAME_LENGTH` (7) characters,
  shorter than a trainer name (`TRAINER_NAME_LENGTH`, 10), so long trainer
  names are cut. The OT gender comes from the trainer's `gender` bit
  (`struct Trainer` in [data.h](../../game/include/data.h)).
- **Party-only pick.** Every storage-screen mode opens the party and the
  boxes together while `OW_CHOOSE_FROM_PC_AND_PARTY` is `TRUE`
  ([config/overworld.h](../../game/include/config/overworld.h)); the
  screen tests party members by `&gPlayerParty[i].box`. Trade's mode,
  `SELECT_PC_MON_NOTABLE_TRADE`, is strict (`isStrict`), as the Day Care
  mode is, and its filter (`NotableTrade_CanPick`) excludes any POKéMON
  outside `gPlayerParty`, an Egg, the last able member, and one with none
  of the trainer's ace types, or, for a trade-back, any but the received
  filler. It reads the types of the species the POKéMON becomes without
  its held item (a copy with the item cleared, through
  `TryBoxMonFormChange`). `NotableTrade_CanPickWanted` is the Wanted form,
  any POKéMON of the wanted species by the same party rules, which Wanted's
  own strict mode filters with ([Wanted engine](#wanted-engine)). A fused form is one that `gFusionTablePointers` lists as
  some fusion's result (`NotableTrade_IsFusedSpecies`); the check refuses
  it after the pick, so the player hears why.
- **Line values.** `GetTotalBaseStat` in
  [battle_ai_util.c](../../game/src/battle_ai_util.c) sums the six base
  stats; `GetSpeciesEvolutions` ([pokemon.h](../../game/include/pokemon.h))
  lists a species' evolutions. Megas and other in-battle forms are form
  changes, not evolutions, and the species flags `isMegaEvolution`,
  `isPrimalReversion`, `isUltraBurst`, `isGigantamax`, and `isTeraForm`
  mark the rest. `GetSpeciesLineValue` in
  [notable_trade.c](../../game/src/notable_trade.c) walks them at
  runtime, so it reads the built species data and can't go stale, and
  needs no generated table. A value check values two species once, after
  the pick: 4 scanlines for the usual case (Omanyte's line and Geodude's),
  and at most 67, under a third of a frame, for the slowest species,
  Milcery, whose 63 Alcremie forms are each an evolution target (measured
  by the unit test's benchmark on 2026-12-11).
- **Wanted species.** Derived at runtime, as line values are, so it reads
  the built wild data and nothing generated can go stale
  ([the wanted species](#the-wanted-species)). It walks `gWildMonHeaders`
  ([wild_encounter.h](../../game/include/wild_encounter.h)), which the
  v2 tables fill for the haunts' maps, for every map of the haunt, every
  time of day (each v2 table fills two, and a repeated table is read once),
  and the land, surfing, rocks, and fishing tables; the hidden tables
  aren't the v2 tables' and don't count. Each map gives its base header
  only, the first `GetWildMonHeaderIdForMap` finds
  (`NotableWanted_IsPoolHeader`): a map with more headers after it (the
  contest's weekday tables follow a map's base header) adds none of them,
  and the Bug-Catching Contest's map is never in a pool. Each slot gives its species and
  the stages `GetSpeciesStepDownPredecessor`
  ([notable_moves.c](../../game/src/notable_moves.c)) steps it down to,
  each valued once, and the best by line value, then species number, is
  kept twice: of those sharing a type with the aces, and of any type. The
  haunt generator fails a Wanted haunt whose maps have no species in any
  of those tables ([generate.py](../../game/tools/notable_haunts/generate.py)).
  For the offer's [family](#wanteds-offer) check, `GetSpeciesFamilyRoot`
  walks back through the downward rule's predecessor table and its baby
  edges, the table egg moves already read; a regional root matches its
  region-less one by name, its regional suffix ("SANDSHREW-A") dropped,
  since with `P_SEPARATE_REGIONAL_FORMS` its dex number, form table, and
  sometimes its cry are its own. A unit test walks every regional form
  and fails the build if its name stops naming a region-less species of
  its family. A form with no pre-evolution of its own (Zen Mode
  Darmanitan) roots through its base form. Deriving the species costs at
  most 171 scanlines, at the Cerulean Cave (three maps, 66 species with
  their step-downs), and 34 of them are the scan of every wild header
  (measured by the unit test's benchmark), and 208 with
  the offer's line values and families; that is over
  a third of a frame, so a talk derives it once
  ([Wanted engine](#wanted-engine)).
- **Where the records live.** SaveBlock1 measures 15,780 of its 15,872
  bytes, leaving 92; SaveBlock2 3,892 of 3,968; SaveBlock3 1,460 of its
  1,624 (`WayfarerSaveBlock3SectorAllocation` in
  [save.c](../../game/src/save.c)), leaving 164, which the rest of the
  haunt state takes most of ([saved state](#saved-state)).
  `struct PokemonStorage`
  ([pokemon_storage_system.h](../../game/include/pokemon_storage_system.h))
  measures 33,744 of its nine sectors' 35,712 bytes, leaving 1,968, and its
  size is already asserted (`WayfarerPokemonStorageSectorAllocation` and
  `PokemonStorageFreeSpace` in save.c). The record pool is appended there,
  leaving 1,328.
  Sizes were measured by compiling `sizeof` against the Wayfarer build's
  headers and defines (not the test build) on 2026-12-10.
- **Slots outside the team.** `ResolveNotableTrainerSnapshot`
  ([notable_trainers.c](../../game/src/notable_trainers.c)) resolves only
  the slots inside the trainer's current team size. One slot resolves
  alone, at its member level, through `GetNotableTrainerSlotSpecies`:
  `{ACE}`, Trade's offered filler, Wanted's offer, and the egg's species
  read it, and it never reads a traded slot.
- **The traded slot.** Built, read from the saved record and nothing else,
  with no new RAM. The resolver takes each member's species from
  `GetNotableTrainerMemberSpecies`: for the trainer's traded slot (never an
  ace), `NotableTrade_TradedSpecies` walks forward from the record's
  species to the member level; any other slot steps down as before. After
  the party is built, `CreateNPCTrainerPartyInternal`
  ([battle_main.c](../../game/src/battle_main.c)) passes the member
  built from the traded slot to `NotableTrade_ApplyTradedIdentity`, which
  rebuilds it from the record (personality, OT ID and name, nickname, IVs,
  ability, nature, shininess, ball, language) and keeps the member's
  species, level, moves, held item, EVs, friendship, and gimmicks. The
  rebuild is a `CreateMon`, since setting the personality of a built
  POKéMON would leave its data under the old encryption key. The record's
  IVs replace a challenge's. That covers the trainer's battles, the
  prebuilt haunt battles, and a [league event](leagues.md#event-lineup)'s
  acceptance (`BuildLeagueEventSavedTeam`, whose saved member keeps no
  nickname). The walking partner's party is built in
  [battle_partner.c](../../game/src/battle_partner.c), so
  `NotableInteractions_ApplyPartnerTradedSlot` re-walks the partner's
  battle order and applies the identity to the member from the traded
  slot. The buddy (`{BUDDY}`, the POKéMON beside the trainer, and its
  cry when talked to) reads `GetNotableTrainerBuddySpecies`, the member species
  at the buddy slot. `NotableTrade_TradedObjectFlags` adds the object's
  `OBJ_EVENT_MON_SHINY` bit from the record, and `OBJ_EVENT_MON_FEMALE` only
  when the species has a female overworld palette: the follower palette's
  tag carries that bit only then, and the haunt's palette count
  (`NotableHaunt_PalettesNeeded`) matches tags. The test build runs the
  notable partner too (`GetTrainerStructFromId` in
  [data.h](../../game/include/data.h) and `FillPartnerParty`), since no
  battle test uses `PARTNER_NOTABLE`.

### Wanted engine

Built and tested, and called by the haunt talk
([quests and rewards](#quests-and-rewards)):
[notable_wanted.c](../../game/src/notable_wanted.c), with the script
flow in [notable_wanted.h](../../game/include/notable_wanted.h). It is
Trade's transaction with Wanted's ask: `NotableWanted_GetOffer`,
`NotableWanted_SetUp`, `chooseboxmon SELECT_PC_MON_NOTABLE_WANTED`,
`NotableWanted_CheckPick` (fused only; there is no value check),
`NotableTrade_TakeHeldItem`, `NotableWanted_Prepare`, the scene, and
`NotableWanted_Finish`, with the character in `VAR_0x8006` and the haunt in
`VAR_HAUNT_NUMBER`. GetOffer answers with Trade's `NOTABLE_TRADE_OFFER_*`
plus `NO_FAIR` ([no fair offer](#no-fair-offer)), and buffers `{WANTED}` in
`STR_VAR_1` and `{FILLER}` (or a trade-back's `{TRADED}`) in `STR_VAR_2`;
the lines themselves are the talk's. The haunt talk's step derives the
offer with `NotableWanted_OfferFor` in GetOffer's place, which answers the
same without the strings. Either derives the wanted species once a
talk, into `VAR_0x8009`, where the later specials and the selection
screen's filter read it, as Catch me one's species is read there. SetUp
derives it once more and refuses (`NO_OFFER`) when `VAR_0x8009` holds
anything else, such as a species left from another talk. Prepare answers
`FALSE` and builds nothing when there is no offer to hand over, so the
script ends before the scene; Finish reads the slot from the filler the
player received (its personality and OT,
`NotableTrade_ReceivedFillerSlot`), never from `VAR_0x8009`. While
the trainer holds a record, each Wanted special takes the trade-back's
path, which reads the record, never an offered slot, so the trade-back
plays the same at a Trade or a Wanted haunt. Prepare and Finish are
Trade's, given Wanted's slot (`NotableTrade_PrepareAt`,
`NotableTrade_FinishAt`, which refuse a slot that isn't a filler), so the
record holds the slot the filler came from. At the pick, a regional form
is matched by its region flags as well as its dex number
(`NotableTrade_CanPickWanted`), so the rule holds with either setting of
`P_SEPARATE_REGIONAL_FORMS`. The offer reads each filler at its current stage
(`NotableTrade_SlotSpecies`) and its family through
`GetSpeciesFamilyRoot`. Nuzlocke and One-Type runs get no offer, as at
Trade (`NotableTrade_IsAllowed`).

### Egg engine

- **Giving an egg.** The `giveegg` macro
  ([event.inc](../../game/asm/macros/event.inc)) takes only a species.
  `ScrCmd_giveegg` ([scrcmd.c](../../game/src/scrcmd.c)) calls
  `ScriptGiveEgg`
  ([script_pokemon_util.c](../../game/src/script_pokemon_util.c)), which
  builds the egg with `CreateEgg` ([daycare.c](../../game/src/daycare.c))
  and hands it over through `GiveCapturedMonToPlayer`
  ([pokemon.c](../../game/src/pokemon.c)), returning
  `MON_GIVEN_TO_PARTY`, `MON_GIVEN_TO_PC`, or `MON_CANT_GIVE` in
  `VAR_RESULT`. `CreateEgg` calls `CreateRandomMonWithIVs`, so the
  personality is random; it gives the level-up moveset at
  `EGG_HATCH_LEVEL` (1, since `P_EGG_HATCH_LEVEL` is `GEN_LATEST`), a POKé
  BALL, the egg nickname, met level 0, and the species' `eggCycles` in the
  friendship field. `GiveCapturedMonToPlayer` sets the player as OT and,
  with no free party slot, sends the egg to the PC (`CopyMonToPC`), which is
  where Egg sitting's full-party rule comes from.
- **A variant is needed.** Egg sitting needs a command beside `giveegg`
  that takes the trainer: it builds the egg as `CreateEgg` does, but with
  `CreateMonWithIVs` and the derived [personality](#the-egg), clears
  `MON_DATA_IS_SHINY`, adds the trainer's egg move as `BuildEggMoveset`
  does (`GiveMoveToMon`, then `DeleteFirstMoveAndGiveMoveToMon` when four
  are known), and gives it through `GiveCapturedMonToPlayer`, keeping the
  result codes. Egg moves come from `GetSpeciesEggMoves`
  ([pokemon.h](../../game/include/pokemon.h)).
- **Steps.** `TryProduceOrHatchEgg` in daycare.c counts one cycle each
  256 steps under `P_EGG_CYCLE_LENGTH` `GEN_3`
  ([config/pokemon.h](../../game/include/config/pokemon.h)), over
  `gPlayerParty` only, and lowers each party egg's friendship by
  `GetEggCyclesToSubtract()` (2 with Magma Armor, Flame Body, or Steam
  Engine in the party, [egg_hatch.c](../../game/src/egg_hatch.c)); an egg
  already at 0 hatches.
- **Hatching.** `CreateHatchedMon` in egg_hatch.c rebuilds the POKéMON
  with the egg's personality, moves, IVs, shininess, and ball and the
  player's OT ID; `AddHatchedMonToParty` then sets met level 0 ("hatched
  at" on the summary) and the current map as met location. The egg itself
  also has met level 0, so recognition tells an egg from a hatchling by
  `MON_DATA_IS_EGG`. With the randomizer's egg option on,
  `CreateHatchedMon` may change the species, which recognition ignores.
- **Finding and removing.** A small special scans the party, every box,
  and the Day Care for a POKéMON with a given personality and the player's
  OT ID, and reports which it found, an egg or a hatchling. Giving the egg
  back removes it: from a box through `RemoveSelectedPcMon`
  ([pokemon_storage_system.c](../../game/src/pokemon_storage_system.c)),
  which reads the box and position from `gSpecialVar_MonBoxId` and
  `gSpecialVar_MonBoxPos` (or `ZeroBoxMonAt`), and from the party with
  `ZeroMonData` and `CompactPartySlots`.

Built and tested, and called by the haunt talk's Egg sitting
([quests and rewards](#quests-and-rewards);
[notable_egg.c](../../game/src/notable_egg.c)). Nothing per egg is
stored: the species, the egg move, and the personality are derived from
the trainer and their eggs-given count, so the outstanding egg is the one
at the current count. `CreateEggWithPersonality` and
`GetBreedingOffspringSpecies` in daycare.c build it by the Day Care's own
rules. Each special takes the character in `VAR_0x8004`:

- **`specialvar VAR_RESULT, NotableEgg_CanPropose`**: `FALSE` while the
  trainer has an outstanding egg or has given fifteen, in a Nuzlocke (either
  mode) or One-Type run, or for a trainer with no filler slot; the haunt then
  behaves as completed for that trainer.
- **`specialvar VAR_RESULT, NotableEgg_Give`** gives the next egg and
  returns `MON_GIVEN_TO_PARTY`, `MON_GIVEN_TO_PC` (a full party, or a party
  limit of 1), or `MON_CANT_GIVE` (the PC full too, or `CanPropose` false).
  On a give it raises the eggs-given count and sets the outstanding bit in
  the same call; on `MON_CANT_GIVE` nothing changes. It owns only the
  trainer's state: the script sets the haunt's claim and follow-up bits
  right after it, in the same script, with no save point between.
- **`specialvar VAR_RESULT, NotableEgg_Find`** returns `NOTABLE_EGG_GONE`,
  `NOTABLE_EGG_EGG`, or `NOTABLE_EGG_HATCHLING`
  ([constants/notable_egg.h](../../game/include/constants/notable_egg.h),
  which a haunt script includes), by [recognition](#the-egg). It reads only
  the unencrypted personality and OT ID of each slot until one matches, so
  a full PC costs little.
- **`specialvar VAR_RESULT, NotableEgg_TakeBack`** removes the found egg
  from the party (compacting it) or its box and settles it; `FALSE`, with
  nothing changed, when no unhatched egg is found.
- **`special NotableEgg_Settle`** clears the outstanding bit and keeps the
  count: after the hatched follow-up's reward is given, or on Gone.

### Courier engine

- **The item.** FRLG's `ITEM_OAKS_PARCEL` is an alias of `ITEM_PARCEL`
  (746, [items.h](../../game/include/constants/items.h)), a key item named
  "PARCEL" whose description is Oak's ("A parcel for Prof. Oak from a
  Pokémon Mart's clerk.", [items.h data](../../game/src/data/items.h)).
  Reusing it would collide with the Pallet opening:
  `WayfarerKanto_TryReceiveParcel` gives Oak's parcel only when the Bag
  has none, and `WayfarerKanto_TryAcceptParcel` takes any one away
  ([wayfarer_kanto_opening.c](../../game/src/wayfarer_kanto_opening.c)),
  so a courier parcel held at that point would stand in for Oak's.
  **Recommendation:** a new Wayfarer-only key item, `ITEM_COURIER_PARCEL`,
  added after `ITEM_SILPH_CARD_KEY` under `POKEMON_WAYFARER`, which sets the
  precedent of a Wayfarer key item reusing an existing icon. Its name is
  "PARCEL", its description generic ("A parcel to deliver for a friend."),
  its pocket `POCKET_KEY_ITEMS`, its use `ItemUseOutOfBattle_CannotUse`,
  its importance nonzero so it can't be tossed, sold, or held, and its icon
  `gItemIcon_Parcel`.
- **Delivery is script logic.** The talk script compares the talked-to
  trainer with the saved recipient, and the sender's trail and away lines
  read the current placement (`{PLACE}` from the recipient's haunt). When
  real travel replaces placement, the same reads go to the world record
  ([travel](#travel-and-on-map-walking)); nothing in the parcel depends on
  how the recipient got where they are.
- **At a Gym.** A Gym Leader's own Gym object checks for an active parcel
  addressed to them before running the Gym's script, so the delivery plays
  first; the next talk runs the Gym as before. It delivers only to an
  introduced leader (a first meeting runs the Gym's own introduction) and
  only while their reward can be given now. The [home Gyms](#the-recipient)
  check reads the same object's shown state that the
  [world simulation](notable-world-simulation.md#who-is-simulated)
  sets; a face-only leader's, which no world record sets, is read from
  their Gym object's own flag. Tate & Liza's Gym has one object for each
  twin, and either delivers their parcel. They receive a parcel but never
  send one, since they are never placed. A face-only leader's own object
  in their home town delivers too: Wattson's in Mauville, so a parcel for
  him doesn't wait out his New Mauville request, when his Gym object is
  hidden. He is the only face-only leader with one.
- **Introductions.** Every Gym Leader introduces themselves before their
  first battle (`notable_introduce`), in every region
  ([story continuity](notable-story-continuity.md#2-introductions)). So
  the home Gyms name a leader once the player has met them: in their Gym,
  at a haunt, or walking together.

Built and tested ([notable_courier.c](../../game/src/notable_courier.c));
at a haunt, the talk plays the proposal, the gift, the sender's trail and the
recipient's delivery ([quests and rewards](#quests-and-rewards)), and the Gym
object's delivery plays (below). The PARCEL is `ITEM_COURIER_PARCEL`
(903, after `ITEM_SILPH_CARD_KEY`), as recommended above; the saved
first-time item flags keep their 113 bytes. The courier state's getters
and setters are in notable_haunts.c, and load validation step 2 makes the
Bag hold one PARCEL while a parcel is active and none otherwise; a
PARCEL that can't come back to a full Key Items pocket settles the parcel
unpaid, as an unplaceable sender or recipient does. Each
special takes the talked-to character in `VAR_0x8004`:

- **`specialvar VAR_RESULT, NotableCourier_Give`** (`VAR_0x8005` the
  haunt): re-derives the recipient and, together, gives the PARCEL, saves
  the courier state with the trail bit set, and sets the haunt's claim bit,
  so a placement gives one parcel and only the next placement there can
  give another. `FALSE`, with nothing changed, while a parcel is active,
  when the haunt is claimed or isn't the sender's, with no recipient, or
  with no room in Key Items (`NOT_READY`).
- **`specialvar VAR_RESULT, NotableCourier_FollowUp`**: which Courier
  follow-up the talk plays, without changing anything:
  `COURIER_FOLLOWUP_DELIVERY` for the recipient, `COURIER_FOLLOWUP_TRAIL`
  for the sender while the trail bit is clear, else `COURIER_FOLLOWUP_NONE`
  ([constants/notable_courier.h](../../game/include/constants/notable_courier.h),
  which a haunt script includes). The talk flow's follow-up step orders it:
  a delivery, then an Egg sitting follow-up, then the trail.
- **`special NotableCourier_BufferTrail`**: the trail into `gStringVar4`
  (the away line for the partner or the lineup, else their Gym's town while
  the Gym object shows, else their haunt, else "Nobody's seen"), and sets
  the trail bit.
- **`special NotableCourier_BufferDelivery`**: "A parcel from {SENDER}? For
  me? Thank you!" into `gStringVar4`.
- **`special NotableCourier_Settle`**, once the recipient's reward is
  given: removes the PARCEL, clears the courier state, and adds the
  sender's +10. The sender's reward counter doesn't move.

The recipient's reward is the shared `NotableHaunt_EventScript_Reward`
with `VAR_0x8005` 0, no haunt: it pays the recipient's next entry, moves
their counter, and adds their +10 through `NotableHaunts_PayTrainer`,
claiming no haunt. So a delivery script is: the delivery line, the
recipient's `PRAISE`, the reward with no haunt, and on `VAR_RESULT` `TRUE`
`NotableCourier_Settle`; a reward that waits leaves the parcel active.
That script is `NotableCourier_EventScript_Deliver`
([wayfarer_notable_haunts.inc](../../game/data/scripts/wayfarer_notable_haunts.inc)),
called with `VAR_0x8004` the recipient after the greeting; it returns
`VAR_RESULT` `TRUE` once settled. On every return, settled or not,
`VAR_0x8004` and `VAR_HAUNT_CHARACTER` are the recipient and `VAR_0x8005`
and `VAR_HAUNT_NUMBER` are 0.

At a Gym, the talk to a map object picks its script as before, then hands
it to `NotableCourier_GymObjectScript`
([field_control_avatar.c](../../game/src/field_control_avatar.c)): while
a parcel is active and the object is its recipient's own Gym object (their
world trainer's `leaderLocalId`, visible, on their `gymNode`'s map, the
same match the walkers use; for a face-only leader, one of the Gym objects
`gNotableHauntFaceOnlyGyms` holds, which the catalog generator derives from
the Gym map as the routines derive a leader's object: the one running
`<map>_EventScript_<Name>`, both twins' at Mossdeep; or their own object on
their home map, Wattson's in Mauville), the leader is introduced, and their reward
can be given now (`CanGiveNotableRewardNow`: room for the item, or a
POKéMON in the party or boxes able to take the lesson; the fallback's
money always can), the talk runs `NotableCourier_EventScript_GymDelivery`
instead: the greeting, the delivery, and `BYE`. Otherwise it runs the
Gym's own script, so a first meeting keeps the Gym's introduction, and a
reward that can't be given doesn't hold back the badge battle or the TM;
the parcel stays active for a later talk. A delivery there that waits (a
lesson cancelled) sets the courier state's Gym-waited bit
(`NotableCourier_SetGymWaited`, from a spare bit, so no save changes
shape): the next talk runs the Gym's own script once and clears it, and
the talk after delivers again. The bit is only ever set while a parcel is
active; settling clears it, and load validation treats it set on an
inactive parcel as corrupt. No Gym's map script changes. Once the parcel is settled,
the same object runs the Gym's own script, its battle while the leader is
unbeaten. Only a plain talk reaches it: a Gym's scripted scene runs its own
script.

### Handicap engine

- **Built.** The engine half exists, and the talk runs it at any Handicap
  haunt, the [League plaza](#worked-example-league-plaza) ([quests and rewards](#quests-and-rewards)):
  [notable_handicap_battle.c](../../game/src/notable_handicap_battle.c).
  A script sets `VAR_0x8004` to the character and `VAR_0x8006` to the
  haunt, then runs `special NotableHandicap_SetUp`, `dotrainerbattle` and
  `special NotableHandicap_End` (`VAR_RESULT` `TRUE` for a win) with no
  save point between them. The battle is a spar of kind Handicap
  (`NOTABLE_SPAR_HANDICAP` in
  [notable_interactions.h](../../game/include/notable_interactions.h)),
  so it pays no money, sets no beaten flag, counts no win, and leaves the
  walking partner out; unlike the other spars it sets only
  `FLAG_NO_WHITEOUT`, so the player's team keeps its experience,
  level-ups, evolution, and Pokérus. SetUp refuses, with nothing changed,
  a spar or haunt quest already in progress, an unknown haunt, an unknown
  or double-battle trainer, a Nuzlocke run ([challenge
  modes](#challenge-modes)), a spent attempt
  (`NotableHaunts_HandicapAttempted`), a party with nothing able to
  battle, and a trainer with no ace; `NotableHandicap_BufferRefusal` names
  the reason. Otherwise it queues the totem boost and marks the haunt's
  quest in progress (`HAUNT_IN_PROGRESS_HANDICAP`). The battle builds the
  lone ace as it starts (`CreateNotablePrebuiltEnemyParty` in
  [battle_main.c](../../game/src/battle_main.c), the Swap battle's
  route) and writes the AI below into the snapshot's flags. End spends the
  attempt once the battle ran (`NotableHaunts_RecordHandicap`, beaten on a
  win; a battle that never ran spends nothing), clears the spar and the
  quest in progress, heals the party after a loss, gives each fainted
  POKéMON 1 HP after a win, and brings the
  following POKéMON back (`UpdateFollowingPokemon`). An aborted battle
  drops the queued boost and the mark. `NotableHandicap_IsGateOpen`
  checks the [gate](#the-gate) with `HANDICAP_MARGIN` (40), reading the
  trainer's haunt TR through `NotableHaunts_GetTrainerRating` against
  `NotableHaunts_GetWorldProgress`, so the world-progress test hook moves both
  sides. Placement's reach band reads the same helper
  (`NotableHaunts_GetTrainerRatingAt`), and a Swap, Handicap or One on one
  battle resolves its snapshot at haunt world progress, never a circuit's
  battle rating, so the ace fielded is the one the gate compared. A test
  places Bruno and Lance at haunt world progress from 0 to 250: the gate
  opens across the Handicap band, and the ace's TR and level match. The overworld debug menu's
  "Handicap battle" entry runs one against Brock at the Fighting Dojo
  haunt, and says why when it is refused.
- **Gimmicks.** A handicap battle is an ordinary notable battle here: the
  ace keeps the Dynamax or Tera its full team gives it, and the player
  keeps theirs. Only a Swap battle turns gimmicks off, since there each
  side holds the other's POKéMON. No catalog roster gives a slot a Tera
  type or a Dynamax level yet, so today the ace fights without one; the
  battle passes on whatever the team's build reports for slot 1.
- **Totem boost.** The `settotemboost battler, atk, def, speed, spatk,
  spdef, acc, evas` script macro
  ([event.inc](../../game/asm/macros/event.inc)) runs
  `callnative ScriptSetTotemBoost`
  ([battle_main.c](../../game/src/battle_main.c)), which queues the stage
  changes for that battler position in `gQueuedStatBoosts`. The next
  battle applies them before the first turn
  (`FIRST_TURN_EVENTS_TOTEM_BOOST` in battle_main.c runs
  `BattleScript_TotemVar` in
  [battle_scripts_1.s](../../game/data/battle_scripts_1.s) for every
  battler with a queued boost); `BS_GetTotemBoost` in
  [battle_script_commands.c](../../game/src/battle_script_commands.c)
  plays `BattleScript_TotemFlaredToLife` ("{B_DEF_NAME_WITH_PREFIX}'s aura
  flared to life!", `STRINGID_AURAFLAREDTOLIFE` in
  [battle_message.c](../../game/src/battle_message.c)) and raises each
  stat in turn, then the queue is cleared. Nothing checks the battle type,
  so it works in a trainer battle as in a wild one, and HNS already uses
  it that way: `settotemboost B_POSITION_OPPONENT_LEFT, …` directly before
  `trainerbattle_no_intro TRAINER_ZUKI_HNS`
  ([Ecruteak Theater](../../game/data/maps/EcruteakCity_Theater_hns/scripts.inc)).
  `NotableHandicap_SetUp` queues the same boost in C, as
  `settotemboost B_POSITION_OPPONENT_LEFT, 1, 1, 1, 1, 1` would, so
  nothing in the talk script can come between the boost and the battle
  and start another battle. `B_POSITION_OPPONENT_LEFT` is position 1
  ([constants/battle.h](../../game/include/constants/battle.h)), the
  opponent's battler in singles.
- **The ace-only team.** [Gym Leader scaling](gym-leader-scaling.md) owns
  battle construction; the Handicap needs it to resolve the full snapshot
  and then build the enemy party from slot 1 alone, so the ace keeps the
  moves, item, and stage it has in the full team. Swap battle's prebuilt
  `gEnemyParty[0]` with `CreateNPCTrainerParty` skipped
  ([Swap battle engine](#swap-battle-engine)) is one route; a construction
  parameter is the other.
- **AI override.** `BattleAI_SetupFlags` in
  [battle_ai_main.c](../../game/src/battle_ai_main.c) sets the opponent's
  flags from the trainer's data (`GetAiFlags` for `B_BATTLER_1`) and copies
  them into the player-side prediction slots (`B_BATTLER_0` and
  `B_BATTLER_2`). The [Trainer AI override
  point](trainer-ai.md#runtime-and-the-override-point) writes after it; for
  a Handicap it writes the resolution with skill tiers 0-3 and
  `AI_FLAG_OMNISCIENT`
  ([battle_ai.h](../../game/include/constants/battle_ai.h)), whose
  comments recommend Omniscient alongside Predict Switch and Predict Move.
- **No whiteout.** The engine skips the whiteout when `B_FLAG_NO_WHITEOUT`
  names a set flag (`battle_setup.c`): `FLAG_NO_WHITEOUT`, set and cleared
  around the battle as the spar does
  ([Swap battle engine](#swap-battle-engine)). Its config note warns that
  the party is not healed then
  ([config/battle.h](../../game/include/config/battle.h)). After a loss the script heals the party
  with `special HealPlayerParty`
  ([script_pokemon_util.c](../../game/src/script_pokemon_util.c)).
- **Doubles against one POKéMON** (for the [Later](../roadmap/specs/notable-haunts.md#later) two-on-one
  variant). A trainer battle becomes a double battle from the trainer's
  battle type alone, with no party-size check
  ([battle_setup.c](../../game/src/battle_setup.c)). At battle start,
  battle_main.c marks every battler with no valid POKéMON absent, on
  either side ("for example when starting a double battle with only one
  pokemon"), and `TwoOpponentIntroMons`
  ([battle_controllers.c](../../game/src/battle_controllers.c)) sends out
  one opponent when its partner slot is empty. So a double battle against
  a one-POKéMON team is supported by the engine as read, but that marking
  is skipped for trainer-only encounters (`IsTrainerOnlyEncounter`) and in
  the Safari Zone, and it is untested here; it needs a battle test before
  the variant is designed.

### Cameos and the Dojo

- **Cameos: retired.** HNS placed a one-off cameo of many Gym Leaders on
  the overworld: a Kanto leader's after the player beat that leader's Gym,
  and a Johto leader's (Falkner, Bugsy, Whitney, Morty, Jasmine, Pryce,
  Clair) on entering its map once the player held that leader's badge and
  had visited Vermilion City, the condition that also sent Chuck to the
  Dojo. Talking to a cameo hid it and revealed that leader in the Saffron
  Dojo's rematch room. Wayfarer never shows any of the thirteen: each cameo
  object keeps its place in its map's templates, so no later object's local
  id shifts under an old save, but takes `FLAG_WAYFARER_RETIRED_OBJECT`,
  which always reads as set, and no script. Its script, the Gym line or
  map-entry script that revealed it, and Chuck's Dojo pointer at Cianwood
  Gym are HNS-only, so no cameo opens a Dojo seat in Wayfarer
  ([test_retired_cameos.py](../../game/tools/notable_haunts/test_retired_cameos.py)).
  Blue's post-Indigo Dojo seat is retired with the rematch room.
  Blaine's cameo stood on `CinnabarIsland_hns`, which Wayfarer doesn't load
  ([Blaine's cameo](../roadmap/prds/frlg-cinnabar-seafoam-port.md#blaines-cameo)).
- **The Dojo: retired.** In HNS, the rematch room
  (`SaffronCity_FightingDojoVIP_hns`) seats each leader whose cameo the
  player met, and its rematches pay Battle Points (`givebp`). Wayfarer keeps
  the room as the [Dojo back room](#worked-example-dojo-back-room) haunt and
  retires its sixteen seats, their POKéMON, its nurse, and its clerk as the
  cameos are retired: they keep their templates, so the shop row keeps its
  local ids under an old save, but never show, and no Wayfarer script
  fights or pays a leader there. Blue's seat goes too: his
  Wayfarer Dojo battle after the first Indigo win is retired with the room,
  and returns as his Viridian Gym rematch ([Gym Leader rematches](gym-leader-rematches.md#seats)). The row of
  Battle Point exchange clerks and move tutors stays, so Battle Points won
  in Hoenn are still spent there. The training hall's nurse stays.
- **Old saves.** The cameo and `FLAG_HIDE_DOJO_*` flags stay defined, since
  HNS uses them, and Wayfarer no longer reads them, nor reuses them: a save
  that met a cameo or opened a seat loads with no cameo or seat standing,
  and keeps the Battle Points it won. A save made on a cameo's map or in
  the rematch room holds that map's templates with the retired object's old
  flag, and the object itself if it stood on screen. On Continue, Wayfarer
  takes the retired flag from the map header into each retired template and
  drops a live retired object before its sprite is made again
  (`HideRetiredSaveblockObjects` in `overworld.c`). The retired flag is the
  last special flag, which is never saved, so it costs no save bit.
- **Brock's trade.** Brock's Bonsly trade at Pewter Gym opened with his
  Dojo seat. It opens with his badge now; a NO, a cancelled pick or a pick
  of the wrong species ends with his farewell, as his other talks after the
  badge do, and once it's done he talks as every leader does after the
  badge.
- **Jasmine's trade.** RUSTY, a Steelix holding a SOOTHE BELL, for any
  POKéMON from the party or boxes, once, at the Olivine Gym. In HNS it
  opens with her Dojo seat. Wayfarer opens it as her thanks for AMPHY,
  once she has given her badge and the medicine has reached the
  Lighthouse (`VAR_OLIVINE_CITY_STATE` at least 5), so it no longer
  depends on the cameo. The medicine always comes first: her Gym copy
  only appears once it is delivered. Her offer, which opens the talk with
  no greeting, adds one line after "…Um, {PLAYER}…": "…AMPHY is well again,
  thanks to you.", which holds whatever the player's origin. Declining, or
  cancelling the pick, plays her decline line and then her notable farewell,
  and leaves the offer open; after the trade she asks after
  RUSTY. RUSTY's original trainer is JASMINE, female. The saved state
  is the one-off trade flag. It stays at her Gym rather than becoming a
  haunt [trade](#trade): a haunt trade is generic, so she would offer her
  filler, never an authored POKéMON like RUSTY.

### Quiz engine

Built and tested, and called by the Quiz
([notable_quiz.c](../../game/src/notable_quiz.c)). It is pure: the
questions are rebuilt from the trainer's battle snapshot on every call, so
nothing is kept between talks, and the same aces always give the same
questions ([Quiz](#quiz)).

- **`BuildNotableQuiz(trainer, worldProgress, &quiz)`** runs steps 1 to 6
  and fills three questions, each with its ace's species, its template, the
  answer, the four options in chart order, and the answer's place among
  them. `BuildNotableQuizFromAces` does the same from an ace list.
- **`special NotableQuiz_PrepareQuestion`** builds the quiz for the
  character in `VAR_0x8004` at the player's world progress and readies
  question `VAR_0x8005` (0 to 2): its template in `gStringVar4` with
  `{ACE}` as `STR_VAR_3`, and its four type names pushed, with ids 0 to 3,
  for `dynmultistack`, and sets `VAR_RESULT` `TRUE`. It sets `FALSE`, with
  nothing pushed and no line, for an unknown trainer or question or when
  the options can't be allocated; the script then ends the quiz as a
  `NO` would.
- **`specialvar VAR_RESULT, NotableQuiz_IsAnswerCorrect`** answers whether
  option `VAR_0x8006` is question `VAR_0x8005`'s answer.

A question in a haunt script, then, is: `setvar VAR_0x8005, i`,
`special NotableQuiz_PrepareQuestion`, a branch on `VAR_RESULT` `FALSE`,
the line from `gStringVar4`,
`dynmultistack` with B ignored and `shouldSort` `FALSE` (the menu frees the names), `copyvar VAR_0x8006, VAR_RESULT`, and
`specialvar VAR_RESULT, NotableQuiz_IsAnswerCorrect`. The proposal, done,
and loss lines are the quest's haunt lines, written with the haunt
scripts.

### Prize money

Haunts host no trainer battles of their own that pay: One on one, Swap
battle, and Handicap pay no prize money, and a walk's trainer battles on the
way pay as they always do. Only the quest
[fallback](#rewards-and-claims) pays money, on a snapshot level basis (the
one the planned [tag match](../roadmap/specs/sevii-masters.md#tag-matches) uses): the level
of the last member the trainer brings, with their class's rate. Battle Points from Dojo
rematches are not carried over.

Built, and paid by the reward's fallback: `NotableHaunts_GetPrizeMoney(trainer,
worldProgress)` in [notable_quiz.c](../../game/src/notable_quiz.c) pays
4 × the signature POKéMON's level (`teamLevel` at their current TR) × the
money rate of their own League encounter's trainer class (their first
encounter alias; 5 when the class has none), doubled for a double-battle
trainer (Tate & Liza), on the snapshot basis. Brock at world progress 20
(Lv 22) pays 4 × 22 × 25 = 2200. `special NotableHaunts_BufferPrizeMoney`
puts it, for the character in `VAR_0x8004` at the player's world progress,
into `STR_VAR_1` as digits for the system line.

### On the map

[notable_haunt_talk.c](../../game/src/notable_haunt_talk.c) puts a
haunt's trainer and buddy on the map and runs the talk.

- **The trainer.** The
  [world simulation](notable-world-simulation.md#who-is-simulated)
  has a **Pinned at a haunt** state, shown at the haunt.
  `WayfarerWorld_BuildContext`
  ([wayfarer_world.c](../../game/src/wayfarer_world.c)) gives it to
  every placed world trainer, after the two Away rows and before
  Home-locked, so no walker spawns them anywhere else. The haunt spawns
  the trainer's object itself at runtime, with no map template, at its
  standing tile facing down (local id `0xFB`): the world trainer's own
  graphics, or for the thirteen face-only trainers, who have no world
  record ([follower NPCs](#follower-npcs)), their league graphics.
- **The buddy** is a second runtime object at the haunt's buddy tile
  (local id `0xFC`): the buddy slot at its
  [current species](#trainer-values) as a POKéMON object. Talking to it
  plays its cry.
- **Both or neither.** The pair spawns only while both tiles are in view
  and free, two object slots are free beyond the three the walkers keep
  for the map's own objects coming into view, and every sprite palette the
  pair would load (the trainer's and the buddy's, each unless already
  loaded) is free with one more to spare, as the walkers' companion keeps. Otherwise neither spawns, and the haunt shows no one
  until slots free up; its saved state is untouched. A map too crowded for
  the pair to fit near its standing tile would show no one at all that day:
  the [validator](#haunt-data-and-saved-state) refuses such a tile. The pair spawns with
  the map's own objects (on the map load and as the camera brings its
  tiles into view), and the walkers' spawn period checks it again, so a
  pair whose trainer or buddy no longer matches the placement is removed
  whole. The trainer walking with the player is never shown at their haunt.
- **Seams.** A pair belongs to the map it spawned on. Across a map seam the
  old map's pair stays, and talks as that map's haunt, until it leaves the
  view; the new map's pair spawns once it has.
- **Talk.** [Talk flow](#talk-flow) runs as
  `NotableHaunt_EventScript_Talk`
  ([wayfarer_notable_haunts.inc](../../game/data/scripts/wayfarer_notable_haunts.inc)),
  reusing the spots' greeting and farewell. `YES` starts Catch me one,
  Quiz, One on one, Bring me, Swap battle, Handicap, Egg sitting, Courier,
  Trade and Wanted ([quests and rewards](#quests-and-rewards)), a walk, or Lost something's
  search ([haunt walks and Lost something](#haunt-walks-and-lost-something));
  for the other quests `YES` and `NO` only answer: nothing starts, and the
  next talk proposes again. Every follow-up plays: a Courier delivery, Egg
  sitting's, and the Courier trail. No catalog haunt is a Wanted haunt yet;
  the quest test hook (`gNotableHauntsDebugQuest`) makes one for the tests
  and the journeys.
- **Dialogue.** The haunt line and the voice bits are buffered into the
  same three string variables: a voice bit's `{BUDDY}` is `STR_VAR_1`,
  `{ITEM}` `STR_VAR_2`, and `{ACE}` `STR_VAR_3`; a haunt line's `{OTHER}`
  is `STR_VAR_1`, its one haunt slot (`{LOCAL}`, `{KIND}`, `{HINT}`,
  `{FILLER}`, or `{PLACE}`) `STR_VAR_2`, and `{ACE}` `STR_VAR_3`. Wanted's
  `{WANTED}` is `STR_VAR_1`, beside its `{FILLER}`. A haunt
  with no proposal line of its own uses its quest's default. A test
  measures every haunt's assembled proposal for every trainer against the
  message box.
- **Courier's recipient** is one pure function of the sender, the haunt,
  today's placement, world progress, the S.S. Ticket, and the home Gyms
  shown ([the recipient](#the-recipient)), so the Courier quest reuses
  what the proposal named.
- **Tiles.** A test checks each haunt's standing tile and buddy tile
  against the map's own objects, its warps, and the daily world slots'
  objects.

### Quests and rewards

[notable_haunt_quests.c](../../game/src/notable_haunt_quests.c) and the
quest scripts in
[wayfarer_notable_haunts.inc](../../game/data/scripts/wayfarer_notable_haunts.inc)
run Catch me one, Quiz, One on one, Bring me, Swap battle and Handicap after
the proposal's `YES`, and pay the reward.

- **The talk's own vars.** On `YES` the character and the haunt are copied
  from `VAR_0x8004` and `VAR_0x8005` into `VAR_0x800A` and `VAR_0x800B`
  (`VAR_HAUNT_CHARACTER` and `VAR_HAUNT_NUMBER`), which no pick screen
  writes; after each screen or battle the script copies them back.
- **Catch me one.** `YES` sets the asked bit, and the talk becomes `SHOW`:
  `checkboxmonselectable SELECT_PC_MON_SPECIES_ANY_FORM` for `NOT_READY`,
  then `chooseboxmon` on the storage screen.
- **Quiz.** The three questions run through the
  [Quiz engine](#quiz-engine): a wrong answer plays the loss line (a haunt's
  own, else the shared one) and ends the talk.
- **One on one** ([notable_one_on_one.c](../../game/src/notable_one_on_one.c)).
  `NotableOneOnOne_ChooseMon` opens the choose-party screen in
  `FACILITY_HAUNT_ONE_ON_ONE`. `NotableOneOnOne_SetUp` checks the trainer
  has a lead ace (`CreateNotableAce`), starts the spar
  (`NOTABLE_SPAR_ONE_ON_ONE`: no prize money, no blackout, no trainer flag,
  no Mirror challenge, experience on, as Handicap's), and makes the pick the
  whole party after `SavePlayerParty`. The battle builds the ace alone as a
  Handicap battle does (`CreateNotablePrebuiltEnemyParty`), with the
  Dynamax or Tera the trainer's whole team gives it, and the trainer's own
  AI. The battle's restore (`RestorePartyAndCheckEvolution`, or
  `AbortUnpreparedNotableBattle` if it never starts) puts the pick back in
  its slot, reloads the party, and moves the level-ups and critical hits
  the battle counted under slot 0 to the pick's slot, so the evolution
  check that follows evolves the pick and no one else;
  `NotableOneOnOne_End` gives a fainted pick 1 HP, won or lost, clears the
  spar, and answers whether it won.
  In a Nuzlocke run, either mode, the talk gives `QUIRK` in place of the
  proposal, and `NotableOneOnOne_SetUp` refuses as a guard. It starts the
  spar through `NotableInteractions_BeginSpar`, so the plain spar's
  `NotableInteractions_SetUpSpar` and its Nuzlocke check never run for it.
  With no able, non-Egg POKéMON in the party (`NotableHaunt_HasAblePick`),
  `NOT_READY` and the screen doesn't open. A refused set-up gives
  `NOT_READY`.
- **Swap battle.** `NotableHaunt_HasAblePick` for `NOT_READY`, then One on
  one's choose-one screen (`NotableOneOnOne_ChooseMon`; a cancel ends the
  talk), then `NotableHaunt_PrepareSwap`, which sets the character, the
  pick's party slot and the haunt for `NotableSwap_SetUp` (a refusal:
  `NOT_READY`), and only then the reveal
  (`NotableHaunt_BufferSwapReveal`, `{ACE}` for the trainer), so it never
  promises a battle that can't run. The battle and `NotableSwap_End`
  follow with no save point; a win plays the done line
  ("You made it listen. Not bad at all."), a loss the loss line ("It had a
  mind of its own. Try again?") and leaves the quest open.
- **Handicap.** The talk step checks, after the owed bit and the claim, the
  trainer's attempted bit (`CALLBACK`), a Nuzlocke run (`QUIRK`) and the
  gate (`NotableHandicap_IsGateOpen`; closed: `GATE`, the gate line then
  `QUIRK`). `YES` runs `NotableHandicap_SetUp` with the haunt in
  `VAR_0x8006` (a refusal: `NOT_READY`), the battle and
  `NotableHandicap_End`, then `NotableHaunt_SetOwed` sets the owed bit,
  and answers whether the battle spent the attempt: one that never ran
  owes nothing, and the talk ends with `BYE`. The
  outcome (`NotableHaunt_BufferHandicapOutcome`, by the beaten bit) plays
  the win or loss line, `PRAISE` after a win only, then the reward. A
  reward that waits leaves the bit set, and the next talk is `OWED`: the
  outcome again and the reward. `NotableHaunt_HandicapCallback` buffers the
  callback and sets the claim, with no reward. The talk step returns `OWED`
  for the three quests with an owed bit: Handicap, Trade, and Wanted,
  which completes as Trade does.
- **Trade.** The talk step gives `QUIRK` when `NotableTrade_OfferFor` has
  no offer (a double-battle trainer, a Nuzlocke or One-Type run). The
  proposal is the trade-back's, "I'd trade {TRADED} back for the one you
  got from me. Interested?", while the trainer holds a record, whatever
  the haunt's own line; else the haunt's, or "I'd trade {FILLER} for one
  of yours. Interested?". `YES` runs `NotableHaunt_EventScript_Trade` with
  the character in `VAR_0x8006`: `NotableTrade_SetUp` (any refusal:
  `NOT_READY`), the party-only pick (a cancel: `BYE`), `CheckValue`
  (unfair: the trainer's "That's not a fair trade.", then `NO`; fused: a
  system line), `TakeHeldItem` (no room in the Bag or the mailbox: a
  system line), then `Prepare`, the scene and `Finish`, with no voice line
  and no save point between them. Once traded, `NotableHaunt_SetOwed`
  sets the owed bit, and the done flow runs: the done line ("A fair
  trade. Look after that one." by default), `PRAISE` and the reward. A
  reward that waits leaves the bit set, and the next talk is `OWED`: the
  done flow again. Trade's lines are C strings
  (`NotableHaunt_BufferTradeLine`, `HAUNT_TRADE_LINE_*`), so the width
  test covers them.
- **Wanted.** The talk step derives the wanted species once a talk with
  `NotableWanted_OfferFor`, into `VAR_0x8009`, which nothing in the talk
  writes again: `QUIRK` with no offer (a double-battle trainer, a Nuzlocke
  or One-Type run, no local species), `HAUNT_TALK_NO_OFFER` 9 with no fair
  filler (the no-offer line, `NOT_READY` and `BYE`, with the claim clear),
  else the proposal: the trade-back's while the trainer holds a record, as
  at Trade, else the haunt's or "I'm looking for {WANTED}. Got one to
  trade?". `YES` runs `NotableHaunt_EventScript_Wanted` with the
  character in `VAR_0x8006`: `NotableWanted_SetUp` (any refusal, a
  `VAR_0x8009` that isn't the haunt's wanted species included:
  `NOT_READY`), the offer line "My {FILLER} for your {WANTED}, then." (not
  on a trade-back), the party-only pick in Wanted's mode (a cancel: `BYE`),
  `CheckPick` (anything but the wanted species, or a trade-back that fails
  Trade's value check: the trainer's "That's not a fair trade.", then
  `NO`; fused: the system line), then Trade's held item, `Prepare` (`FALSE`
  with no offer left: `NOT_READY`, and the scene never plays), the scene
  and `Finish`, the owed bit, and Trade's done flow, with Trade's done
  line by default. The owed bit's next talk is Trade's `OWED`. Wanted's
  two lines are Trade's C lines (`HAUNT_TRADE_LINE_WANTED_OFFER`,
  `HAUNT_TRADE_LINE_WANTED_NO_FAIR`), measured with the widest species
  name in both slots.
- **Follow-ups.** `NotableHaunt_FollowUp` (the special
  `NotableHaunt_GetFollowUp`) is checked first, ahead of the owed bit and
  the claim, and returns `HAUNT_TALK_FOLLOW_UP` 8 with which one plays:
  `HAUNT_FOLLOW_UP_EGG` while the trainer's egg is outstanding: for a
  hatchling while `CanGiveNotableRewardNow` holds for the trainer, else
  while the haunt's follow-up bit is clear;
  else `HAUNT_FOLLOW_UP_TRAIL` while Courier's engine reports the trail
  (`GetNotableCourierFollowUp`). `HAUNT_FOLLOW_UP_DELIVERY` comes first,
  while the engine reports the delivery and `CanGiveNotableRewardNow`
  holds for the recipient: it calls the shared
  `NotableCourier_EventScript_Deliver`, then `BYE`. The trail is
  `NotableCourier_BufferTrail`'s line, then `BYE`; it sets the trail bit.
- **Courier.** `YES` runs `NotableCourier_Give`: `FALSE` (no room in Key
  Items, or no recipient now) is `NOT_READY`; otherwise the key-item
  fanfare and the system line "{PLAYER} received the PARCEL.", then `BYE`.
  The gift sets the claim, with no reward.
- **Egg sitting.** The talk step gives `QUIRK` when
  `CanNotableTrainerGiveEgg` is false (an outstanding egg, fifteen given,
  no egg species, a Nuzlocke or One-Type run). `YES` runs
  `NotableEgg_Give`: `MON_CANT_GIVE` is `NOT_READY` and the quest stays
  open; otherwise `NotableHaunt_EggGiven` sets the claim and follow-up
  bits, with no reward, and the system line "{PLAYER} received an EGG."
  plays with the item fanfare, followed by the PC line when it went there.
  The follow-up sets the haunt's follow-up bit, asks "Still holding on to
  my egg?", and branches on `NotableEgg_Find`: the hatchling plays the
  hatched line, `PRAISE` and the reward with `VAR_0x8005` 0 (no haunt, so
  `NotableHaunts_PayTrainer` pays the counter and +10 and no claim moves),
  then `NotableEgg_Settle` once it is given; an egg asks to keep it
  (`YES`: the trainer's `YES`; `NO`: `NotableEgg_TakeBack` and "Of course.
  Thanks for looking after it."); gone plays the system line and the two
  trainer lines, then settles. The lines are C strings
  (`NotableHaunt_BufferEggLine`, `HAUNT_EGG_LINE_*`), so the width test
  covers them.
- **Bring me.** `HasItemOfKind` for `NOT_READY`, then the
  [Bag kind screen](#bag-kind-screen). The item is removed only once the
  reward is given, so a reward that waits leaves it in the Bag.
- **Done.** The haunt's done line (its own, else the quest's default),
  `PRAISE`, then `NotableHaunt_EventScript_Reward`, which every quest
  calls, Walk with me and Lost something included. It answers `VAR_RESULT`
  `TRUE` once the reward is given and `FALSE` when it waits.
- **The reward.** `NotableHaunt_NextReward` picks the next pool entry by
  the counter and the world-progress gate, else the fallback. An item goes
  through `GIFT` and `giveitem` (a full Bag waits); a lesson through
  `checkboxmonselectable` (nobody able: `NOT_READY`) and the
  [lesson pick](#storage-screen-modes) (a cancel waits); the fallback's
  [prize money](#prize-money) through a system line, "{PLAYER} received
  ¥{AMOUNT}.". Once given, `NotableHaunts_OnQuestCompleted(haunt,
  poolEntry)` sets the claim bit, moves the counter for a pool entry (never
  past the pool's length), adds the quest's friendship
  (`NotableFriendship_AddQuestPoints`), and clears the asked bit, the
  Lost something search and the owed bit.
- **Tests.** Mechanics tests
  ([notable_haunt_quests.c](../../game/test/notable_haunt_quests.c),
  [notable_one_on_one.c](../../game/test/notable_one_on_one.c)) cover
  the gate order for every trainer, the counter cap, the fallback, a
  waiting reward, the lesson's `NOT_READY`, the line widths, the One on
  one setup, restore and refusals, Swap battle's reveal, and every
  Handicap talk step: the proposal, the gate, Nuzlocke, the owed outcome
  and the callback, Egg sitting's give, follow-up order, hatched reward
  with no claim and the hatched follow-up waiting while the reward can't
  be given now, the Courier trail after an egg follow-up, the delivery's
  readiness gate and order, and Trade's talk step (the filler's proposal,
  the trade-back's while the trainer holds a record, `QUIRK` with no
  offer), its owed done flow, its line widths, its script from `YES` to
  the first line for each way it ends with nothing traded (a full record
  pool, a cancelled pick, an unfair or fused pick, no room in the Bag or
  the mailbox), and the buddy after a trade, which shows the traded
  POKéMON only when the offered slot is the buddy's; and in
  [notable_haunt_wanted.c](../../game/test/notable_haunt_wanted.c),
  Wanted through the quest test hook at Diglett's Cave (Giovanni, ZUBAT,
  his NIDORAN♀) and on Route 1 (Drake, nothing fair for PIDGEY): the talk
  step and its one derivation, the proposal, the trade-back's, `QUIRK`
  with no trade or no local species, the no-offer line, the owed done
  flow, the script from `YES` to the offer line, and each way it ends with
  nothing traded (no wanted species in the party, a species the talk
  didn't derive, a cancelled pick, a pick that isn't the wanted species or
  with the species lost, no room in the Bag), and the line widths. A
  journey
  ([wayfarer-notable-haunts-quests.e2e.ts](../../e2e/src/journeys/wayfarer-notable-haunts-quests.e2e.ts))
  plays each quest through to the reward: the Pewter Museum's Quiz with
  Giovanni, Bring me on Route 1 with Bugsy (and a full Bag), Catch me one in
  Viridian Forest with Brock, One on one at the Seafoam Islands with
  Misty, lost and then won, and at the Fighting Dojo with Brawly: Swap
  battle, lost and then won with the party given back untouched; and
  Handicap there through the quest test hook, with Koga placed by hand
  (placement at world progress 0 puts no one who passes the gate), lost
  (paid, the party healed, then the callback at his next placement) and
  won with a full Bag (owed, and the outcome again). At the League plaza,
  placed from the catalog on day 5, it plays both
  [worked scenes](#worked-example-league-plaza): Steven at 8 badges, lost
  (HEARD, then HARD STONE), and Lance at 18, won (PRAISE, DRAGON FANG,
  then the beaten callback, which pays nothing). Egg sitting plays at the
  Lavender Soul House with Janine: given to the party, kept on `YES` at the
  next meeting and given back on `NO` at the one after, and given to the
  PC with a full party, then gone after a new game and settled with no
  reward, and hatched in place in the party (the egg flag cleared and the
  checksum taken again): with her POISON BARB's pocket full her own talk
  plays, and once a slot frees the next talk asks after it, pays her with no
  claim, settles it, and ends on her `BYE`. An egg's next meeting is a new
  placement, the claim and the per-placement bits cleared. Courier's gift
  plays with Misty at Viridian City (the PARCEL in the Bag, the courier
  state and the claim, with no reward), and with Key Items full its `YES`
  is `NOT_READY` and leaves the quest open; a delivery to Janine waits
  while her reward's pocket is full, then pays her and the sender with no
  claim and takes the PARCEL from the Bag. Trade plays
  the [Cinnabar shore](#worked-example-cinnabar-shore)'s scenes with
  Blue on day 9 at world progress 50: a SLUGMA refused as unfair, a Lv 23
  HOUNDOUR traded for his SCYTHER (the done line, `PRAISE`, the reward,
  the claim), `QUIRK` for the rest of the placement, then at his next
  placement the trade-back, with only his SCYTHER lit at the pick, HOUNDOUR home, and his SCYTHER offered again;
  and with a full Bag the trade stands, SILK SCARF is owed, the next talk
  plays the done flow again with no pick, and once a slot frees it pays
  and claims. Wanted plays there too, through the quest test hook: Blue
  wants HORSEA and offers his NIDORINO; with no HORSEA in the party `YES`
  is `NOT_READY` and the screen never opens, and with one the offer line,
  only the HORSEA lit at the pick, the scene, the done flow and the claim.
  The haunt
  journeys fail on a script that waits for a button twice on one message,
  and turn a page only for a message's own page breaks.

### Voice bits and catalog fields

Implemented: the catalog data, the nine haunt bits the talk and the four
quests play, and the reward pools they pay from.

- The catalog
  ([catalog.json](../../game/tools/notable_trainers/catalog.json)) holds
  all fifteen [voice bits](notable-haunt-voice-bits.md) for every trainer,
  copied from that file. The generator
  ([generate.py](../../game/tools/notable_trainers/generate.py),
  `VOICE_BITS`) emits them into `struct NotableVoice`
  ([notable_trainers.h](../../game/include/notable_trainers.h)) as
  `meet`, `heard`, `again`, `hello`, `close`, `bye`, `notYet`, `news`,
  `ask`, `yes`, `no`, `notReady`, `praise`, `gift`, and `quirk`, with the
  line breaks already placed.
- Its validator requires exactly those fifteen per trainer, each one message
  box and at most 70 characters, with slots counted at their worst case
  (`{PLAYER}` 7, `{ACE}` and `{BUDDY}` 10, and `{ITEM}` as the longest item
  name in that trainer's reward pool). Voice bits may use only `{PLAYER}`,
  `{BUDDY}`, `{ACE}`, and `{ITEM}`, and the six talk-flow bits only
  `{PLAYER}` and `{BUDDY}`, the slots the talk flow fills; `HEARD` always
  holds `{PLAYER}`, `GIFT` always holds `{ITEM}`, and no other bit does. Every Tate & Liza bit
  alternates halves ("TATE: … LIZA: …").
- The code that prints a bit fills the string variables first: `{BUDDY}` is
  `{STR_VAR_1}` (the talk flow already does this), `{ITEM}` is
  `{STR_VAR_2}`, and `{ACE}` is `{STR_VAR_3}`. No v0 bit uses `{ACE}`.
- The catalog's buddy field is `buddySlot`; every trainer's matches the
  `Buddy:` line in the voice bits.
- Reward pools are the catalog field `rewardPool`, copied from
  [notable trainer reward pools](notable-haunt-reward-pools.md): an ordered
  list of `{"item": "ITEM_…", "fromProgress": n}` or
  `{"lesson": true, "fromProgress": n}`. The generator emits each as a
  `struct NotableRewardEntry` array (`item`, with `ITEM_NONE` for a lesson,
  and `fromProgress`) on `struct NotableTrainer` (`rewardPool`,
  `rewardPoolCount`). The generator checks the
  [pool rules](#rewards-and-claims): 1 to `MAX_NOTABLE_REWARD_POOL` (15)
  entries, existing items and never `ITEM_NONE`, whole gates from 0 that
  never decrease, a lesson only with a move pool, and `GIFT` within 70
  characters with the pool's longest item name. The ROM's catalog check
  (`IsNotableTrainerCatalogValid`) repeats the count, item, and gate order.

### Challenge modes

- In a standard Nuzlocke or One-Type run, Walk with me isn't offered, as for the
  Notable interactions walk (`notable_interactions.c`), and neither are
  Trade, Wanted, and Egg sitting, which hand the player a POKéMON the run
  didn't choose. The haunt behaves as if its quest were completed for that
  talk; the other quests run as usual. For Trade, Wanted, and Egg sitting, as
  for spars, a Nuzlocke run is either mode, Easy included; Walk with me, like
  the Notable interactions walk, is refused only in the standard mode. `NotableTrade_GetOffer`
  gives no offer in either run, and `NotableTrade_SetUp` refuses as a
  guard.
- The Max party IVs challenge sets a received filler's IVs as it does for
  gifts; a POKéMON handed back keeps the IVs its record holds.
- In a Nuzlocke run, either mode, [Handicap](#handicap) isn't offered:
  a loss faints the whole team, the run would delete all of it, and with
  no whiteout the player would stand in the field with no party. The
  haunt behaves as if its quest were completed for that talk, as above,
  and `NotableHandicap_SetUp` refuses as a guard. A One-Type run keeps
  it: the player fights with their own team. The plain
  [spar](notable-interactions.md#spar) follows the same rule,
  and so does [One on one](#one-on-one), which is a spar too
  (`NotableOneOnOne_SetUp` is its guard).
- The Mirror challenge sits out a [Handicap](#handicap) battle as it does
  a Swap battle: the point is the player's whole team against the lone
  ace.
- With a party limit of 1, a given egg goes to the PC, as `ScriptGiveEgg`
  already does ([script_pokemon_util.c](../../game/src/script_pokemon_util.c)),
  and Trade can't run, since it never takes the last able member.
- With the randomizer's trainer option on, a trainer's battles and a
  league event's saved team randomize the trainer's source party instead
  of building the battle snapshot's team, so the
  [traded slot](#the-trainers-team-after-a-trade) is left out: the
  randomizer owns the team. `{BUDDY}` still names the traded POKéMON.
- With the Mirror challenge on, a [Swap battle](#swap-battle-engine) leaves
  it out: the swap already trades the sides, and the Mirror's party copy
  would overwrite the parked party. The Nuzlocke deletion of a fainted
  POKéMON sits it out too, since the fainted ace isn't the player's.

### Haunt data and saved state

- **Catalog.** [catalog.json](../../game/tools/notable_haunts/catalog.json)
  holds the 22 [Kanto haunts](#kanto-haunts) in catalog order, with every tag,
  the standing tile and the buddy tile (authored where a worked example names
  one, otherwise derived: the first good tile beside the standing tile, east,
  west, south, then north, by `generate.py --maps --derive-buddies`, and
  marked `buddyDerived`),
  and the quest details: a walk's exit and wrong exits, the lost spots and
  hints, the catch species, the Bring me kind, and the haunt-authored
  proposal, done, and loss lines.
  [generate.py](../../game/tools/notable_haunts/generate.py) emits
  `gNotableHaunts` and the `NOTABLE_HAUNT_*` numbers. Numbers 23 and up are
  reserved for the other regions' lists, appended once each haunt is worked
  through; nothing reads a fixed haunt count. Two standing tiles sit where
  an HNS object stood, Brock's Diglett's Cave cameo and Sabrina's Dojo
  rematch seat; both are [retired](#cameos-and-the-dojo), so every standing
  tile is free of objects.
- **Validator.** `generate.py --check --maps`, run by `make check`, covers the
  haunt half of [acceptance](#acceptance) item 1: tags from the closed lists,
  capacity 1, names of at most 20 characters, existing maps, a standing tile
  reached on foot from the map's warps and open edges (never water, a ledge,
  or a warp) and clear of objects, triggers, and background events (a sign
  or a hidden item under a trainer can't be read or found), a walk's exit
  and every other warp or edge out of its quest maps as a wrong exit, two or
  three lost
  spots each reached on foot or faced from such a tile and never in water, a
  catch species on a
  land table of the haunt's maps that is its slot's whole range (it steps
  down to nothing, so the slot never rolls an earlier stage: Viridian
  Forest's Metapod slot rolls Caterpie until late, so Metapod fails; Pikachu
  steps down only to the baby Pichu, which the downward rule never enters,
  so it passes), a Bring me kind from the kind table, and
  haunt lines that fit one message box. A buddy tile meets the standing
  tile's rules and sits beside it; a derived one must still be the first
  good tile. With both tiles solid, the pair closes no way between the map's
  entrances (its warps and connected edges, an edge counting as one
  entrance: a route's north and south stay joined), and cuts off none of
  the map's events or the haunt's own lost spots on it. Every event met on
  foot before is still met from the map's edges and the warps that lead in,
  with elevation, ledges and stairs as the flood moves, and met as the
  engine meets it: an object from a tile beside it or across a counter from
  two tiles off, at a matching elevation (equal, or either 0); a sign only
  from the side its facing allows and a hidden item from any side (in the
  Game Corner, the slot machine at (2, 9) is played only from (1, 9));
  a trigger stepped on; a sign, hidden item or trigger at elevation 0 or the
  player's; a lost spot from any side. Sideways stairs' diagonal talk is not
  modelled. An event no one meets anyway is not the pair's to keep open.
  The trainer half (buddy slots and reward pools) is the trainer catalog's.
  For the other regions it also checks:
  - **Fill order.** Each region's haunts are one block, in fill order:
    Kanto, Johto, Hoenn, Sevii, Alola.
  - **Reach.** Obstacle objects (Strength boulders, Cut trees, Rock Smash
    rocks, the hidden Kecleon) are walls, whatever their flag. A warp leads
    in only from somewhere reached: reach spreads over the haunt's maps and
    the maps their warps lead to (on those, Surf too: Route 10's river to
    the Power Plant), so a pocket whose only way in is a dead-end Gym's
    door is reached from nowhere (Fortree's, behind the Kecleon). Water
    across a map's edge lands on the shore beside it (Treasure Beach, which
    has no warps). Surf here is plain Surf: never across a waterfall
    (Waterfall) or a current, and never down (Dive). A map the check doesn't
    load counts as reached.
  - **Every layout.** A tile must hold in every layout the map's scripts
    load (`setmaplayoutindex`: Shoal Cave's and the Lake of Rage's tides),
    and never on a tile the scripts change (`setmetatile`: Burned Tower's
    hole).
  - **Crowding.** At most 10 live templates within the spawn window
    around the standing tile (20 × 17: 9 to the left, 10 to the right, 7
    above, 9 below, as `TrySpawnObjectEvents` keeps them in view), so the
    pair's 2 slots fit beside the player's and the walkers' 3 of 16.
    Retired templates and light sprites take no slot; a hide-flagged one
    counts, since its flag may be clear. A following POKéMON isn't counted:
    the walkers take it off while slots run short. Kanto's fullest are the
    Fighting Dojo and the Safari Zone entrance, at exactly 10: no margin.
    With a partner walking with the player (one more object), their pair
    may not show that day. That is safe: the haunt shows no one, as any
    crowded moment does, and its saved state is untouched.
- **Saved state.** `struct NotableHauntState` in SaveBlock3 is 105 bytes, as
  [saved state](#saved-state) budgets it, pinned by `STATIC_ASSERT`s in
  save.c. New Game clears it. The sixteen traded-slot records,
  `struct NotableTradedSlot` in
  [global.h](../../game/include/global.h), are 40 bytes each (a
  `STATIC_ASSERT` pins it), appended to `struct PokemonStorage`; New Game
  frees them, and an older save, whose bytes there are zero, reads every
  record free.
- **Load validation.** Every load runs steps 1 to 3 of
  [load validation](#load-validation) after the world simulation's: it clears
  the quest in progress (a Swap battle's clears `FLAG_DISABLE_EXP_GAIN` and
  the swap's `FLAG_NO_WHITEOUT`; a handicap battle's,
  `HAUNT_IN_PROGRESS_HANDICAP`, clears `FLAG_NO_WHITEOUT` only),
  prunes, then checks, and a failed check is a corrupt save; then step 4
  recomputes the placement. Step 1 removes a walk's follower. The
  traded-slot records are pruned and checked with the rest
  (`NotableTrade_PruneRecords` and `NotableTrade_AreRecordsValid` in
  [notable_trade.c](../../game/src/notable_trade.c)); a record of a
  double-battle trainer, who never trades, is freed as a slot no longer a
  filler. The PARCEL follows the courier state in step 2
  ([Courier engine](#courier-engine)). A reward counter past its pool's
  length stays as it is and reads as a used-up pool.

### Haunt placement

Built: [placement](#placement) in full, in
[notable_haunts_placement.c](../../game/src/notable_haunts_placement.c),
with the API the map objects and the talk flow read in
[notable_haunts.h](../../game/include/notable_haunts.h).

- **Inputs.** The daily slots' stamped day (`DailySlots_GetStampedDay`), world
  progress (`NotableHaunts_GetWorldProgress`), the accepted event lineup, the
  story flags and badges, and the catalogs. The draws are
  `Hash32(0, day, DAILY_ROLL_HAUNT, i, 0 or 1)`, with `DAILY_ROLL_HAUNT` the
  daily slots' next draw kind (9) and `i` the haunt's 0-based catalog
  position. Placement scores on the stack and keeps nothing in RAM.
- **Candidates and score** as [candidates](#candidates) and [score](#score)
  give them, with [momentum](#momentum) from the TR curves. "Next door"
  (qualifier 5) is derived from the maps by the catalog generator: the town's
  map section, the maps an edge connects to the town, and the buildings and
  caves entered from the town or from such a map, with their floors (never a
  gate's far side). From the maps it adds two haunts to the Kanto list:
  Seafoam Islands for Blaine (entered from Route 20, which meets Cinnabar)
  and Diglett's Cave for Giovanni (off Route 2, which meets Viridian; it
  applies only while his Gym object shows). In Hoenn it adds Petalburg
  Woods to Rustboro and Petalburg (a forest off Route 104, as qualifier 5
  defines one). A test pins every Johto and Hoenn town's next-door maps. A
  Gym object counts as shown while its template's flag is clear; a
  face-only leader's is their own Gym object in `gNotableHauntFaceOnlyGyms`
  (Tate & Liza by the first twin's), so Wattson's is hidden while he waits
  outside Mauville's Gym. Two
  Gyms stage their leader behind a temp flag on entry, which means nothing
  on another map, so placement reads the story's rule instead: Giovanni's
  copy shows from his finale's prerequisites until he departs, and
  Whitney's while she isn't out at the Radio Tower.
- **Saving.** `NotableHaunts_UpdatePlacement` runs on every map load, right
  after the daily slots stamp the day, and `NotableHaunts_RecomputePlacement`
  as load validation's step 4. A map load whose inputs match the saved stamp
  (the day, world progress, the accepted lineup, the trainer walking with
  the player, the Gym badges, qualifier 4's story flags and Giovanni's Gym
  copy) keeps the saved
  placement: about 8 scanlines, against about 263 for a recompute with
  Kanto's four open haunts, Johto's three, Hoenn's three, and the islands'
  two, and 252 with all sixteen open slots filled. The stamp hashes the
  inputs in words: the day, world progress and the lineup; then the badges
  (one bit per hometown's Gym, a word of their own) and the story flags (a
  word of their own, so up to 32 fit; seven are used); then the walking
  trainer. A `STATIC_ASSERT` keeps the hometowns within a word. A Gym object the story
  shows or hides reaches placement with the next change of those. It
  keeps a haunt's slot when the same trainer holds it again, and otherwise
  starts it clear, clearing the courier's trail bit when the haunt held or
  now holds the parcel's sender or recipient (a haunt that closed included).
  While a quest is in progress it waits (**Held.**, below). The catalog isn't among the inputs,
  so a haunt the catalog adds (such as the League plaza) reaches an old save
  at its next day: until then the saved placement stands.
- **Pinned.** `WayfarerWorld_BuildContext` marks each placed world trainer
  Pinned, after the league and partner rows, and entering Pinned puts the
  record on the haunt's map and drops where it was heading. A heartbeat
  queued at a seam derives the pins again when it begins. On load, step 4
  runs before the world applies its derived states. The trainer walking
  with the player is never placed (qualifier 1). The phone says a placed
  trainer, simulated or face-only, is around the haunt's map, even during a
  haunt walk; only the Notable interactions walking partner, who is never
  placed, is reported as travelling with the player.
- **Host mirror.** [placement.py](../../game/tools/notable_haunts/placement.py)
  mirrors the rules over the same catalogs (`--day`, `--report SLUG` for a
  haunt's open rate and draw shares per badge count). Badges come in each
  region's order (`--start-region`): `--badge-mode start` holds that many
  of the start region's badges only, and `each` that many in every region
  at once, as the other regions' "Who's likely" tables count them. Its tests reproduce
  every scene the worked examples quote (day, world progress, the trainer
  drawn, and the weights), Route 1's first open days, and Diglett's Cave's
  rates. Each region keeps its own registry of quotes (with its badge mode
  and start region), and every worked example of a region in the catalog
  must be registered. The open counts (`ceil(n / 6)` below and at the elite
  gate) and the next-door lists are checked per region present in the
  catalog, so a region's PR adds its rows.
- **Held.** While any quest is in progress (a walk, or a battle that parks
  the quest across its return to the field), placement keeps the saved
  slots, so the trainer is still at the haunt when the quest ends; the next
  map load after it draws again.
- **Masters partner.** No Masters partner is resolved yet, so qualifier 1
  excludes no partner ([roadmap](../roadmap/specs/notable-haunts.md#masters-partner)).
  Placement recomputes on map loads and loads only: a badge won,
  an event accepted or ended mid-map reaches the haunts at the next map load.

### Haunt walks and Lost something

[notable_haunt_walk.c](../../game/src/notable_haunt_walk.c) runs the two
quests that go on past the talk.

- **Offered.** A Walk with me haunt's talk gives `QUIRK`, with the claim bit
  clear, while the walk can't start: the engine holds a follower (either
  walk's), another quest is in progress, a standard Nuzlocke or One-Type run is on, the trainer has no world record
  (the thirteen face-only trainers), or, by sea, no ship is at the port's
  berth (`Ferry_GetPortShip`) or the S.S. Ticket isn't in the Bag. A party
  with no able POKéMON still gets the proposal: `YES` answers with the
  trainer's `NOT_READY`, then `BYE`.
- **Start.** Otherwise `YES` is the trainer's `YES` and no `BYE`: the quest
  in progress becomes the walk, and the engine's follower is created with the
  trainer's walker sprite, `PARTNER_NOTABLE`, the Bike and water flags and
  `FOLLOWER_NPC_FLAG_CLEAR_ON_WHITE_OUT`. The trainer and buddy leave the
  standing tile; the trainer stays Pinned, and the phone has them at the
  haunt.
- **Exits.** Each of the field's warp checks (a step-on, arrow, stair or door
  warp) asks the walk first, at its top, and so does a step across a map
  edge into a connected map, only where the tile across can be entered (a
  wall across the edge never asks). The edge check reads the held
  direction, not the facing, since running or walking on, a press turns and
  steps at once; the player then faces the edge. An exit on an arrow warp
  asks as the player steps onto it. The exit plays the haunt's done line, `PRAISE`, the
  reward, and `BYE` on the exit's tile; then the follower leaves and the
  player takes the warp. A wrong exit asks "Giving up on the walk?": `YES`
  is the trainer's `NO`, the walk ends, and the player takes the warp (at an
  edge, walks on); `NO` steps the player one tile back, away from where they
  face. A follower standing on that tile steps onto the player's at the same
  time, so the two swap tiles and never share one. Talking to the follower
  asks the same, and `YES` ends the walk there.
- **Unfinished.** A whiteout ends the walk after the follower flag has
  cleared the follower; a reload ends it at load validation step 1, which
  clears the follower's data and removes its object from the save and from
  the objects the load has already copied out for Continue. The walk is on
  only while its own follower is (`PARTNER_NOTABLE` with the walker's talk
  script): when the engine drops the follower (no free object slot on a warp
  or a reload), no exit, edge or partner check sees a walk, and the next
  warp's object spawn ends it unpaid with the claim bit clear; placement
  stops waiting from the next map load. A Notable interactions walk started
  meanwhile is never taken for the walker. Every other end runs the
  placement update the walk held back, so the trainer is back at their
  haunt, or a new day's draw takes it.
- **By sea.** The walk's port is the berth among the haunt's quest maps.
  While it lasts, Vermilion's sailor leaves out the Seagallop and "Board
  S.S. Anne" rows, and every
  Lilycove charter is unavailable, so the attendant boards the ship directly.
  Aboard at sea, talking to the trainer asks the bed's question
  (`Ferry_EventScript_SleepAsk`). Stepping off, by the exit sailor or by
  the Anne's gangway warp, reads the voyage: in port at the stop after the
  walk's port in the ship's loop, the done flow plays aboard, then the
  player goes ashore; in port at the walk's own port, "Giving up on the
  walk?" (`NO` stays aboard). The ferry's field poll ends the walk silently
  once the voyage has left the next port.
- **Lost something.** `YES` sets the search state to searching. While it is
  searching and the claim bit is clear, facing the active spot and pressing
  A plays the item fanfare and "{PLAYER} found the lost keepsake!", and sets
  found; the next talk is the greeting, the done line, `PRAISE`, the reward,
  and `BYE`. The Dowsing Machine's scan counts the active spot as a hidden
  item.
- **Reward.** Every completion, at an exit, ashore or in the talk after
  a find, runs the shared done line, `PRAISE` and reward
  ([quests and rewards](#quests-and-rewards)). The walk sets the talk's
  trainer and haunt for it, since an exit starts from the field. The walk
  ends whatever the reward does: one that waits (a full Bag) leaves the
  claim bit clear, so the trainer proposes the walk again.
- **Tests.** The mechanics tests are prefixed "Haunt quests" in
  [test/notable_haunt_walk.c](../../game/test/notable_haunt_walk.c): the
  offer, `NOT_READY`, the partner, both walks' exits, giving up, a whiteout,
  a dropped follower, a reload, a save and load mid-walk, and the search. The journey
  [wayfarer-notable-haunts-walk.e2e.ts](../../e2e/src/journeys/wayfarer-notable-haunts-walk.e2e.ts)
  walks Rock Tunnel with Brock (day 7), gives up and reloads, sails from the
  Vermilion harbour with Misty (day 13) to Slateport, and finds Brock's
  keepsake outside Mt. Moon (day 8).
- **Not as written.** Rock Tunnel's second scene has Bruno walk, but his sheet is face-only, so
  until it is drawn he gives `QUIRK` there.

### Test hooks and budgets

- **Day and world progress.** Placement reads the daily slots' stamped day,
  so tests set it with the daily slots' debug day (`gDailySlotsDebugDay`,
  under `TESTING` and `E2E_TESTING`, in
  [wayfarer_daily_slots.c](../../game/src/wayfarer_daily_slots.c)). World
  progress has a hook of the same kind beside it: with
  `DAILY_DEBUG_WORLD_PROGRESS` set, `NotableHaunts_GetWorldProgress` returns
  `gDailySlotsDebugWorldProgress` instead of the player's TR. The
  [acceptance](#acceptance) fixtures come from a host mirror of `Hash32`,
  the TR growth curves, and `EvaluateTrainerScaler`'s rounding (half up,
  [trainer_scaler.c](../../game/src/trainer_scaler.c)).
- **Quest.** For a quest type no catalog haunt uses yet (Wanted), or one
  played at a haunt other than its own (Handicap at the Fighting Dojo), tests
  set `gNotableHauntsDebugHaunt` and `gNotableHauntsDebugQuest` (under
  `TESTING` and `E2E_TESTING`, in
  [notable_haunts.c](../../game/src/notable_haunts.c)):
  `NotableHaunt_Get` then gives that haunt the quest, with the quest
  type's own lines. Placement's draw reads it too, so a journey sets it
  after the haunt is placed. Its copy of the haunt is in IWRAM, since
  EWRAM has no room (below). No save clear touches IWRAM, so the test
  runner clears the hook before every test and a journey's `arrange`
  clears it too: a failing test can't leave it on for the next.
- **ROM.** The Wayfarer release build uses 29.03 MiB of 32 MiB, leaving
  2.97 MiB, of which 2.47 MiB is headroom before the 512 KiB protected
  reserve (the CI's ROM budget report). The other regions' haunts add about 6 to 12 KB of
  catalog and lines, and no save or RAM.
- **EWRAM.** The test build fills EWRAM to within 32 bytes of its limit
  ([ram_budget.json](../../game/tools/ram_report/ram_budget.json)), so
  haunts add no EWRAM statics: placement scores on the stack or in a heap
  workspace and keeps only the saved state. The saved state itself is
  resident, though: `PokemonStorage` lives in EWRAM, so the 640-byte
  traded-slot record pool grows EWRAM by exactly 640 bytes in every build.
  Trade raised the release ceiling to 253,056 (253,052 used, 9,092 of
  262,144 free) and the e2e ceiling to 259,152 (259,076 used), and moved
  the persistence test's 4 KB sector buffer and SaveBlock3 copy to the
  heap so the test build still links.

## Saved state

Haunts add:

- the **open slots**: sixteen, one per open haunt (a day opens at most
  thirteen: four in Kanto, four in Johto, three in Hoenn, and two in the
  islands). Each holds the haunt's number (7 bits, 0 for a free slot), its
  placed trainer's `characterId` (6 bits, 0 when empty), and the
  per-placement bits below, 19 bits, and 5 bits of the **stamp** (a
  fingerprint of the inputs the placement came from, spread over the first
  six open slots), so 3 bytes and **48 bytes** in all. A
  closed haunt keeps nothing, since one that reopens starts fresh
  ([days and badges](#days-badges-and-placement)). The placement is
  derivable from the inputs; it is saved to detect changes for the
  per-placement bits and to hold the walking trainer during a walk. Every
  per-placement bit clears when its slot's haunt or trainer changes. They
  are a **claim bit**, a 2-bit **search state**, an **asked bit**, an
  **owed bit**, and a **follow-up bit**, as below. Friendship is saved by
  [Notable trainers](notable-trainers.md#friendship), and haunts read only
  its stage;
- one **reward counter** per notable trainer entry, 4 bits each (0-15),
  so 38 × 4 bits in v0. Tate & Liza's counter stays 0 until the duo is
  placed ([rewards and claims](#rewards-and-claims));
- at a Lost something haunt, the **search state**, 2 bits: none, searching
  (the player said `YES`), or found (the keepsake is in hand). It lasts the
  whole placement, through reloads and whiteouts, and clears with the claim
  bit when the haunt's placement changes. The active lost spot is derived
  from the placement and not saved ([Lost something](#lost-something));
- at a Catch me one haunt, the **asked bit**, set by `YES` and cleared with
  the claim bit ([Catch me one](#catch-me-one)); and
- at a Trade, Wanted, or Handicap haunt, the **owed bit**, set when a
  trade's or a handicap battle's reward waits and cleared with the claim
  bit ([Trade](#accepted), [Handicap](#the-handicap-outcome));
- the **follow-up bit**, set when an egg is given or an Egg
  sitting follow-up plays there and cleared with the claim bit
  ([follow-up](#the-follow-up));
- per notable trainer entry, one **outstanding bit** and a 4-bit
  **eggs-given count** (0-15), 5 bits each, so 38 × 5 bits, 190 bits or 24
  bytes in v0 ([Egg sitting](#egg-sitting)). They sit with the reward
  counters in the haunt state in SaveBlock3; the egg itself is a normal POKéMON in
  the player's party or boxes, so nothing per egg is stored;
- per notable trainer entry, a **handicap attempted** bit and a **handicap
  beaten** bit ([Handicap](#handicap)), 2 bits each, so 38 × 2 bits, 76
  bits or **10 bytes** in v0, beside the reward counters in SaveBlock3's
  haunt state. They never clear: one
  attempt per trainer, ever. Beyond picking the callback line, nothing
  reads the beaten bit in v0; it is a record for later gossip, phone
  calls, and the trainer card;
- one **courier state** for the whole game ([Courier](#courier)): the
  sender's and the recipient's `characterId` (6 bits each, as in a
  traded-slot record), the active flag, the
  [trail bit](#refreshing-the-trail), and the Gym-waited bit
  ([Courier engine](#courier-engine)), 15 bits packed into **2 bytes**
  beside the reward counters in SaveBlock3's haunt state. The PARCEL itself is a key item in the Bag, saved with
  it;
- the **traded-slot records** (below); and
- the **quest in progress**: a walk (its haunt), cleared on load and on
  whiteout, or a Swap battle (its haunt), set when the party is parked and
  cleared at the restore. Bring me adds nothing: it runs within one talk.
  Swap battle adds nothing per placement either, and a trade runs in one
  script, so it needs no quest in progress. A handicap battle runs in one
  script too, and its attempt is spent only at its end, but it is marked
  in progress (`HAUNT_IN_PROGRESS_HANDICAP`) around the battle as a swap
  is, so a save written mid-battle, which normal play never does, can't
  keep its `FLAG_NO_WHITEOUT`.

**Budget.** The haunt state in SaveBlock3 is about **105 bytes**: the open
slots (48), the reward counters, egg bits and counts, and handicap bits
(11 bits for each of 38 trainers, 53 bytes), the courier state (2), and the
quest in progress (about 2). SaveBlock3 has 164 bytes free
([trade engine](#trade-engine)), so 59 stay free; the engine's follower
state (24 bytes) is already counted, since follower NPCs are on. A
`STATIC_ASSERT` pins the haunt state's size, as save.c pins SaveBlock3's
other parts. It doesn't go in `PokemonStorage`, whose 1,968 free bytes are
promised to the traded-slot records (640), the Masters lineup (about
1,150), and the face-only trainers' world records (96), leaving about 82
([unbuilt systems](../roadmap/specs/notable-world-simulation.md#saved-state-for-the-unbuilt-systems)).

**Traded-slot records.** A pool of sixteen records, each naming its
trainer, holds every [traded slot](#the-trainers-team-after-a-trade); a
trainer has at most one. A record holds everything needed to rebuild the
player's POKéMON on the trainer's team and to hand it back:

| Field | Size | Holds |
| --- | ---: | --- |
| `personality` | 32 bits | Gender, the natural nature, and every personality-derived trait. |
| `otId` | 32 bits | The original OT ID. |
| `species` | 16 bits | Species and form as traded (forms are species IDs); the stage floor. |
| `otName` | 7 bytes | The original OT name. |
| `nickname` | 12 bytes | `POKEMON_NAME_LENGTH` characters. |
| `characterId` | 6 bits | The trainer. |
| `slot` | 3 bits | The roster slot it replaced, 2-6; 0 marks a free record. |
| `tradeLevel` | 7 bits | Its level when traded, 1-100. |
| `ivs` | 30 bits | Six IVs, 5 bits each. |
| `nature` | 5 bits | Its nature, mints included (the hidden nature). |
| `abilityNum` | 2 bits | Its ability slot. |
| `shiny` | 1 bit | Shininess as it was. |
| `otGender` | 1 bit | The original OT's gender. |
| `ball` | 6 bits | Its POKé BALL. |
| `language` | 3 bits | Its language. |

That is 29 bytes of whole fields and 64 bits packed into two words, 37
bytes, padded to **40 bytes** a record with three reserved zero bytes, so
the pool takes **640 bytes**. It is appended to `struct PokemonStorage`,
whose nine sectors have 1,968 bytes free, leaving 1,328. It never goes in
SaveBlock1, which has 92 bytes left, and it doesn't fit in SaveBlock3,
whose 164 free bytes the rest of the haunt state needs
([trade engine](#trade-engine)). The received filler needs no
record: its personality and OT derive from the trainer and slot.

**Budget risk.** The pool caps traded slots at sixteen across all
trainers ([limits](#limits)). One record for each of the 37 placeable
trainers would take 1,480 of the storage sectors' 1,968 free bytes,
leaving 488, less than the Masters lineup needs, so it is not proposed. The storage struct is shared with
the PC boxes, so a later change to box count or box layout competes for
the same bytes; `PokemonStorageFreeSpace` fails the build rather than
overflow. The [save layout
decision](notable-world-simulation.md#where-it-lives) drops one PC box (14
to 13) to make room for this pool, the world state, and the Masters teams.

New Game saves every open slot free (the first map load fills them for
world progress 0), every reward counter at 0, every outstanding bit and
handicap bit clear, every eggs-given count at 0, every traded-slot record
free, no active parcel (the courier state all zero), and no quest in
progress. SaveBlock3 already holds the engine's follower state, which a
walk uses.

## Load validation

On every load, before the overworld runs:

1. **Quest in progress.** Clear it; if it was a walk, remove the walk's
   follower (a follower from the
   [Notable interactions walk](notable-interactions.md#walk-with-me) stays, since that walk
   survives a reload). A walk interrupted by a reload is unfinished
   ([walk](#walk-with-me)). A Swap battle in progress means the save was
   written mid-swap, which [normal play never
   does](#save-and-reset-during-a-swap); the saved party is the parked
   one, so keep it as it is, clear `FLAG_DISABLE_EXP_GAIN` and `FLAG_NO_WHITEOUT`, and leave the
   quest unfought and open: neither a win nor a loss. A handicap battle in
   progress clears `FLAG_NO_WHITEOUT` and leaves the attempt unspent.
2. **Pruning.** Drop the reward counters of characters no longer in the
   registry, free the open slots of haunts no longer in the catalog, and
   clear a slot's search state, asked bit, or owed bit when its haunt's
   quest no longer uses it. Drop the handicap bits of characters no longer
   in the registry, and the outstanding bits and eggs-given counts of characters no
   longer in the registry; their eggs stay with the player as ordinary
   POKéMON. An active parcel whose sender or recipient is no longer in the
   registry, or whose sender is no longer placeable (Tate & Liza, who
   receive at their Gym but never send), is settled: the
   PARCEL is removed from the Bag, the courier state is cleared, and
   nothing is paid. The Bag follows the courier state: a PARCEL with no
   active parcel is removed, and an active parcel with no PARCEL in the
   Bag gets it back. A reward counter above its trainer's current pool
   length (the pool got shorter) is left as it is: the pool counts as
   used up, and nothing is taken back or paid. A traded-slot record is freed
   when its trainer is no longer in the registry, its species no longer
   exists or has become an Egg, Mega, or other battle-only form, or its slot
   is no longer a filler slot: the slot reverts to its authored filler, the
   player's POKéMON is gone, and nothing is paid back.
3. **Checks.** Reward counters exist only for known trainers; open slots
   name known haunts, each at most once, and a free slot is all zero;
   search states only for known
   Lost something haunts, never the unused fourth value, and never
   searching or found at an empty haunt or with the claim bit set; asked
   bits only for known Catch me one haunts, never set at an empty haunt or
   with the claim bit set; a saved
   placement names known characters, each at most once; an owed bit only
   at a known Trade, Wanted, or Handicap haunt, never at an empty one, and
   at a Handicap haunt only when its placed trainer's attempted bit is set;
   handicap bits only for known trainers, and never a beaten bit without
   the attempted bit; a follow-up bit
   only at a known haunt, never at an empty one; an outstanding bit and an
   eggs-given count only for known trainers, never a count above the cap
   (15, so the check guards a lowered cap), and never an outstanding bit
   with a count of 0; an active courier state names a sender and a
   recipient that differ, and an inactive one is all zero. Each
   traded-slot record in use names a known character, at most one record
   per character, a slot from 2 to 6, a trade level from 1 to 100, a
   nature below 25, an ability slot below 3, a valid ball, a nickname and
   OT name each non-empty and padded with end-of-string bytes after their
   end (a name of full length has none), and zero reserved bytes; a free
   record is all zero. A failed check is an invalid save, never a reason to
   reward anything.
4. **Recompute.** Compute the placement from the current inputs and compare
   it with the saved one, clearing the claim bit, search state, asked bit,
   owed bit, and follow-up bit of every haunt whose trainer changed, and the trail
   bit when that haunt held or now holds the parcel's sender or recipient,
   then save it.

## Presentation

- The placed trainer stands at the haunt's standing tile with their buddy
  beside them as a POKéMON object at its current species, as the Dojo's
  rematch room shows its leaders' POKéMON today. An empty haunt shows no
  one.
- The namebox names the trainer (BROCK) over each of their lines; Tate &
  Liza's lines keep their split format for when the duo is placed later.
- Talking runs the [talk flow](#talk-flow) straight through; there is no
  menu. The quest proposal ends in a [YES / NO] prompt.
- During a walk the trainer follows the player; the double wild battles
  show them beside the player with their back pic.
- In a Swap battle the player's side shows the ace, and the trainer sends
  out the copy of the player's pick under its own nickname.
- A handicap battle is an ordinary singles battle against the lone ace,
  which opens with the totem animation and "…aura flared to life!" before
  the first turn.
- A trade plays the in-game trade scene, with the trainer's name as the
  partner. When the traded slot is the buddy slot, the POKéMON object
  beside the trainer is the traded POKéMON at its current stage.

## Acceptance

The acceptance checks:

1. **Catalog.** Every haunt has valid tags (one or two activities from the
   shared list, capacity 1 in v0, and a name of at most 20 characters),
   existing maps, an active standing
   tile, and its quest details (a walk's start and exit, two or three lost
   spots, each on a reachable tile with a hint, a catch species on its wild
   table, a Bring me kind from the kind table, local species on a Wanted
   haunt's maps); every notable trainer has
   a buddy slot 1-6 and a reward pool that passes the
   [pool rules](#rewards-and-claims).
2. **Buddy.** `{BUDDY}` resolves to the slot's stepped-down species at every
   world progress, including a slot not yet on the team (Giovanni's slot 4
   is MEOWTH at world progress 10 and PERSIAN at 40; Brock's slot 1 is ONIX
   until world progress 115).
3. **Qualifiers.** No placement breaks a hard qualifier at any world
   progress 0-200 and any day: region or traveller, aloof only at remote
   elite haunts, TR at most world progress + 30 (at a Handicap haunt, at
   least 40 above the player's TR and at most world progress + 70),
   a score of at least 2, no story contradiction at the haunt's map, no
   unbeaten leader next door to their own Gym, no open haunt on day 1,
   and no Tate & Liza, accepted-lineup trainer, or resolved partner.
4. **Placement.** The same inputs (world progress, day, lineup, partner)
   always give the same placement, through reloads and resets; each trainer
   holds at most one haunt; in each region, and in the islands' group,
   exactly `ceil(n / 6)` active haunts are open;
   scores, momentum, the open haunts, the fill order, and the draws match
   golden fixtures from host tooling built on the same `Hash32`; an inactive
   elite haunt and a closed haunt are empty; a new day takes effect at the
   next map load, and accepting an event, asking a partner, and becoming a
   Master each recompute it. A walking trainer keeps their haunt until the
   walk ends.
5. **Talk flow.** Every talk is a greeting, then the proposal or `QUIRK` (or a
   follow-up in their place: a Courier delivery, else an Egg sitting
   follow-up, else a Courier trail), then `BYE`, with no menu, battle
   offer, or team-up at any stage. The greeting follows the stage: a Stranger
   gets `MEET`, or `HEARD` when the player's fame reaches them (the player's TR
   at least `min(80, their TR − 10)`, a reign at any league, or being a Master),
   Met gets `AGAIN`, Friend `HELLO`, Close `CLOSE`. Talks never change the
   stage, and a Stranger is proposed the quest like anyone else; while the claim bit is
   clear every talk proposes it (`ASK`, the proposal, [YES / NO]), `NO` changes
   nothing and the next talk proposes again, and a talk that starts a walk ends
   at `YES`; once the claim bit is set every talk is the greeting, `QUIRK`, and
   `BYE`. No haunt line uses `NOT_YET` or `NEWS`. Only a completed quest (+10) adds
   points at a haunt; a quest that crosses the Friend
   threshold hands over the number once.
6. **Quests.** Each quest completes, fails, and retries as specified; a walk
   ends unfinished on whiteout and on reload, and a wrong exit asks "Giving up
   on the walk?" (YES ends it with the trainer's `NO` line, NO steps the player
   back one tile and the walk continues); Fly, Teleport, and an Escape Rope are
   refused during a walk, and a whiteout clears its follower; its wild battles
   are double battles beside the trainer with the snapshot's roster slots 1 to 3
   (`PARTNER_NOTABLE`); the walk isn't offered with another follower present, in
   a Nuzlocke or One-Type run, or to a trainer without walking frames; Catch me one opens the
   storage screen only after `YES` and with a match, dims every non-match,
   accepts any form but never an Egg, leaves the shown POKéMON with the player,
   answers `NOT_READY` with none to show, and stays open through the placement;
   the quiz's questions, answers, and options match golden fixtures built from
   the type chart (Brock's lone ONIX gives Fighting, Normal, and Electric;
   Blue's KADABRA and EEVEE give Bug, Fighting, and Fighting), every wrong
   option is wrong under the chart, a wrong answer ends the attempt with the
   loss line and no penalty, and the same stages give the same questions on
   every attempt; a One on one loss plays the haunt's loss line (or
   `NOT_READY`), costs nothing, and leaves the claim bit clear, and a win adds
   +10 as a quest, never as a first win. Lost something picks the same active spot for the
   same placed trainer (catalog position mod spot count) and names its hint in
   the proposal; the spot is inert before `YES`, after it is found, and once the
   claim bit is set; after `YES` it is found by facing it and pressing A, stays
   armed across leaving, whiteout, and reload, is re-armed by the next
   placement's `YES`, and makes the Dowsing Machine respond; finding it adds no
   Bag item; the next talk plays the done line, `PRAISE`, the reward, and `BYE`
   for +10; and a reshuffle clears an open search.
7. **Bring me.** The Bag opens only after `YES` and only with an item of
   the kind in the Bag (otherwise `NOT_READY`), on the kind's pocket with
   no pocket switching; every item the kind table resolves is accepted and
   every other is refused in place with nothing removed; key items never
   count; a matching pick removes exactly one, plays the done line,
   `PRAISE`, the reward, and `BYE` for +10; a cancel or a waiting reward
   removes nothing and leaves the quest open.
8. **Swap battle.** `YES` parks the party, and the player fights with only
   the signature ace at its snapshot stage, with the trainer's OT name and
   ID, against a healed copy of the able non-Egg POKéMON the player picked
   under the trainer's AI, the proposal never mentions a swap, and the
   reveal line plays only after the pick; with the player's TR giving a
   soft cap below the ace's
   level the ace can disobey, and at or above it never does; neither side
   gains experience; afterwards the party equals the parked one exactly
   (HP, PP, status, held items, friendship) after a win and after a loss;
   a win adds +10 as a quest, never as a first win; a loss plays the loss line, costs
   nothing, and leaves the claim bit clear; a reset mid-swap reloads a
   whole party with the quest open, and a save written mid-swap is
   recovered on load with the parked party.
9. **Trade.** The offer is the highest-numbered filler slot of the six at
   its stepped-down stage, never an ace, and `{FILLER}` names it (Brock's
   OMANYTE at world progress 0); the screen opens only after `YES`, over
   the party only, dimming boxed POKéMON, Eggs, the last able member, and
   any without one of the aces' types, and none of them can be picked;
   with none eligible, `NOT_READY`; the value check matches golden line
   values from host tooling (final forms through every branch, own total
   without evolutions, no Megas, Gigantamax or battle-only forms, regional
   lines apart), accepts at equal values and refuses one below with "That's
   not a fair trade." and `NO`, leaving everything as it was; a held item
   goes to the Bag, or with no room nothing is traded; an accepted trade
   plays the in-game trade scene and gives the filler at the given
   POKéMON's level, stepped down and never above the offered stage, with
   the trainer as OT, the same personality for the same trainer and slot,
   and the scene's trade evolution; then the done line, `PRAISE`, the
   reward, and `BYE` for +10, and a waiting reward sets the owed bit and is
   paid at the next talk. In the trainer's battles the traded POKéMON holds
   the slot's place in battle order, never an ace, at their team level and
   slot offset, with its species, nickname, shininess, gender, nature, IVs,
   and ability, moves from their pool, evolving forward by the evolution
   levels and never below its traded stage; as the buddy slot it is
   `{BUDDY}`. A later Trade quest with that trainer offers it back for the
   received filler only, identified by personality and OT, with no value
   check, returns it with its record intact at the filler's level, and
   frees the slot; one trade or trade-back per placement; with all sixteen
   records in use a new trade answers `NOT_READY`; a reset during a trade
   leaves neither the trade nor the record.
10. **Wanted.** The wanted species matches golden fixtures hand-copied
    from the spec's [Wanted examples](#wanted-examples): the local species of the v2 land, surfing, fishing, and
    trees-and-rocks tables of both times of day on the haunt's maps, each
    slot's stage cap and the stages it steps down to, ranked by line value
    and then lowest species number; the first sharing an ace type, else the
    first of any type (Giovanni and Drake at Diglett's Cave want ZUBAT,
    Misty at the Cerulean Cape HORSEA, Bugsy at Viridian Forest VENONAT and
    Erika BULBASAUR);
    it is the same at every talk, time of day, and placement for that
    trainer and haunt; a Wanted haunt with no local species fails the
    build. The offer is the filler with the highest line value at most the
    wanted species', ties to the highest-numbered slot, never an ace and
    never of the wanted species' family, a regional line included
    (Giovanni's NIDORAN♀ at 1 badge,
    Misty's LAPRAS, Brock's OMANYTE at Diglett's Cave rather than his
    ZUBAT); with no such
    filler, the no-offer line, `NOT_READY`, and `BYE` replace the proposal
    and the claim bit stays clear (Drake on Route 1). After `YES`
    the offer line names `{FILLER}`, and the screen opens over the party
    only, where only the wanted species (any form but another region's,
    not an Egg, not the last able member) can be picked; with none, `NOT_READY` and no screen; there
    is no value check; an accepted trade runs exactly as Trade's (held
    item, scene, received filler, done line, `PRAISE`, reward, `BYE`, +10,
    owed bit, traded slot). A trainer holding a traded slot offers the
    trade-back at a Wanted haunt, and Trade and Wanted share one traded
    slot per trainer, one trade per placement, and the sixteen records.
11. **Egg sitting.** The proposal is "Could you hold on to this egg for a
    while?", and no line before the hatched follow-up mentions hatching or
    hints that the player keeps the hatchling. `NO` changes nothing; `YES`
    gives an egg of the species breeding would produce from the
    highest-numbered filler slot's authored species, by the Day Care's own
    rules without incense, never an ace line or a traded slot (Brock's
    OMANYTE; a Raichu filler gives PICHU, a Snorlax filler SNORLAX), knowing
    the first egg move of that species in the trainer's move pool order,
    never shiny, with the personality its golden fixture gives for that
    `characterId` and count; with a full party it goes to the PC, and with
    the PC full too the talk is `NOT_READY` and nothing changes. Giving it
    sets the claim bit, pays nothing, and adds no friendship. With an egg
    outstanding, an Egg sitting haunt gives `QUIRK`, and so does one whose
    trainer has given fifteen. At a later meeting with that trainer, at any
    haunt, the follow-up replaces the proposal or `QUIRK` once per meeting,
    or whenever the hatchling is found, and never at the meeting that gave
    the egg while it is unhatched; the next talk returns to the haunt's own
    quest, whose claim bit the follow-up never touches. A hatchling, found
    by personality, the player's OT ID, not an Egg, and met level 0, in the
    party, a box, or the Day Care, plays the surprised reveal, `PRAISE`,
    the next reward-pool entry, and `BYE` for +10, and settles the egg; while
    the reward can't be given now the haunt's own talk plays and the
    hatchling waits, and a cancelled lesson leaves it outstanding. An
    unhatched egg, in the party or
    a box, plays the still-an-egg line and [YES / NO]: `YES` keeps it
    outstanding, and `NO` removes exactly that egg and settles it with no
    reward. With neither found, the explanation, "…You WHAT?!", the calmer
    line, and `BYE` play and the egg is settled with no reward and no
    change in friendship. No outcome costs the player anything; a settled
    egg lets a later Egg sitting quest give the next one, with a new
    personality. A different POKéMON of the same species never counts.
12. **Courier.** The proposal names a recipient placed right now, never the
    sender: the trainer at offset `wp mod m`, from the first after the
    sender in catalog order, among placed trainers of the sender's home
    region, or of any region when none is placed, matching golden fixtures
    from host tooling; `{PLACE}` is the recipient's current haunt name. With
    no one to name, or while a parcel is active anywhere, a Courier haunt
    gives `QUIRK` with the claim bit clear. `NO` changes nothing; `YES` gives
    the PARCEL (`ITEM_COURIER_PARCEL`, never `ITEM_OAKS_PARCEL`, so the
    Pallet opening's parcel works with a courier parcel held), sets the
    claim bit, and pays nothing. Placement never reads the parcel: the
    recipient moves as usual. At the sender's next meeting, the trail names
    the recipient's current haunt, or the away line for a league lineup,
    the partner, or no haunt, once, and again only after a recompute
    changes the sender's or the recipient's haunt. At any talk with the
    recipient, at any haunt and at a first meeting after `MEET` or `HEARD`,
    the delivery line, the recipient's `PRAISE`, their next reward-pool
    entry, and `BYE` play, +10 with each of the sender and the recipient;
    the PARCEL is removed and the courier settled, and a waiting reward
    leaves it active. A delivery comes before an Egg sitting follow-up, and
    that before the trail; none touches a claim bit, and the haunt's own
    quest returns at the next talk. No expiry or penalty applies.
13. **Handicap.** The proposal, "Your whole team against my {ACE}. Think
    that's enough?", plays only while the trainer's haunt TR is at least
    the player's TR plus the margin (40), checked at each talk: one TR
    below, the gate's line, `QUIRK`, and `BYE` play, the claim bit stays
    clear, and the attempt stays unused. `NO` changes nothing. `YES` starts
    a singles battle against the signature ace alone at its snapshot stage,
    level (capped at Lv 100), moves, and held item, never with a second ace
    or a filler (a Double Ace trainer brings one POKéMON); the ace opens at
    +1 Attack, Defense, Speed, Sp. Atk, and Sp. Def with the aura message,
    and accuracy and evasion at 0; its flags are the trainer's resolution
    with every skill tier through Predictive and Omniscient, at every
    trainer TR and with or without the boss flag, written to the opponent
    and the prediction slots; the player uses the full party and Bag; no
    prize money is paid and a loss never blacks out, leaving the party
    fully healed, while a win leaves each fainted POKéMON at 1 HP. A win plays "…Six against one, and you actually did
    it.", `PRAISE`, the next reward-pool entry, and `BYE`, sets the
    attempted and beaten bits, and adds +10, never as a first win; a loss plays "Not
    bad for being outnumbered. Take this anyway.", the reward with no
    `PRAISE`, and `BYE`, sets only the attempted bit, and adds +10. It is
    the only quest that isn't retryable: after either outcome no Handicap
    haunt ever proposes again with that trainer, in this or any later
    placement. There, the first talk of each placement plays the callback,
    "Still thinking about our six-on-one?" after a win or "Come back when
    you can take me one-on-one." after a loss, then `BYE`, and sets the
    claim bit with no reward or friendship; later talks give `QUIRK`. A
    waiting reward sets the owed bit and is paid with the outcome line at
    the next talk.
14. **Claims.** A reward is given once per placement; a changed placement
    reopens it; a full Bag, a cancelled lesson, or no POKéMON able to learn
    keeps it open and leaves the reward counter unchanged.
15. **Reward pools.** The reward never depends on the quest type. Quests
    with one trainer at different haunts pay that trainer's pool in order,
    one entry each; a gated next entry or a used-up pool pays the fallback
    (prize money equal to a win over the trainer at current TR) and leaves
    the counter alone; entries open by world progress, never the trainer's
    TR, so a quest just before and just after a gate pays the fallback and
    then the entry, and Lance's and Agatha's pools open gradually. A lesson
    teaches the first move in pool order the chosen POKéMON can learn and
    doesn't know, and offers only POKéMON with such a move. Brock's first
    quest gives PEWTER CRUNCHIES and Giovanni's gives a NUGGET.
16. **Dialogue.** Every assembled line resolves its slots and fits its text
    box with worst-case values; no haunt dialogue carries gossip.
17. **Cameos.** No cameo or Dojo rematch seat remains in Wayfarer; the Dojo
    back room works as a haunt; no stranger battle, rematch, prize money
    beyond the quest fallback, or Battle Points come from haunts.
18. **Save.** A new game and a reload give the saved state described above; a
    search state, asked bit, owed bit, follow-up bit, outstanding bit,
    eggs-given count, handicap bit, traded-slot record, or courier state
    survives a reload, and the first four clear with their haunt's
    placement, while handicap bits never clear; corrupt reward counters,
    claim bits, search states, asked bits, owed bits, follow-up bits,
    outstanding bits, eggs-given counts, handicap bits (a beaten bit
    without its attempted bit), placements, traded-slot records, or courier
    states are rejected; removed characters
    or haunts are pruned, and so are records of removed species or of slots
    no longer fillers; a parcel with a removed sender or recipient is
    settled with the PARCEL removed and nothing paid, and the PARCEL in the
    Bag follows the courier state; a counter past a shortened pool is
    left as it is and reads as used up; and the record pool fits
    `PokemonStorageFreeSpace`.

## References

- [Notable haunts PRD](../prds/notable-haunts.md)
- [Notable trainers](notable-trainers.md)
- [Notable spots](notable-spots.md)
- [Sevii Masters](sevii-masters.md)
- [Leagues](leagues.md)
- [Gym Leader scaling](gym-leader-scaling.md)
- [Trainer AI](trainer-ai.md)
- [Notable trainer voice bits](notable-haunt-voice-bits.md)
- [Notable trainer reward pools](notable-haunt-reward-pools.md)
- [Trainer roster influence](../roadmap/specs/trainer-roster-influence.md)
