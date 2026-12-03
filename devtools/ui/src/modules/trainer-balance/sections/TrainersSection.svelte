<script lang="ts">
  import type { BalanceLab } from "../lab.svelte.js"
  import DormantMoves from "../parts/DormantMoves.svelte"
  import MovePoolEditor from "../parts/MovePoolEditor.svelte"
  import RosterEditor from "../parts/RosterEditor.svelte"
  import TeamSummary from "../parts/TeamSummary.svelte"
  import TrainerHeading from "../parts/TrainerHeading.svelte"
  import TrainerList from "../parts/TrainerList.svelte"
  import TrainerReference from "../parts/TrainerReference.svelte"
  import TrainerSettings from "../parts/TrainerSettings.svelte"

  /** Trainers: the trainer list and the selected trainer's settings, team, roster and pool. */
  let { lab }: { lab: BalanceLab } = $props()
</script>

<div class="workspace">
  <TrainerList {lab} />
  <aside class="trainer-panel" aria-label="Selected trainer">
    <TrainerHeading {lab} />
    {#if lab.selected.trainer.doubleBattle}<p class="hint" data-testid="double-battle-note">
        A double battle: both leaders send Pokémon from the shared roster in order. Leagues are
        singles only, so this entry is not in the league pool.
      </p>{/if}
    <p class="hint provenance">{lab.selected.trainer.trSource}</p>
    <TrainerSettings {lab} />
    <TeamSummary {lab} />
    <DormantMoves {lab} />
    <RosterEditor {lab} />
    <MovePoolEditor {lab} />
    <TrainerReference {lab} />
  </aside>
</div>
