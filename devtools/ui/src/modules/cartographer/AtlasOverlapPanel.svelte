<script lang="ts">
  import type { AtlasLayoutOverlap } from "./geography.js"

  type Props = {
    overlaps: readonly AtlasLayoutOverlap[]
    visible: boolean
  }

  let { overlaps, visible }: Props = $props()
</script>

{#if visible && overlaps.length > 0}
  <section class="window w-full max-w-[40rem] px-3 py-2.5" aria-label="Overlap details">
    <h2 class="m-0 flex items-center gap-2 text-label">
      <span class="size-2.5 border-2 border-ink bg-gold" aria-hidden="true"></span>Overlaps
    </h2>
    <p class="mt-1 mb-2 text-xs leading-5 text-ink-2">
      These rectangles overlap in the current atlas layout. They do not identify a source-data
      error.
    </p>
    <ul class="m-0 grid max-h-40 list-none gap-1.5 overflow-y-auto p-0">
      {#each overlaps as overlap (`${overlap.maps[0]}:${overlap.maps[1]}`)}
        <li class="border-2 border-line bg-paper px-3 py-2 text-xs">
          <p class="m-0 font-mono text-ink">
            {overlap.maps[0]} × {overlap.maps[1]}
          </p>
          <p class="mt-1 mb-0 text-ink-3">
            Shared area: <span class="font-mono">{overlap.area.width} × {overlap.area.height}</span>
            metatiles at <span class="font-mono">({overlap.area.x}, {overlap.area.y})</span>.
          </p>
        </li>
      {/each}
    </ul>
  </section>
{/if}
