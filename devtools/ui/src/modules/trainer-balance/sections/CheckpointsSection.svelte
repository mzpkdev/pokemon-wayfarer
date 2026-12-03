<script lang="ts">
  import type { BalanceLab } from "../lab.svelte.js"
  import CheckpointTable from "../parts/CheckpointTable.svelte"
  import Milestones from "../parts/Milestones.svelte"
  import TrainerHeading from "../parts/TrainerHeading.svelte"
  import TrainerList from "../parts/TrainerList.svelte"
  import LabDoors from "../parts/LabDoors.svelte"
  import TeamLevelChart from "../TeamLevelChart.svelte"

  /**
   * Checkpoints: the trainer list and the selected trainer across world progress: the checkpoint
   * report, the milestones and the team level chart.
   */
  let { lab }: { lab: BalanceLab } = $props()
</script>

<div class="workspace">
  <div class="workspace-side">
    <TrainerList {lab} />
    <LabDoors
      docs={[
        { path: "specs/notable-trainers.md", title: "Notable trainers" },
        { path: "specs/player-trainer-rating.md", title: "Player Trainer Rating" },
      ]}
    />
  </div>
  <aside class="trainer-panel window" aria-label="Selected trainer">
    <TrainerHeading {lab} />
    <CheckpointTable {lab} />
    <Milestones {lab} />
    <TeamLevelChart
      name={lab.selected.trainer.name}
      points={lab.chart}
      milestones={lab.milestones}
      playerTR={lab.playerTR}
    />
  </aside>
</div>
