# Team Rocket across regions

Implemented: Yes

Specification: [Team Rocket across regions](../specs/team-rocket-across-regions.md)

## Intent

Team Rocket runs operations in Kanto, Johto and Sevii, and the player can meet
them in any order. Their HeartGold and SoulSilver lines assumed one history:
Rocket "broken up three years ago" by an unnamed kid, Giovanni "missing". In
Wayfarer the player plays Giovanni's Kanto story themselves, before or after
Johto, so those lines contradicted what many players had just seen.

Rocket's lines now hold for every player, whatever their origin and whatever
they have done. Because Rocket is the one group present in every land, its
lines also point across the water: Johto's Rockets talk about their boss in
Kanto, and Giovanni looks to his men in Johto. That makes the other land's
Rocket story something the player wants to see, never something they must do.

## Design

### One line for every player

Most Rocket lines are written once and stay true in every state. They are
hearsay, plans, hopes and opinions, never a claim about what the player has or
has not done, and never a date.

- Johto's Rockets know their boss is in Kanto: "Last we heard, he was in
  KANTO." They hope he will come to lead them once he sees what Johto has built.
- Johto locals remember that Team Rocket started out in Kanto and that some of
  them came over to Johto. No one says when, or who broke them up.
- The Rocket broadcast during the Radio Tower takeover, which most radio
  stations carry in every region, names Goldenrod and calls Giovanni.
- Once Giovanni has left Kanto, a Vermilion local says only his boss is gone;
  the grunts still in Kanto are stragglers.

### A few lines that know what the player did

Four places, each a named character in a scene every player of that story
sees, change with the player's progress. Each has two versions, and both are
written to be worth hearing:

| Who | Before | After |
| --- | --- | --- |
| Archer, Radio Tower | The boss in Kanto will come to lead them once he hears what Johto can do. | The player beat Giovanni at Viridian: Archer recognises them as the reason he is gone. |
| Giovanni, his Viridian farewell | Johto's Radio Tower not yet resolved: "KANTO is finished with me. JOHTO, perhaps, is not." | Resolved: he has heard a child scattered his men in Johto too, and guesses it was the player. |
| Silver, Victory Road (Johto origin only) | His usual challenge. | The player beat Giovanni: Silver says he knows they beat his father, and that he is nothing like him. |
| Sevii Warehouse administrator | The Sevii operation ends with this loss. | The player beat Giovanni: Giovanni was beaten in Kanto, and now this. |

"The player beat Giovanni" means the Viridian Gym finale, after which Giovanni
leaves the Gym for good. Johto's Radio Tower and Kanto's finale can happen in
either order, so every combination has a true line.

### Tohjo Falls

With Celebi, the player can relive the day of Rocket's broadcast at Tohjo
Falls and stop Giovanni on his way to Goldenrod. The scene waits until the
player has done both stories (the Radio Tower and the Viridian finale, in
either order) and plays once. Giovanni does not know the player there: the
day might come before or after they met, so he only senses he has met them
before, or will.

## Boundaries

- No Rocket operation's steps, battles, rewards or prerequisites change.
- Lines that already hold in every state stay: the Underground grunts waiting
  for Giovanni's return, Ariana as interim boss, Petrel's "Hail GIOVANNI"
  password, and Johto's existing recognition variants
  ([Johto independent story beats](johto-independent-story-beats.md)).
- Kanto's leftover grunts (Mt. Moon, Nugget Bridge, Route 24, Pokémon Tower)
  keep their lines; they never claim Rocket is over.
- The Route 22 Celebi flashback is unchanged.

## Playtesting

- Do Johto players who have not been to Kanto want to find Giovanni there?
- Does Giovanni's farewell make Kanto-first players curious about Johto?
- Does Archer recognising the player land as a payoff?

## References

- [Johto independent story beats](johto-independent-story-beats.md)
- [FRLG Kanto story on HNS maps](frlg-kanto-story-on-hns-maps.md)
- [Sevii independent story beats](sevii-independent-story-beats.md)
- [Viridian Gym and Giovanni finale](../specs/frlg-kanto-viridian-finale.md)
