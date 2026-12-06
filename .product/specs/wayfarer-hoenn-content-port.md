# Wayfarer Hoenn content port

For Wayfarer, native-utility Pokémon follow [Native HM catch windows](native-hm-catch-windows.md).
Regional routes, field-use authorization, scaling and unrelated mechanics are as
below; standalone builds keep their own contract.

PRD: [Wayfarer Hoenn integration](../prds/wayfarer-hoenn-integration.md)
Implemented: Yes

## Scope

The [regional start choice](wayfarer-regional-start-choice.md) defines
the native Hoenn exception to the visitor-only opening below, including truck
content and first-starter acquisition.

This specification defines the Hoenn content included in Wayfarer and the rules
for making that content work with the HNS engine. It covers maps, NPCs, items,
Trainers, wild encounters, Gyms, the Emerald main story, the Pokémon League,
and content-completeness validation.

The runtime foundation owns map generation, persistent storage, regional state
isolation, and the ROM budget. This specification owns the adapted Birch
rescue and Hoenn campaign. The Hoenn entry specification owns the first
interregional arrival and safe harbor handoff. The implemented
Emerald open-world traversal specification remains authoritative for Hoenn's
opening settlement network.

## Behavior

### Required Hoenn content

Wayfarer includes the Emerald versions of the following content:

- all maps, layouts, connections, warps, tilesets, map scripts, and map events
  needed to traverse Hoenn and complete its main campaign;
- all ordinary towns and cities, including their accessible interiors;
- the routes, caves, sea routes, hideouts, dungeons, and League maps used by
  the main campaign;
- map NPCs, dialogue, shops, Pokémon Centers, Marts, item balls, hidden items,
  gifts, and in-game trades on those maps;
- regular trainers, rivals, Team Aqua and Team Magma battles, Gym Leaders,
  Elite Four members, and the Champion;
- authored land, water, Rock Smash, and fishing populations; and
- the Emerald main story from the adapted Route 101 opening through the Hoenn
  Hall of Fame.

Every included map uses its Emerald layout, tilesets, music, weather, object
events, scripts, and connections unless this specification, the Wayfarer entry
specification, or the existing Emerald traversal specification names a change.

The generated port also owns source-scoped symbol rewrites required by the
union build. In particular, every included Hoenn use of Emerald's shared
`VAR_STARTER_MON` resolves to the dedicated Hoenn starter choice defined by
this specification. The rewrite must not change HNS consumers or the
standalone Emerald build. The content audit enumerates every source occurrence
and fails if an included Wayfarer Hoenn consumer retains the raw shared symbol.

### Content manifest

A generated Wayfarer Hoenn manifest is the completeness authority. For every
Hoenn map it records:

- map group, map number, layout, primary and secondary tileset;
- map script and event-table presence;
- warp and connection targets;
- object, coordinate, background, and warp event counts;
- heal and Fly destinations where applicable;
- referenced Trainer IDs;
- available wild encounter methods; and
- whether the map is required, optional, or intentionally excluded.

No required entry may be omitted silently. A missing required asset, script,
Trainer, encounter profile, map target, or persistent constant fails the
content audit. Every intentional exclusion appears in the manifest with its
reason and the specification that owns the decision.

### NPCs, items, shops, and interactions

Hoenn NPCs retain their Emerald dialogue, movement, graphics, schedules, gifts,
shops, trades, and ordinary interaction behavior unless another approved
Wayfarer rule requires an adaptation.

Every one-time interaction commits its reward and persistent state together:

- An item ball or hidden item disappears only after the item is delivered.
- A gift remains available when the party and storage cannot accept it.
- A full Bag leaves an item reward available to retry.
- A one-time trade cannot be repeated after its result is saved.
- An NPC hidden by story progression remains hidden after travel, save and
  reload, blackout, and another region's League completion.

Shops use the HNS Bag and money systems. Pokémon Centers use the shared party
and storage systems. Entering a Hoenn facility cannot replace the player,
Pokédex, Bag, party, storage, money, options, or play time.

