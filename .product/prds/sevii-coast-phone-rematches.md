# Sevii and Kanto coast phone rematches

Implemented: Yes
Specification: [Phone rematches](../specs/phone-rematches.md)

Terms follow the [glossary](player-trainer-rating.md#glossary)
and [daily world slots](daily-world-slots.md#terms).

## Intent

Wayfarer's FireRed and LeafGreen route trainers on Sevii and on Kanto's coast
(Routes 19–21) have stronger rematch teams that were written for the
Vs. Seeker. The Vs. Seeker can't be obtained in Wayfarer, so the phone carries
those teams instead: these trainers give you their number and call you for
rematches, so route trainers work the same way in every region. The
Vs. Seeker is not part of Wayfarer, as
[daily world slots](daily-world-slots.md#vs-seeker) describes.

## Design

### Who

The trainers in Wayfarer's two FRLG rematch registries who have at least one
stronger team:

| Registry | Families | With a stronger team | Teams |
| --- | ---: | ---: | --- |
| Sevii | 64 | 32 | 27 with two teams, 5 with three |
| Kanto coast, Routes 19–21 | 9 | 9 | 7 with two teams, 2 with three (Missy, Lil & Ian) |

That's 41 phone contacts. A family can be a pair, such as Twins, who share one
number and battle together.

The other 32 Sevii families have only their base team, as in FireRed and
LeafGreen, whose trainer data has no rematch team for any of them. The Vs. Seeker registry simply repeats their base team. They get no number. They still wander and battle
you again under daily world slots, and regular trainer scaling still makes
them stronger as your Trainer Rating grows.

### On the phone

They behave exactly like HNS phone trainers:

- **Number:** after you beat them, they offer their number (see
  [daily world slots](daily-world-slots.md#phone-numbers-and-rematches)).
- **Calls:** they call now and then to chat, and call when they want a
  rematch.
- **Rematch teams:** each rematch uses the family's next team, in the order
  the Vs. Seeker registry already defines. After the last team, rematches keep
  using it. Levels follow [regular trainer scaling](trainer-party-scaling.md).
- **Gifts:** none.

### Call texts

FRLG trainers had no phone calls, so their texts are new. Each contact gets
the same set an HNS phone trainer has: three chats and one battle request.

- **Voice:** each trainer sounds like their FRLG self, based on their class
  and their original battle lines. A Swimmer talks about the sea, a Black Belt
  about training.
- **Place:** chats may mention their home island or route as somewhere they
  like. Battle requests name where the trainer is today, as daily world slots
  requires.
- **Content:** 41 contacts × 4 texts, about 164 new texts. They are reviewed
  like any other authored dialogue.

## Boundaries

- The rematch teams, their order and the trainers' battle dialogue stay as the
  Sevii and coast ports authored them.
- No new teams. Families without a stronger team stay without a number.
- The Vs. Seeker's absence is described in [daily world
  slots](daily-world-slots.md#vs-seeker).


## Constraints

- **Wayfarer only.**
- **Save:** each family already keeps its rematch stage and a "ready" bit in
  Wayfarer's own Sevii and coast save data, outside the shared rematch array.
  The phone reuses those, and the "ready" bit comes from the region step count
  (no call sets it). Phone registration adds one flag per contact, 41 in total.
- **Contact list:** the Pokégear lists ordinary contacts from the HNS rematch
  table and from these registries.
- **Shared capacity:** with HNS's Johto and Kanto trainers, the
  [Hoenn contacts](hoenn-phone-rematches.md) and these 41, the list holds 160
  ordinary contacts plus the special and notable ones.

## Playtesting

- Do the new texts read as the same trainers you fought?
- With about 160 route trainers able to call, does the phone ring too often?

## References

- [Daily world slots](daily-world-slots.md)
- [Hoenn phone rematches](hoenn-phone-rematches.md)
- [Sevii trainer restoration](../specs/sevii-trainer-restoration.md)
- [Regular trainer scaling](trainer-party-scaling.md)
