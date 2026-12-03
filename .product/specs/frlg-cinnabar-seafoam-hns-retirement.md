# HNS Cinnabar and Seafoam map retirement

PRD: [FRLG Cinnabar and Seafoam Islands port](../prds/frlg-cinnabar-seafoam-port.md)
Implemented: Yes

## Scope

Wayfarer does not use HNS Cinnabar, Seafoam, Route 19 through Route 21, or the Route 19 Kyogre Cave. It selects FRLG Cinnabar, Seafoam, Route 19, Route 20, and Route 21 North and South with their route layouts, ordinary NPCs, Trainers, items, and wild encounter profiles. Hoenn's Marine Cave is the only Kyogre capture site. Standalone HNS keeps its own maps, scripts, and encounters unchanged.

These HNS maps are absent from the Wayfarer ROM: Cinnabar Island, Cinnabar Pokémon Center, Seafoam Islands 1F and B1F, Seafoam Gym, Seafoam Secret Cave, Route 19, Route 20, and Route 21. The Wayfarer release link map has no layout, event, script, or wild encounter payload for them. The generated standalone HNS catalog keeps the source maps and layouts, and their scripts and encounter profiles are not edited. Map IDs may stay defined for shared source code, but no Wayfarer route, warp, fall, battle environment, heal record, or Fly destination points into their content. Shared scripts for other legendary birds resolve their encounter text without loading the HNS Seafoam B1F script.

## Behavior

- No Blaine script clears `FLAG_HIDE_VIRIDIAN_BLUE`, and no Fighting Dojo relocation trigger exists. Only the `CinnabarIsland_hns` cameo, which Wayfarer doesn't load, clears `FLAG_HIDE_DOJO_BLAINE`, so Blaine's Dojo rematch seat stays hidden ([roadmap](../roadmap/prds/frlg-cinnabar-seafoam-port.md#blaines-cameo)). Viridian and Pallet dialogue does not claim a Cinnabar meeting or an eruption. See the [Viridian finale](frlg-kanto-viridian-finale.md) for the Viridian Gym.
- No Seafoam Gym or Secret Cave path grants another Blaine or Groudon encounter.
- Pallet and Cinnabar connect through the FRLG Route 21 North and South maps, preserving native-Surf access. Coastal wild ecology follows the Kanto FireRed and LeafGreen merge, the authored day-and-night tables, and Trainer Rating (TR) policies. The coastal and route specifications own the route behavior.

## Checks

1. The HNS payloads are absent from the Wayfarer release link map, remain in the generated HNS catalog, and the Wayfarer release reserve passes.
2. Cinnabar is reachable by Fly and by Surf from Pallet, and Center healing and whiteout use FRLG Cinnabar.

## References

- [Coastal integration specification](frlg-cinnabar-seafoam-integration.md)
