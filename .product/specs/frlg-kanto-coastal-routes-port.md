# FRLG Kanto coastal routes port

PRD: [FRLG Cinnabar, Seafoam Islands, and coastal routes port](../prds/frlg-cinnabar-seafoam-port.md)
Implemented: Yes

Wayfarer includes the complete FRLG Route 19, Route 20, Route 21 North, and Route 21 South
content. The
[coastal integration specification](frlg-cinnabar-seafoam-integration.md)
owns links to Cinnabar, Seafoam, Fuchsia, and Pallet, shared state allocation,
and the release budget.

## Selected maps and traversal

The four FRLG route layouts, tilesets, music, events, and scripts are Wayfarer's maps under `MAP_ROUTE19`, `MAP_ROUTE20`, `MAP_ROUTE21_NORTH`, and
`MAP_ROUTE21_SOUTH`. Wayfarer-specific variants may adapt source events and
layouts while retaining these final logical map IDs. Route 19 runs from
Fuchsia to Route 20. Route 20 runs from Route 19
to Cinnabar and has both Seafoam 1F entrances. Route 21 South and North form
one uninterrupted Cinnabar-to-Pallet route. The source FRLG maps and
standalone HNS maps are unchanged. The Wayfarer catalog has one playable version of each route
section, with no second HNS or navigation-only path that duplicates
Trainers, items, or encounters.

Fuchsia and Pallet remain Wayfarer's selected HNS towns. Their
boundaries with the adjacent FRLG routes are authored in Porymap, with shoreline tiles,
elevation, collision, Surf launch and landing points, and camera previews fixed there. The Route 19/Fuchsia, Route 19/20, Route 20/Cinnabar, Route 21
South/Cinnabar, Route 21 South/North, and Route 21 North/Pallet connections work in
both directions, including saving and reloading near each seam. Mixed primary
or secondary tilesets must not corrupt the entering frame or its outgoing
preview. Preserve the approved native-Surf access from Pallet to Cinnabar
without a badge, HM item, or story victory.

Apply Wayfarer's existing native-Surf field-use rule to all selected coastal
water, including Routes 19 and 20; no route-specific badge or HM-item check
may be introduced. The Pallet-to-Cinnabar Route 21 crossing remains the
required settlement access path.

There is no HNS Route 19 Kingler blockade or dialogue that treats
Blaine's defeat as the condition for opening the Fuchsia coast. No FRLG route
Trainer or NPC may close the only open-world route. Ordinary sight-based
Trainer battles remain possible. Route 20's Seafoam entrances stay usable
from both sides independently of Mansion, Gym, or Articuno progress.

Do not add a Route 19 warp to `Route19_UnusedHouse_Frlg`: its source map has
no entrance, objects, or reward. The HNS Route 19 Cave entrance and
its Kyogre encounter are not in Wayfarer. Hoenn's Marine Cave remains
the later Kyogre capture site under the Hoenn story contract; the route port
must not create a second capture or leave a reachable orphan cave. Standalone
HNS retains its cave and encounter.
The HNS Fuchsia Route 19 Gate is not in the Wayfarer
catalog. The selected Fuchsia
exterior connects directly to FRLG Route 19.

## Objects, Trainers, and items

Carry the FRLG route object and background-event content, adapting source
references to the selected Wayfarer maps. The source roster contains twelve
Trainer objects on Route 19, ten on Route 20, five on Route 21 North, and five
on Route 21 South. Route 19's Lia/Luc and Route 21 North's Lil/Ian are paired
double battles: either sibling starts the pair's shared battle and defeat
identity, including its authored two-Pokémon party requirement and rematch path.
Do not register each sibling as a separate victory or reward. Retain the other
Trainers' authored party identities, approach geometry, sight ranges, intro and
post-battle dialogue, and one-time defeat state. Map their parties through
Wayfarer's Trainer Rating (TR) scaling and trainer defeat systems. Preserve
source rematches where supported by Wayfarer's rematch rules; do not create a
second battle identity for an HNS counterpart.

