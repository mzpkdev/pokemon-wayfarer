# Wayfarer Hoenn integration

Implemented: Yes
Specifications: [Wayfarer Hoenn entry](../specs/wayfarer-hoenn-entry.md),
[Wayfarer Hoenn content port](../specs/wayfarer-hoenn-content-port.md),
[S.S. ferries](../specs/ss-ferries.md)

## Intent

Wayfarer adds Pokémon Emerald's Hoenn region to the HNS-based game. The same
player, party, Bag, Pokédex, storage, money, options, and play time continue
into Hoenn. Entering Hoenn does not start another save or replace the player
with Emerald's protagonist.

Hoenn is reached by sea. The [S.S. ferries](ss-ferries.md) link it to the other
regions: Slateport and Lilycove are Hoenn ports on the S.S. Aqua and S.S.
Tidal loops, and the S.S. Ticket alone gates boarding. A Johto start earns the
Ticket on the S.S. Aqua's authored maiden voyage from Olivine to Vermilion;
the reunion at its end grants it. There is no regional lockout, payment,
badge, League, or story gate on the ferries beyond the Ticket. Ferry travel is
the normal route between regions, not a temporary Hoenn-entry exception.

Hoenn keeps the identity and authored content of Pokémon Emerald. Wayfarer uses
the HNS engine and progression rules around that content, including HNS wild
level scaling, field-move behavior, battle mechanics, and quality-of-life
features. The finished ROM must remain within the standard 32 MiB GBA ROM
limit.

## Design

The [regional start choice](wayfarer-regional-start-choice.md) adds a native
Hoenn opening and Hoenn-origin S.S. Ticket access. The visitor flow below is
the contract for players from Johto, Kanto and other regions entering Hoenn.

### Shared player and save

- The HNS opening is the start of a Johto-origin game.
- A Johto-origin player reaches Kanto through the S.S. Aqua maiden voyage.
- The S.S. ferries link every region once the player holds the S.S. Ticket.
- Each trip lands inside its destination harbor.
- The Magnet Train is the bidirectional Johto and Kanto connection.
- Hoenn uses the same player and global Pokémon and inventory systems while
  keeping its regional story state separate.
- Entering Hoenn never prevents the player from continuing to Johto, Kanto, or
  the other regions.

### S.S. Aqua access

The HNS S.S. Aqua story is the authority for the S.S. Ticket's maiden-voyage
source:

1. The player boards the maiden voyage at Olivine.
2. The missing-granddaughter sequence is completed aboard the ship.
3. The reunion grants the S.S. Ticket and its rewards.
4. The player disembarks at Vermilion and completes the maiden voyage.

After that, a departure requires the S.S. Ticket; boarding without it uses the
no-credentials response and changes no state. Ferry travel does not require a
Kanto badge, the Machine Part, the Magnet Train Pass, a League result,
payment, or regional story progress. The [S.S. ferries](ss-ferries.md) PRD
owns the routes and schedule. Other special Vermilion destinations, including
the HNS Battle Frontier option, behave as before and are not ferry service.

### First Hoenn arrival

The first ferry arrival in Hoenn (at Slateport or Lilycove), or boarding the
S.S. Tidal, initializes only Hoenn's local starting state. It preserves the HNS
player, party, Bag, Pokédex, storage, money, options, play time, Trainer ID,
clock, Johto progress, and Kanto progress.

Initialization establishes the pre-campaign Hoenn baseline, records Hoenn as
visited and current, and registers the port as a safe recovery destination. It
does not grant a Hoenn starter or advance Birch, rival, Gym, team, legendary,
harbor, ferry, or League state. The player arrives on walkable ground in the
harbor and can exit normally into the city.

The operation runs once. Saving and reloading in Hoenn cannot repeat it.

### Hoenn campaign start

The player reaches Littleroot and Route 101 through Hoenn's open settlement
network. Birch's Route 101 rescue belongs to Hoenn-origin players alone.
A visitor arrives after it: Route 101 has no rescue, and Birch
waits in his lab. At the first talk there he thanks the visitor, hands over a
Pokédex if they have none, upgrades it to National and rates it. A visitor
gets no Treecko, Torchic, or Mudkip and no gift from him, matching Elm's and
Oak's visitors. Those three Pokémon stay part of the Hoenn-origin opening.

Brendan's and May's rivalry belongs to Hoenn-origin players. A visitor never
battles them. The gifts their scenes carry, the Itemfinder, HM Fly, and the
Go-Goggles, reach a visitor in short scenes with no battle, independently of
Birch. Open exploration remains available throughout.

