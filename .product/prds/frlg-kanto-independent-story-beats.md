# FRLG Kanto independent story beats

Implemented: Yes

The adventures below are built through per-adventure specifications: [Celadon Rocket Hideout](../specs/frlg-kanto-celadon-hideout.md),
[Mt. Moon](../specs/frlg-kanto-mt-moon.md),
[Nugget Bridge](../specs/frlg-kanto-nugget-bridge.md),
[Safari teeth](../specs/frlg-kanto-safari-teeth.md),
[Silph liberation](../specs/frlg-kanto-silph-liberation.md),
[Silph President and Master Ball](../specs/silph-president-master-ball.md),
[Pokémon Tower](../specs/frlg-kanto-pokemon-tower.md),
[Viridian finale](../specs/frlg-kanto-viridian-finale.md),
[Power Plant](../specs/frlg-kanto-power-plant.md), and
[S.S. Anne](../specs/frlg-kanto-ss-anne-adventure.md). The legendary rewards, Mewtwo included, share one readiness threshold (see Late-game rewards).

Not built yet: see [roadmap](../roadmap/prds/frlg-kanto-independent-story-beats.md).

## Intent

FRLG Kanto's local adventures are playable in different orders and keep
their original characters, locations, objectives, battles, rewards, and most
dialogue. Short causal connections and Giovanni's final confrontation
stay, rather than every scene becoming an unrelated episode.

