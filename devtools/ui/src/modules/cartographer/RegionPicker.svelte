<script lang="ts">
  import type { MapCatalog } from "./catalog.js"
  import Button from "../../ui/Button.svelte"
  import { cn } from "../../lib/cn.js"

  type Props = {
    regions: MapCatalog["regions"]
    activeRegionId: string
    onSelectRegion?: (regionId: string) => void
  }

  let { regions, activeRegionId, onSelectRegion }: Props = $props()
</script>

<nav class="grid gap-1.5" aria-label="Regions">
  <h3 class="m-0 flex items-baseline justify-between text-label">
    Regions<span class="font-mono text-xs text-ink-3 normal-case">{regions.length}</span>
  </h3>
  <div class="grid gap-1">
    {#each regions as region}
      {@const active = region.id === activeRegionId}
      <Button
        class={cn(
          "flex min-w-0 items-baseline justify-between gap-2 px-2.5 py-1 text-left text-sm",
          !active && "border-line",
        )}
        variant={active ? "selected" : "subtle"}
        aria-pressed={active}
        onclick={() => onSelectRegion?.(region.id)}
      >
        <span class="truncate">{region.label}</span>
        <small class="shrink-0 font-mono text-[11px] font-normal">{region.mapCount} maps</small>
      </Button>
    {/each}
  </div>
</nav>
