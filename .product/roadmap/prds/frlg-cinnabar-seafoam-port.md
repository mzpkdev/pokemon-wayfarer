# FRLG Cinnabar and Seafoam port: roadmap

Implemented: No

Built behavior is in [FRLG Cinnabar and Seafoam port](../../prds/frlg-cinnabar-seafoam-port.md).

## Blaine's cameo

Not built. Every other Gym Leader with a Saffron Dojo seat has an overworld
cameo that sends the player to the Dojo. Blaine's stood on HNS Cinnabar, which
Wayfarer replaces with FRLG Cinnabar, so he has none, and his Dojo rematch seat
(`FLAG_HIDE_DOJO_BLAINE`) never opens.

Bring it back the way the Kanto leaders' cameos work: after the player beats
Blaine at the Cinnabar Gym, a Blaine cameo stands on FRLG Cinnabar. Talking to
it hides the cameo and opens his Dojo seat. Where on the island he stands is
open; it must not block the Gym, the Lab, or the Route 20 and Route 21 shores.

When [notable haunts](../specs/notable-haunts.md#cameos-and-the-dojo) replace the
cameos and the Dojo rematch room, Blaine's cameo retires with the others.
