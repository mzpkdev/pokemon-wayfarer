# Native HM catch windows

Implemented: Yes
Specification: [Native HM catch windows](../specs/native-hm-catch-windows.md)

## Intent

Players can find field-move users among a wide range of compatible wild Pokemon. Which species knows a utility move when caught depends on its level, so the world offers useful options at every point of the Trainer Rating (TR) range. A player who keeps an already-known move can keep using that Pokemon beyond its wild-catch window.

Each utility is carried by overlapping catch windows across the roster, not by a few anchor species with repeated entries. No species has to be useful at every level, and no species carries too many roles.

## Scope

This applies to Wayfarer, which includes Johto, HNS Kanto, Hoenn, the Sevii Islands, Alola and Sinjoh together. Standalone Emerald, FireRed, LeafGreen and HNS builds keep their own learnsets.

The roster is 130 species and 166 species/utility roles. The data authority is `game/tools/wild_encounters/v2/hm_data/wild-encounters-v2/roster_v2.json`.

## Design

A fresh catch receives its ordinary level-derived moves. A young Tentacool may know Surf, while a higher-level Staryu supplies that role later. The player can catch a suitable companion for their current TR without searching for one designated HM species.

Utility moves are ordinary battle moves. They use normal move slots and may be kept, replaced or forgotten. Native learnset entries are preserved, but not every original four-move wild moveset: adding a utility can displace another move on a particular fresh catch.

Owning an HM still provides the compatible-party field-use route without requiring the move to be known (see [HM field use](hm-field-use.md)). Native utility distribution is an alternative acquisition route, not a replacement for HM rewards.

## Distribution requirements

- A utility is added to a species' learnset once. If the species already learns it natively, the native occurrence is kept and nothing is added.
- All native moves, levels and relative order are kept.
- A species has at most two authored native utility types, including pre-existing ones. Evolution paths involving the roster never accumulate a third type through inherited and successor-native moves.
- Assignments use existing species compatibility and favor plausible anatomy, behavior or elemental identity.
- Levels are staggered and catch windows overlap across species. No species keeps every utility in its generated wild moveset at every later level.
- Original utility occurrences elsewhere in the learnsets are left alone, including unrelated duplicates. The rule forbids only newly introduced repetition.

The eight counted utilities are Cut, Flash, Surf, Strength, Rock Smash, Waterfall, Whirlpool and Dive. Fly is excluded. The cap governs authored native roles; it does not restrict a player's manually taught, bred or copied moveset.

## Coverage and travel

Regional encounter-table coverage holds across TR 0-160 (0 to 24 badges, the [v0 scale](player-trainer-rating.md#how-you-earn-it)) for the field moves each region's maps need:

- Johto, Kanto and Hoenn: all eight utilities.
- Sevii Islands: Surf, Cut, Rock Smash, Strength and Waterfall.
- Alola: Surf.
- Sinjoh: Rock Smash. Its water, waterfalls and Strength boulders open nothing.

The Safari Zones and the Bug-Catching Contest are outside the guarantee.

Coverage belongs to the roster, not to each species. A claimed acquisition source is reachable without the utility it provides, the player can return, and it works at the current time of day; waiting for night or day is not part of the guarantee. A detour through nearby routes or the next town is acceptable, and same-town catches are not required. Evolution-only, optional and special-area entries may enrich the roster but do not count as ordinary reachable acquisition.

Native Surf supports the approved crossings: both land-connected sides of Olivine/Cianwood, mainland Kanto/Cinnabar, Route 118, and Lilycove/Mossdeep/Pacifidlog. A Surf encounter on water does not prove that a player on shore can obtain Surf. The design assumes a prepared player with capture supplies and a reachable rod; it adds no emergency recovery after depositing, releasing or forgetting the last Surf user.

Each of 11 crossing scenarios, including Blackthorn's Surf approach and Dragon's Den's Whirlpool requirement, provides a source where at least 8% of catches actually know the required move. A source is one map and encounter method. It is an ordinary land encounter or an Old Rod fishing encounter; carrier outcomes sum within a source, never across places or methods. For fishing, 8% means 2% per unmodified cast at the Old Rod's 25% bite rate. Land probability is conditional on an encounter, not on each step.

The 8% floor holds from two badges (TR 20) to TR 160 at the original crossings, on arrival at every Sevii and Alola island, at Dewford, Sootopolis and Ever Grande, and on both sides of the Rock Smash rocks into Sinjoh. These arrival sources are land tables and shore fishing reachable on foot with no field move. Before two badges, crossings rely on the Surf HM, since no Kanto or Johto species knows Surf below level 7.

Dragon's Den requires local Whirlpool acquisition before the shrine obstacle, after Clair's defeat, with Surf already available. Blackthorn's Surf acquisition has a qualifying local source at every tested TR and time. Neither mandatory Blackthorn acquisition depends on the optional Ice Path detour, and neither badge 8 nor the Rocket Hideout HM is assumed. The Ice Path detour is allowed only with the cleared puzzle needed for a return trip. Whirl Islands are out of scope.

The wild encounter tables carry the crossing carriers directly; see [Wild encounters v2](wild-encounters-v2.md). Standard Rod weights, bite rates and selection rules are unchanged.

## Evolution, reminders and presentation

Evolution preserves already-known moves. Listed descendants have their own single utility entries. There are no blanket level-one reminder copies, so an unlisted descendant keeps its native learnset and an inherited utility may not be relearnable after it is forgotten. That tradeoff is intentional.

Existing move lists and field-use prompts are the only presentation. There is no new UI, tutorial or innate field-skill system.

## Boundaries

HM item locations, rewards, move power, accuracy, PP, battle effects, terrain checks, TR calculation and encounter projection are unchanged. Field-use eligibility and Dive authorization are unchanged: a native Dive move does not bypass Steven's Hoenn grant or the HNS authorization (see [HM field use](hm-field-use.md)). A field action is not activated in maps that do not support it merely because the roster contains the move.

There are no encounter-specific movesets, post-catch move injection, runtime utility retention, protected party slots or separate innate-ability system. Randomized species and learnsets are outside the coverage guarantee. Existing owned Pokemon are not rewritten.

## Behavior contract

- Wayfarer's learnsets match the roster and preserve native entries, ordering, compatibility and table limits.
- No repeated utility entry or third authored family utility exists.
- Production wild creation matches the declared catch windows and regional coverage.
- All 11 crossing scenarios meet the 8% single-source floor on both sides, with return paths and the documented Ice Path condition.
- Evolution, forgetting, reminder behavior, HM-owned fallback and Dive gates behave as specified; standalone builds are unchanged.

## References

- [Technical specification](../specs/native-hm-catch-windows.md)
- [HM field use](hm-field-use.md), [Standard Rod fishing](standard-rod-fishing.md) and [Wild encounters v2](wild-encounters-v2.md)
