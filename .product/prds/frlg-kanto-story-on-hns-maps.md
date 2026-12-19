# FRLG Kanto story on HNS maps

Implemented: Yes

Not built yet: see [roadmap](../roadmap/prds/frlg-kanto-story-on-hns-maps.md).

FRLG is Kanto's narrative baseline and HNS is its general geographic base. Wayfarer ships the Mt. Moon, Nugget Bridge, S.S. Anne, Celadon Hideout, Pokémon Tower, Power Plant, Safari and Silph adventures, the Viridian finale, the coastal port, the Pallet-origin opening, the shared Indigo League and the Sevii Masters Challenge, each with its own specification. The full FRLG Cinnabar, Seafoam, and Routes 19–21 port is owned by [its dedicated PRD](frlg-cinnabar-seafoam-port.md). The [S.S. Anne adventure](../specs/frlg-kanto-ss-anne-adventure.md) is a permanently recoverable, one-time adventure. The [Kanto origin opening](wayfarer-kanto-origin-opening.md) owns the native Pallet sequence through Parcel delivery, Pokédex receipt, and five Poké Balls.

League lineups follow the [Leagues](leagues.md) design: the strongest willing trainers by league score. Giovanni's and Blue's battles follow the [notable trainers](notable-trainers.md) design; Blue gains no badge.

## Intent

FireRed and LeafGreen's recognizable Kanto adventures play out in Wayfarer's HNS Kanto. The routes, towns, and interregional connections players already explore stay, and the story spaces for the Rocket investigations, Fuji's rescue, and the other mainland adventures are added.

This is one shared Kanto. Its date is deliberately imprecise: players can experience FRLG Kanto and HNS Johto adventures in the same world. FRLG is the narrative baseline, so HNS Kanto content that conflicts with it is adapted to it. As much HNS Kanto story content as possible is kept through coherent adaptations. There are no transitions between historical world states, and Cinnabar is intact; an eruption is outside the coastal port.

## Design

### HNS geography with selected story interiors

HNS is the base for Kanto's exterior maps, route connections, settlements, and links to Johto. NPC positions, movement, encounters, and entrances are adapted to those spaces rather than to FRLG's exterior coordinates.

The Celadon Rocket Hideout, Pokémon Tower, and Silph's missing floors are the principal story interiors owned here, built from the FRLG layouts and their recognizable puzzles with small entrance or transition adjustments. Cinnabar, Seafoam, and Routes 19–21 are exceptions owned by the [coastal port](frlg-cinnabar-seafoam-port.md). No other city or route is replaced wholesale.

The adventures are not collapsed into a single room with a final battle and reward: the player investigates the hideout, navigates Silph, climbs the Tower, and explores the Mansion.

### Coastal port ownership

The [FRLG coastal port](frlg-cinnabar-seafoam-port.md) owns Cinnabar, Seafoam, Routes 19–21, their local puzzles, services, encounters, rewards, and the coastal connections. The Mansion Secret Key leads to Blaine's Cinnabar Gym. Seafoam has the FRLG current puzzle and Articuno. Bill's Sevii story is independent, and Groudon is catchable through Hoenn's Terra Cave. The coastal port also owns fossil revival at Cinnabar's laboratory, independently of unrelated regional campaign completion.

### Adventure coverage

