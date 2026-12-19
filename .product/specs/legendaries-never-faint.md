# Legendaries never faint

PRD: [Legendaries never faint](../prds/legendaries-never-faint.md)
Implemented: Yes

## Scope

Wayfarer protects catchable legendary and mythical encounters in battle and
records which encounters are resting. Standalone Emerald and HnS retain their
own battle and map behavior.

## Behavior

### Which battles

The rule protects the opposing Pokémon when all of these hold:

- the battle has `BATTLE_TYPE_LEGENDARY` or `BATTLE_TYPE_ROAMER`;
- it is not a trainer battle; and
- `B_FLAG_NO_CATCHING` is clear. This exempts Arceus's first battle.

Species marks (`isMythical` and so on) are not consulted. A new legendary gets
the rule by starting its battle through one of the legendary functions in
`battle_setup.c`.

### In battle

`ShouldHoldLegendary` checks the current battler and lethal damage at the HP
write. It runs after False Swipe, Endure, Sturdy, Focus Sash and Focus Band.
A Substitute takes its own damage. Surviving through one of these mechanics
allows the battle to continue.

| Writer | Damage covered |
| --- | --- |
| `MoveDamageDataHpUpdate` | Direct hits, critical hits, multi-hit attacks, one-hit KO moves and Future Sight |
| `PassiveDataHpUpdate` | Poison, burn, weather, Leech Seed, recoil, Perish Song, Destiny Bond and Bad Dreams |
| `Cmd_setatkhptozero` | Explosion, Memento and other self-sacrificing moves |

The health bar previews the same limit before the write, including the spread,
Explosion, Memento and instant HP drop paths. The HP write leaves 1 HP and
calls `TryLegendaryFlee` immediately. A self-sacrificing attacker finishes
its move first. The pending marker lets Explosion reach its faint check at 1 HP.

If the player has no usable Pokémon left, the loss takes priority. Otherwise
the legendary becomes the message subject. The battle prints the cling and
flee lines and ends with `B_OUTCOME_MON_FLED`. Trapping effects cannot stop
this exit. No further hits, recoil, secondary effects, held items or abilities
resolve. There is no knockout reward or change to Nuzlocke area usage.

Two spare bits in `gBattleResults` track a pending self-KO and a forced
exit. Battle initialization clears both. The forced exit bit distinguishes
a normal roamer flee from a legendary driven off. The existing
`lastOpponentSpecies` field preserves the name after enemy party cleanup.

### After battle

The `legendaryresult FLAG_REST_…` macro passes a mapped rest flag to
`GetLegendaryResult` in `VAR_0x8004`. It returns one of three values in `VAR_RESULT`.

| Result | When | What the script does |
| --- | --- | --- |
| 1 · Caught | `B_OUTCOME_CAUGHT` | Set the resolved flag and remove the object |
| 2 · Driven off | The forced exit bit is set | Start the rest, remove the object, show the rest line |
| 0 · Pending | Every other outcome | Leave it available on the next visit |

Rest line:

> {species} is gone for now.
>
> It may come back once it has rested.

Only capture sets a permanent resolution flag. Some are named
`FLAG_DEFEATED_*`. Where Hoenn clears defeated flags on entering the Hall
of Fame, the encounter uses its separate caught or battled flag. The active
Indigo circuit bypasses the legacy HnS cleanup scripts.

### Rest

- Each static encounter has one saved rest bit. Two places that hold the same
  species, such as Registeel in Hoenn and in the Sinjoh Ruins, have one each.
- `UpdatePerDay` ends every rest when the in-game day changes, beside
  `ClearDailyFlags`. Skipped days count as one change.
- A legendary driven off just before midnight is back just after it. This is
  accepted: the rule is the next day, not a number of hours.
- A legendary never appears while the player is standing on its map. It is there
  on the next map entry.

Encounters hide their object in two ways, and each needs its own step:

| Kind | While resting | When the rest ends |
| --- | --- | --- |
| The map's transition script shows the object (Emerald and FRLG maps) | The script also checks the rest bit | Nothing more |
| A saved hide flag alone (HnS maps) | The hide flag stays set | Queue the hide flag for clearing on the next map load |

A table in C maps each rest bit to its hide flag, if it has one. At midnight,
only resting encounters queue a reveal. Pending reveals use mapped Hoenn
flags `0x2A9–0x2BB`. The hide flags stay set until map load so moving the
camera cannot respawn a legendary. A catch cancels rest and any pending reveal.

