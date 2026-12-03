# Wayfarer Hoenn entry

PRD: [Wayfarer Hoenn integration](../prds/wayfarer-hoenn-integration.md)
Implemented: Yes

## Scope

This specification defines how a player enters Hoenn from another region in
Wayfarer: first-arrival initialization, the S.S. Ticket checks, the Hoenn-side
safe arrival, and the Town Map, Fly, healing and blackout rules across the HNS
and Hoenn boundary.

Travel itself is [S.S. ferries](ss-ferries.md): the S.S. Aqua, S.S. Anne and
S.S. Tidal sail fixed loops, the S.S. Ticket alone gates boarding, and Slateport
and Lilycove are Hoenn's ports. Regional travel is route-based. Wayfarer has no
selectable Town Map region tabs, and Fly cannot cross the HNS and Hoenn
boundary. The maiden voyage of the S.S. Aqua is owned by the
[HNS traversal specification](hns-open-world-region-traversal.md).

The [regional start choice](wayfarer-regional-start-choice.md) defines
Hoenn-origin ticket acquisition and the native Hoenn opening. The rules below
apply to a player who enters Hoenn from another region, a visitor.

The [runtime foundation](wayfarer-runtime-foundation.md) owns the build, map
catalog, persistent-state model, active-region dispatch, and ROM budget. The
[Hoenn content port](wayfarer-hoenn-content-port.md) owns the adapted Birch
rescue, starter choice, maps, Trainers, encounters, Gyms, main campaign, and
League.

## Behavior

### S.S. Ticket

The S.S. Ticket granted during the HNS maiden voyage, by Bill in Kanto, or at
the Slateport gangway for a Hoenn-origin player is the shared ticket item. The
ferries check it at every gangway and never consume it. It is the only
requirement for boarding: no badge, Machine Part, Magnet Train Pass, payment,
League, or regional-story requirement applies. A missing ticket changes no
state. The Slateport gangway sailor grants the Hoenn start's Ticket under
`WayfarerCanReceiveSlateportTicket`.

Mr. Briney's boat, event-island ferries, Fly, Teleport, blackout, and Hall of
Fame processing are not interregional routes. Saving, reloading, healing,
blacking out, and Hall of Fame processing preserve the player's current region
and current local heal location.

### First-arrival initialization

