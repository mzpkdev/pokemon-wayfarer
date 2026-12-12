# Notable haunts

Implemented: Yes

Specification: [Notable haunts specification](../specs/notable-haunts.md)

Not built yet: see [roadmap](../roadmap/prds/notable-haunts.md).

Notable trainers spend their time between Gyms and leagues at **haunts**, one
shared pool of authored places that names no trainer. Only about one haunt in
six is open on a given day, so a meeting is something the player stumbles on
now and then; each open haunt draws a fitting trainer who isn't far ahead of
the player, its best fit most often. A haunt offers only its own **quest**: no battle offers, no
rematches, and no menu. Every talk greets the player by the trainer's
**friendship** (a stranger, then met, a friend, and close), proposes the quest
while it is open, and says goodbye. Haunt lines describe only the place and
activity, and each trainer's **voice bits** supply the personality. The ROM
holds every region's list: Kanto, Johto, Hoenn, and the Sevii and Alola islands. Weights,
gates, and reward pools are placeholders. Terms follow
the [glossary](player-trainer-rating.md#glossary).

## Intent

Notable trainers should feel like people who live in the world, not
statues waiting in their Gyms. Between their Gym and league battles, the
player should bump into them out in the overworld: Brock resting in a cave,
Lt. Surge watching the harbour, a Hoenn traveller passing through Kanto.
Meetings should emerge rather than be scripted one by one: a small pool of
places, each able to host many trainers, a few of them open on any day and
filled by who fits there at this point in the journey. They should be nice
side quests the player happens upon once in a while, not a fixture of every
route, and they shouldn't play out the same way in every game: a League
champion shouldn't be waiting on the first route with a late-game gift. Every meeting should sound like that trainer, and
every placement should give the player one thing to do with them: the
haunt's quest.

Haunts go wrong in a few recurring ways, so every new haunt is checked
against the specification's [design rules](../specs/notable-haunts.md#design-rules) before it is proposed. In short: the ask makes
sense coming from every trainer who can be there, to a player who may be
far weaker; a haunt never contradicts what the story says about that place
at that moment, though meeting a trainer elsewhere on their own journey is
fine; trainers and rewards match the player's progress; a haunt is an
occasional side quest with no fixed host and no guaranteed meeting; the
quest can be done whenever the haunt is open; and every number comes from
the game's data.

## Design

### Haunts

A **haunt** is an authored place where a notable trainer can be found. No
haunt names a trainer, and one haunt serves many trainers over a
playthrough. Each haunt has tags that describe it:

- its **region**;
- its **theme types**, such as Ground for Diglett's Cave;
- whether it is **elite**: an elite haunt only opens once the player's TR
  reaches its gate, and it is the only kind an aloof trainer visits;
- its **hometown**, when it sits in a Gym Leader's city;
- up to two **activities** from one shared list: train, care, study, home,
  relax, gamble, shop, lie low, and sightsee;
- its **setting**: public, such as a harbour, or remote, such as a cave;
- its **capacity**, how many trainers it holds at once: 1 unless a haunt
  says otherwise, and 1 for every haunt in v0; and
- the map details its quest needs.

Haunts are the highlights; [spots](notable-spots.md) are the everyday layer
of the future routine and travel design, the places without quests where
trainers will spend most of their time once routines and travel switch on.

### Who goes where

Placement puts at most one trainer in each haunt and each trainer in at most
one haunt. Each in-game day (two hours of play) only about one haunt in six
is open, picked afresh; the rest stand empty. It is worked out again when the
day changes and when world progress changes, so the cast shifts as the player
plays and earns badges. The draws use the day and world progress only, with
no save input: players differ by how far and how long they have played.
Day 1 opens nothing, since every new save spends it on the same first
steps out of Pallet Town.

Some rules keep the text true, and a trainer who breaks one never goes to
that haunt:

- **Region.** A trainer visits haunts in their home region, and a traveller
  goes anywhere.
- **Aloof.** An aloof trainer only visits elite haunts, and never public
  ones.
- **Within reach.** A trainer much stronger than the player isn't out yet:
  their TR may be at most 30 above the player's. On a new save that means
  the Gym Leaders and a few travellers; the Elite Four turn up from about
  four or five badges.
- **The story.** A haunt never contradicts the story at its own map:
  Giovanni never turns up in Viridian City, whose Gym is shut because he
  is away. Meeting a trainer elsewhere on their own journey is fine.
- **Not next door to their Gym.** A Gym Leader the player hasn't beaten
  still stands in their Gym, so they don't turn up in their own town or on
  the routes beside it, where being in two places would show. Brock can be
  out in Viridian City, but not at the Pewter Museum before his badge.

Among the trainers who pass, preferences rank the fit:

- **Theme.** A haunt whose theme matches a trainer's aces draws them.
- **Activity.** A trainer's play style leans them towards some activities,
  and so does their **momentum**: a trainer who is rising, getting stronger
  fast right now, goes training, while a settled one relaxes or sightsees.
- **Hometown.** A Gym Leader likes the haunts of their own city.

Each open haunt draws one free trainer, weighted towards the best fit: once
the player has his badge, Brock is the Pewter Museum's regular, but on some
days it's Giovanni or Blue. A
trainer who fits a haunt in no way never goes there. Trainers are not placed while they
are in an accepted league lineup, or while they are the player's
[Masters partner](sevii-masters.md#design).

### Meeting a trainer

A haunt offers only its quest. There is no battle offer, rematch, or menu there,
and every talk goes the same way:

1. **A greeting** by the trainer's **friendship** with the player
   ([Notable trainers](notable-trainers.md#friendship)), which only grows:
   - **Stranger:** the player has never talked to them. They introduce
     themselves, or greet the player as someone they have heard of when the
     player's fame has reached them (the player is famous everywhere at TR
     80, or close to their own TR, or holds a league title or is a Master).
   - **Met:** they remember the player and greet them again.
   - **Friend:** they greet the player warmly. They have given their number.
   - **Close:** a warmer greeting still.
2. **The quest**, proposed while it is still open during this placement; the
   player says yes or no, and no costs nothing: the next talk asks again.
   Once the quest is done, the trainer shares a quirk instead. While the
   trainer has an egg out from Egg sitting, they ask after it in its place,
   once per meeting. While the player carries a Courier parcel, its
   recipient receives it in the quest's place, and its sender says where
   the recipient was last seen.
3. **A goodbye.**

Strangers get the quest too, so a first meeting both introduces them and
proposes it. Talking adds no friendship; it grows through finished quests and
through a first win against them elsewhere (Gym, story, league); a battle
in a haunt quest counts as the quest, not as a win. The player can revisit a haunt as often
as they like while the trainer is placed there.

### Quests

Each haunt has one quest, which the trainer proposes at every talk until
it is done:

| Quest | What happens |
| --- | --- |
| Walk with me | The trainer follows the player to the haunt's exit; wild POKéMON on the way are tag battles beside them. At a ferry port the walk goes by sea: the trainer boards with the player and the walk ends at the ship's next port, in another region. |
| Lost something | Something valuable went missing at the haunt; the player finds it. |
| Catch me one | The player catches a POKéMON that lives at the haunt and shows it to the trainer, keeping it. |
| Quiz | The trainer quizzes the player on type matchups for their aces. |
| One on one | One of the player's POKéMON against the trainer's lead ace. |
| Bring me | The player brings one cheap item of a kind that fits the place, such as a berry, a healing item, or a stone, and hands it over. |
| Swap battle | It looks like a One on one: the player picks their best POKéMON, and only then the trainer reveals the twist. The two trade places: the player battles with the trainer's ace, which may not listen, against a copy of their own pick. The player's own party comes back untouched. |
| Trade | The trainer offers one of their fillers, never an ace, for a POKéMON of their type from the player's party. It's accepted if its line is worth at least as much as the filler's; the player's POKéMON then takes that filler's place on the trainer's team, keeps who it is, and evolves as the trainer grows. A later Trade quest offers it back. |
| Wanted | The trainer asks for the strongest wild POKéMON that lives at the haunt and shares a type with their aces, worked out from the haunt's wild tables rather than authored, and offers their best filler worth no more than it. The player gives one from the party; it works like Trade, with no value check, since the offer is fair by construction. If every filler is worth more, the trainer has nothing fair to offer. |
| Egg sitting | The trainer asks the player to hold on to an egg of one of their filler lines for a while, nothing more. At a later meeting, at any haunt, they ask after it. If the player has hatched it, the trainer is surprised, tells the player to keep it, and pays the reward; if it is still an egg, the player can keep holding it or hand it back; if it is gone, the trainer is shocked, then lets it go. Nothing costs the player anything. |
| Courier | The trainer asks the player to take a parcel to another trainer from their home region who is out at a haunt right now, or, for a trainer away from home, a Gym Leader at home in their Gym back in their region; never one in a region the player can't reach yet: "Could you take this to {OTHER}? Last I heard, they were around {PLACE}." The recipient keeps moving as usual, so the place is only a hint; asking the sender again gives the latest, or says the recipient is away at a league. Handing it over at any meeting with the recipient, at any haunt and even a first meeting, pays the recipient's next reward and raises friendship with both trainers. One parcel at a time, with no expiry and no penalty. |
| Handicap | Offered only by a trainer whose TR is well above the player's (a placeholder 40 TR ahead): "Your whole team against my {ACE}. Think that's enough?" The player's full party and Bag face the trainer's signature ace alone, never a second ace, at full strength with a +1 totem aura on Attack, Defense, Speed, Sp. Atk, and Sp. Def, and the trainer's smartest AI. Win or lose, the trainer pays their next reward, but each trainer offers it once, ever: the only quest that can't be retried, a humbling one-shot moment rather than a wall. Afterwards the trainer recalls the six-on-one instead. |

Every trainer can give every quest. Haunt quest lines never imply the trainer
needs help or is asking a favour, except Egg sitting's and Courier's plain
requests, and
personality comes only from the trainer's voice bits.

The reward comes from the trainer, never from the quest: the haunt carries
the ask, and the trainer carries the reward. Each trainer has a short
**reward pool**, an ordered list of about five items and lessons, much like
their move pool. A lesson teaches the player's chosen POKéMON the next move
from the trainer's move pool that it can learn. Each entry opens once
world progress reaches its gate, so modest gifts come first and strong held
items come late. Every quest the player finishes with a trainer, at any
haunt, pays their next entry; if it isn't open yet, or the pool is used up,
the trainer pays prize money instead, as much as a win over them. A trainer
gives one reward while they are placed at a haunt; when someone else takes
the haunt, its quest can be done again. The starting pools are in
[notable trainer reward pools](../specs/notable-haunt-reward-pools.md).

### Voices

Haunt lines describe only the place and the activity. Personality comes from
each trainer's fifteen **voice bits**, short reusable lines for greeting,
asking, thanking, and so on ([voice
bits](../specs/notable-haunt-voice-bits.md)). Lines can mention the player, the
reward item, the trainer's ace, and their **buddy**. Haunts carry no gossip in
v0. A trainer's buddy is their companion POKéMON, one slot of their roster,
shown at its current stage: Brock's buddy is Onix early in the journey and
Steelix later.

## Sample playthrough

Diglett's Cave is a Kanto haunt with a Ground theme, remote, where trainers
come to train or lie low; its quest is Walk with me, from the Route 2
entrance to the Vermilion exit. Any Kanto trainer or non-aloof traveller can
be placed there; Giovanni fits it best, then Brock and Drake. (The switch to
the shared activity list moved these scores, so exactly who is free for the
cave at each badge is pending the routine design.)

1. With one badge, the player finds Giovanni there. They have never talked,
   and the player's fame hasn't reached him, so he introduces himself, and in
   the same talk proposes a walk through the tunnel. The player says no; it
   costs nothing, and the next time Giovanni greets them as someone he has
   met and asks again. This time they say yes.
2. On the walk, pairs of wild Diglett are tag battles with Giovanni at the
   player's side. Heading back towards Route 2 asks whether they are giving
   up; saying yes ends the walk with no reward, and so does a whiteout.
   Either way Giovanni is back at his standing tile and the walk can start
   again. At the Vermilion exit he hands over a Nugget, the first entry of
   his reward pool, and says goodbye.
3. The player comes back: Giovanni is still there, but his reward is
   claimed, so he greets them, remarks on his Meowth, and says goodbye.
4. On a later day the cave opens again, and this time Misty is there. The
   player beat her at her Gym, so she is already a friend. The walk is open
   again with her, and it pays the first entry of her own pool, Mystic
   Water; after that, she greets the player, shares her quirk, and says
   goodbye.
5. Late in the game, Brock is close with the player after a Gym win and
   several quests. At the cave he greets them warmly and proposes the walk,
   which now pays a lesson from his pool, open once world progress reaches
   40. His quirk now names Steelix, since his Onix has grown up with the
   world. Giovanni's next quest, wherever he turns up, will pay his second
   entry, Soft Sand.

A second worked haunt, the Celadon Game Corner, is public and draws
trainers by one activity, gamble: Lt. Surge and Blaine share it, Surge
alone early on, before Blaine is within reach. Its quest is One on one framed as a bet, "One POKéMON each,
winner takes the pot": the player's one POKéMON against the trainer's ace
at its current stage, such as Lt. Surge's Pikachu early on. A win pays the
trainer's next reward; a loss costs nothing, and the bet stays open. The
[specification](../specs/notable-haunts.md#worked-example-celadon-game-corner)
works it through.

A third, Cerulean Cape, is the quiet clifftop past Bill's house on Route 25:
Water-themed, Misty's hometown, remote, where trainers relax and sightsee.
Its quest is Lost something: the trainer mentions something went missing
"by the rocks" or "near the fence", and the player searches that spot,
which stays open while they come and go until the haunt closes or changes
trainer; the
Dowsing Machine helps. Finding it and reporting back pays the trainer's
next reward. Misty is its natural regular, the iconic pairing from HGSS,
and Lorelei takes it on her Water aces when Misty is elsewhere. The
[specification](../specs/notable-haunts.md#worked-example-cerulean-cape)
works it through.

A fourth, the Pewter Museum, is public and indoors, Rock-themed, Brock's
hometown, where trainers study and sightsee among the fossils. Its quest is
a Quiz: three type-matchup questions about the trainer's own aces as they
stand right now, such as what hits Brock's Onix super effectively. All
three right pays the trainer's next reward; a wrong answer costs nothing,
and the quiz stays open. Brock is its regular once the player has beaten
him (before that he is at his Gym down the street), and Giovanni and
Blue, Oak's grandson, come when Brock is elsewhere; Steven, who would
love the fossils, is aloof and never visits a public place. The
[specification](../specs/notable-haunts.md#worked-example-pewter-museum)
works it through.

A fifth, Viridian Forest, is remote, Bug- and Grass-themed, where trainers
study and sightsee among the trees. Its quest is Catch me one: "A wild
Pikachu lives around here. Catch one and show me?" Pikachu comes from the
forest's own grass, about one encounter in four; the player catches one,
shows it from the party or the boxes, and keeps it, and the trainer pays
their next reward. Bugsy, a Johto traveller on a Bug-hunting trip, is its
natural regular, as the HNS cameo had it, and Erika, on her Grass
aces, and Janine, on her Venomoth, take it when Bugsy is elsewhere. The
[specification](../specs/notable-haunts.md#worked-example-viridian-forest)
works it through.

A sixth, Route 1, is the road out of Pallet Town, where trainers run their
POKéMON all day. Its quest is Bring me: a trainer who has used up their
potions asks for any healing item, a small favour a beginner can do, and
pays their next reward. Most days the route is empty; early on Giovanni,
Janine, Brock, and the young travellers turn up, and Drake once the player
is within reach of him. The
[specification](../specs/notable-haunts.md#worked-example-route-1) works it
through.

A seventh, Viridian City, is the crossroads every journey passes. Its
quest is Courier: a trainer passing through, most often Brock, asks the
player to drop a parcel off with a friend who is out at another haunt
today, and the friend pays when the player finds them, wherever they are
by then. The
[specification](../specs/notable-haunts.md#worked-example-viridian-city)
works it through.

An eighth, Mt. Moon outside, is the summit square where trainers climb up
for the view and the CLEFAIRY dance at night. Its quest is Lost something:
the trainer dropped something by the white rock or by the boulders,
depending on who they are, and the search walks the player round the
square. Giovanni, Brock, and Misty are its regulars, and from 6 badges
Will, for Gardevoir's Fairy type: he holds it on 27% to 37% of its open
days and leads at 18, 19, and 24 badges, while Misty, on 15% to 23%
through 4 badges, falls to 6% to 14%. The
[specification](../specs/notable-haunts.md#worked-example-mt-moon-outside)
works it through.

A ninth, Rock Tunnel, is the long dark tunnel on Route 10, where fighters
come to train. Its quest is Walk with me: the trainer asks the player to
come through with them, out to the Lavender side, and every wild pair on
the way is a tag battle side by side. Brawly, travelling from Hoenn, and
Giovanni are its regulars early, and Bruno from about four badges. The
walk needs no Flash and no Rock Smash. The
[specification](../specs/notable-haunts.md#worked-example-rock-tunnel)
works it through.

A tenth, the Power Plant, puts its trainer in the old generating hall
behind the working plant, well away from the manager and the Machine Part
story. Its quest is Catch me one: VOLTORB, which lives in the hall, so the
quest can be done at any point in the game; the hall's ELECTRODE decoys
don't count. Lt. Surge is its regular. The
[specification](../specs/notable-haunts.md#worked-example-power-plant)
works it through.

An eleventh, the Lavender Soul House, is the town's chapel, where Erika and
Janine come for somewhere quiet. Its quest is Egg sitting: the trainer asks
the player to look after an egg, a favour of trust rather than a test in a
place of mourning, and pays when the player meets them again after it has
hatched; only then does the trainer say the player can keep it. The
[specification](../specs/notable-haunts.md#worked-example-lavender-soul-house)
works it through.

A twelfth, the Vermilion harbour, is the one haunt that takes the player
abroad with company. Its quest is Walk with me by sea: "I'm catching the
next boat out. Come along?" The trainer boards with the player, lends a
cabin to sleep in, and pays on stepping off at the next port, Slateport
by day or One Island by night. It is offered only while a ship can sail and
the player holds the S.S. Ticket. Misty and Lt. Surge are its regulars,
Lt. Surge once his badge is won. The
[specification](../specs/notable-haunts.md#worked-example-vermilion-harbour)
works it through.

Courier sends the player abroad without company: a traveller from another
region, such as Drake at Viridian City, can send the parcel home, to a
trainer of their region out at a haunt there or to one of its Gym Leaders
the player has met at their Gym, once the player holds the S.S. Ticket.
Until then a parcel never names anyone the player can't reach. The
[Viridian City example](../specs/notable-haunts.md#worked-example-viridian-city)
adds Drake's parcel to Roxanne at Granite Cave.

A thirteenth, the Celadon rooftop, asks for a drink: "Got a drink on you?
Bring me one." The store's vending machines are a few steps away, so it can
always be done, and it nods to the thirsty girl FRLG had on this roof.
Misty and Brock come early; once the player holds Erika's badge, the roof
is mostly hers. The
[specification](../specs/notable-haunts.md#worked-example-celadon-rooftop)
works it through.

A fourteenth, the Saffron Fighting Dojo, is a training hall, and its quest
is Swap battle: "One POKéMON each. Pick your best?", and then the player
fights with the trainer's ace against a copy of their own pick. An ace far
above the player's level cap may not obey, so the drill is easy with Brawly
early and hard with Bruno at 4 badges; a loss costs nothing. The
[specification](../specs/notable-haunts.md#worked-example-saffron-fighting-dojo)
works it through.

A fifteenth, the Dojo back room, keeps its Quiz. It replaces the old
rematch room, opens from 8 badges, and is remote, so the aloof can come:
Sabrina holds it most often, with Misty, Will, Blue, and later Steven. The
questions come from the drawn trainer's aces, so here they are on dual
types. The
[specification](../specs/notable-haunts.md#worked-example-dojo-back-room)
works it through.

A sixteenth, the Safari Zone, asks for FURFROU, the Safari's rarest
catch, with the trainer waiting in the entrance hall. It is the hardest
Catch me one, with a fee, Safari Balls, a step limit, and a rare slot, but
the ask holds while the same trainer stays, and a FURFROU caught once
counts again later. Erika holds it early; Janine takes over once her badge
is won. The
[specification](../specs/notable-haunts.md#worked-example-safari-zone)
works it through.

A seventeenth, the Seafoam Islands, keeps its One on one: trainers come to
the cold to train, and the player's chosen POKéMON takes on their ace,
named before the pick, so knowing the matchup wins it. Misty holds it
early and Lorelei from 5 badges. The
[specification](../specs/notable-haunts.md#worked-example-seafoam-islands)
works it through.

An eighteenth, the Cinnabar shore, is a warm beach where trainers relax
and look round. Its quest is Trade, in place of the Quiz the catalog first
gave it: the trainer offers one of their POKéMON for one of the player's
of their own types, worth at least as much, and the player's POKéMON then
fights on the trainer's team until a later trade brings it back. Its tags
gained sightsee, so Misty, Blue, and Brock share it before Blaine's badge,
and Blaine holds it after. The
[specification](../specs/notable-haunts.md#worked-example-cinnabar-shore)
works it through.

A nineteenth, Victory Road, is the gauntlet before the League, open only
once the player qualifies. Its quest is Walk with me: a fighter or dragon
tamer training for the League asks the player to walk the cave with them,
up from the Reception Gate to Route 23, with the trainer fighting beside
them in every wild battle. The
[specification](../specs/notable-haunts.md#worked-example-victory-road)
works it through.

A twentieth, Cerulean Cave, is Kanto's deepest cave, open once the player
qualifies for the League and reached once they have cleared the Masters.
Its quest is Catch me one: DITTO, rarer near the door and common at the
bottom.
Psychic masters hold it, Sabrina among them, and Steven from abroad. The
[specification](../specs/notable-haunts.md#worked-example-cerulean-cave)
works it through.

A twenty-first, the Indigo Plateau Pokémon Center, is the League's lobby.
Its tags first drew nobody at all; with study added beside relax, Will,
Misty, Blue, and Brock come to size up the League, and its Quiz is a last
revision on matchups before the door. The
[specification](../specs/notable-haunts.md#worked-example-indigo-plateau-pokémon-center)
works it through.

A twenty-second, the League plaza, is the statue plaza on Route 23 below
the Plateau, and Kanto's Handicap: a trainer 40 to 70 TR ahead offers
their lone ace against the player's whole team, once ever. Only aloof
trainers are that far ahead after the first badges, so the remote elite
plaza draws one late-game host per stretch of the journey: Steven at 8
badges, Wallace from 9, and Lance from 18. The
[specification](../specs/notable-haunts.md#worked-example-league-plaza)
works it through.

The twenty-two worked haunts, every Kanto haunt, cover eleven quest types;
Kanto has no Wanted haunt.

Johto has nineteen, from Cherrygrove City to Mt. Silver, covering all
twelve quest types. Each region opens its own haunts each day, 3 of
Johto's 18 below TR 120 and 4 of its 19 from 120, so adding Johto leaves
every Kanto day as it was. Wanted gets its first worked haunt at the
National Park, where a trainer asks for a POKéMON of the park's own grass.
Handicap is at Sprout Tower, whose pool holds only trainers far enough
ahead to offer one: Drake, Will, Koga, and Bruno in the first badges, and
nobody after, so the tower stands empty then. Union Cave is a walk to the
Azalea side, the Olivine harbour a trip by sea to Vermilion by day or
Slateport by night, and Mt. Silver,
Johto's elite haunt from TR 120, is One on one with an Ice, Dark, or
Dragon master. The story keeps three leaders away where it shows them
elsewhere: Bugsy stays out of Ilex Forest, a few steps from his Gym, until
his badge; Whitney stays out of Goldenrod until the Radio Tower quiz is
solved; and Jasmine out of Olivine while she tends AMPHY. The
[specification](../specs/notable-haunts.md#johto-haunts) lists them and
works each one through.

Hoenn has eighteen, from Oldale Town to the Battle Frontier, covering all
twelve quest types, and opens 3 of its 16 haunts below TR 80 and 3 of its
18 from 80. Wanted is at the Hoenn Safari Zone, whose trainer waits in the
Route 121 entrance and asks for a POKéMON of the zone's grass. Handicap is
at Trainer Hill, whose pool, as at Sprout Tower, holds only trainers far
enough ahead to offer one: Bruno, Sidney, and Drake in the first badges,
and nobody from 2, so the hill stands empty then. Swap battle is at the
Battle Frontier, where rental battles are the place's own game, and at the
Seashore House. Fiery Path is a walk out to the north side, and the
Lilycove harbour a trip by sea to Olivine by day or Seven Island by night.
The Hoenn Victory Road, from TR 80, is One on one with a Fighting, Dragon,
or Steel master: the one Hoenn haunt an aloof trainer can reach, so
Steven turns up there, while Wallace and Glacia, whose aces fit none of
its themes, never do. Oldale Town holds Courier, and a Hoenn trainer's
parcel can go home to any Hoenn Gym whose leader the player has met,
even to a leader who never travels, such as Roxanne. The story keeps two
leaders away: Norman is never placed for a player who grew up in his
household, since he is their father, and Wattson stays out of Mauville's
haunts while his New Mauville request stands. The
[specification](../specs/notable-haunts.md#hoenn-haunts) lists them and
works each one through.

With Hoenn's list, every Gym Leader and non-aloof Elite Four member has
haunts in their region, and travellers are placed in any region. Agatha,
aloof and staying home, fits no elite haunt there and is never placed;
Karen, aloof too, comes only to Mt. Silver, Johto's elite haunt, whose
themes take in her Dark.

The islands have eight: six in Sevii, from the Ember Spa to Tanoby Ruins,
and two in Alola, Melemele's beach and Akala Forest, opening 2 of their 8
a day as one group. Sevii counts as Kanto, so its haunts draw Kanto's
trainers and travellers; Alola is nobody's home, so travellers turn up
there on holiday, at the S.S. Anne's island stop. The islands fill after
every other region, so before 5 badges their haunts are often empty on
their open days, Treasure Beach most of all. Four of the six Sevii haunts
need Surf. No island haunt stands where an island story plays: Lorelei's
Icefall Cave, Moltres's Mt. Ember, Berry Forest, Lost Cave, Five Isle
Meadow, where Rockets guard the Warehouse, or Four and Six Island, where
Blue's scene plays. Sevii's Courier is at Trainer Tower, where Johto and
Hoenn travellers come to train about half the time, so a parcel can go
home to their region; the Ember Spa holds Egg sitting. Cape Brink asks for
a Morpeko and Akala Forest for an Oricorio. The
[specification](../specs/notable-haunts.md#sevii-and-alola-haunts) lists
them and works each one through.

Trade is the first slice of the parked
[trainer roster influence](../roadmap/prds/trainer-roster-influence.md) design. The trainer
offers the filler that leads their battle order, "I'd trade OMANYTE for one of
yours. Interested?", and accepts a POKéMON that shares a type with their aces
when the best final form its line can reach has a base stat total at least
as high as the filler's line. A refusal costs nothing. An accepted trade
plays the usual in-game trade scene, and the player gets the filler at the
level of the POKéMON they gave. That POKéMON keeps its nickname, shininess,
nature, IVs, and ability in the trainer's battles, uses the trainer's moves
and levels, evolves as they grow, and never appears weaker than when it was
traded. A later Trade quest with the same trainer swaps the two back. The
[specification](../specs/notable-haunts.md#trade) works out the rules and
the save cost.

Egg sitting is the first quest that spans two meetings. The trainer asks
"Could you hold on to this egg for a while?", and the egg hatches into the
base form of one of their fillers, knowing a move from their move pool.
Nothing says the player keeps it. At the trainer's next meeting, wherever it
is, they ask "Still holding on to my egg?", and only a hatched egg brings
the reveal: "It hatched?! …It's already attached to you. Keep it. It
belongs with you now." Each trainer has at most one egg out at a time, and
the game recognises the egg and hatchling by a personality derived from
the trainer, so the save holds only a few bits per trainer. The
[specification](../specs/notable-haunts.md#egg-sitting) works out the
rules.

## Boundaries

In: the haunt pool and tags, placement, momentum, the talk flow (greetings
by friendship stage, the quest proposal, and the quirk), the twelve quest
types, including Trade and Wanted and the traded slot they leave on a
trainer's team, Egg sitting and its follow-up at a later meeting, and
Courier, its PARCEL key item, and its delivery to a recipient wherever
they are, and Handicap, offered once per trainer ever and paid win or lose;
quest rewards from each trainer's reward pool, the voice-bit writing rule,
buddy and reward pool as trainer values, every region's haunt lists, retiring the
HNS cameos and the Dojo rematch hub, and the saved state for all of this.

Unchanged: every battle with a notable trainer uses their current TR and team
([Notable trainers](notable-trainers.md)), which reads a traded slot, except
that a Handicap brings only the signature ace, with its aura and the
trainer's smartest [AI](trainer-ai.md); phone
numbers are given as [Sevii Masters](sevii-masters.md#design) describes, at
Friend; league lineups belong to [Leagues](leagues.md).

Out of scope for v0: two trainers in
one haunt; authored trade offers, item swaps, and gifts at haunts (and as
friendship sources), beyond the one item a Bring me quest asks for, the
generic Trade and Wanted quests, and Egg sitting's egg; Tate & Liza at
haunts, since the duo gives no number and could never become a friend.

## Balance

Informational for now. Haunts offer no battles outside their quests, and a
quest's battle (One on one, Swap battle, Handicap) pays only the quest's
reward, so haunts give no TR, no Battle Points, and no prize money beyond a
quest's fallback. The Dojo
rematches and their Battle Points are gone. The placement weights, the elite
gate (player TR 80), the momentum window, and the reward pools and their gates
are placeholders to tune in playtesting. With every region's list in the
ROM, every region's trainers are placed at home, and the travellers abroad.

## Presentation

The placed trainer stands at the haunt's standing tile with their buddy
beside them. Talking to them runs straight through: a greeting for their
friendship stage, the quest proposal with a yes or no (or a quirk once the
quest is done), and a goodbye, with no menu. Dialogue is spliced from haunt
lines and the trainer's voice bits.

## Interactions

- **Phone numbers.** A trainer who becomes a Friend, through a win in any
  battle elsewhere or through quests at haunts, gives their number
  ([Sevii Masters](sevii-masters.md#design)). Asking them to be the Masters
  partner happens by phone, never at a haunt.
- **Leagues.** A trainer in an accepted league lineup leaves their haunt
  until the event ends.
- **Existing cameos.** The HNS cameos, one-off meetings that send the player
  to the Saffron Dojo for a rematch, and the Dojo's rematch room are replaced
  by haunts ([cameos](../specs/notable-haunts.md#cameos-and-the-dojo)).
  Haunts host no rematches, so the Dojo's rematches, Blue's post-Indigo
  battle among them, have no replacement until Gym Leader rematches come
  ([roadmap](../roadmap/prds/notable-haunts.md#gym-leader-rematches)).

## Open risks

- Walk with me reuses the follower and partner of
  [Notable interactions](../specs/notable-interactions.md#walk-with-me), and
  the ferries carry that follower for a walk by sea. The trainers with no
  walking frames offer no walk until they have them.
- Trades need saved space for the player's POKéMON on trainers' teams. The
  main save blocks have little room left, so the
  [specification](../specs/notable-haunts.md#saved-state) puts sixteen
  records in the PC storage's spare bytes, which caps traded POKéMON at
  sixteen across all trainers.

## Specifications

- [Notable haunts specification](../specs/notable-haunts.md): haunt tags,
  trainer values, placement and momentum, the talk flow, quests and
  rewards, dialogue assembly, the Kanto list, engine notes, saved state,
  load validation, and acceptance.
- [Notable spots specification](../specs/notable-spots.md): the everyday
  places of the future routine and travel design.

## References

- [Notable trainers](notable-trainers.md)
- [Notable spots](notable-spots.md)
- [Sevii Masters](sevii-masters.md)
- [Leagues](leagues.md)
- [Trainer AI](trainer-ai.md)
- [Trainer roster influence](../roadmap/prds/trainer-roster-influence.md)
- [Notable trainer voice bits](../specs/notable-haunt-voice-bits.md)