The 64 saved rest bits occupy mapped Hoenn source flags `0x268–0x2A7`.
Jirachi’s caught flag uses `0x2A8`. Mt. Ember Moltres uses Sevii visibility
flag 207. Wayfarer uses save version 20 with no migration.

### Roamers

The resting byte in `struct Roamer` keeps a driven-off roamer active but
unavailable for encounters and invisible on the Pokédex area screen. It has
full HP and no status. The daily update and slot initialization clear the
byte. Normal fleeing preserves HP and status. Only a catch deactivates the slot.

### Story and visibility

| Encounter | Behavior |
| --- | --- |
| Main Lugia or Ho-Oh | The ceremony plays once. Running, teleporting or losing leaves the battle pending without replaying the scene. A catch or forced exit sets progress 3 and unlocks Pewter’s other Wing. An uncaught legendary returns at level 50 without the Kimono Girls, at (29, 12) for Lugia or (10, 6) for Ho-Oh. |
| Other Wing | The level 70 encounter stays at progress 4 until caught, then moves to 3. |
| Suicune | Route 25 advances to 8. Eusine leaves once. |
| Celebi | The shrine takes the GS Ball and commits Azalea state 10 before battle. Kurt never restarts the quest from 10. Kurt leaves after the battle script resumes. The second object appears on reentry while uncaught and rested. Both encounters record capture. |
| Jirachi | The rock works at night unless Jirachi is present, caught or resting. It summons Jirachi again after rest. |
| Groudon and Kyogre | A forced exit ends the weather. Both Institute floors, Slateport Harbor and weather selection exclude resting and caught encounters. |
| Deoxys and Mew | The puzzle or chase resets on entry after rest. Only capture resolves it. |
| Tapu | A catch or forced exit sets the story’s battled flag. Rest controls temporary visibility separately. |
| Arceus | Story progress 12 or later selects the catchable second phase directly. |
| Southern Island | The chosen sibling stays fixed. Hoenn checks rest in the trigger script. |

The same rule applies to Articuno, Zapdos, both Moltres, Mewtwo, both Rayquaza,
and the Hoenn and Sinjoh Regis. The retired HnS Route 19 and Seafoam caves,
Navel Rock and unused copies of event islands keep their source scripts.

### Adding a legendary

Each catchable static encounter starts a legendary battle, has its own rest
flag, and handles all three results. The Johto story content check scans map
and shared scripts for legendary battle starts without `legendaryresult`.
The first Arceus battle is exempt.

## Validation

- **Every source of damage:** attack, multi-hit, one-hit KO, critical hit,
  poison, burn, weather, Leech Seed, recoil, Perish Song, Destiny Bond, Future
  Sight, and the legendary's own Explosion and Memento. Each leaves 1 HP, shows
  both lines in order and ends with `B_OUTCOME_MON_FLED`. The HP bar never
  empties.
- **Not driven off:** False Swipe, Endure, Sturdy, Focus Sash and a broken
  Substitute let the battle go on, and a Ball can be thrown.
- **Both sides fall:** the player's last Pokémon uses Explosion. The battle is a
  loss and the legendary is there on the next visit.
- **Exempt:** Arceus's first battle can be won. Trainers' legendaries faint.
  Ordinary wild Pokémon faint.
- **Outcomes:** for each encounter, test catch, driven off, run, teleport and
  loss, then re-enter, save and reload. It is absent for the rest of the day and
  present the next, at full HP. A caught one stays gone after several day
  changes and after a Hoenn Hall of Fame.
- **Roamers:** one that is driven off can't be met that day and returns healed.
  One that flees normally keeps its damage. Other roamers are unaffected.
- **Stories:** the Kimono ceremony, Eusine, Kurt, the weather event, Pewter's
  Wing and Alola each finish once after driving the legendary off, and none of
  their scenes replays when it returns.
- `make check` and the content checks pass.

## References

- [HP writes and fainting](../../game/src/battle_script_commands.c)
- [Damage formula and Endure effects](../../game/src/battle_util.c)
- [Legendary battle setup](../../game/src/battle_setup.c)
- [Roamers](../../game/src/roamer.c)
- [Daily update](../../game/src/clock.c)
