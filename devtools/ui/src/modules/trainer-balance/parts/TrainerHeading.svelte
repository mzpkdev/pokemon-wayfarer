<script lang="ts">
  import type { BalanceLab } from "../lab.svelte.js"

  let { lab }: { lab: BalanceLab } = $props()

  // The display face draws "&" badly, so it is set in the UI face.
  let nameParts = $derived(lab.selected.trainer.name.split("&"))
</script>

<div class="selected-heading">
  <div>
    <span class="eyebrow">{lab.selected.trainer.region} · {lab.selected.trainer.role}</span>
    <h2>
      {#each nameParts as part, index (index)}{#if index > 0}<span class="amp">&amp;</span
          >{/if}{part}{/each}{#if lab.selected.trainer.doubleBattle}<span
          class="prototype-chip double-chip"
          data-testid="double-battle">Double battle</span
        >{/if}
    </h2>
  </div>
  <div class="tr-badge">
    <span>TR</span><strong data-testid="selected-tr">{lab.selected.tr}</strong>
  </div>
</div>
