# Trainer Rating party progression

PRD: [Trainer Rating party progression](../prds/trainer-rating-party-progression.md)
Implemented: Yes

The level cap curve, Wayfarer's experience awards (base, level-gap scaling and
the Exp. Share split), the half-experience reduction (battle, catch, Exp. Share
and Day Care awards) and level-cap obedience are live. The TR design (badge
scale, uncapped TR, scalers, and notable trainers' separate TR) is in
[Player Trainer Rating](player-trainer-rating.md); this document owns the
[level cap curve](#level-cap-curve). Mechanics tests in
`game/test/trainer_rating.c` cover the experience reduction.

## Scope

This specification defines the Wayfarer level cap, numerical experience
reduction, and obedience rules derived from Trainer Rating (TR). The
[TR lifecycle](player-trainer-rating.md#trainer-rating-lifecycle)
owns the shared value and persistence; [Wild encounters v2](../prds/wild-encounters-v2.md)
owns ordinary wild levels and species eligibility.

The existing missing-badge catch penalty remains active under its existing
rules. This specification does not replace, disable, or remap that penalty.

## Behavior

### Level cap curve

Wayfarer derives one level cap from the current TR. The cap is not saved
separately. It is an independently authored [scaler](player-trainer-rating.md#scalers)
on the [v0 TR scale](player-trainer-rating.md#formula-v0), interpolated between
anchors and flat at Lv 75 from TR 160:

| Badges | v0 TR | Level cap |
| ---: | ---: | ---: |
| 0 | 0 | 15 |
| 4 | 40 | 25 |
| 8 | 80 | 35 |
| 16 | 120 | 50 |
| 24 | 160 | 75 |

The curve spreads Pokémon's level-up evolutions and moves across the regions
([Experience and level caps](../prds/experience-and-level-caps.md)). Levels 75
to 100 are reached past the soft cap, at half experience.

League wins do not move the cap. The wild level curve and the level cap curve
are separate source data: changing one does not change the other. Experience
reduction, obedience, Exp. Candy, Rare Candy, and the missing-badge catch
penalty read whatever cap this curve yields.

### Experience awards

Wayfarer computes each battle or catch award from Gen 3's base award (base
experience yield times the fainted Pokémon's level, divided by 7, times 1.5 in
a trainer battle), then:

1. **Base:** multiplies it by 3/4 (`B_WAYFARER_BASE_EXP_NUM` /
   `B_WAYFARER_BASE_EXP_DEN`).
2. **Exp. Share split:** with the Exp. Share key item off, the Pokémon that
   battled share the award evenly. With it on, they share half of it and the
   benched party members share the other half evenly. With nobody on the bench,
   the Pokémon that battled share all of it. The Exp. Share never adds
   experience. A held Exp. Share from an old save keeps the classic held rule
   while the key item is off.
3. **Per-Pokémon multipliers:** traded, Lucky Egg and Exp. Charm, each ×1.5.
4. **Level-gap scaling** (`B_SCALED_EXP` Gen 7): each Pokémon's share is
   multiplied by `((2L + 10) / (L + Lp + 10))^2.5`, where `L` is the fainted
   Pokémon's level and `Lp` the receiver's, then 1 is added. Beating a Pokémon
   above your own level pays more and beating one below it pays much less.
5. **Challenge option:** the opt-in Exp. Multiplier.
6. **Soft cap:** the reduction below.

Standalone builds keep their own experience rules.

### Numerical experience

The level cap is soft: its reduction applies independently to each Pokémon
receiving a positive numerical experience award. It covers battle participation,
catch experience, Exp. Share, and Day Care experience. Existing eligibility
rules still decide whether the Pokémon receives an award. Exp. Candy does not
use the reduction.

Calculate the amount the Pokémon would ordinarily receive first, including
trade, held-item, global experience, and challenge-option multipliers. Apply
the level cap reduction to that final amount before adding experience or
processing level gains.

Let `C` be the current level cap, `E` the Pokémon's experience before the award,
`T` the minimum total experience for level `C`, and `A` the otherwise-awarded
amount. Split the award as follows:

```text
full = min(A, max(T - E, 0))
reducedBase = A - full
reduced = 0                              when reducedBase = 0
reduced = max(1, floor(reducedBase / 2)) when reducedBase > 0
granted = full + reduced
```

This gives full experience up to the start of the cap level and half experience
after that boundary. A Pokémon already at or above the cap receives half of
the entire award. An otherwise-positive reduced portion always grants at least
one experience point. A zero award remains zero.

Day Care treats the accumulated experience being applied on withdrawal as one
award for this calculation. Exp. Candy bypasses the reduction entirely: it
grants its normal full numerical experience amount, and its existing display
continues to report that full amount. Rare Candy remains unaffected and grants
its normal level increase. Reaching a level above the cap through either Candy
does not disable later numerical-experience reduction from a covered source.

An enabled challenge level cap keeps its existing behavior. Apply the TR
reduction first, then let the challenge rule further restrict or cancel the
award. The stricter result wins.

### Obedience

Resolve obedience against the current level cap whenever a player-controlled
Pokémon attempts an action in a battle where obedience applies. A Pokémon at
the exact cap obeys.

The reference level depends on ownership:

| Pokémon state | Reference level |
| --- | ---: |
| Egg | Always obeys |
| Same original Trainer as the current player | Met level |
| Different original Trainer | Current level |

If the reference level is at or below the current cap, the Pokémon obeys. If it
is above the cap, use the existing disobedience outcome selection. This keeps
the established chances and outcomes for loafing, choosing another move,
falling asleep, and hurting itself.

A same-OT Pokémon met within the cap remains obedient if training later raises
its current level above the cap. A same-OT Pokémon met above the cap becomes
obedient as soon as the cap reaches its met level. A foreign-OT Pokémon becomes
obedient only while the cap covers its current level.

Link battles, recorded battles, Battle Frontier battles, and the player's
in-game battle partner keep their existing obedience exemptions. Existing
species-specific obedience rules remain in force. Wayfarer does not derive its
obedience threshold from regional badge flags, and a regional eighth badge does
not bypass the TR cap. Other product builds keep their existing obedience behavior.

### Missing-badge catch penalty

The configured missing-badge catch penalty continues to use its existing badge
count, level thresholds, and cumulative catch-rate reduction. Wild encounter
projection and the level cap do not alter its calculation. A wild Pokémon may
therefore be harder to catch under that rule and may also disobey after capture
when its obedience reference level exceeds the level cap.

Under the current Generation IX rule, the capture runtime counts its existing
eight badge flags and clamps the result to eight. Starting at the current badge
count, each threshold below the wild Pokémon's level multiplies the catch odds
by `4 / 5` using integer arithmetic. The thresholds remain 25, 30, 35, 40, 45,
50, 55, 60, and 100 for indices zero through eight. This feature does not
replace that badge source with global badge count.

### Shared implementation authority

Every covered Wayfarer experience source calls one shared reduction helper so
award ordering and rounding cannot drift. Exp. Candy and Rare Candy never call
that helper. All Wayfarer obedience checks call one shared level cap resolver.
The resolver reads TR rather than a regional badge count or the TR save variable
as though it were already a Pokémon level.

The existing generic `EXP_CAP_SOFT` behavior is not the authority for this
feature. Its progressively smaller divisors do not implement the flat one-half
rule. Wayfarer may reuse its call sites only after they route through the rules
defined here.

The cap is derived from saved TR, and obedience uses existing Pokémon
ownership, met-level, and current-level data. There is no separately saved cap
or new per-Pokémon state.

### Coverage

Deterministic tests cover the cap curve (every anchor, interpolation, range,
monotonicity), numerical awards below, at, crossing and above the cap, the
one-point minimum, and challenge-cap ordering. The behavior contract also
requires:

1. Battle participation, catch experience, Exp. Share, and Day Care all use
   the shared reduction.
2. Exp. Candy and Rare Candy keep their ordinary rewards below, at, and above
   the cap.
3. Same-OT Pokémon are checked by met level and foreign-OT Pokémon by current
   level, at, below and above the cap; Eggs always obey; each retained
   battle-format exemption holds.
4. Raising TR changes obedience immediately, with no separately persisted cap.
5. Missing-badge catch odds are unaffected by the cap.

## References

- [Trainer Rating lifecycle](player-trainer-rating.md#trainer-rating-lifecycle)
- [Level-cap configuration](../../game/include/config/caps.h)
- [Level-cap runtime](../../game/src/caps.c)
- [Experience awards](../../game/src/battle_script_commands.c)
- [Obedience runtime](../../game/src/battle_util.c)
