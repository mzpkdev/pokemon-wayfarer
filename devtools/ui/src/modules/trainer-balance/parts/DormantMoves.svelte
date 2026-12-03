<script lang="ts">
  import { dormantReasonText } from "../engine.js"
  import type { BalanceLab } from "../lab.svelte.js"
  import SectionLabel from "./SectionLabel.svelte"

  /** The move pool entries no member takes at the current TR, with why. */
  let { lab }: { lab: BalanceLab } = $props()
</script>

<SectionLabel title="Dormant pool moves"
  >Entries no member takes at TR {lab.selected.tr}</SectionLabel
>
{#if lab.selected.dormant.length}<ul class="dormant-list" data-testid="dormant">
    {#each lab.selected.dormant as entry (entry.index)}<li
        data-testid={`dormant-${entry.index + 1}`}
      >
        <span class="slot">{entry.index + 1}</span><strong>{entry.move}</strong
        >{#if entry.fromLevel !== null}<small>from Lv {entry.fromLevel}</small>{/if}<span
          class="dormant-reason">{dormantReasonText(entry)}</span
        >
      </li>{/each}
  </ul>{:else}<p class="hint dormant-none" data-testid="dormant">
    None: every pool entry is assigned.
  </p>{/if}
