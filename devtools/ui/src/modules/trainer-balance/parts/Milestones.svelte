<script lang="ts">
  import { milestoneEventText } from "../engine.js"
  import type { BalanceLab } from "../lab.svelte.js"
  import SectionLabel from "./SectionLabel.svelte"

  /** Every player TR where the selected trainer's team changes, with the player TR marked. */
  let { lab }: { lab: BalanceLab } = $props()
</script>

<SectionLabel title="Milestones"
  >Player TR where {lab.selected.trainer.name}’s team changes</SectionLabel
>
<ol class="timeline" data-testid="milestones">
  {#each lab.milestones as milestone, index (milestone.worldProgress)}{@const next =
      lab.milestones[index + 1]}
    <li
      class:current={milestone.worldProgress === lab.playerTR}
      class:past={milestone.worldProgress < lab.playerTR}
      aria-current={milestone.worldProgress === lab.playerTR ? "step" : undefined}
      data-testid={`milestone-${milestone.worldProgress}`}
    >
      <span class="timeline-at">{milestone.worldProgress}</span><span
        >{milestone.events.map((event) => milestoneEventText(event, milestone)).join(" · ")}</span
      >
    </li>
    {#if milestone.worldProgress < lab.playerTR && (!next || next.worldProgress > lab.playerTR)}<li
        class="timeline-now"
        data-testid="milestone-now"
      >
        <span class="timeline-at">{lab.playerTR}</span><span>Player TR now</span>
      </li>{/if}{/each}
</ol>
