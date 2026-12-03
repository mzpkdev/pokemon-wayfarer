<script lang="ts">
  import {
    ALOOF_MARGIN,
    AWAY_COST,
    FATIGUE,
    HOME_REGIONS,
    INVITATIONS,
    INVITATION_INTERVAL,
    LINEUP_SIZE,
    QUALIFYING_TR,
    REGION_BADGES,
    TRAVELLER_AWAY_COST,
    WILLINGNESS_FLOOR,
  } from "../engine.js"
  import { reflect } from "../format.js"
  import type { BalanceLab } from "../lab.svelte.js"
  import InvitationEvent from "../parts/InvitationEvent.svelte"
  import InvitationTable from "../parts/InvitationTable.svelte"
  import LabDoors from "../parts/LabDoors.svelte"

  /** League: the invitation simulator, its rules, the invitations and the selected event. */
  let { lab }: { lab: BalanceLab } = $props()
</script>

<section class="league window" aria-label="Invitation simulator">
  <div class="panel-title">
    <h2>
      Invitation simulator <span
        >world progress {lab.worldProgress} · Indigo {lab.simulation.badges.Indigo} badges · Hoenn
        {lab.simulation.badges.Hoenn} badges</span
      >
    </h2>
    <div class="league-controls">
      <label
        >Invitations<input
          aria-label="Invitations"
          type="number"
          min="1"
          max={INVITATIONS.max}
          step="1"
          value={lab.invitationChoices.length}
          onchange={(event) => {
            lab.setInvitationCount(event.currentTarget.valueAsNumber)
            reflect(event.currentTarget, lab.invitationChoices.length, true)
          }}
        /></label
      >
      {#each HOME_REGIONS as region (region)}
        <label
          >{region}<input
            aria-label={`${region} badges`}
            type="number"
            min="0"
            max={REGION_BADGES}
            step="1"
            value={lab.badgeSplit[region]}
            onchange={(event) => {
              lab.setRegionBadges(region, event.currentTarget.valueAsNumber)
              reflect(event.currentTarget, lab.badgeSplit[region], true)
            }}
          /></label
        >
      {/each}
      {#if lab.badgeSplitSet}
        <button type="button" class="day-button" onclick={lab.resetBadgeSplit}
          >Follow badge total</button
        >
      {/if}
    </div>
  </div>
  <p class="hint league-note" data-testid="badge-split-note">
    {lab.badgeSplitSet
      ? `Badge split set by hand: ${HOME_REGIONS.map((region) => `${region} ${lab.badgeSplit[region]}`).join(", ")}${
          HOME_REGIONS.reduce((sum, region) => sum + lab.badgeSplit[region], 0) === lab.badgeFloor
            ? ""
            : ` (the player TR gives ${lab.badgeFloor} badges)`
        }.`
      : `Badge split from the ${lab.badgeFloor} badges of the player TR, filling Kanto, Johto, then Hoenn (${REGION_BADGES} each).`}
  </p>
  <p class="hint league-note">
    The player qualifies at player TR {QUALIFYING_TR} (day 0 here). A league phones every {INVITATION_INTERVAL}
    in-game days, counted from qualifying and restarted when an invitation resolves; no countdown runs
    while an invitation or accepted event is pending (here the player arrives the day they accept). The
    countdown counts only forward day advances: a clock turned back neither advances nor resets it. A
    league calls only where the player is known: Indigo with a Kanto or Johto badge, Hoenn with a Hoenn
    badge, and the Sevii Masters, whose caretaker calls, once the player has won both Indigo and Hoenn;
    with none, no call is made and the countdown keeps waiting. Each call takes the next number on a call
    counter, and among the eligible leagues the one whose last call has the lowest number calls (never
    counts as least recent); ties go to the most badges (Indigo = Kanto + Johto, Hoenn = Hoenn; the Masters
    has none), then to Indigo. A single eligible league calls every time. Accepting freezes the lineup,
    and the event waits for the player: one attempt, a loss ends it. Declining runs it without them. The
    reigning champion is the player after a win, otherwise the lineup’s strongest (last in battle order).
    A Master is anyone, the player or a notable trainer, who has been champion at both Indigo and Hoenn
    (a Masters title never counts). The Masters Gallery tallies each Masters winner’s wins (listed here
    by event). Days never change anyone’s strength.
  </p>
  <p class="hint league-note">
    Each event gives every league-eligible trainer (singles only: no Red, no Tate & Liza) a
    willingness of 100 − travel cost − fatigue, at least {WILLINGNESS_FLOOR}. Travel cost is 0 at
    home (a trainer whose home region is a location region, or anyone at the neutral Sevii Masters);
    away it is
    {TRAVELLER_AWAY_COST} for a trainer with the traveller trait and {AWAY_COST} for everyone else. Fatigue
    is {FATIGUE} for a trainer in the lineup of the most recent resolved event. The league score is floor(TR
    × willingness / 100). The top {LINEUP_SIZE} trainers who are not aloof are the base lineup, and its
    strongest team level is the base lineup level; an aloof trainer joins only when their team level is
    at most the base lineup level + {ALOOF_MARGIN}, aloof trainers are never compared with each
    other, and with no base lineup every aloof trainer skips. The top {LINEUP_SIZE}
    of everyone who joins (ties in catalog order, standing in for characterId) make the lineup, which
    fights by ascending TR, strongest last. At the Sevii Masters the aloof rule is off (everyone joins,
    so there is no base lineup), and notable trainers who are Masters get guaranteed seats, the highest
    league scores first when more than {LINEUP_SIZE} are Masters; the seats left go to the highest league
    scores. There is no randomness.
  </p>
  {#if !lab.simulation.qualified}
    <p class="hint league-note" data-testid="not-qualified">
      No league calls: player TR {lab.playerTR} is below {QUALIFYING_TR}.
    </p>
  {:else if !lab.simulation.invitations.length}
    <p class="hint league-note" data-testid="not-qualified">
      No league calls: the player holds no badges, so no league knows them.
    </p>
  {:else}
    <InvitationTable {lab} />
  {/if}
  {#if lab.event}
    <InvitationEvent event={lab.event} />
  {/if}
</section>
<LabDoors
  docs={[
    { path: "specs/leagues.md", title: "Leagues" },
    {
      path: "specs/wayfarer-interregional-league-circuit.md",
      title: "Interregional League circuit",
    },
  ]}
/>