Retain Route 20's Camper and two Seafoam signs, Route 19's route sign, Route
20's hidden Stardust, and Route 21 North's hidden Pearl. Each hidden item has
one collision-safe placement and a persistent one-time receipt. Adapt Route
21 North's off-map Pallet NPC clone to the selected HNS Pallet actor if that
actor can safely be shared; otherwise render one equivalent actor at the
boundary without duplicating an interaction or leaving an invalid FRLG Pallet
reference. Preserve any other source object needed for the authored route
presentation. Remove lines that refer to a Seafoam Gym, Cinnabar eruption,
forced Bill trip, or another event absent from the selected coast.

Route 20 runs FRLG's Seafoam boulder reset on every map transition into the
route, including from either Seafoam entrance, Cinnabar, or Route 19. Restart
only unfinished B3F and B4F boulder chains and leave each stopped current
solved. Compose this with Wayfarer's route time-of-day wild setup. The
[Seafoam specification](frlg-seafoam-islands-port.md) owns the boulder and
current behavior inside the cave.

Every selected object flag, hidden-item flag, Trainer ID, rematch
entry, map script, and referenced text has Wayfarer state where raw FRLG IDs are zero, collide with HNS/Emerald, or denote
a different event. Preserve the same encounter or reward identity only when
it truly represents the same one-time result. Standalone FRLG and HNS retain
their original flags and scripts.

Non-map consumers use the FRLG route IDs: rematch
entries do not target HNS Route 20, and Kanto roamer
adjacency uses the selected FRLG Route 19, Route 20, and both Route 21
sections. Native-HM coverage fixtures and battle-environment records
name the FRLG route IDs. Standalone HNS behavior is unchanged.

## Ordinary wild encounters

Wild encounters for the four route maps are authored in `game/src/data/wild_encounters_v2/kanto.json` (see [Wild encounters v2](../prds/wild-encounters-v2.md)), each with a separate map identity and complete day/night source binding under `MAP_ROUTE19`, `MAP_ROUTE20`, `MAP_ROUTE21_NORTH`, and `MAP_ROUTE21_SOUTH`, with Wayfarer's Standard Rod and TR rules. Standalone HNS rows are unchanged. No encounter header in the
Wayfarer release points to a route that is absent or unreachable.

## Acceptance

1. Generate the Wayfarer catalog and Kanto encounter audit with four selected
   route map identities, 32 regular route trainer objects, source-equivalent
   non-Trainer objects, and no duplicate active HNS route content. Route 19
   Cave and the disconnected FRLG unused house are not Wayfarer destinations;
   Hoenn Marine Cave's Kyogre encounter remains reachable through its owner.
   Standalone FRLG and HNS catalogs keep their own routes.
2. From Fuchsia, travel Route 19 → Route 20 → Cinnabar and back. From Pallet,
   travel Route 21 North → South → Cinnabar and back. Cross every seam while
   Surfing and check camera preview, graphics, music, collision, native-Surf
   launch and landing, save/reload, and Fly or whiteout recovery at Cinnabar.
3. Challenge every route Trainer by sight and by direct talk where possible.
   Trigger both paired double battles from either sibling, with enough and
   too few usable Pokémon. Verify scaling, shared defeat persistence,
   after-battle dialogue, supported rematches, and no HNS counterpart or
   Kingler blockade on the selected path.
   Talk to the Camper and read the signs; collect Stardust and Pearl once,
   including after travel and save/reload.
4. Verify land, Surf, and each rod method on the maps that author them, in day
   and night conditions and at representative TR values. Confirm the
   FRLG version species merge and encounter provenance audit still pass.
5. Enter and leave Seafoam through both Route 20 doors. Unfinished boulder
   chains reset on Route 20; stopped currents remain solved. Neither door nor
   the Fuchsia and Pallet crossings depends on Blaine or another story win.
6. The production Wayfarer ROM meets its size reserve. No navigation-only map,
   orphaned HNS route payload, or duplicate route event is in the
   release.

## References

- [FRLG Route 19](../../game/data/maps/Route19_Frlg/map.json)
- [FRLG Route 20](../../game/data/maps/Route20_Frlg/map.json)
- [FRLG Route 21 North](../../game/data/maps/Route21_North_Frlg/map.json)
- [FRLG Route 21 South](../../game/data/maps/Route21_South_Frlg/map.json)
- [Wild encounters v2](../prds/wild-encounters-v2.md)
- [Coastal and state integration](frlg-cinnabar-seafoam-integration.md)