### Trainer registry

Existing HNS Trainer IDs remain unchanged. Every Hoenn Trainer referenced by an
included map or script receives a stable, noncolliding Wayfarer Trainer ID. A
generated mapping rewrites or resolves every Hoenn Trainer reference to that
ID. Ordinary IDs remain below the runtime foundation's partner boundary at
2,048, while partner Trainer IDs begin at that boundary.

Trainer records follow these rules:

- Regular trainers, rivals, and team encounters match the Emerald-authored
  species, levels, moves, held items, AI, party size, battle type, and
  double-battle behavior in source data. Regular trainers and Gym members then
  apply [Trainer-party scaling](trainer-party-scaling.md) at battle creation;
  rivals and bosses remain excluded. Initial Gym Leader badge battles use the
  separate [Gym Leader scaling](gym-leader-scaling.md): singles Gym Leaders use
  their own TR, grown from world progress, and a six-slot roster; source
  Emerald parties are provenance, not mandatory opening teams. Tate and Liza
  are one notable duo that keeps its double battle and badge and stays out of
  league lineups. Hoenn League battles come from the [Leagues](leagues.md)
  saved event lineup. Species, party sizes, moves, items, abilities, and AI
  remain authored.
- Other than an initial Gym Leader badge battle enrolled in the Gym Leader
  scaling specification, the same authored party is selected regardless of the
    player's TR or HNS difficulty option.
- Regular trainer object coordinates, movement types, trainer types, and sight
  ranges remain unchanged.
- A traversal change may move a scripted story actor, but it cannot silently
  move or shorten the sight range of a regular trainer.
- Defeat state uses the dedicated Wayfarer Trainer bitset rather than a flag
  calculated from the global Trainer ID.
- Defeating a Hoenn Trainer cannot mark an HNS Trainer defeated, and the reverse
  is also forbidden.
- Saving and reloading preserves each defeat result.

Rematches are included only where the required campaign or an already
compatible Emerald interaction uses them. Full Match Call compatibility is an
optional system and does not block the required Hoenn campaign milestone.

### Wild encounters

Each included Hoenn map receives Wayfarer encounter profiles for every method
authored for that map in Emerald:

- land;
- water;
- Rock Smash;
- Old Rod;
- Good Rod; and
- Super Rod.

The source species, slot ordering, method weights, and encounter rates remain
the Emerald values. Profile generation targets Wayfarer explicitly. A profile
must not disappear merely because its original label belonged to the Emerald
build.

Ordinary wild Pokémon pass through the existing HNS TR level projection. The
interregional League circuit owns the Wayfarer TR inputs:
Hoenn badges contribute to the global badge total, and the Hoenn League
provides the final circuit milestone. Other Hoenn story variables do not add
TR inputs. The effective population exposed to normal encounters is also
exposed to systems such as DexNav and Pokédex area data when those systems
already consume ordinary encounter profiles.

The following encounters retain their authored level and do not enter ordinary
wild scaling unless a specification says otherwise:

- gifts and starters;
- static and scripted encounters;
- legendary encounters;
- hidden encounters;
- roaming encounters; and
- battle-facility or other special populations.

Tests must cover at least one Hoenn profile for every encounter method at
several TR values, including the minimum and maximum production TR.
The population before level projection must match Emerald exactly.

### Native utility learnsets

Wayfarer builds the native utility learnsets of
[Native HM catch windows](native-hm-catch-windows.md) for the HNS and Hoenn
rosters together, and does not apply the standalone HNS rule that suppresses
Hoenn rows when `IS_HNS` is selected.

- HNS utility additions are available to their Johto and Kanto encounter
  populations, and Hoenn utility additions to Hoenn encounter populations.
- Duplicate additions for the same species, move, and level are emitted
  once.
- Standalone HNS and Emerald builds keep their own regional rows.

