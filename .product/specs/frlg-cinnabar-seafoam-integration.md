# Cinnabar and Seafoam coastal integration

PRD: [FRLG Cinnabar, Seafoam Islands, and coastal routes port](../prds/frlg-cinnabar-seafoam-port.md)
Implemented: Yes

## Scope

Integrate FRLG Cinnabar, Seafoam, and Routes 19–21 with Wayfarer's selected
Kanto towns, state banks, travel services, encounters, and Trainer systems. The town, cave, and
[route](frlg-kanto-coastal-routes-port.md) specifications own local gameplay.
This specification does not implement the unrelated Kanto story branch or
Sevii campaign.

## Behavior

### Map selection and coastal boundaries

Enable the thirteen Cinnabar maps, five Seafoam floor maps, and four FRLG
coastal route maps, plus Seafoam's two stopped-current layouts, for
`POKEMON_WAYFARER` only. Include their required FRLG primary and secondary
tilesets, object graphics, door effects,
music, scripts, layouts, events, and wild encounters. The selected catalog
must have unique map IDs and complete warp, connection, and heal references.
The HNS island, HNS Center, HNS Seafoam 1F/B1F, Gym, Secret Cave,
HNS Routes 19–21 and the HNS Route 19 Kyogre Cave are not in the Wayfarer catalog
(see [HNS map retirement](frlg-cinnabar-seafoam-hns-retirement.md)). The only playable route set is the complete FRLG route
events and encounter bindings; there is no parallel navigation-only route.
Do not change standalone HNS or FRLG selection.
The HNS Fuchsia Route 19 Gate is not in the Wayfarer catalog, so nothing
references the removed route. Fuchsia connects directly
to the selected FRLG Route 19 exterior.

Use the FRLG Route 19, Route 20, Route 21 North, and Route 21 South layouts
and full route content. Route 19 connects Fuchsia to Route 20; Route 20 connects
Route 19 to FRLG Cinnabar and has two Seafoam 1F doors, each returning to its
corresponding coast side. Route 21 South connects Cinnabar to Route 21 North,
which connects to Pallet. Both Cinnabar connections reciprocate the town's
east and north edges. Resolve offsets against the selected Fuchsia and Pallet
layouts; source FRLG offsets alone do not prove a correct HNS-town seam.

Inspect all six route and town boundaries, both Seafoam door sites, adjacent
shoreline tiles, elevations, collisions, Surf launch/landing points, and camera
seams in Porymap. Author any static tile, collision, or elevation correction
there. Never byte-patch `map.bin`. Validate walking and Surf transitions in
both directions in an emulator, including repeated crossings and save/reload.
No story, badge, HM item, Blaine, or Articuno flag may close the only
Pallet-to-Cinnabar native-Surf path or strand a player inside Seafoam.

Run FRLG Route 20's Seafoam reset behavior on the selected Route 20
transition without losing its time-of-day encounter setup. On reentering Route
20, reset the unsolved B3F boulder chain to its 1F starts and the unsolved B4F
chain to its B3F starts, using the new Wayfarer flag identities; do not reset a
chain whose current is already stopped. The FRLG Seafoam signs stay; there is no
HNS Seafoam Gym sign or Blaine text, and no HNS Route 19
Kingler blockade or Blaine-dependent dialogue on the path.
Hoenn Marine Cave's Kyogre capture is reachable; the HNS Route 19
Cave provides no duplicate or orphaned warp.

### Saved state and rewards

Every selected FRLG script, object flag, and variable, including route Trainers, hidden items, the Route 21/Pallet
boundary actor, and Route 20's transition reset, has Wayfarer persistence. Disjoint persistence exists for Mansion switches/items,
the Secret Key, Gym quiz doors, Blaine victory and TM, Lab trades, tutor and
fossil processing, Seafoam boulders/currents/items, and Articuno. Map one-time Trainer defeat state into the selected Wayfarer
trainer system. Reuse an existing Wayfarer identity only when it denotes the
same reward or encounter. Do not use raw FRLG constants that resolve to zero
or numeric slots already owned by HNS or Emerald. New-game initialization and
save validation must recognize each selected state and leave other regional
adventures unchanged.

