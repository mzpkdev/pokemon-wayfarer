<script lang="ts">
  import type { MapCatalog } from "./catalog.js"

  type Props = {
    builds: MapCatalog["builds"]
    activeBuildId: string
    onSelectBuild?: (buildId: string) => void
  }

  let { builds, activeBuildId, onSelectBuild }: Props = $props()
</script>

<label class="grid gap-1.5">
  <span class="text-label">Game build</span>
  <select
    class="w-full border-2 border-ink bg-surface px-2.5 py-1.5 text-sm text-ink"
    value={activeBuildId}
    onchange={(event) => onSelectBuild?.(event.currentTarget.value)}
  >
    {#each builds as build (build.id)}
      <option value={build.id}>{build.label} ({build.mapCount} maps)</option>
    {/each}
  </select>
</label>