Any player who enters Hoenn without first catching a Johto utility user
must be able to obtain the Hoenn-native users required by the Emerald traversal
specification. Encounter, learnset, and traversal tests must prove that the
required users are available from Hoenn encounters and can satisfy Route 118
and eastern-sea traversal without relying on a Pokémon transferred from another
region. This proof does not require a SkyEmu capture-and-traversal journey.

### Existing open-world progression

The implemented Emerald open-world regional traversal specification applies to
Wayfarer Hoenn maps. Its public Route 104 ferry, road lanes, Mt. Chimney states,
Route 111 survey, Route 120 Kecleon transaction, native Surf crossings, and
early-arrival rules remain unchanged unless the Wayfarer entry specification
defines a cross-region addition.

Using an open travel lane does not complete its attached Emerald story. A
player may visit the opening-network settlements first, return to Route 101,
and complete every preserved story afterward. Each original battle, item,
dialogue, and aftermath remains available once.

Sootopolis stays outside the opening settlement network. Its Dive entrance,
weather crisis, Cave of Origin scenes, Gym, and related rewards retain their
late-game Hoenn progression.

### Adapted Hoenn opening

Birch's Route 101 rescue plays only for Hoenn-origin players; see
the [Hoenn story beats specification](hoenn-independent-story-beats.md). A
visitor's first Hoenn arrival marks the rescue done, so Route 101 has no
trigger, and Birch waits in his lab. At the first talk he thanks the visitor,
hands over a Pokédex if they have none, upgrades it to National and rates it,
with no starter and no gift.

`VAR_HOENN_STARTER_CHOICE` starts at `HOENN_STARTER_CHOICE_NONE` and stays there
for a visitor. `FLAG_HOENN_STARTER_RECEIVED` stays unset. Neither value reads or
writes the HNS starter variable or changes Silver's party selection.

Every included Hoenn consumer of Emerald's shared `VAR_STARTER_MON` resolves to
`VAR_HOENN_STARTER_CHOICE` through a Hoenn-source-scoped rewrite. Standalone
Emerald and all HNS consumers retain their original symbol and behavior. The
content audit fails if an included Hoenn consumer keeps the raw shared symbol.