| Adventure | Adaptation |
| --- | --- |
| Mt. Moon | The Rocket encounters, Super Nerd battle, and fossil choice are in the existing HNS cave. The local sequence and reward choice are kept; FRLG's full cave topology is not reproduced. |
| Nugget Bridge | The ordered Trainer challenge, prize, and recruitment attempt are on HNS Route 24, without overlapping its existing Rocket scenes. |
| Bill and the S.S. Anne | Bill's rescue and Ticket reward, plus the captain's adventure and Cut reward aboard a persistent Anne. Any S.S. Ticket permits boarding; Bill is not a prerequisite for players who already have one. Bill introduces himself only once across Route 25, Ecruteak and One Island (`FLAG_WAYFARER_SEVII_BILL_MET`); the Route 25 Bill always stays. Persistence prevents missable content; the adventure provides no transport or recurring utility. |
| Celadon Rocket Hideout | Hideout interiors connect to the HNS Game Corner. Discovery of the entrance, local key and lift progression, Giovanni, and the Silph Scope reward are kept. Mahogany's HNS Rocket Hideout is a separate Johto location. |
| Pokémon Tower and Fuji | The upper memorial floors are restored while the ground floor is being converted for radio use. The Scope-dependent ghosts, Marowak resolution, Rocket rescue, Fuji's return, and physical Flute handoff are kept. The [Tower specification](../specs/frlg-kanto-pokemon-tower.md) owns the shared building and transition. |
| Snorlax | The existing HNS Vermilion Snorlax is the one Flute target, woken by Fuji's Flute item or the radio channel. It never closes the only ordinary travel route. |
| Silph Co. | The existing Saffron destination has the missing interior adventure: access puzzles, staff rescue, Giovanni, Lapras, and the Master Ball reward, which the President gives right after liberation ([specification](../specs/silph-president-master-ball.md)). |
| Safari Zone and Warden | HNS Fuchsia's Safari areas host the Surf destination and Gold Teeth search. Returning the Teeth for Strength is a separate local objective. The FRLG Safari is not imported. |
| Mansion and Blaine | The coastal port owns the intact town, Mansion, Secret Key, Gym, Lab, Center, Mart, and Blaine's local rewards. No broader Rocket or League prerequisite applies. |
| Giovanni's finale | After Celadon Hideout and Silph liberation, the full FRLG Viridian Gym holds Giovanni's one-time Earth Badge and Earthquake TM. Blue leaves Viridian entirely; his repeatable Dojo battle unlocks on the first committed Indigo victory. The [finale specification](../specs/frlg-kanto-viridian-finale.md) owns both roles. |
| Legendary sites | The coastal port owns full FRLG Seafoam and Articuno. The operating HNS Power Plant is kept and its FRLG old generating hall holds the sole Zapdos encounter ([specification](../specs/frlg-kanto-power-plant.md)). Mewtwo is in HNS Cerulean Cave. Groudon belongs to Hoenn. |

### Local causes and different adventure orders

The adventure dependencies and reward rules of [FRLG Kanto independent story beats](frlg-kanto-independent-story-beats.md) apply. In particular:

- Celadon Hideout leads to the Scope, then the Tower rescue and Flute.
- Silph is independently available without requiring the Tower rescue.
- Celadon Hideout and Silph liberation lead to Giovanni's finale in either order. Tower/Fuji, smaller Rocket incidents, and Snorlax are not prerequisites.
- Bill provides a route to the S.S. Ticket and Anne boarding; an existing Ticket also permits boarding. The Mansion's local Key and Blaine connection does not trigger Bill's Sevii trip.
- Unrelated badges, league wins, or regional campaigns do not activate these adventures. Ordinary field preparation and necessary local puzzles remain.

An early visit introduces the problem without completing it, and returning later with the required tool or completed predecessor makes the next scene playable. Travelling to another region does not reset an adventure. Players can alternate between the Rocket investigations.

Original objectives, important characters, battle identities, ordinary rewards, and dialogue are kept where they remain true, with short variants for different encounter orders and for the HNS setting.

### Lavender during the radio conversion

Lavender is partway through converting Pokémon Tower for radio use. Its ground floor is the HNS radio lobby and studio; the memorial floors, graves, and Channelers remain above. The Soul House is open as a public chapel and has received some memorials. Mr. Fuji supervises the remaining relocation, which pauses when disturbances begin and he disappears. This is Wayfarer's local continuity, without a fixed year or a claim that all Gen 1 events preceded all Gen 2 events.

Both purposes are legible and independently playable. Visitors can reach the memorial floors before obtaining the Scope or restoring Power Plant service. The Scope is necessary to resolve the ghost and rescue Fuji. The radio director's Machine Part upgrade, services, and broadcasts keep their own conditions; Tower progress does not grant or disable them. The physical Poké Flute from Fuji is a separate reward from the radio's Poké Flute program. The memorial floors stay accessible after the rescue.

A guard-led fade transition leads from the radio lobby to 2F; the downward stair returns to the lobby. The FRLG upper-floor layouts are reused without `map.bin` changes. The [Tower specification](../specs/frlg-kanto-pokemon-tower.md) owns the floor graph, Fuji staging, and entrance.

### Power Plant old generating hall

The HNS Power Plant keeps its staffed entrance, back room, Machine Part repair, trade, and power-dependent services. An entrance-hall worker offers a scripted fade into the complete FRLG old generating hall; all of its exits return safely to the HNS lobby. The hall's maze, encounters, items, and two Electrode are available independently of the repair. The back room's west exit keeps its repair condition. There is no exterior replacement or `map.bin` edit.

The only Route 10 Zapdos is in the old hall. Players can explore it before `WAYFARER_LEGENDARY_TR`; the fixed level 50 battle becomes available at that threshold (120 under the v0 trainers, 55 otherwise). Only a catch resolves Zapdos permanently. Driving it off starts a [rest until the next in-game day](legendaries-never-faint.md). Running, teleporting, or blacking out leaves it available on return. League completion does not respawn it. The [Power Plant specification](../specs/frlg-kanto-power-plant.md) owns the entrance, returns, source content, and encounter state.