### Open exploration and authored content

Hoenn uses the implemented Emerald open-world traversal behavior. Its public
Route 104 ferry, road lanes, native Surf crossings, and early-arrival rules
remain available. Visiting a location does not complete its story, award its
reward, or defeat its opponent.

Wayfarer includes the Emerald maps, NPCs, shops, healing facilities, items,
regular trainers, rivals, team encounters, Gym Leaders, Elite Four, Champion,
and main story required to complete Hoenn. Non-League Trainer parties other than
enrolled initial Gym Leader badge battles retain their Emerald-authored source
rosters, items, AI, and battle formats. Regular trainers and Gym members apply
the separate [Trainer-party scaling design](trainer-party-scaling.md) to those
rosters; rivals and bosses retain authored battle parties. Initial Gym Leader
badge battles follow the separate
[Gym battle design](notable-trainers.md#gym-battles). Leader rematches follow
the notable model through the
[every-battle rule](../specs/notable-trainers.md#trainer-rating). Hoenn Elite
Four and Champion battles are [Leagues](leagues.md) events: the
[Leagues selection](../specs/leagues.md#selection-and-order) picks the
top five by league score (TR scaled by willingness), favouring trainers at
home. Emerald source parties are provenance
references, not required opening or league teams. Tate and Liza are one
notable duo that keeps its double battle and badge; leagues field trainers who
battle alone, so the duo stays out of league lineups.

Ordinary Hoenn wild encounters retain Emerald's species, methods, weights, and
locations while using the HNS TR level projection. Hoenn badges
count toward Wayfarer's global badge total. The Hoenn League adds no TR
and calls the player once they hold a Hoenn badge and TR 80 ([Leagues](leagues.md)).
Fixed, gift, legendary, hidden, and scripted Pokémon
retain their authored levels unless another feature governs them.

Sootopolis remains a late-game town. Its Dive entrance, weather crisis, Cave
of Origin, Gym, and related rewards retain their original Hoenn progression.
This milestone adds no special transport to Ever Grande or another inland
Hoenn destination.

### Regional progression

- Hoenn has eight independent badge states.
- Hoenn-local story checks use only Hoenn badges unless a feature such as
  [Hoenn independent story beats](hoenn-independent-story-beats.md) changes
  that story.
- Hoenn badges count toward global League qualification and TR.
- Hoenn Champion completion is independent from the shared Indigo win and
  the Sevii Masters Challenge win.
- Hoenn calls by [invitation](../specs/leagues.md#invitations). The first
  Hoenn win keeps its player rewards and local completion ownership.
- Hoenn Trainers, NPCs, items, gifts, and story rewards remain consumed through
  saving, reloading, and blacking out.

HNS field-move rules apply throughout Wayfarer. Wayfarer includes the HNS and
Hoenn native utility learnsets together. HM08 remains Whirlpool and HM09 is
Dive. Hoenn Dive spots require the Hoenn authorization granted by Steven's
Mossdeep event.

### Ticket and ship ownership

Wayfarer has one S.S. Ticket item. The HNS maiden-voyage reunion is a source
of it and the item is not consumed by travel.

Every ferry boarding checks the ticket without consuming it. The S.S. Tidal
is a ferry like the others, in service from the start for anyone holding the
Ticket.

### Map, Fly, healing, and blackout

On a Hoenn map, the Town Map and Fly interface use only Hoenn map art, names,
visited state, and destinations. The player cannot select an HNS map or Fly
destination while in Hoenn. On an HNS map, the existing HNS Town Map and Fly
behavior remains unchanged. Wayfarer has no region tabs or other manual map
switcher, and Fly never crosses the HNS and Hoenn boundary.

Each ferry trip sets the destination's valid local recovery location before
returning control. Later healing updates the ordinary active healing location.
A blackout recovers at that location, even after ferry travel. Wayfarer does
not keep a separate healing history for every region.

## Boundaries

- Ferry travel has no fare, or regional, badge, League, or story gate beyond
  the S.S. Ticket and, for a Johto start, the maiden voyage.
- Wayfarer has no selectable Town Map region tabs and Fly cannot cross the HNS
  and Hoenn boundary.
- There is no early Ever Grande transport.
- Regular trainer and Gym member scaling is owned by the
  [Trainer-party scaling design](trainer-party-scaling.md). Enrolled initial
  Gym Leader badge battles are separately owned by the
  [Gym battle design](notable-trainers.md#gym-battles). Leader rematches follow
  the notable model through the
  [every-battle rule](../specs/notable-trainers.md#trainer-rating).
- The Hoenn League freezes its five opponents, teams, and levels for the
  event when the player accepts its invitation, each from that trainer's own
  TR at that moment and roster. Reload and reconstruction during the run
  preserve that event lineup. Rosters are authored per trainer and need no
  immutable prefix of one Emerald roster.
- Battle Frontier, Contests, Secret Bases, Match Call, television events,
  multiplayer features, event islands, and other optional Emerald systems are
  preservation targets, not requirements for this milestone.
- This PRD does not define Sinnoh integration.

Wayfarer's regional transport is route-based. The Magnet Train links Johto and
Kanto in both directions, while the S.S. ferries sail fixed loops. Neither
adds region tabs or cross-boundary Fly.

## Balance

Rivals and bosses use their Emerald-authored levels, so the player may meet
battles much stronger or weaker than the current party. Regular trainers and
Gym members follow the Trainer-party scaling design.

Wild levels follow TR. Hoenn badges raise the global Wayfarer TR; winning the
Hoenn League adds no TR, and all 24 badges give TR 160
([TR](player-trainer-rating.md#how-you-earn-it)). Other Hoenn story
milestones do not raise TR. Rewards remain attached
to their original Hoenn interactions.

## Presentation

- Player-facing build and save identifiers use the name "Wayfarer".
- A ferry's gangway sailor names the ship's next stop.
- Canceling leaves the player at the current port with no state change.
- Hoenn entry treats the existing player as a visiting Trainer and adds no
  replacement introduction.
- Existing Emerald music, maps, dialogue, and encounter identity remain intact
  unless a Wayfarer rule changes them.

## Interactions

The HNS open-world traversal specification owns the S.S. Aqua maiden voyage
and the Kanto settlement network. The [S.S. ferries](ss-ferries.md) PRD owns
the routes between regions.

The Emerald open-world traversal specification remains authoritative inside
Hoenn. The Hoenn content port owns the adapted Birch rescue and campaign
content. The Hoenn entry specification owns first arrival and safe
destination handoffs.

Pokémon Centers, shops, the PC, party storage, the Bag, money, and player
identity remain shared. Hoenn events cannot read an HNS flag or variable merely
because the source games assigned both meanings to the same numeric value.

## Constraints

- The final ROM must be no larger than 32 MiB.
- Release builds must keep at least 512 KiB of unused ROM space during Hoenn
  development.
- Existing HNS map identifiers and persistent meanings cannot be renumbered.
- Map group and map numbers must remain representable by the existing warp
  format.
- Added persistent state and runtime buffers must fit the existing save,
  EWRAM, heap, and decompression limits.
- Every release build reports total ROM use and fails before exceeding its
  active ceiling.

## Playtesting

Automated acceptance is layered. Static and ROM tests own the gate matrix,
state isolation, one-time initialization, destination validity, and ticket
behavior. The `wayfarer-ss-ferries` and `wayfarer-hoenn-entry` SkyEmu journeys
board the ferries, arrive in Hoenn, and save and reload at Slateport Harbor.

Acceptance answers these questions:

- Does boarding require the S.S. Ticket without adding another story gate?
- Does arrival preserve Johto and Kanto progress?
- Does first-arrival initialization run exactly once?
- Can the player save, reload, heal, and black out safely in Hoenn?
- While the player is in Hoenn, does the Town Map show only Hoenn and does Fly
  exclude every HNS destination?
- On HNS maps before and after Kanto unlock, do the Town Map and Fly behave as
  in standalone HNS and exclude every Hoenn destination?
- Does Route 101 skip the Birch rescue for a visitor? Yes: the rescue plays
  only for Hoenn-origin players.
- Does the HNS Battle Frontier option stay unchanged?
- Does the build remain within the active ROM limit?

## References

- [Wayfarer runtime foundation specification](../specs/wayfarer-runtime-foundation.md)
- [Wayfarer Hoenn content port specification](../specs/wayfarer-hoenn-content-port.md)
- [Wayfarer Hoenn entry specification](../specs/wayfarer-hoenn-entry.md)
- [S.S. ferries](ss-ferries.md)
- [Emerald open-world regional traversal](../specs/emerald-open-world-region-traversal.md)
- [HNS open-world regional traversal](../specs/hns-open-world-region-traversal.md)
- [Wayfarer interregional League circuit](wayfarer-interregional-league-circuit.md)
- [Trainer Rating lifecycle](../specs/player-trainer-rating.md#trainer-rating-lifecycle)
- [Badge-free HM field use](../specs/hm-field-use.md)
- [Native HM catch windows](../specs/native-hm-catch-windows.md)
