<script lang="ts">
  import type { CatalogMetatile, MetatileTileset } from "./catalog.js"
  import { metatileScopedLabel } from "./catalog.js"
  import { fieldDoorHref, type FieldMapIndex } from "./fieldDoors.js"
  import CollapsibleSection from "../../ui/CollapsibleSection.svelte"
  import Door from "../../ui/Door.svelte"
  import Window from "../../ui/Window.svelte"
  import MetatilePreview from "./MetatilePreview.svelte"

  type Props = {
    metatile: CatalogMetatile | null
    tileset: MetatileTileset | null
    /** Maps Field can open, once Field's map list is read. */
    fieldMaps: FieldMapIndex | "loading" | "unavailable"
  }

  let { metatile, tileset, fieldMaps }: Props = $props()

  const hexadecimal = (value: number): string => `0x${value.toString(16).toUpperCase()}`

  const tileLabel = (layer: number, quadrant: number): string => {
    const positions = ["top left", "top right", "bottom left", "bottom right"]
    return `Layer ${layer + 1} · ${positions[quadrant] ?? `quadrant ${quadrant}`}`
  }

  const doorHref = (mapName: string): string | null => {
    return typeof fieldMaps === "string" ? null : fieldDoorHref(fieldMaps, mapName)
  }

  const placementsLabel = (usage: CatalogMetatile["usedBy"][number]): string => {
    return usage.placements
      .map(
        (placement) =>
          `collision ${hexadecimal(placement.collision)} · elevation ${placement.elevation} (${placement.count})`,
      )
      .join("; ")
  }
</script>

<Window
  as="aside"
  class="min-w-0 self-start overflow-x-hidden lg:col-start-2 xl:col-start-auto overflow-y-auto xl:sticky xl:top-[7.5rem] xl:max-h-[calc(100vh-9rem)]"
  aria-live="polite"
  aria-label="Metatile inspector"
>
  {#if !metatile || !tileset}
    <div class="border-b-2 border-ink bg-room px-4 py-3 text-room-ink">
      <span class="text-label text-room-ink">Inspector</span>
      <h2 class="m-0 mt-0.5 font-display text-[1.6rem] leading-tight font-semibold">
        No metatile selected
      </h2>
    </div>
    <p class="m-0 p-4 text-sm leading-6 text-ink-2">
      Select a metatile in the atlas to inspect its scoped ID, source tiles, attributes and map use.
    </p>
  {:else}
    <div class="border-b-2 border-ink bg-room px-4 py-3 text-room-ink">
      <span class="text-label text-room-ink">Metatile</span>
      <h2 class="m-0 mt-1 font-mono text-lg leading-snug font-medium break-all">
        {metatileScopedLabel(metatile)}
      </h2>
    </div>
    <div class="grid min-w-0 grid-cols-[auto_minmax(0,1fr)] items-start gap-4 p-4">
      <MetatilePreview class="border-2 border-ink" {metatile} size={96} {tileset} />
      <dl class="m-0 grid min-w-0 gap-2 text-xs">
        <div class="grid gap-0.5">
          <dt class="text-label text-[10px]">Local ID</dt>
          <dd class="m-0 font-mono break-words text-ink">
            {metatile.id} · {hexadecimal(metatile.id)}
          </dd>
        </div>
        <div class="grid gap-0.5">
          <dt class="text-label text-[10px]">Tileset</dt>
          <dd class="m-0 font-mono break-all text-ink">{tileset.tilesetId}</dd>
        </div>
        <div class="grid gap-0.5">
          <dt class="text-label text-[10px]">Layer</dt>
          <dd class="m-0 text-ink">{tileset.kind}</dd>
        </div>
      </dl>
    </div>
    <dl
      class="m-0 grid grid-cols-[auto_minmax(0,1fr)] gap-x-4 gap-y-1.5 border-y-2 border-line px-4 py-3 text-[0.8rem]"
    >
      <dt class="text-ink-3">Raw attributes</dt>
      <dd class="m-0 text-right font-mono break-all">{hexadecimal(metatile.attributes.raw)}</dd>
      <dt class="text-ink-3">Behavior</dt>
      <dd class="m-0 text-right font-mono break-all">
        {metatile.attributes.behaviorName ?? hexadecimal(metatile.attributes.behavior)}
      </dd>
      <dt class="text-ink-3">Behavior ID</dt>
      <dd class="m-0 text-right font-mono">
        {metatile.attributes.behavior} · {hexadecimal(metatile.attributes.behavior)}
      </dd>
      <dt class="text-ink-3">Layer type</dt>
      <dd class="m-0 text-right font-mono">
        {metatile.attributes.layerType} · {hexadecimal(metatile.attributes.layerType)}
      </dd>
    </dl>
    <CollapsibleSection title="Source tiles" count={metatile.tiles.length} open>
      <ol class="m-0 grid min-w-0 list-none divide-y-2 divide-line p-0">
        {#each metatile.tiles.toSorted((left, right) => left.layer - right.layer || left.quadrant - right.quadrant) as tile (`${tile.layer}:${tile.quadrant}`)}
          <li class="grid min-w-0 gap-0.5 px-4 py-2 text-xs">
            <div class="flex min-w-0 items-center justify-between gap-3">
              <span class="min-w-0 break-words text-ink"
                >{tileLabel(tile.layer, tile.quadrant)}</span
              >
              <span class="shrink-0 font-mono font-medium text-room-text"
                >{hexadecimal(tile.tileId)}</span
              >
            </div>
            <p class="m-0 font-mono text-[0.68rem] leading-5 break-words text-ink-3">
              {tile.source} · source tile {hexadecimal(tile.sourceTileId)} · palette {tile.paletteId}{tile.horizontalFlip
                ? " · flip H"
                : ""}{tile.verticalFlip ? " · flip V" : ""}
            </p>
          </li>
        {/each}
      </ol>
    </CollapsibleSection>
    <CollapsibleSection title="Used by maps" count={metatile.usedBy.length}>
      {#if metatile.usedBy.length === 0}
        <p class="m-0 p-4 text-sm text-ink-3">No rendered source layout uses this metatile.</p>
      {:else}
        <ul class="m-0 grid min-w-0 list-none gap-3 p-4">
          {#each metatile.usedBy as usage (`${usage.mapId}:${usage.layoutId}`)}
            {@const href = doorHref(usage.mapName)}
            <li class="grid min-w-0 gap-1.5">
              {#if href}
                <Door {href} room="field" title={usage.mapName} detail={`${usage.count} blocks`} />
              {:else}
                <div class="grid min-w-0 gap-0.5 border-2 border-line bg-paper px-3 py-2">
                  <b class="text-sm break-words">{usage.mapName}</b>
                  <span class="text-xs text-ink-3"
                    >{fieldMaps === "loading"
                      ? "Checking Field…"
                      : fieldMaps === "unavailable"
                        ? "Field map list unavailable"
                        : "Not drawn in Field"} · {usage.count}
                    blocks</span
                  >
                </div>
              {/if}
              <p class="m-0 px-0.5 font-mono text-[0.68rem] leading-5 break-all text-ink-3">
                {usage.mapId} · {usage.layoutId}
              </p>
              <p class="m-0 px-0.5 font-mono text-[0.68rem] leading-5 break-words text-ink-3">
                {placementsLabel(usage)}
              </p>
            </li>
          {/each}
        </ul>
      {/if}
    </CollapsibleSection>
  {/if}
</Window>