This document sets the story requirements
for Wayfarer's FRLG Kanto adventures. References to Viridian, Lavender, the rival, and other content below mean
their FRLG versions. The [Wayfarer Kanto story PRD](frlg-kanto-story-on-hns-maps.md#lavender-during-the-radio-conversion)
selects Lavender's shared radio and memorial building; the
[Tower specification](../specs/frlg-kanto-pokemon-tower.md) owns that adaptation.

## Design

### Independent adventures with minimal changes

An adventure may contain several ordered scenes and span several locations.
It has no unrelated Gym badge, campaign flag, or distant activation errand as a prerequisite.
Direct causes stay, such as obtaining a ticket before boarding
a ship, or using the Silph Scope to identify a ghost.

Introduce each adventure through existing local characters. Dialogue
stays when true; brief first-meeting variants or conditional callbacks cover an
earlier event that did not happen. There are no new NPCs, factions, maps, replacement plots, or
quest-selection interface.

An unavailable successor scene leaves ordinary travel and unrelated adventures
available. Visiting early neither completes its predecessor nor consumes the scene,
and returning after the real prerequisite is satisfied makes it available normally.

### Adventure boundaries

| Adventure | Preserved content | Independence or retained connection |
| --- | --- | --- |
| Mt. Moon fossils | Rocket encounters, the Super Nerd battle, and the existing fossil choice. | A local cave adventure. No later Rocket adventure requires its completion. Fossil rewards remain attached to their existing interactions. |
| Nugget Bridge | Trainer challenge, prize, and Rocket recruitment attempt. | The local challenge order needs no other Rocket adventure. |
| Bill and the S.S. Anne | Help Bill and receive his Ticket; board the ship, help the captain, and receive Cut. | Bill is one route to the Ticket, not a boarding prerequisite when the player already owns one. The [dedicated Anne specification](../specs/frlg-kanto-ss-anne-adventure.md) owns the persistent, one-time ship adventure. |
| Celadon and Pokémon Tower | Discover the hideout, defeat Giovanni, obtain the Scope, resolve Marowak's ghost, rescue Fuji, and receive the Flute. | A connected investigation, independent of Silph Co., Mt. Moon completion, and specific Gyms. |
| Snorlax | Wake the sleeping Snorlax with the Poké Flute. | The Vermilion City Snorlax is the Flute's target. Fuji's Poké Flute item wakes it when the player stands beside it (from the bag, or by talking to it with the Flute), in addition to the Kanto radio's Poké Flute channel. Either path resolves the same battle and releases the Reception Gate Kanto guard. It never gates ordinary regional travel. |
| Silph Co. | Infiltrate the occupied company, solve its local access puzzles, defeat Giovanni, and rescue the staff. | Mr. Fuji's rescue is not an entrance prerequisite. The adventure is independently available in Saffron. |
| Safari Zone | Reach the Secret House for Surf; find the Gold Teeth and return them to the Warden for Strength. | Parallel local objectives. Neither requires the other or a distant adventure. Koga's challenge remains separate. |
| Pokémon Mansion and Blaine | Explore the mansion, find the Secret Key, and unlock Blaine's Gym. | The [FRLG Cinnabar and Seafoam port](frlg-cinnabar-seafoam-port.md) owns this complete local adventure and its independence from unrelated campaigns. |
| Giovanni in Viridian | Discover Giovanni as Gym Leader, confront him, and receive the Earth Badge and Earthquake TM. | [The finale specification](../specs/frlg-kanto-viridian-finale.md) requires completed Celadon Hideout and Silph liberation in either order. Tower/Fuji is independent; no badge or TR gate applies. |

The [Kanto origin opening](wayfarer-kanto-origin-opening.md) keeps its local
FRLG sequence through receiving and returning Oak's Parcel, Blue's lab arrival,
Pokédex receipt, and five Poké Balls. Daisy's Town Map and later campaign beats
are separate work. Neither the bounded opening nor its Parcel state becomes an
unrelated prerequisite for every later adventure.

### Bill and the S.S. Anne

Bill remains the Ticket giver, and the captain remains the Cut reward giver.
The [S.S. Anne adventure](../specs/frlg-kanto-ss-anne-adventure.md)
is a persistent ship. It stays accessible so unfinished one-time content cannot disappear,
but the adventure itself offers no transport, recurring service, or rematch, and the only renewable rewards are its daily item spots.
Its Blue scene is not a requirement for obtaining Cut.

### Celadon, Lavender, and the Flute

The sequence is:

```text
Game Corner investigation -> Rocket Hideout -> Silph Scope
    -> Pokémon Tower / Marowak -> Fuji rescue -> Poké Flute
        -> Vermilion Snorlax (the radio channel also wakes it)
```

A player may discover Lavender's problem first. Local dialogue
provides enough direction to investigate the missing identification tool without
requiring knowledge of the original campaign. Exploring the Tower early does
not resolve Marowak, rescue Fuji, or award the Flute.

The Scope is not granted for merely entering the hideout, and its normal reward
event is not skipped. The Tower's ghost encounter, Rocket rescue, and Fuji's return form one
recoverable sequence. Receiving the Flute does not automatically resolve the
Vermilion Snorlax encounter. Radio access and its Machine Part upgrade stay
independent of this sequence; Fuji's physical Flute remains its own reward.

### Two investigations and Giovanni's finale

The structure is:

```text
Celadon Hideout ------------------+
                                  +-> Viridian Giovanni
Silph Co. rescue -----------------+
```

Either investigation can be completed first, and the player can alternate between
them. Silph's entrance and local puzzles do not require Fuji, the Scope, the Flute,
or completing Celadon. Giovanni's first-meeting and repeat-meeting dialogue
reflects the order actually played.

Viridian's Giovanni confrontation is available after Celadon's Giovanni
has been defeated and its Scope obtained, and Silph's occupation has ended.
Fuji's rescue is independent. Outstanding ordinary
reward collection stays recoverable; claiming the Master Ball is
not a finale prerequisite. The Snorlax encounter is not required.

The finale has no specific-Kanto-badge, TR, total-badge-count, or league-win condition. It is a direct story
dependency preserving Giovanni's reveal and withdrawal, not a late-reward gate
on an ordinary badge.

His final battle, Earth Badge, and Earthquake TM reward sequence is intact. The main
operations are resolved first, so he does not announce Team Rocket's end
while still running Silph or the Celadon hideout.

Smaller Rocket incidents, including Mt. Moon and Nugget Bridge,
remain optional and available afterward; the finale's global cleanup does not remove them.
Small conditional variants keep their dialogue coherent, and the minor encounters are not mandatory
prerequisites.

### Late-game rewards

The [late-game reward exception](johto-independent-story-beats.md) delays
specifically named powerful rewards through Trainer Rating (TR) while leaving
their ordinary adventures playable. TR determines eligibility; it is not spent.

| Reward | Required treatment |
| --- | --- |
| Silph Master Ball | Requires the resolved Silph rescue only. The President is the reward giver. The [Master Ball specification](../specs/silph-president-master-ball.md) has no Trainer Rating (TR), badge, League, legendary-readiness, origin, or other story threshold: the ball is immediate after liberation, and a full Ball pocket leaves it pending for retry. |
| Silph Lapras | An ordinary local gift with its giver and one-time delivery behavior. There is no legendary-tier TR gate. |
| Articuno and Zapdos | Local exploration and puzzles are intact. Each encounter is gated by legendary readiness, without requiring the other bird or a Rocket story. The coastal port owns FRLG Seafoam and Articuno's placement; the [Power Plant specification](../specs/frlg-kanto-power-plant.md) covers Wayfarer's Zapdos hall, legendary-readiness battle threshold, and FRLG encounter outcomes. |
| Mewtwo | The level 80 encounter is gated on `WAYFARER_LEGENDARY_TR`, the same threshold as the birds, in addition to the Cerulean Cave guard (below), with no Celio Ruby/Sapphire campaign dependency. Cerulean Cave and the existing encounter are unchanged, with no new capture quest. Below the threshold, interacting gives a not-ready message and leaves Mewtwo in place, as with Articuno. |
| Cut, Surf, Strength, Flute, fossils, and ordinary gifts | Keep their local acquisition requirements, with no late-game TR gates. |

Ending Silph's occupation, returning its civilians, receiving ordinary rewards,
and proceeding toward Giovanni do not wait for the Master Ball. The
President's reward survives travel, save/reload, and a failed Bag handoff.

The player may discover and explore the birds' sites before capture readiness.
Articuno's boulder/current puzzle is in the full FRLG Seafoam port with the
applicable field-move requirements.
A high encounter level alone is not a gate, and unmet readiness never consumes or
permanently hides an encounter.

Mewtwo keeps the Cerulean Cave guard, who leaves after a Kanto-run
League clear, and also needs `WAYFARER_LEGENDARY_TR`, enforced at the
encounter itself so every activation path obeys it. The readiness requirement
does not wait on Sevii's unrelated delivery chain.

Every legendary bird, and Mewtwo, shares one threshold,
`WAYFARER_LEGENDARY_TR` (alias `WAYFARER_BIRD_CAPTURE_TR`): 120 under the v0
trainers (≈ 16 badges), 55 otherwise. The Wayfarer Power Plant port uses it for
Zapdos, Seafoam for Articuno, and Mt. Silver's Moltres room uses it too. The
Master Ball has no threshold. All alternate activation paths obey the
reward rules.

### Rival continuity

FRLG's rival scenes stay at their locations. Blue has no Cinnabar introduction and no Viridian Gym role (see the [Viridian finale](../specs/frlg-kanto-viridian-finale.md)). The [notable trainers](notable-trainers.md) design gives Blue and Giovanni their own TR, growing with world progress, for every battle with them; it assigns Blue no badge. Later scenes wait for their predecessors where character development needs the order. Chapters are not relocated or chosen dynamically from where the player arrives.

Deferred rival scenes do not block Bill, the captain, Pokémon Tower, or Silph. Completing a host adventure does not advance an unseen rival chapter, rewind a completed one, or make a required chapter unrecoverable. The same holds for Lapras and other rewards located near rival scenes.

## Boundaries

- This is Wayfarer's FRLG Kanto story contract. It does not change standalone
  FireRed/LeafGreen behavior.
- HNS Kanto coexistence, shared locations, NPC identities, badge
  ownership, and transport integration are covered by the [Kanto story on HNS maps](frlg-kanto-story-on-hns-maps.md). The
  [coastal port](frlg-cinnabar-seafoam-port.md) owns its Cinnabar,
  Seafoam, Blaine, and Groudon decisions.
- Sevii's story, Lostelle, Celio's deliveries, and its transport design are outside
  scope. Mewtwo's lack of a Celio dependency does not complete or delete those
  quests. Moltres is at Mt. Ember in FRLG and belongs to that separate Sevii scope.
- Existing characters, maps, puzzles, ordinary rewards, and battle
  identities are kept. There is no broad rewriting, new faction, quest journal, or map redesign.
- TR calculation, trainer scaling, encounter levels, and League
  qualification are unchanged. Giovanni's badge follows the normal badge accounting.
- Unrelated Gym challenges are unchanged. Blaine's local Secret Key requirement
  and Giovanni's named story finale are retained connections.
- Exact dialogue, script state, and map events are in the per-adventure specifications.

## Interactions

Passing through an area does not complete its story. Open traversal holds while field preparation and optional shortcuts remain. The
Snorlax travel contract is the single Vermilion encounter. It releases the Reception
Gate Kanto guard and is not otherwise a road requirement.

Each adventure keeps its own progress and unclaimed rewards through losses,
travel, save/reload, and Bag or party capacity failures. Reordered Giovanni battles
do not regress Saffron, reset the hideout, erase the Tower rescue, or award the
Earth Badge prematurely. Viridian completion does not suppress unfinished minor
Rocket incidents.

These requirements work alongside the
[FRLG traversal design](frlg-open-world-region-traversal.md) (an FRLG-build feature). Story state is kept
distinct from unrelated regional progression.

## Playtesting

- Discover and complete Mt. Moon and Nugget Bridge before and after
  the major Rocket investigations and Giovanni finale. No incident is erased or
  attributes an unplayed encounter to the player.
- Help Bill and complete the captain's adventure without unrelated Gym or rival
  progress. Verify Ticket and Cut handling, persistent access to outstanding
  one-time content, and the absence of recurring ship utility.
- Discover the Tower problem before visiting Celadon. Follow locally understandable
  guidance, obtain the Scope normally, and return to complete the rescue and Flute.
- Finish Silph before Celadon/Lavender, then test the opposite order and interrupted
  interleaving. Giovanni's dialogue and each adventure's state remain truthful.
- Approach Viridian with neither investigation resolved, with each alone resolved,
  and with both resolved. Only both enable its finale; badge count and TR do not
  add requirements. An unclaimed Master Ball and an unfinished Snorlax encounter do not
  prevent the finale.
- Finish Silph with a full Ball pocket. The city recovers and other stories
  proceed. Return to receive the reward once, including after save/reload.
- Complete both Safari objectives in either order and verify Surf and Strength
  come from their respective givers. Neither objective requires Koga or another arc.
- Complete the separately specified Mansion/Secret Key/Blaine adventure
  without unrelated campaign progress.
- Wake the Vermilion Snorlax with the Flute item and, separately, with the radio
  channel. Both resolve the same encounter and release the Reception Gate
  Kanto guard. Ordinary Kanto travel does not require it.
- Test Articuno and Zapdos discovery below readiness and capture eligibility at
  the same `WAYFARER_LEGENDARY_TR` boundary. Neither requires the other. Test
  Mewtwo below and at that threshold, with the Cerulean Cave guard present and
  gone, without Celio's quest, including alternate access and save/reload paths.
- Visit later rival locations early, finish their host adventures where possible,
  then progress the rival and return. No chapter or reward is silently lost.

Players unfamiliar with FRLG should understand each local problem and its next
step. Players familiar with it should recognize the original adventures and
Giovanni's finale without a replacement plot.

## Built behavior

- Finding the Tower first: the 2F clue and Lavender dialogue point toward the
  Silph Scope without granting it. The Scope gates only the Marowak spirit and
  passage to Fuji, not entry or the radio
  ([Pokémon Tower](../specs/frlg-kanto-pokemon-tower.md), Design).
- Optional Rocket incidents after Giovanni withdraws: his defeat does not run the
  source's broad `FLAG_HIDE_MISC_KANTO_ROCKETS` cleanup or mark optional
  incidents complete ([Viridian finale](../specs/frlg-kanto-viridian-finale.md)).
- Rival chapters and Silph: Blue's S.S. Anne scene is a one-time visitor scene
  with no battle, rivalry, or forward progress
  ([S.S. Anne](../specs/frlg-kanto-ss-anne-adventure.md), "Blue"); the Tower's
  Blue scene never gates the stair, Scope, Marowak, Rockets, Fuji, or Flute.
- Master Ball threshold: none; the President hands it over after liberation and
  retries after a full Ball pocket
  ([Master Ball](../specs/silph-president-master-ball.md), Contract).
- Legendary readiness: Articuno, Zapdos, and Mewtwo share
  `WAYFARER_LEGENDARY_TR`; Mewtwo also keeps the Cerulean Cave guard (see
  Late-game rewards).

## Open questions

1. Which existing local presentation explains each legendary's readiness
   requirement to a player below the threshold?
2. The rival's League appearance has not been reviewed by any specification.

## References

- [Johto story design and late-game reward exception](johto-independent-story-beats.md)
- [Hoenn independent story beats](hoenn-independent-story-beats.md)
- [FRLG open-world regional traversal](frlg-open-world-region-traversal.md)
- [Kanto origin opening](wayfarer-kanto-origin-opening.md)
- [FRLG traversal specification](../specs/frlg-open-world-region-traversal.md)
