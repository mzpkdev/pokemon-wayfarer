<script lang="ts">
  import Checkbox from "../../ui/Checkbox.svelte"

  type Props = {
    kinds: readonly { label: string; count: number; visible: boolean }[]
    onToggle?: (label: string, visible: boolean) => void
  }

  let { kinds, onToggle }: Props = $props()
</script>

<section class="window max-w-[52rem] px-3 py-2.5" aria-label="Object filters">
  <div class="flex items-baseline justify-between gap-4">
    <h2 class="m-0 text-label">Object filters</h2>
    <span class="font-mono text-xs text-ink-3">
      {kinds.filter((kind) => kind.visible).length}/{kinds.length} kinds
    </span>
  </div>
  <div class="mt-2 grid grid-cols-2 gap-x-4 gap-y-2 sm:grid-cols-3 xl:grid-cols-4">
    {#each kinds as kind (kind.label)}
      <Checkbox
        checked={kind.visible}
        onCheckedChange={(visible) => onToggle?.(kind.label, visible)}
        >{kind.label} ({kind.count})</Checkbox
      >
    {/each}
  </div>
</section>