### One coherent Kanto cast and history

The player experiences one version of each shared character and institution. No HNS NPC describes an event as long finished while an FRLG adventure presents it as unresolved. The coastal port resolves Blaine's location, Cinnabar and Seafoam's condition, and Routes 19–21. Unrelated HNS flavor, services, and side content stay available.

The Machine Part and radio story keeps its causal chain: repair enables Misty's return, the Magnet Train's power, Copycat's Pass, and the radio upgrade. The old generating hall and Zapdos neither require nor advance that chain.

Consequences of that chain:

- Copycat's doll and Pass quest is gated on the Machine Part repair, an inherited HNS gate.
- A visiting origin needs eight Kanto badges, including the Giovanni finale and Misty's chain, before Oak opens Mt. Silver. A Pallet-origin player reaches the same check through Oak after the opening.
- The Vermilion Snorlax is the Poké Flute's target: the Flute item or the radio channel wakes it, and beating it releases the Reception Gate Kanto guard. Route 27's first steps never reset a Reception Gate guard.

Retained HNS side quests are not prerequisites for the FRLG investigations and do not restore removed restrictions on interregional travel. Their unfinished scenes and rewards stay coherent after Giovanni's finale.

### Selected HNS story adaptations

- Devon operates Fuchsia Safari. Baoba visits his former home and loses his Gold Teeth while inspecting the Safari. The Teeth/Strength adventure and his Safari research/competition quest both exist, with dialogue reflecting this arrangement rather than a closed Fuchsia Safari.
- The normal Silph lobby interactions and gifts are available after liberation, including the Up-Grade interaction.
- The Celebi scenes are an optional adventure: Route 22 after the player's actual Giovanni finale (`FLAG_VIRIDIAN_GIOVANNI_DEPARTED_HNS`), and Tohjo after that finale and the Radio Tower, playing once. Tohjo's lines carry no year and Giovanni only senses he has met the player ([Team Rocket across regions](team-rocket-across-regions.md)). These prerequisites gate only this optional adventure, not either regional campaign.
- The shared Kanto/Johto Indigo lineup and the non-League Sevii Masters Challenge follow the [Leagues](leagues.md) design and the circuit specification.

### Misty's sequence

The player returns the Machine Part and repairs the Power Plant, meets Misty on her Cape date, then returns her and the Gym Trainers to Cerulean Gym. This is the prerequisite for her initial Cascade Badge, not for ordinary Kanto settlement traversal; the [League circuit PRD](wayfarer-interregional-league-circuit.md) explicitly permits this regional prerequisite. The date is not a post-badge outing. The chain has no unrelated prerequisites and no circular dependency on Misty's own badge or another regional campaign.

### Blue's role

Blue's built scenes are the opening lab battle, a no-battle S.S. Anne scene (with a greeting for a Pallet-origin player) and a no-battle Tower 2F scene. Both road scenes are gone once the player's first Indigo win is committed. Johto- and Hoenn-origin players meet Blue through a visitor introduction and face him as Kanto Champion, without a Kanto-origin rival itinerary or being told they grew up together. Other origins keep their own rivals; visiting Kanto does not change the player's rival identity.

The [Kanto origin opening](wayfarer-kanto-origin-opening.md) registers the Pallet origin, selects the FRLG starter trio, and owns Blue's first lab battle. Supported visiting origins use Blue's visitor role and never replay native opening scenes. Retiring a Tower or Silph rival scene does not rescue Fuji, identify Marowak, defeat Giovanni, liberate Silph, award Lapras, grant an HM, or complete the ship adventure.

## Boundaries

- Wayfarer only. Standalone HNS and FRLG keep their existing campaigns.
- Mainland Kanto adventures are in scope. Sevii, its transport, Celio's deliveries, Lostelle, and Mt. Ember are separate work.
- The Kanto origin opening is bounded through Parcel delivery, Pokédex receipt, and five Poké Balls. Visiting players do not need an Oak's Parcel opening to access Kanto stories.
- No wholesale replacement of HNS city or route layouts beyond the Cinnabar, Seafoam, and Routes 19–21 exceptions, no parallel Kanto, and no general import of every FRLG house, gate, cave, tileset, or soundtrack.
- No quest-selection interface or quest journal.
- No change to the global TR formula, scaling rules, League order, or total of 24 sanctioned Gym Badges.

## Interactions

### Badges, battles, and rewards

Wayfarer's Trainer, Gym Leader, and League scaling systems apply to every battle here; no standalone FRLG party or progression check is copied.

