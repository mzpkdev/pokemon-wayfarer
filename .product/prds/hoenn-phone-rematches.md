# Hoenn phone rematches

Implemented: Yes
Specification: [Phone rematches](../specs/phone-rematches.md)

Terms follow the [glossary](player-trainer-rating.md#glossary)
and [daily world slots](daily-world-slots.md#terms).

## Intent

Johto and Kanto route trainers such as Joey give you their number, call you on
the Pokégear and ask for rematches with stronger teams. Hoenn's route trainers
work the same way: they register on the Pokégear, call, and come back with
stronger teams, so every region's route trainers behave alike.

## Design

### Who

The 64 ordinary trainers in Emerald's rematch table, from Rose on Route 118 to
Kira and Dan on the Abandoned Ship. Five of them are pairs, such as Lila and
Roy. Emerald's special Match Call contacts (Wally, the Gym Leaders, the Elite
Four and the Champion) are out of scope. Notable trainers own them.

### On the phone

A Hoenn phone trainer behaves exactly like an HNS phone trainer:

- **Number:** after you beat them, they offer their number (see
  [daily world slots](daily-world-slots.md#phone-numbers-and-rematches)).
- **Calls:** they call now and then to chat, and call when they want a
  rematch.
- **Rematch teams:** each rematch uses their next authored Emerald team, up to
  five. Teams Emerald skips, such as Cindy's second, stay skipped. Levels
  follow [regular trainer scaling](trainer-party-scaling.md), which picks the
  rematch team first and then scales it.
- **Gifts:** none. Emerald's Hoenn trainers never gave gifts by phone.

### Call texts

The calls reuse Emerald's own Match Call texts. Emerald gives each trainer one
personal chat plus their own pick from shared sets of battle chats and battle
requests. Each trainer keeps that same selection, converted into the
Pokégear's per-trainer call format.

- References to the PokéNav or Match Call become the Pokégear.
- Lines that only make sense in Emerald's story order, such as the few that
  mention Team Magma or Team Aqua, get neutral wording.
- Battle requests name where the trainer is today, as
  [daily world slots](daily-world-slots.md#phone-numbers-and-rematches)
  requires. Emerald's "different route" requests already do this ("You can
  find me around {place}").

## Boundaries

- No new trainers, teams or maps. All 64 trainers, every rematch team and the
  call texts already exist and are compiled into Wayfarer.
- HNS phone trainers keep their current texts, gifts and team order.
- The PokéNav's other Emerald features, such as the condition and ribbon
  screens, stay out.

## Content

- **Trainers:** 64 rematch entries. Every team they reference is already
  defined in Wayfarer's trainer data.
- **Texts:** Emerald's 319 Match Call text blocks, converted and audited as above.
- **Hoenn map scripts** run the register and rematch steps for the trainers in
  the rematch table.

## Constraints

- **Wayfarer only.**
- **Rematch table:** Wayfarer compiles HNS's table, which reuses Emerald's
  entry names for different people (Emerald's Rose slot holds Joey). Hoenn
  trainers have their own entries and never reuse an HNS one. Entries 28–63
  hold 36 of them; the other 28 are appended after the table's original 90
  entries, for 118 rows in all.
- **Flags and saved state:** the phone registration flags (`0x310`–`0x369`)
  cover indexes 0–89 and end flush against the HNS extended content flags. The
  28 appended indexes use a free flag window at `0x8BE`–`0x8D9`. The saved
  rematch progress array holds 118 entries. The cost is one byte and one flag
  per new trainer, under 100 bytes in total.
- **Contact list:** the Pokégear contact list holds the special headers, 160
  ordinary contacts (HNS's trainers, these 64 and the 41 from
  [Sevii and Kanto coast phone rematches](sevii-coast-phone-rematches.md)) and
  the notable contacts, with a bounds check.
- **Badge level ceiling:** HNS caps rematch team levels by badges with a table
  tuned to Johto and Kanto. That ceiling does not apply in Wayfarer, where
  regular trainer scaling sets levels.

## Playtesting

- With about 100 route trainers able to call, does the phone ring too often?
- Do converted Emerald texts read naturally next to HNS's?

## Open questions

- Should call frequency drop as the contact list grows, so more contacts don't
  mean more interruptions?

## References

- [Daily world slots](daily-world-slots.md)
- [Sevii and Kanto coast phone rematches](sevii-coast-phone-rematches.md)
- [Regular trainer scaling](trainer-party-scaling.md)
- [Notable trainers](notable-trainers.md)
