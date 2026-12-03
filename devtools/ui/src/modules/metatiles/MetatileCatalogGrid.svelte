<script lang="ts">
  import type { CatalogMetatile, MetatileTileset } from "./catalog.js"
  import { metatileScopedLabel } from "./catalog.js"
  import { cn } from "../../lib/cn.js"
  import MetatilePreview from "./MetatilePreview.svelte"

  type Props = {
    includeUnused: boolean
    metatiles: readonly CatalogMetatile[]
    selectedId: number | null
    tileset: MetatileTileset
    onSelect?: (metatile: CatalogMetatile) => void
  }

  let { includeUnused, metatiles, selectedId, tileset, onSelect }: Props = $props()
</script>

{#if metatiles.length === 0}
  <p class="m-0 p-5 text-sm text-ink-3">
    {includeUnused
      ? "No source metatiles match the current filter."
      : "This tileset has no metatiles used by maps in this render context."}
  </p>
{:else}
  <div class="checker p-4">
    <div
      class="grid grid-cols-[repeat(auto-fill,48px)] justify-center gap-[3px]"
      role="group"
      aria-label={`${tileset.tilesetId} metatiles`}
    >
      {#each metatiles as metatile (metatile.sourceId)}
        {@const selected = selectedId === metatile.id}
        <button
          type="button"
          class={cn(
            "relative block size-12 p-0 hover:z-10 hover:outline-2 hover:outline-ink",
            selected &&
              "z-10 shadow-[0_0_0_5px_var(--color-ink)] outline-3 outline-offset-1 outline-room hover:outline-3 hover:outline-room",
          )}
          title={metatileScopedLabel(metatile)}
          aria-label={metatileScopedLabel(metatile)}
          aria-pressed={selected}
          onclick={() => onSelect?.(metatile)}
        >
          <MetatilePreview {metatile} size={48} {tileset} />
        </button>
      {/each}
    </div>
  </div>
{/if}

<style>
  /* Transparent-pixel checkerboard behind the atlas, as in image editors. */
  .checker {
    background-color: #e4e4e2;
    background-image:
      linear-gradient(45deg, #d4d4d1 25%, transparent 25%),
      linear-gradient(-45deg, #d4d4d1 25%, transparent 25%),
      linear-gradient(45deg, transparent 75%, #d4d4d1 75%),
      linear-gradient(-45deg, transparent 75%, #d4d4d1 75%);
    background-size: 16px 16px;
    background-position:
      0 0,
      0 8px,
      8px -8px,
      -8px 0;
  }
</style>
