# Team Rocket across regions

PRD: [Team Rocket across regions](../prds/team-rocket-across-regions.md)
Implemented: Yes

## Scope

The Rocket lines that refer to Rocket's history, Giovanni, or another land's
operation, and the Tohjo Falls scene's gate. Johto's in-region recognition
variants (Proton, Ariana, the hideout grunt, the Radio Tower 3F grunt, Archer's
disband or withdraw ending) stay in
[Johto independent story beats](johto-independent-story-beats.md#rocket-dialogue).

## Behavior

### Same for every player

| Where | Line |
| --- | --- |
| Proton, Slowpoke Well, after battle | "The boss? Last we heard, he was in KANTO. Till he calls us home, we run JOHTO our own way!" |
| Petrel, Mahogany hideout B3F, after battle | "Our GIOVANNI is far away in KANTO. But once he sees what we've built here, he'll come back to lead us! Wahahaha!" |
| Radio Tower 2F grunt, before battle | "TEAM ROCKET is making a comeback, right here in JOHTO! And the boss will hear all about it!" |
| Archer, after battle, disband ending | "TEAM ROCKET is finished in JOHTO. I disband it here today." |
| Kurt, before the Well | Rocket is "supposed to have gone quiet around here". |
| Violet Pokémon Center gentleman | "TEAM ROCKET started out in KANTO, up to no good with POKéMON. Word is, some of them came over to JOHTO, too." |
| Rocket radio broadcast (`radio_strings.h`) and the Tohjo Falls radio | "Ahem, we are TEAM ROCKET! Here in GOLDENROD, we have risen again from the ashes! GIOVANNI! Can you hear?" |
| Vermilion Mart Super Nerd, after `FLAG_VIRIDIAN_GIOVANNI_DEPARTED_HNS` | "TEAM ROCKET's boss is gone from KANTO. The rest of them are just stragglers now." |

No Rocket line dates Rocket's breakup or says Giovanni disbanded Team Rocket.

### Progress-aware lines

`FLAG_VIRIDIAN_GIOVANNI_DEPARTED_HNS` (the Viridian finale) and
`FLAG_WAYFARER_JOHTO_RADIO_TOWER_RESOLVED` (Archer's defeat) are the only
conditions. Each line reads one of them and writes neither.

| Where | Condition | Line |
| --- | --- | --- |
| Archer, Radio Tower 5F, before battle | Giovanni departed | `RocketBossSeenKnowsPlayer`: "Wait… I know that face. You're the kid from VIRIDIAN! You're the reason GIOVANNI is gone! This broadcast will call him back. I won't let you ruin it, too!" |
| | Otherwise | `RocketBossSeen`: "…When the boss in KANTO hears what JOHTO can do, he'll come to lead us himself!…" |
| Giovanni, Viridian Gym, after the Earthquake TM | Radio Tower resolved | `GiovanniDepartureJohtoDone`: "My time as this GYM's LEADER is over. I hear a child scattered my men in JOHTO as well. You, of course. Farewell." |
| | Otherwise | `GiovanniDeparture`: "My time as this GYM's LEADER is over. KANTO is finished with me. JOHTO, perhaps, is not. Farewell." |
| Silver, Victory Road (chapter 10), before his challenge | Giovanni departed | `RivalFather`: "…So you're the one who beat my father at VIRIDIAN. Hmph. He was weak. I'm nothing like him." It plays at every talk until the battle. |
| Sevii Warehouse administrator 2, after battle | Giovanni departed (`WayfarerSeviiIsMainlandGiovanniComplete`) | `WarehouseAdmin2GiovanniEnding`: "So GIOVANNI was beaten in KANTO, and now this… We abandon this WAREHOUSE." |
| | Otherwise | `WarehouseAdmin2LocalEnding`, unchanged. |

### Tohjo Falls

`TohjoFalls_GiovanniRoom_OnTransition` stages the scene only when the Celebi
check passes, Giovanni has departed and the Radio Tower is resolved. Once the
scene has played (`VAR_TOHJO_FALLS_GIOVANNI_STATE` 2) it never stages again.
Giovanni's lines carry no date and do not name Viridian: "You have a certain
look. As if we have met before... Or as if we will..." and, after battle,
"How can a kid like you stand in my way, even here?"

## Validation

- `tools/johto_story/test_scripts.py` (`RocketAcrossRegions`): Archer's intro,
  Giovanni's farewell and Silver's line follow their flag; Tohjo stages only
  with Celebi and both stories, and never after it played; no Rocket file dates
  the breakup.
- `test/wayfarer_sevii_story.c`: the Warehouse predicate follows the finale
  flag, not a Kanto League clear.