Blaine's single initial award sets Kanto badge 15 and the existing global
badge/TR contribution once. The consumers of
`FLAG_DEFEATED_CINNABAR_ISLAND_GYM`, `FLAG_BADGE15_GET`, HNS Seafoam actor
flags, Route 19 blockers and dialogue, HNS route references,
Viridian Gym's Blaine callback, and Gym guide/statue state are consistent. No second Blaine
badge battle or reward remains reachable; his one repeat battle is the day's
[Gym rematch](gym-leader-rematches.md), for prize money only.
Kanto roamer adjacency, rematch entries, battle
environment routing, and native-HM coverage use the FRLG coastal maps.
`HEAL_LOCATION_CINNABAR_ISLAND` is the FRLG Center, and the region
map, Fly, whiteout, and respawn records use its map IDs and coordinates.
Arriving before visiting the Center must not create an invalid recovery point.

### Blue and Viridian

No Cinnabar script sets `FLAG_HIDE_VIRIDIAN_BLUE`, and no dialogue refers to a Cinnabar meeting, an eruption, or a fifteen-badge prerequisite. Giovanni owns the Viridian Gym and the Earth Badge and Blue is absent from Viridian (see the [Viridian finale](frlg-kanto-viridian-finale.md)). Blue's Dojo unlock follows the first committed Indigo victory independently of Giovanni (see the [Leagues](../prds/leagues.md) design and [runtime contract](leagues.md)); Leagues picks the strongest willing trainers by league score rather than guaranteeing Blue as an Indigo finalist. Giovanni's and Blue's battles follow the [notable trainers](notable-trainers.md) design; Blue gains no badge.

### Encounters, services, and release budget

The Kanto encounter manifest and day/night source bindings cover the
selected four coastal route maps, Cinnabar, and five Seafoam maps, preserving
the regional ecology and native Surf availability (see [Wild encounters v2](../prds/wild-encounters-v2.md)). Rod-source contracts name `MAP_CINNABAR_ISLAND`. The 32 FRLG route Trainer objects,
including two shared-identity double-battle pairs, and Mansion and Gym
Trainers, including Blaine, are registered in Wayfarer's scaling, defeat, rematch, and
badge systems. Keep route encounter methods and one-time items attached to
the selected playable maps, without duplicate HNS route content.

The release build meets its ROM free-space reserve with the four
routes, town, five-floor cave, puzzle, services, and rewards in place.

### Acceptance

1. Generate the Wayfarer catalog and content audits with no unavailable map,
   warp, connection, heal, state, Trainer, or encounter reference. Standalone
   HNS and FRLG catalogs remain valid. The final catalog has one playable
   route set and no orphaned HNS or navigation-only route payload, including
   Fuchsia gate and Route 19 Cave warps.
2. Traverse Pallet ↔ Route 21 North ↔ Route 21 South ↔ Cinnabar and
   Cinnabar ↔ Route 20 ↔ both Seafoam entrances ↔ Route 19 ↔ Fuchsia,
   by normal field movement and native Surf.
   Check shoreline, camera, music, collision, and return landing points.
   Leaving either Seafoam door resets each unfinished boulder path but leaves
   stopped currents solved; Route 20 still sets time-based encounters and its
   signs do not advertise a Seafoam Gym. Verify route Trainers, NPCs, hidden
   items, and encounter methods under the companion route specification.
3. Verify one Blaine badge/TM path, one Articuno encounter, no Seafoam or
   Dojo Blaine reward, no Seafoam Groudon, and Hoenn Terra Cave's Groudon
   encounter unaffected.
4. Save and reload during Mansion switches, Gym quiz progress, Lab revival,
   Seafoam current progress, Articuno's run/teleport reentry behavior,
   and deferred item delivery. Verify Fly, whiteout,
   Center healing, and the Mart.
5. Visit Viridian before and after Cinnabar and after Blaine; Giovanni holds the Gym and no dialogue mentions a Cinnabar meeting.
6. The release ROM meets its reserve.

## References

- [Current Wayfarer map selector](../../game/tools/mapjson/mapjson.cpp)
- [FRLG Route 19](../../game/data/maps/Route19_Frlg/map.json)
- [FRLG Route 20](../../game/data/maps/Route20_Frlg/map.json)
- [FRLG Route 21 North](../../game/data/maps/Route21_North_Frlg/map.json)
- [FRLG Route 21 South](../../game/data/maps/Route21_South_Frlg/map.json)
- [Cinnabar FRLG](../../game/data/maps/CinnabarIsland_Frlg/map.json)
- [Seafoam FRLG 1F](../../game/data/maps/SeafoamIslands_1F_Frlg/map.json)
- [Map editing rule](../../AGENTS.md)
