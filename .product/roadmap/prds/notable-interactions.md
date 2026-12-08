# Notable interactions

Implemented: No

Today a meeting with a notable trainer, at a [spot](../../prds/notable-spots.md)
or out walking, is a greeting, an activity line and a goodbye. This design
gives those meetings something to see: a short greeting beat between the
Pokémon, and at most one offer. Which offer comes up depends only on the
trainer's **friendship** stage, **where** they are, and a few plain facts
about the player. Terms follow the
[glossary](../../prds/player-trainer-rating.md#glossary).

## Intent

Running into a trainer you know should be worth stopping for, without turning
every meeting into a quest. [Haunts](notable-haunts.md) stay the place for
quests; spots and walks get small, everyday kindnesses. Every interaction has
feedback the player can see or hear on the spot: a jingle, an item, a battle,
a Pokémon walking over. Nothing raises a stat in secret or points the way.

The rule must be easy to learn: a friend out walking asks to tag along, a
trainer in the grass wants a spar, a trainer at a Mart has something for you.

## Design

A meeting has two layers. Both are worked out from the situation; nothing is
random.

### The greeting beat

It plays as the player walks up, before any text, and asks nothing:

| Beat | When | What happens |
| --- | --- | --- |
| **Pokémon meet** | The player's following Pokémon is out, and so is the trainer's ace. | The two face each other and show emotion bubbles; a heart when they share a type, a music note otherwise. |
| **Ace says hi** | The trainer's ace is out, and the player has no following Pokémon in view. | The ace walks up to the player, plays its cry and shows a heart or music note. |

The ace is the one from [the ace comes out](../../prds/notable-ambience.md#the-ace-comes-out),
so it needs a spare object slot; without one, there is no beat.

### The offer

After the greeting the trainer makes at most one offer, a yes or no
question. The first row that fits wins:

| # | Offer | When |
| --- | --- | --- |
| 1 | **Heal** | A Pokémon in the party has fainted or is under half HP, and either the trainer is at a care spot, or they are a Friend or closer. |
| 2 | **Walk with me** | The trainer is out walking, not at a spot. They are a Friend or closer, and nobody is walking with the player yet. |
| 3 | **Gift** | The trainer is at a shop spot, is a Friend or closer, and hasn't given the player a gift today. |
| 4 | **Spar** | The trainer is at a train spot (tall grass), and the player has met them. |
| — | Nothing | The greeting, the activity line and the goodbye, as today. |

Saying no costs nothing, and the same offer comes up at the next meeting
if the situation is the same. The trainer's [voice bits](../specs/notable-haunt-voice-bits.md)
phrase every offer, so personality lives in the words, not in the rules.

- **Heal.** The healing jingle plays and the party is fully restored, as at a
  Pokémon Center.
- **Walk with me.** The trainer follows the player. The player's following
  Pokémon goes back to its ball as they join and comes back out when they
  leave. Battles become tag battles: a lone trainer sends out two Pokémon
  against the pair, two trainers make a full multi battle, and wild battles
  are always against two wild Pokémon. The player brings their first three
  Pokémon able to battle; the partner brings three from their own current
  team, which the player doesn't pick. The partner never leaves on their own
  and there is no limit on time or battles; talking to them ends the walk,
  and they go back to their routine.
- **Gift.** "{PLAYER} received an Oran Berry!" with the item jingle: one
  cheap item that fits the shop, at most once a day for each trainer.
- **Spar.** A battle against the trainer's current team. It gives no money,
  no experience and no friendship, and losing it doesn't send the player to a
  Pokémon Center.

## Boundaries

In: the two layers, the four offers and their gates, and the changes below
to spots and walkers.

Changed: [Notable spots](../../prds/notable-spots.md) say "There are no
quests, battles, or menus at spots". Spots and walks gain yes or no offers
and the spar battle, still with no menus and no quests.

Unchanged: friendship. Heals, spars, gifts and walks give no points, as the
[friendship rules](../../specs/notable-trainers.md#friendship) already say.
Haunt quests, routines and travel are untouched, except that a trainer
walking with the player is off their routine until the walk ends.

Not used: archetype, play style, and the aloof trait. Tate & Liza never reach
Friend, so they only ever offer a heal at a care spot or a spar.

## Constraints

- Nothing uses the game's random numbers.
- Save: the gift needs a "given today" bit for each trainer (about 5 bytes),
  cleared with the other daily flags; the walk needs one byte for who is
  walking with the player. Heal and spar need none.
- Only one follower at a time: the engine's partner follower replaces the
  following Pokémon while a trainer walks with the player.

## Open questions

- Whether healing anywhere from Friend makes a walking friend too much of a
  moving Pokémon Center; if so, heal only at care spots.
- Whether a lost spar heals the party afterwards or leaves it as the battle
  did.
- Where a trainer goes when a walk ends far from their routine.
- Which items each shop gives, and whether a Close friend gives better ones.

## References

- [Notable spots](../../prds/notable-spots.md)
- [Notable ambience](../../prds/notable-ambience.md)
- [Notable trainers](../../prds/notable-trainers.md)
- [Notable haunts](notable-haunts.md)
