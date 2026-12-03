<script lang="ts">
  import { NEAR_BAND } from "../engine.js"
  import { signed } from "../format.js"
  import type { BalanceLab } from "../lab.svelte.js"
  import LabDoors from "../parts/LabDoors.svelte"

  /** Gym ladder: the Gym Leader entries by TR, each below, near or above the player TR. */
  let { lab }: { lab: BalanceLab } = $props()
</script>

<section class="league window" aria-label="Gym ladder">
  <div class="panel-title">
    <h2>
      Gym ladder <span
        >{lab.ladder.length} Gym Leader entries at world progress {lab.worldProgress}</span
      >
    </h2>
    <span class="hint" data-testid="ladder-counts"
      >{lab.ladder.filter((row) => row.mark === "below").length} below · {lab.ladder.filter(
        (row) => row.mark === "near",
      ).length} near · {lab.ladder.filter((row) => row.mark === "above").length} above</span
    >
  </div>
  <p class="hint league-note">
    Sorted by TR. Near means within {NEAR_BAND} of the player TR ({lab.playerTR}); below and above
    are further away.
  </p>
  <ol class="ladder" data-testid="gym-ladder">
    {#each lab.ladder as row (row.trainer.id)}
      <li class="ladder-row {row.mark}" data-testid={`ladder-${row.trainer.id}`}>
        <span>{row.trainer.name}{row.trainer.doubleBattle ? " · double battle" : ""}</span><span
          class="numeric">TR {row.tr}</span
        ><span class="gap-chip {row.mark === 'near' ? 'even' : row.mark}"
          >{row.mark} {signed(row.gap)}</span
        >
      </li>
    {/each}
  </ol>
</section>
<LabDoors
  docs={[
    { path: "specs/player-trainer-rating.md", title: "Player Trainer Rating" },
    { path: "specs/notable-trainers.md", title: "Notable trainers" },
  ]}
/>