Giovanni is Viridian's sole Earth Badge giver. There is one Kanto badge identity and one first-award contribution to TR; Giovanni departs after the Earthquake TM is delivered and has no rematch. Blue's repeatable Dojo battle is retired with the Dojo rematch room; it returns as Viridian's [rematch](../specs/gym-leader-rematches.md#seats): Blue [succeeds Giovanni](../specs/frlg-kanto-viridian-finale.md#blue-succeeds-giovanni) once Giovanni has departed and the player has a first Indigo win, and awards no badge. The Earth Badge has no TR, badge-count, or league-win condition. See the [finale specification](../specs/frlg-kanto-viridian-finale.md).

Ordinary local rewards stay attached to their adventures even when the player already owns the corresponding HM or can use the field move through another region's progression. A prior acquisition does not auto-complete the story. Repeated conversations never repeatedly award one-time items or Pokémon, and Bag and party capacity failures leave rewards claimable later.

The Silph Master Ball has no threshold and does not delay Silph's rescue or Giovanni's finale. The birds and Mewtwo share the battle threshold `WAYFARER_LEGENDARY_TR` (120 under the v0 trainers, about 16 badges; 55 otherwise). Mewtwo has no Sevii delivery requirement.

### S.S. Anne ownership

The [S.S. Anne adventure](../specs/frlg-kanto-ss-anne-adventure.md) is the single authority for its 25 interiors, Vermilion boarding, return path, Trainers, items, Blue scene, captain, Cut reward, and saved state. Any S.S. Ticket permits boarding. Bill remains the normal Kanto source of a Ticket, and his rescue stays playable when the player already owns one.

The Anne stays accessible so players can recover unfinished one-time content. The adventure does not reset on revisit or provide recurring services, battles, or rewards. After the captain's reward the Anne is a sailing ferry under [S.S. ferries](ss-ferries.md), which owns the ferry menus; S.S. Aqua and Seagallop are the other travel networks.

Tower, Silph, ship, and Gym completion do not gate ordinary city access, regional return travel, or an unrelated region's adventure. Local optional shortcuts keep their own requirements.

### Circuit opponents

Indigo is the one shared Kanto/Johto League and uses the FRLG rooms. The HNS sequence of Will, Koga, Bruno, Karen, and Lance is the non-League Sevii Masters Challenge in the Seven Island battle house. The [circuit specification](../specs/wayfarer-interregional-league-circuit.md) owns admission, order, scaling, save/load recovery, loss/retry, rewards, and presentation for both stages. Indigo's shared admission and Champion role are unchanged by the Viridian finale.

## Constraints

The ROM fits Wayfarer's standard 32 MiB release budget and reserve policy. Existing FRLG source files do not imply that their data or scripts are in the Wayfarer ROM; interiors are enabled selectively and share existing assets.

Adventure state is distinct from unrelated HNS and Hoenn progression, with mapped flags, battle identities, rewards, and scene entry points. Saving within an imported interior preserves progress and provides a valid return to the HNS world.

## Playtesting

- Does Kanto still feel like the same HNS region, with clear entrances and consistent building presentation for the added adventures?
- Can a player unfamiliar with FRLG discover the Celadon/Tower connection and complete Silph first without confusing dialogue or missing scenes?
- Do the dungeons preserve exploration and puzzle progression rather than feeling like abbreviated reward rooms?
- Do Mt. Moon and Safari keep their objectives in the HNS spaces?
- Can all supported origins complete the adventures in varied orders, including with HMs already obtained elsewhere?
- Does the Anne pass its boarding, return, one-time content, revisit, isolation, and no-recurring-utility checks?
- Can an existing Ticket holder rescue Bill later without a duplicate reward or an automatic story completion? Can a player without one obtain it normally?
- Can the player leave and return to Kanto throughout every adventure without affecting the Aqua circuit or unrelated regional progress?
- Does the coastal port pass its route, town, service, Gym, and cave checks?
- Are the Tower/radio and Giovanni/Blue choices coherent to a player who knows either original game?
- Do visitors receive an appropriate introduction without acquiring Blue as their personal rival or changing their original rival?
- Are ordinary rewards recoverable after losses, save/reload, and full Bag or party conditions?
- Does the Earth Badge count exactly once, with all 24 badges and the League circuit still reachable?

## References

- [FRLG Kanto independent story beats](frlg-kanto-independent-story-beats.md)
- [Kanto origin opening](wayfarer-kanto-origin-opening.md)
- [HNS open-world regional traversal](hns-open-world-region-traversal.md)
- [Wayfarer interregional League circuit](wayfarer-interregional-league-circuit.md)
- [Wayfarer regional start choice](wayfarer-regional-start-choice.md)
- [HM field use](hm-field-use.md)
- [S.S. Aqua circuit specification](../specs/wayfarer-hoenn-entry.md)
- [Sevii independent story beats](sevii-independent-story-beats.md)