Brendan and May are for Hoenn-origin players. A visitor's forced encounters on
Route 104 and in Rustboro City leave the player in control, and the rival is
absent from Route 103, Rustboro City and Lilycove City. Route 110, Route 119 and
Lavaridge Town give a visitor the Itemfinder, HM Fly and the Go-Goggles in short
scenes with no battle. The Mauville Game Corner girl does not offer a visitor
her starter Doll. A Hoenn-origin player gets the rival's number from their
scenes: Brendan or May is then on the Pokégear, their calls follow Hoenn's
story, and they ring once, 250 steps after the Space Center battle, outdoors,
to tell the player about Rayquaza. A visitor never gets the number, so never
gets the calls. See the
[Hoenn story beats specification](hoenn-independent-story-beats.md#brendan-and-may).

Wayfarer does not run Emerald's moving-truck arrival, bedroom setup, clock
setup, player creation, naming, initial money, initial Bag, initial party,
initial PC, or initial Pokédex sequence. Hoenn scripts instead use the visitor
baseline prepared for the adapted rescue. Brendan or May remains the local
rival according to the normal player-gender relationship without replacing the
Wayfarer player, family, home, or Trainer identity.

### Main campaign and regional progression

The Emerald main campaign remains completable in its intended order after the
adapted Wayfarer introduction, including:

- Norman and Wally's Petalburg events;
- the Devon, Peeko, Letter, and delivery sequences;
- Team Aqua and Team Magma encounters and hideouts;
- rival and Steven encounters;
- Mt. Chimney, the Weather Institute, Mt. Pyre, and the submarine sequence;
- Mossdeep, Seafloor Cavern, the weather crisis, and the Cave of Origin;
- all eight Hoenn Gyms;
- Victory Road, the Elite Four, the Champion, and the Hall of Fame.

The Devon errands don't follow the Gyms. The Rustboro theft starts at its
street scene with no badge, and Steven and Stern each take a delivery only
from a player who holds its item, in either order. After the harbor scene,
Stern takes the Parts at the harbor. The
[Hoenn independent story beats](hoenn-independent-story-beats.md) specification
holds the rules.

The central villain story follows the
[Hoenn independent story beats](hoenn-independent-story-beats.md), not Emerald's
badge order. Mt. Pyre's theft waits for Mt. Chimney. After Magma Hideout, the
submarine pursuit and the Mossdeep story are sibling branches. The Mind Badge
awards only the badge: the Space Center invasion arms on entering Mossdeep once
the player holds it and Groudon is awake. Matt's escape scene empties Aqua
Hideout. Seafloor Cavern opens once Aqua has escaped and the player has Steven's
Dive.

Hoenn story scripts use only Hoenn variables and flags for Hoenn progress. A
Johto or Kanto badge, Champion result, global game-clear flag, Trainer defeat,
item event, or NPC state cannot satisfy a Hoenn campaign check by numeric
coincidence.

Hoenn has eight badge results. Gym scripts award and check the corresponding
Hoenn badge. No Hoenn story check counts badges: Norman battles once Wally's
catching tutorial is done, with no badge. Entering the Hoenn League instead uses the global twenty-four-badge
circuit and requires the shared Indigo and Sevii Masters Challenge wins. Trainer
cards or badge displays that show regional progress identify the region. The
separate circuit summary shows the global total and stage results.

The [circuit contract](wayfarer-interregional-league-circuit.md) requires
all eight Hoenn badges to remain obtainable with no league wins while
preserving coherent regional quests, including Juan's weather storyline.
The [Wattson placement helper](../../game/data/maps/MauvilleCity_Gym/scripts.inc)
runs on entering Mauville City and his Gym. He steps outside once the Dynamo
Badge is won and TM Shock Wave taken, and returns for good once TM Thunderbolt
is claimed. Norman plays no part, and the order of badges does not matter.
Per-leader TR changes singles Gym strength
without adding a league-win prerequisite or changing badge ownership.

Hoenn badges alter Wayfarer TR through the global badge total.
Other Hoenn story milestones do not. HNS field-move rules remain active in
Hoenn. Story checks that deliberately require a Hoenn badge still use the
Hoenn badge, but ordinary field-move execution does not restore Emerald's
badge or HM-item ownership requirements.

Dive in Hoenn and Whirlpool in HNS remain separate usable field moves. Wayfarer
uses the following machine and permission contract:

- HM08 remains the Whirlpool machine used by HNS content.
- Wayfarer adds HM09 as the Dive machine.
- Steven's Mossdeep event grants HM09 instead of attempting to replace HM08.
- The HM09 item teaches Dive and appears as `HM09` in the TM and HM pocket.
- A successful HM09 delivery sets a dedicated Hoenn Dive authorization.
- If the player already owns HM09 while the authorization is missing, Steven's
  interaction reconciles the authorization without granting a duplicate.
- If HM09 cannot be delivered, Steven's reward and authorization remain
  available to retry.
- Using Dive on a Hoenn dive spot requires both a valid Dive user under HNS
  field-move rules and the Hoenn Dive authorization.
- Using Dive on an HNS map retains that map set's existing HNS permission rule.
- Whirlpool continues to use HM08, Whirlpool-compatible users, and the existing
  HNS field action.

Wayfarer has a build-specific nine-machine registry. Its machine enumeration
retains the complete HNS HM01 through HM08 sequence, including Whirlpool as
HM08, then appends Dive as HM09. The generated constants and tables satisfy all
of the following:

- `NUM_HIDDEN_MACHINES` is 9 in Wayfarer.
- `ITEM_HM_WHIRLPOOL` resolves to HM08 and `ITEM_HM_DIVE` resolves to the
  distinct HM09 item rather than `ITEM_NONE`.
- The item-to-move and move-to-item mappings resolve HM08 to Whirlpool and HM09
  to Dive.
- TM and HM indexing, compatibility generation, item metadata, Bag sorting and
  display, teaching, and `IsMoveHM` recognize both entries.
- Any range checks or storage sized from the machine count include HM09 without
  changing the identities of HM01 through HM08.

Standalone HNS retains its eight-machine registry ending in HM08 Whirlpool.
Standalone Emerald retains its eight-machine registry ending in HM08 Dive.

Wayfarer replaces the global Dive-unlocked preflight with a map-aware dispatch
before either diving or resurfacing starts. Every Dive caller, including the
automatic step trigger, uses that dispatch:

- On a Hoenn surface or underwater map, the preflight checks the dedicated
  Hoenn Dive authorization and does not check `FLAG_BADGE07_GET`.
- On an HNS surface or underwater map, the preflight checks the existing HNS
  Badge 7 rule and does not check the Hoenn authorization.
- A map outside those registered contexts cannot inherit permission from
  either state.

No Wayfarer path may call a global HNS Badge 7 predicate before this regional
dispatch. The same result governs both directions and is combined with the
valid-user requirement before either field effect begins.

No HNS badge, global game-clear result, HM08 ownership, or Whirlpool user can
authorize Dive in Hoenn. HM09 ownership and Hoenn Dive authorization cannot
authorize Whirlpool. Standalone Emerald continues to present Dive as HM08, and
standalone HNS continues to present Whirlpool as HM08.

### Hoenn League and game clear

Hoenn is a [Leagues](leagues.md) league: it calls by
[invitation](leagues.md#invitations) and fields a league-score lineup;
[Notable trainers](notable-trainers.md) owns their TR and teams.
Hoenn-specific Champion/game-clear ownership and local cleanup apply.
Completion owns this league's result and regional effects, independently
of who was selected.

Completing it must:

1. record the Hoenn Hall of Fame entry;
2. set Hoenn Champion state;
3. run only the Hoenn League and story cleanup;
4. preserve Kanto, Johto, Indigo, and Masters Challenge state;
5. show the Hall of Fame presentation, with no credits; and
6. return the player to Ever Grande City outside the Pokémon League, a valid Hoenn location without creating an implicit
   route to Johto or Kanto.

Completing Indigo or the Masters Challenge before Hoenn cannot reveal Hoenn
postgame NPCs, ferries, gifts, or encounters that require the Hoenn Champion
result. Completing Hoenn cannot repeat or erase another circuit stage's
rewards.

### Optional Emerald systems

Battle Frontier, Contests, Secret Bases, Match Call, television events,
multiplayer features, event islands, Safari extensions, and other optional
Emerald systems are included when they already function safely in Wayfarer.
They are not required for acceptance of the first complete Hoenn campaign.

The content manifest reports each optional system as one of:

- compatible and included;
- included with a named limitation;
- excluded from the first milestone; or
- deferred to another specification.

An optional system cannot corrupt shared or regional state even when it is
excluded from acceptance.

Current status:

- **Battle Frontier**, the Battle Tents and Trainer Hill are included. They
  share one facility state with HNS, so a challenge or reward counts once.
- **Match Call** is included for Hoenn's phone trainers, Scott, and Brendan or
  May. Wally's and Roxanne's Emerald calls stay off: Roxanne's number comes
  from notable friendship instead. Wattson's Emerald rematch row never lists.

### Validation

Static and automated validation must prove all of the following:

1. Every required Hoenn map and asset appears in the generated manifest.
2. Every warp and connection resolves and every required interior can be
   entered and exited.
3. Every reachable Hoenn flag and variable is valid in the Wayfarer namespace.
4. A visitor's Route 101 has no Birch rescue, and Birch's first lab talk thanks
   them and rates their Pokédex with no starter.
5. Hoenn starter choice and delivery remain separate from each other and from
   the HNS starter. Cancel, leave-with-Birch, successful delivery, and failed
   delivery preserve their specified states.
6. The adapted opening skips Emerald's replacement-player initialization and
   preserves the Wayfarer player, family, home, clock, party, Bag, money,
   Pokédex, storage, options, and Trainer ID.
7. Every Trainer reference resolves to the expected authored source party and a
   distinct defeat bit. Non-League Hoenn source parties other than enrolled
   initial Gym Leader rosters match Emerald. Hoenn League parties come from the
   saved event lineup and its resolved rosters; original Emerald parties serve
   as provenance references. Eligible regular trainer battle parties apply the
   separate Trainer-party projection; initial Gym Leader badge battles follow
   the Gym Leader scaling specification.
8. Every ordinary HNS and Hoenn Trainer remains below ID 2,048, every partner
   Trainer remains at or above 2,048, and partner battles resolve correctly.
9. Global difficulty does not change ordinary Hoenn source roster selection.
   TR transforms eligible regular trainer and Gym member battle parties
   under the Trainer-party scaling specification. Enrolled initial Gym Leader
   badge battles follow the separate Gym Leader scaling specification. Leader
   rematches follow the notable model
   through the [every-battle rule](notable-trainers.md#trainer-rating).
10. Every authored ordinary wild profile exists in Wayfarer, preserves its
   source population, and uses HNS level projection.
11. HNS and Hoenn native utility schedules are both present, and Hoenn-sourced
   users satisfy the traversal coverage without a Johto capture.
12. Item balls, hidden items, gifts, trades, Trainer defeats, NPC visibility,
   and story scenes persist through save and reload.
13. The Wayfarer registry reports nine HMs; forward and reverse lookups map HM08
    to Whirlpool and HM09 to Dive; both moves pass `IsMoveHM`; Steven grants
    HM09 atomically; and standalone HNS and Emerald retain their eight-HM
    mappings.
14. With a valid Dive user present, the map-aware Dive preflight passes this
    matrix for both diving and resurfacing:

    | Map context | HNS Badge 7 | Hoenn authorization | Result |
    | --- | --- | --- | --- |
    | HNS | unset | unset | denied |
    | HNS | unset | set | denied |
    | HNS | set | unset | allowed |
    | HNS | set | set | allowed |
    | Hoenn | unset | unset | denied |
    | Hoenn | unset | set | allowed |
    | Hoenn | set | unset | denied |
    | Hoenn | set | set | allowed |

15. Each Hoenn Gym awards the correct regional badge; Hoenn-local story checks
        use Hoenn badges; and entering a league and TR use the global badge
    total.
16. Sootopolis remains unavailable until Hoenn Dive authorization and its
    original late-game progression are satisfied.
17. Opening-network topology and representative runtime map loads remain
    compatible with the preserved Emerald campaign content through the Hoenn
    Hall of Fame.
18. Regional-state tests exercise League completion permutations without
    driving every regional campaign from beginning to end.
19. The complete required content passes the runtime foundation's ROM and
    memory gates.

SkyEmu acceptance is deliberately limited to the focused
`wayfarer-hoenn-map-load` journey. It must load an outdoor and indoor Hoenn map
through normal transitions, load representative campaign maps from each Hoenn
traversal class, and preserve one representative Hoenn dungeon location through
a real save and reload. It must not script the full campaign, every Gym and team
event, every regional League order, or a start-to-finish Hall of Fame run.

The generated manifest and static audits own exhaustive content and topology
coverage. Focused Python and ROM tests own regional state, progression, Trainer,
encounter, HM, save, and isolation behavior. A full campaign playthrough may be
performed informally, but it is not a required CI, release, or manual acceptance
test.

## References

- [Wayfarer runtime foundation](wayfarer-runtime-foundation.md)
- [Wayfarer Hoenn entry](wayfarer-hoenn-entry.md)
- [Emerald open-world regional traversal](emerald-open-world-region-traversal.md)
- [Wayfarer interregional League circuit](wayfarer-interregional-league-circuit.md)
- [Gym Leader scaling](gym-leader-scaling.md)
- [Trainer Rating lifecycle](player-trainer-rating.md#trainer-rating-lifecycle)
- [HM field use](hm-field-use.md)
- [Native HM catch windows](native-hm-catch-windows.md)
