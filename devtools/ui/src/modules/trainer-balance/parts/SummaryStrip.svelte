<script lang="ts">
  import { LINEUP_SIZE, ROSTER_SIZE } from "../engine.js"
  import type { BalanceLab } from "../lab.svelte.js"

  let { lab }: { lab: BalanceLab } = $props()
</script>

<section class="summary-strip" aria-label="Roster and cap summary">
  <div class="window">
    <span class="eyebrow">Incomplete rosters</span>
    <strong class="gap-value {lab.gaps.length ? 'risk' : 'even'}" data-testid="roster-gap-count"
      >{lab.gaps.length}</strong
    >
    <span class="hint" data-testid="roster-gap-list"
      >{lab.gaps.length
        ? `Short of ${ROSTER_SIZE}: ${lab.gaps.map((gap) => `${gap.name} ${gap.length}/${ROSTER_SIZE}`).join(", ")}`
        : `Every roster lists ${ROSTER_SIZE} Pokémon`}</span
    >
  </div>
  <div class="window">
    <span class="eyebrow">Above the level cap</span>
    <strong data-testid="above-cap">{lab.aboveCap}</strong>
    <span class="hint">Trainers whose team level exceeds Lv. {lab.cap}</span>
  </div>
  <div class="window">
    <span class="eyebrow">Indigo finalist</span>
    <strong data-testid="league-finalist"
      >{lab.indigo.lineup.at(-1)?.trainer.name ?? "—"}
      {lab.indigo.lineup.at(-1)?.tr ?? ""}</strong
    >
    <span class="hint"
      >Strongest of a fresh Indigo lineup, the top {LINEUP_SIZE} by league score at world progress
      {lab.worldProgress}</span
    >
  </div>
</section>
