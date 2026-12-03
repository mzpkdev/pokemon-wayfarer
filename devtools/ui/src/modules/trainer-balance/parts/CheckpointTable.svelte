<script lang="ts">
  import type { BalanceLab } from "../lab.svelte.js"

  /** The selected trainer at each world progress checkpoint. */
  let { lab }: { lab: BalanceLab } = $props()
</script>

<p class="hint">
  TR = start TR + (peak TR − start TR) × the archetype’s growth % (a whole percent), halves rounded
  up.
</p>
<div class="growth-scroll">
  <table class="growth-table" data-testid="growth-table">
    <thead
      ><tr
        ><th>World progress</th>{#each lab.growth as point}<th
            class:current={point.world === lab.worldProgress}>{point.world}</th
          >{/each}</tr
      ></thead
    >
    <tbody>
      <tr
        ><th>TR</th>{#each lab.growth as point}<td class:current={point.world === lab.worldProgress}
            >{point.tr}</td
          >{/each}</tr
      >
      <tr
        ><th>Team level</th>{#each lab.growth as point}<td
            class:current={point.world === lab.worldProgress}>{point.teamLevel}</td
          >{/each}</tr
      >
      {#each lab.settings.roster as slot, index (index)}<tr
          class="growth-slot"
          data-testid={`growth-slot-${index + 1}`}
          ><th
            >Slot {index + 1}{#if slot.isAce}<span class="ace-chip">Ace</span>{/if}</th
          >{#each lab.growth as point}{@const member = point.team[index]}<td
              class:current={point.world === lab.worldProgress}
              >{#if member}<span class="growth-species">{member.species}</span><small
                  >Lv {member.level}</small
                >
                <ul class="growth-moves">
                  {#each member.moves as move, moveIndex (moveIndex)}<li
                      class:pool={move.source === "pool"}
                      title={move.source}
                    >
                      {move.move}
                    </li>{/each}
                </ul>{:else}<span class="muted">—</span>{/if}</td
            >{/each}</tr
        >{/each}
      <tr data-testid="growth-battle-order"
        ><th>Battle order</th>{#each lab.growth as point}<td
            class:current={point.world === lab.worldProgress}
            ><ol class="growth-order">
              {#each point.battleOrder as member (member.slot)}<li>
                  {member.species}{#if member.isAce}<span class="ace-chip">Ace</span>{/if}
                </li>{/each}
            </ol></td
          >{/each}</tr
      >
      <tr data-testid="growth-dormant"
        ><th>Dormant entries</th>{#each lab.growth as point}<td
            class:current={point.world === lab.worldProgress}>{point.dormant}</td
          >{/each}</tr
      >
      <tr data-testid="growth-ai-tier"
        ><th>AI tier</th>{#each lab.growth as point}<td
            class:current={point.world === lab.worldProgress}>{point.aiTier.name}</td
          >{/each}</tr
      >
    </tbody>
  </table>
</div>
