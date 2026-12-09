# Notable interactions

Implemented: Yes

Specification: [Notable interactions specification](../specs/notable-interactions.md)

A meeting with a notable trainer, at a [spot](notable-spots.md) or out
walking, used to be a greeting, an activity line and a goodbye. Now it has
something to see: a short greeting beat between the Pokémon, and at most one
offer. Which offer comes up depends only on the trainer's **friendship**
stage, **where** they are, and a few plain facts about the player. Terms
follow the [glossary](player-trainer-rating.md#glossary).

Not built yet: see [roadmap](../roadmap/prds/notable-interactions.md).

## Intent

Running into a trainer you know should be worth stopping for, without turning
every meeting into a quest. [Haunts](../roadmap/prds/notable-haunts.md) stay
the place for quests; spots and walks get small, everyday kindnesses. Every
interaction has feedback the player can see or hear on the spot: a jingle, an
item, a battle, a Pokémon coming over. Nothing raises a stat in secret or
points the way.

The rule must be easy to learn: a friend out walking asks to tag along, a
trainer in the grass wants a spar, a friend at a Mart has something for you.

## Design

A meeting has two layers. Both are worked out from the situation; nothing is
random.

### The greeting beat

The first time the player talks to the trainer on a visit to their map, their
ace comes out beside them before the greeting, and asks nothing. Talking to
them again on the same visit is a plain meeting, so the beat stays a small
event:

| Beat | When | What happens |
| --- | --- | --- |
| **Pokémon meet** | The player's following Pokémon is out. | The ace and the following Pokémon face each other, the ace cries, and both show a bubble: a heart when they share a type, a music note otherwise. |
| **Ace says hi** | No following Pokémon is in view. | The ace turns to the player, cries and shows a music note. |

The ace then goes back. It is the trainer's companion from
[the ace comes out](notable-ambience.md#the-ace-comes-out), so it needs a
free tile beside the trainer and a spare object slot and palette; without
them, there is no beat.

### The offer

After the greeting and the activity line, the trainer makes at most one
offer. The first row that fits wins:

| # | Offer | When |
| --- | --- | --- |
| 1 | **Heal** | The trainer is at a spot, not out walking, and is a Friend or closer. A Pokémon in the party has fainted or is under half HP. |
| 2 | **Walk with me** | The trainer is out walking, not at a spot. They are a Friend or closer, nobody is walking with the player yet, and the player has a Pokémon able to battle. Never in a Nuzlocke or One-Type run, whose rules a partner's team would break. |
| 3 | **Gift** | The trainer is at a shop spot, is a Friend or closer, and hasn't given the player a gift today. |
| 4 | **Spar** | The trainer is at a train spot (tall grass), and the player has met them. |
| — | Nothing | The greeting, the activity line and the goodbye, as before. |

Heal, Walk with me and Spar are yes or no questions; a gift is just given.
Saying no costs nothing, and the same offer comes up at the next meeting if
the situation is the same. The offers' lines are shared by every trainer,
like the activity lines; personality stays in the greeting and the goodbye.

- **Heal.** The healing jingle plays and the party is fully restored, as at a
  Pokémon Center. Strangers and trainers the player has only met never heal,
  so a rival or a cold trainer only helps once they are a friend.
- **Walk with me.** The trainer follows the player. The player's following
  Pokémon goes back to its ball as they join and comes back out when they
  leave. Battles become tag battles: a lone trainer sends out two Pokémon
  against the pair, two trainers make a full multi battle, and wild battles
  are always against two wild Pokémon. Before each trainer battle both teams
  show for a moment. The player brings their first three Pokémon able to
  battle; the partner brings the first three of their own current team, the
  signature ace among them, which the player doesn't pick. The partner sits
  out battles against other notable trainers and at leagues, which stay as
  they always were. The partner never leaves on their own, through a whiteout
  too, and there is no limit on time or battles; talking to them and saying
  goodbye ends the walk. The trainer then picks their next step from where
  they stand, like any walker on the player's map, and walks off, where the
  [world simulation](notable-world-simulation.md) takes them over. While
  walking with the player, they are off the simulation.
- **Gift.** "{PLAYER} obtained a POTION!" with the item jingle, at most once
  a day for each trainer. The item comes from a short list by friendship
  stage, picked by the trainer and the day, never at random:

  | Stage | Items |
  | --- | --- |
  | Friend | POTION, POKé BALL, ANTIDOTE, PARLYZ HEAL, ORAN BERRY, ESCAPE ROPE |
  | Close | SUPER POTION, GREAT BALL, FULL HEAL, REVIVE, SITRUS BERRY, ETHER |

  Poké Marts and department stores give from the same lists. With a full
  Bag, the gift waits for another meeting that day.
- **Spar.** A battle against the trainer's current team. It gives no money,
  no experience and no friendship, and doesn't count as beating them.
  Losing it doesn't send the player to a Pokémon Center. Win or lose, the
  party stays as the battle left it, except that after a loss each fainted
  Pokémon gets up with 1 HP, so the player can walk on.

## Boundaries

In: the two layers, the four offers and their gates, the partner in battle,
and the changes below to spots and walkers.

Changed: [Notable spots](notable-spots.md) no longer say "There are no
quests, battles, or menus at spots". Spots and walks have the yes or no
offers and the spar battle, still with no menus and no quests.

Unchanged: friendship. Heals, spars, gifts and walks give no points, as the
[friendship rules](../specs/notable-trainers.md#friendship) already say.
Haunt quests, routines and travel are untouched, except that a trainer
walking with the player is off their routine until the walk ends.

Not used: archetype, play style, and the aloof trait. Tate & Liza never reach
Friend, so they never offer a heal, a walk or a gift.

## Presentation

- The partner walks one step behind the player and keeps up on a bike, on
  water and through warps, Fly and Escape Rope.
- On water the partner rides on the player's surf Pokémon, just behind the
  player and facing the same way, instead of surfing on their own.
- In battle, Lance and Steven show their own back pictures; every other
  partner is drawn from the front, as Battle Frontier partners are.

## Constraints

- Nothing uses the game's random numbers.
- Save: the gift's "given today" bits use 25 unused daily flags, cleared
  with the other daily flags. The walk needs no byte of its own: the
  trainer's world record says Away: partner, and the engine's follower record
  (about 24 bytes) holds the walking trainer's sprite and partner id.
- Only one follower at a time: the engine's partner follower replaces the
  following Pokémon while a trainer walks with the player.

## Playtesting

- Is a high-TR friend walking with the player early on too strong?
- Do shared offer lines feel flat next to the greetings?

## References

- [Notable spots](notable-spots.md)
- [Notable ambience](notable-ambience.md)
- [Notable trainers](notable-trainers.md)
- [Notable world simulation](notable-world-simulation.md)