Initialization has two steps, both run by the ferry before the player warps
onto a Hoenn-source map ([Region and saves](ss-ferries.md#region-and-saves)):

1. **Initializing Hoenn's state.** `WayfarerInitializeHoennState` validates the
   arrival tile, then runs the one-time Hoenn baseline. It runs on boarding
   the S.S. Tidal or going ashore at Slateport or Lilycove, whichever comes
   first, and sets neither the saved region nor the respawn.
2. **Arriving in Hoenn.** `WayfarerPrepareHoennEntry` validates the arrival
   tile and the local heal location, runs the baseline if it has not run,
   records Hoenn as visited, sets the saved current region to Hoenn, and sets
   the respawn to the port's heal location.

The baseline preserves the player, party, Bag, Pokédex, storage, money,
options, play time, Trainer ID, clock, and all Johto and Kanto state. It:

1. applies Emerald's pre-campaign map and NPC visibility, without advancing a
   Hoenn story variable;
2. runs the visitor initialization (`WayfarerHoennVisitor_EventScript_InitializeArrival`),
   which marks Birch's rescue done, as the
   [Hoenn story beats](hoenn-independent-story-beats.md#birchs-opening-and-his-rating)
   describe;
3. sets `HOENN_STARTER_CHOICE_NONE` and clears the starter-received flag; and
4. sets the Hoenn-initialized value last, as the commit point.

The routine returns success or failure. Failure leaves Hoenn uninitialized and
the player at the departure port with nothing changed, and a later attempt
retries the whole operation. Once initialized, later calls skip the baseline,
update the current region and recovery destination, and cannot clear Hoenn
progress. Saving and reloading cannot repeat it.

Every destination coordinate is walkable, outside every coordinate event, and
has an unobstructed path to an ordinary harbor exit. An invalid destination
map, coordinate, or heal location fails static validation.

### Slateport first-arrival state

First arrival does not advance `VAR_SLATEPORT_HARBOR_STATE`, the submarine
theft, Birch, rival, team, Gym, legendary, or League state. The player is a
visiting Trainer: no arrival script claims that the player moved into the
Littleroot house, repeats player creation, changes the clock, or replaces the
party and inventory. The player may leave the harbor for Slateport City and
use the Emerald open-world network to reach Littleroot and Route 101.

While the Slateport harbor scene is waiting to play (`VAR_SLATEPORT_HARBOR_STATE`
1), the berth is closed as [S.S. ferries](ss-ferries.md#at-a-dock-port)
describes.

### Town Map, Fly, healing, and blackout

On a Hoenn map, opening the Town Map or Fly interface renders only the Hoenn
map and uses only Hoenn location, visited, Fly, and Pokédex-area data. The
interface has no region tab or other control that can display an HNS map. Its
destination list contains only valid visited Hoenn Fly destinations, so Fly
cannot leave Hoenn.

On an HNS map, the HNS Town Map and Fly behave as in standalone HNS. No Fly
destination or map control crosses the HNS and Hoenn boundary in either
direction.

Each ferry arrival sets the destination's valid local heal location before
control returns. Later healing behaves normally. A blackout resolves to the
current valid local heal destination and never to an earlier port merely
because it was used before ferry travel.

### Save and reload

Saving and reloading after a ferry trip restores the exact map, position,
active region, visited state, heal destination, initialization state, and all
regional campaign state. Reloading cannot repeat initialization, grant an
item, or reopen a consumed reward.

## Validation

Static, ROM, and focused runtime tests cover:

1. Standalone HNS keeps its Vermilion menu and behavior.
2. Exit, Cancel, and a missing ticket change no persistent or travel state.
3. A trip keeps the S.S. Ticket and a representative snapshot of Johto and
   Kanto progress. The active region and heal destination are the intentional
   changes.
4. First arrival initializes only Hoenn, commits its initialized value last,
   and runs exactly once, and advances no Hoenn campaign state.
5. Every Hoenn destination becomes the active region and safe local heal
   destination before control is returned.
6. Saving and reloading at each harbor preserves the exact state, and a
   blackout after each ferry leg recovers in the destination region.
7. Route 101 has no Birch rescue for a visitor.
8. Fly, other ferries, blackout, and Hall of Fame processing create no other
   route between Hoenn and HNS.
9. On a Hoenn map, the Town Map and Fly interface shows only Hoenn, exposes no
   region selector, and lists no HNS Fly destination. HNS fixtures before and
   after Kanto unlock keep their Town Map layouts and Fly behavior, expose no
   Hoenn map selector, and list no Hoenn Fly destination.
10. The Hoenn-entry static audit (`game/tools/wayfarer_hoenn_entry`) checks
    the ferry wiring at the Slateport and Lilycove berths and the Vermilion and
    Olivine sailors.
11. The release ROM stays within the active Wayfarer size ceiling.

The `wayfarer-hoenn-entry` and `wayfarer-ss-ferries` journeys drive the
arrival, saving and reloading at Slateport Harbor, and the return trips.

## References

- [S.S. ferries](ss-ferries.md)
- [Wayfarer runtime foundation](wayfarer-runtime-foundation.md)
- [Wayfarer Hoenn content port](wayfarer-hoenn-content-port.md)
- [Wayfarer interregional League circuit](wayfarer-interregional-league-circuit.md)
- [HNS open-world regional traversal](hns-open-world-region-traversal.md)
- [Emerald open-world regional traversal](emerald-open-world-region-traversal.md)
- [HM field use](hm-field-use.md)
- [Native HM catch windows](native-hm-catch-windows.md)
