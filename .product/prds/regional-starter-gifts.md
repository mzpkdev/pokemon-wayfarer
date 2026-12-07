# Regional starter gifts

Implemented: Yes

Specification: [Regional starter gifts](../specs/regional-starter-gifts.md)

It replaced the starter gifts in [Johto, Hoenn, and Kanto starting regions](wayfarer-regional-start-choice.md),
[Johto independent story beats](johto-independent-story-beats.md#who-plays-which-story),
[Hoenn independent story beats](hoenn-independent-story-beats.md) and the Hoenn-list
reward in [Home Pokédex lists](home-pokedex-lists.md#completion-and-rewards).

## Intent

Every land in Wayfarer has someone who gives its starters. Before this
design the gifts depended on where you began: a Pallet player collected one
starter from each of Kanto, Johto and Hoenn, a New Bark or Littleroot player
never received a Kanto starter and got a second one from their own region, and
Kalos, Alola and Galar had no starter gift at all.

Now each land has one gifter, a person who already lives there. Each
gift is earned: a local story, a sidequest or an accomplishment that belongs to
that person, so a starter becomes a memento of something you did in that land.

## Design

### One gifter per land

| Land | Gifter | Pick one of | Earned by |
| --- | --- | --- | --- |
| Kanto | Professor Oak, Pallet lab, once he has welcomed you | Bulbasaur, Charmander, Squirtle | Beating his grandson Blue in any battle |
| Johto | Professor Elm, New Bark lab | Chikorita, Cyndaquil, Totodile | Hatching an Egg and showing it to him |
| Hoenn | Professor Birch, wherever he rates your Pokédex (his lab, Route 101 or Route 103) | Treecko, Torchic, Mudkip | Beating his friend Norman at the Petalburg Gym |
| Hoenn (Unova lives here) | Professor Cozmo, Fallarbor | Snivy, Tepig, Oshawott | Returning his Meteorite |
| Safari Zones (Kalos) | Baoba, Safari Zone Gate | Chespin, Fennekin, Froakie | Finishing his Safari challenge |
| Alola | Samson Oak, Melemele Isle | Rowlet, Litten, Popplio | Surveying Melemele Isle's Alolan forms |
| Sevii (Galar) | Celio, One Island | Grookey, Scorbunny, Sobble | Repairing his Network Machine |

Each gifter lets you pick one of their three starters, once per game; you
never receive all three. The offer waits until it is taken: a player who
declines, or has no room, can come back later. Nothing is saved until the
Pokémon is received.

### Who receives which gift

The starter you choose in your origin's opening stays free and unchanged. The
professor who gave it does not give a second one from the same trio:

- A Pallet player already has Oak's starter, so Oak's gift is the opening itself.
- A New Bark player already has Elm's.
- A Littleroot player already has Birch's.

Every other gift is open to every origin. Kanto and Johto are one land with two
professors, so a Pallet player can earn Elm's gift and a New Bark player can
earn Oak's. Hoenn's Cozmo is a separate gifter, so a Littleroot player can earn
a Unova starter as well. Each player can end with one starter from every trio.

### The requirements

- **Oak: beat Blue.** Blue is a notable trainer who travels: he fights in
  leagues, visits haunts such as the Pewter Museum, and waits at the Saffron
  Fighting Dojo after your first Indigo win. Any win against him counts. Oak
  is proud of his grandson, and curious about whoever beat him.
- **Elm: hatch an Egg.** Elm studies Eggs, and Johto's Day Care is on Route 34,
  south of Goldenrod. Hatch any Egg and bring the hatched Pokémon to him. At a talk he asks to see
  one; any Pokémon that hatched counts, including the Mystery Egg's Togepi,
  and one that did not hatch is turned down. Showing is not remembered: until
  the gift is taken he asks again at the next talk.
- **Birch: beat Norman.** Birch's friend Norman leads the Petalburg Gym.
  Win his badge and, once Birch's own opening for you is over (the Pokédex handover for a Hoenn player, the lab thanks for a visitor), he rewards you at his next Pokédex talk. This mirrors Oak and Blue: each land's
  professor rewards the visitor who beats someone close to him.
- **Cozmo: return the Meteorite.** This is Hoenn's existing adventure: Team
  Magma takes Cozmo's Meteorite at Meteor Falls, you win it back on Mt. Chimney,
  and Cozmo thanks you in Fallarbor. He gives the starter along with TM Return.
  He explains the Unova Pokémon in his own words, as specimens from a far-off
  region he corresponds with.
- **Baoba: finish the Safari challenge.** Baoba already asks you to show him an
  exotic Pokémon from each Safari area in turn. When the last one is done and
  the Safari Zone is "thriving", he offers the Kalos starter as thanks.
- **Samson Oak: survey Melemele.** Samson Oak already asks the player to
  survey each isle's Alolan forms and report back to his villa. Report
  Melemele Isle's four (Alolan Rattata, Raticate, Meowth and Persian) and he
  offers a choice of Rowlet, Litten or Popplio. His home isle's survey is the
  first deed he asks for; the totems come only after every isle is surveyed,
  far too late for a starter.
- **Celio: repair the Network Machine.** The Sevii gem investigation ends when
  Celio has both the Ruby and the Sapphire. His thanks for the finished repair
  are followed by the Galar starter.

No requirement depends on another land's story, and none adds a badge,
league or Hall of Fame condition beyond what its own quest already has.

### Gifters point to each other

The gifters know each other, and each one points the player to a colleague
in another land. The open world gives the player many reasons to stay where they
are and few to sail away. A word from someone they just helped makes travel
feel like part of the journey, not a detour. It is a tip, never an errand:
nothing is tracked, nothing is owed, and ignoring it costs nothing.

A gifter mentions one colleague:

- right after their own gift, once the Pokémon is received;
- at later talks, once there is no gift of their own left for this player:
  it was taken, or their trio was the player's opening starter. A gifter
  whose own gift is still open to the player talks only about that.

The mention is gossip between colleagues, not directions. The gifter says how
they know the colleague, where that colleague lives, and what the colleague
cares about, which is also what earns their gift: Oak's pride in his grandson
Blue, Elm's fascination with Eggs, Cozmo's Meteorite. A ship comes up only
where it is part of someone's life: Samson Oak sailed to Alola on the S.S.
Anne, met Celio aboard, and sends him notes with every sailing. Gifters are not
timetables; how to get somewhere is the ports' business. No mention promises a
reward; finding one is the player's surprise. It names only a gift the
player can still receive: never one already taken, and never the trio of the
player's own opening. Each gifter has two colleagues, both in other lands, and
mentions the first one still open. When neither is, the gifter says nothing
more.

| Gifter | Colleagues, in order |
| --- | --- |
| Oak | Samson Oak, his cousin in Alola; Elm, his former student in Johto |
| Elm | Oak, his old teacher in Kanto; Birch, who trades notes with him from Hoenn |
| Birch | Oak in Kanto; Elm in Johto |
| Cozmo | Celio, whose Network Machine carries his letters to Unova; Baoba, who keeps Kalos Pokémon as Cozmo keeps Unova's |
| Baoba | Samson Oak and Alola's exotic forms; Cozmo and his Unova Pokémon |
| Samson Oak | Oak, his cousin in Kanto; Celio, one stop away on the S.S. Anne |
| Celio | Cozmo, who writes to Unova through Celio's network; Samson Oak, the S.S. Anne's next stop |

Every gifter is somebody's colleague, so whichever gift a player finds first,
the others are within a word or two. The three opening professors, Oak for
a Pallet player, Elm for a New Bark player and Birch for a Littleroot player,
are the people the player keeps coming home to: once the opening is over, they
are the first to say the world is there to see.

### Steven gives no starters

Steven no longer gives a Treecko, Torchic or Mudkip in the Silph Co. lobby, and
he has left the lobby. The gift had no condition, so it was the easiest starter
in the game and a second Hoenn starter for Littleroot players. Birch's gift
replaces it. Steven is still introduced elsewhere, such as Vermilion and the
Fuchsia Safari entrance, and the Lati choice in Vermilion is unchanged.

## Boundaries

- The opening starter choice, the rival who follows it, and each origin's
  opening scenes do not change.
- This design does not change where wild starters live. Every Gen I–III and
  V–VIII starter's basic form is already catchable in the wild at a low Trainer
  Rating, and breedable later, so these gifts are rewards, not the only source
  (`make wayfarer-pokedex-audit`).
- No gifter is added for Sinnoh or Sinjoh. Gen IV is not in the world, and
  Sinjoh's Hisuian forms come from evolving existing starters there.
- The gifters' existing quests keep their steps and their other rewards; only
  the starter is added.
- Choosing a gift starter never changes a rival's team or the player's origin.

## Interactions

- **Johto visitors.** Visitors to Johto are players who started in Kanto or
  Hoenn. They have no Elm errand and no starter choice. The errand, the choice,
  the Mystery Egg and the Silver story stay with New Bark players only, but
  visitors get Elm's starter gift once they show him a hatched Pokémon.
- **Hoenn visitors.** Visitors meet Birch in his lab, with no rescue: the
  Route 101 rescue belongs to Hoenn-origin players. His first talk thanks a
  visitor and rates their Pokédex with no gift. His starter gift comes after
  Norman, at a later talk.
- **Birch's Johto-starter reward is gone.** Birch used to offer a Johto starter
  for completing the Hoenn Pokédex. Each trio now comes only from its own land's
  gifter, so Elm gives a Johto starter and Birch gives only a Hoenn starter.
  Completing the Hoenn list keeps Birch's Pokédex rating but earns no starter.
  The Hoenn reward in [Home Pokédex lists](home-pokedex-lists.md#completion-and-rewards)
  no longer names it. The National Dex upgrade at Birch is unchanged.
- **Pokédex.** A gift starter records as seen and caught like any received
  Pokémon.
- **Randomizer.** Gift starters follow the "starter and gift Pokémon"
  randomizer option: each of the three is replaced once, the same way for a
  whole playthrough, so the menu, the picture and the gift agree. The one-type
  challenge does not apply to gifts.
- **Full party.** A gift goes to the PC when the party is full, like other
  gifts. When the party and PC are both full the gifter says so and the offer
  waits.

## Balance

The gifts spread across the game. Cozmo's Meteorite and Elm's Egg come early;
Norman, Baoba's challenge, Celio's repair and Samson's Melemele survey sit
mid-game; Blue comes late. A dedicated traveller ends with one starter
from each of the seven trios: the opening one plus six gifts.

Every gift starter arrives at level 5, as the earlier gifts did. A late gift is a
fresh partner to raise, not an instant team member.

## Presentation

Every gifter uses the same offer: the gifter's line, a choice of the three
species names or "Not now", the picked Pokémon's picture and cry, a yes/no
confirmation, the usual received-Pokémon messages with the nickname prompt, and
a farewell line. "Not now", B or "no" ends the offer with "No hurry. Come back
any time.". The thanks line names what you did ("You beat my grandson!",
"The SAFARI ZONE is thriving!").

## Playtesting

- Does each gift feel like a reward for the deed it follows, rather than a
  handout?
- Do the gifters' mentions of their colleagues make players want to sail, or
  feel like errands? Do players who never earn a gift notice the gifters
  without another hint (an aide, a sign, a phone call)?
- Do players raise a level-5 gift that arrives late, after Blue,
  or leave it in the PC?
- Does Cozmo's explanation for having Unova Pokémon read naturally?

## References

- [Johto, Hoenn, and Kanto starting regions](wayfarer-regional-start-choice.md)
- [Johto independent story beats](johto-independent-story-beats.md#who-plays-which-story)
- [Hoenn independent story beats](hoenn-independent-story-beats.md)
- [Sevii independent story beats](sevii-independent-story-beats.md)
- [Notable trainers](notable-trainers.md) and [Notable haunts](../roadmap/prds/notable-haunts.md), for Blue
- [Kanto Viridian finale](../specs/frlg-kanto-viridian-finale.md), which removed Blue from the Viridian Gym
- [Home Pokédex lists](home-pokedex-lists.md#completion-and-rewards), whose Hoenn-list reward this changes
