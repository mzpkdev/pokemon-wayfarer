<script lang="ts">
  import type { CatalogMap, CatalogObject, CatalogWarp } from "./catalog.js"
  import type { ObjectSelection, WarpSelection } from "./types.js"
  import { mapImageUrl } from "./urls.js"
  import { objectPlaceholderFor } from "./object-placeholders.js"
  import Button from "../../ui/Button.svelte"
  import InspectorHead from "./InspectorHead.svelte"
  import CollapsibleSection from "../../ui/CollapsibleSection.svelte"
  import { cn } from "../../lib/cn.js"

  type Props = {
    maps: readonly CatalogMap[]
    selectedMap: CatalogMap | null
    selectedWarp: WarpSelection | null
    selectedObject: ObjectSelection | null
    renderedMapNames: ReadonlySet<string>
    onSelectWarp?: (warp: CatalogWarp) => void
    onSelectObject?: (object: CatalogObject) => void
    onFocusMap?: (name: string) => void
    /** Region the map belongs to, for the inspector's caption. */
    regionLabel?: string
    /** Deselects the map and closes the inspector. */
    onClose?: () => void
  }

  let {
    maps,
    selectedMap,
    selectedWarp,
    selectedObject,
    renderedMapNames,
    onSelectWarp,
    onSelectObject,
    onFocusMap,
    regionLabel,
    onClose,
  }: Props = $props()

  const destinationFor = (warp: CatalogWarp): CatalogMap | null => {
    return (
      maps.find((map) => map.name === warp.destinationMap || map.id === warp.destinationMapId) ??
      null
    )
  }

  const objectFor = (map: CatalogMap, selection: ObjectSelection | null): CatalogObject | null => {
    if (selection?.sourceMapName !== map.name) return null
    return map.objects.find((object) => object.objectId === selection.objectId) ?? null
  }

  const evidenceLabel = (evidence: CatalogObject["kind"]["evidence"]): string => {
    return {
      "trainer-type": "trainer type",
      graphics: "graphics",
      script: "script",
      fallback: "fallback",
    }[evidence]
  }
</script>

<aside
  class="window flex max-h-full min-h-0 min-w-0 flex-col overflow-y-auto"
  aria-label="Map inspector"
  aria-live="polite"
>
  {#if !selectedMap}
    <div class="p-4">
      <p class="m-0 text-label">Inspector</p>
      <h2 class="mt-1.5 mb-2 font-display text-2xl leading-tight font-semibold">No map selected</h2>
      <p class="m-0 text-sm leading-6 text-ink-2">
        Select a plotted map or use the source search to inspect its layout and exits.
      </p>
    </div>
  {:else}
    {@const objects = selectedMap.objects ?? []}
    {@const inspectedObject = objectFor(selectedMap, selectedObject)}
    {@const inspectedPlaceholder = inspectedObject ? objectPlaceholderFor(inspectedObject) : null}
    <InspectorHead
      caption={regionLabel ? `Map inspector · ${regionLabel}` : "Map inspector"}
      title={selectedMap.name}
      {onClose}
    />
    <div class="grid gap-4 p-4">
      <dl class="m-0 grid grid-cols-[auto_minmax(0,1fr)] gap-x-4 gap-y-1.5 text-sm">
        <dt class="text-ink-3">Source ID</dt>
        <dd class="m-0 break-words font-mono text-xs leading-5"><code>{selectedMap.id}</code></dd>
        <dt class="text-ink-3">Section</dt>
        <dd class="m-0 break-words font-mono text-xs leading-5">
          {selectedMap.mapSection ?? "Not assigned"}
        </dd>
        <dt class="text-ink-3">Layout</dt>
        <dd class="m-0 break-words">
          <span class="font-mono text-xs"
            >{selectedMap.layout.widthMetatiles} × {selectedMap.layout.heightMetatiles}</span
          > metatiles
        </dd>
        <dt class="text-ink-3">Render state</dt>
        <dd class="m-0 break-words">
          {renderedMapNames.has(selectedMap.name)
            ? "Rendered default-visible surface map"
            : "Not visible in the default cartographer"}
        </dd>
      </dl>
      {#if inspectedObject}
        <section
          class="border-2 border-ink bg-room-soft p-3"
          aria-labelledby="object-inspector-title"
        >
          <p id="object-inspector-title" class="m-0 text-label">Object inspector</p>
          <div class="mt-2.5 flex items-start gap-3">
            {#if inspectedObject.sprite}
              <div
                class="flex size-12 shrink-0 items-end justify-center border-2 border-ink bg-surface"
              >
                <img
                  src={mapImageUrl(inspectedObject.sprite.path)}
                  alt={inspectedObject.graphicsId}
                  width={inspectedObject.sprite.widthPixels}
                  height={inspectedObject.sprite.heightPixels}
                  class="max-h-10 max-w-10 object-contain [image-rendering:pixelated]"
                />
              </div>
            {:else if inspectedPlaceholder}
              <div
                class="object-placeholder flex size-12 shrink-0 items-center justify-center border-2 border-ink bg-surface"
                data-kind={inspectedPlaceholder.kind}
                aria-label={inspectedPlaceholder.label}
              >
                <span aria-hidden="true"></span>
              </div>
            {/if}
            <div class="min-w-0">
              <h3 class="m-0 break-words text-base font-semibold">
                {inspectedObject.kind.label}
              </h3>
              <p class="mt-0.5 mb-0 break-all font-mono text-[0.68rem] leading-5 text-ink-2">
                {inspectedObject.graphicsId} · ({inspectedObject.xMetatiles}, {inspectedObject.yMetatiles})
              </p>
            </div>
          </div>
          <dl
            class="m-0 mt-3 grid grid-cols-[auto_minmax(0,1fr)] gap-x-3 gap-y-1.5 border-t-2 border-ink/15 pt-3 text-xs"
          >
            <dt class="text-ink-2">Kind</dt>
            <dd class="m-0 text-right">
              {inspectedObject.kind.label} · {evidenceLabel(inspectedObject.kind.evidence)}
            </dd>
            {#if inspectedObject.kind.action}
              <dt class="text-ink-2">Action</dt>
              <dd class="m-0 break-all text-right">{inspectedObject.kind.action}</dd>
            {/if}
            <dt class="text-ink-2">Script</dt>
            <dd class="m-0 break-all text-right font-mono">{inspectedObject.script}</dd>
            <dt class="text-ink-2">Flag</dt>
            <dd class="m-0 break-all text-right font-mono">{inspectedObject.flag}</dd>
            <dt class="text-ink-2">Movement</dt>
            <dd class="m-0 break-all text-right font-mono">
              {inspectedObject.movementType} · {inspectedObject.movementRange.x} × {inspectedObject
                .movementRange.y}
            </dd>
            <dt class="text-ink-2">Trainer / state</dt>
            <dd class="m-0 break-all text-right font-mono">
              {inspectedObject.trainerType} · {inspectedObject.trainerSightOrBerryTreeId}
            </dd>
            {#if inspectedObject.sprite}
              <dt class="text-ink-2">Sprite</dt>
              <dd class="m-0 text-right font-mono">
                {inspectedObject.sprite.widthPixels} × {inspectedObject.sprite.heightPixels}px
              </dd>
              <dt class="col-span-2 border-t-2 border-ink/15 pt-2 text-ink-2">Resolved from</dt>
              <dd class="col-span-2 m-0 break-all font-mono text-[0.68rem]">
                {inspectedObject.sprite.source}
              </dd>
            {/if}
          </dl>
          {#if !inspectedObject.sprite}
            <div class="mt-2 border-t-2 border-ink/15 pt-2 text-xs">
              {#if inspectedPlaceholder}
                <p class="m-0 font-mono text-[0.68rem] text-ink-2">{inspectedPlaceholder.label}</p>
              {/if}
              <p class="mt-1 mb-0 flex gap-2 text-ink">
                <span class="mt-1 size-2.5 shrink-0 border-2 border-ink bg-ruby" aria-hidden="true"
                ></span>
                {inspectedObject.diagnostic?.message ??
                  "No source sprite resolved for this object. The map uses the fallback marker."}
              </p>
            </div>
          {/if}
        </section>
      {/if}
    </div>
    <div class="border-t-2 border-ink">
      <CollapsibleSection title="Exits" count={selectedMap.warps.length}>
        {#if selectedMap.warps.length === 0}
          <p class="m-0 p-4 text-sm text-ink-2">This map has no catalogued warp exits.</p>
        {:else}
          <ul class="m-0 grid min-w-0 list-none gap-1.5 p-3">
            {#each selectedMap.warps as warp (warp.warpId)}
              {@const destination = destinationFor(warp)}
              {@const selected =
                selectedWarp?.sourceMapName === selectedMap.name &&
                selectedWarp?.warpId === warp.warpId}
              <li class="min-w-0">
                <Button
                  class={cn(
                    "flex w-full min-w-0 items-center justify-between gap-3 px-2.5 py-1.5 text-left text-xs shadow-none",
                    selected ? "border-ink bg-room-soft" : "border-line",
                  )}
                  aria-pressed={selected}
                  onclick={() => onSelectWarp?.(warp)}
                >
                  <span class="shrink-0 font-mono"
                    >Warp {warp.warpId} · ({warp.xMetatiles}, {warp.yMetatiles})</span
                  >
                  <small
                    class="min-w-0 flex-1 break-words text-right font-mono text-[0.68rem] font-normal text-ink-3"
                    >{destination?.name ?? warp.destinationMap ?? warp.destinationMapId}</small
                  >
                </Button>
                {#if destination && renderedMapNames.has(destination.name) && selected}
                  <Button
                    class="mt-1.5 text-xs"
                    variant="solid"
                    onclick={() => onFocusMap?.(destination.name)}>Focus {destination.name}</Button
                  >
                {/if}
              </li>
            {/each}
          </ul>
        {/if}
      </CollapsibleSection>
      <CollapsibleSection title="Objects" count={objects.length}>
        {#if objects.length === 0}
          <p class="m-0 p-4 text-sm leading-6 text-ink-2">This map has no catalogued objects.</p>
        {:else}
          <ul class="m-0 grid min-w-0 list-none gap-1.5 p-3">
            {#each objects as object (object.objectId)}
              {@const selected =
                selectedObject?.sourceMapName === selectedMap.name &&
                selectedObject?.objectId === object.objectId}
              {@const placeholder = objectPlaceholderFor(object)}
              <li class="min-w-0">
                <Button
                  class={cn(
                    "flex w-full min-w-0 items-center justify-between gap-3 px-2.5 py-1.5 text-left text-xs shadow-none",
                    selected ? "border-ink bg-room-soft" : "border-line",
                  )}
                  aria-pressed={selected}
                  onclick={() => onSelectObject?.(object)}
                >
                  <span class="min-w-0 flex-1">
                    <span class="block"
                      >{object.kind.label} ·
                      <span class="font-mono">({object.xMetatiles}, {object.yMetatiles})</span
                      ></span
                    >
                    <small class="block break-all font-mono font-normal text-ink-3"
                      >{object.graphicsId}</small
                    >
                  </span>
                  <small class="shrink-0 text-right text-[0.68rem] font-normal text-ink-3"
                    >{selected
                      ? "Selected"
                      : object.sprite
                        ? "Sprite ready"
                        : (placeholder?.label ?? "No sprite")}</small
                  >
                </Button>
              </li>
            {/each}
          </ul>
        {/if}
      </CollapsibleSection>
    </div>
  {/if}
</aside>

<style>
  .object-placeholder > span {
    display: block;
  }

  .object-placeholder[data-kind="stateful"] > span {
    width: 12px;
    height: 12px;
    background: var(--color-cartographer-object-stateful);
    border: 2px solid var(--color-ink);
  }

  .object-placeholder[data-kind="variable"] > span,
  .object-placeholder[data-kind="unresolved"] > span {
    width: 12px;
    height: 12px;
    border: 2px solid var(--color-ink);
  }

  .object-placeholder[data-kind="variable"] > span {
    background: var(--color-cartographer-object-variable);
  }

  .object-placeholder[data-kind="expression"] > span {
    width: 0;
    height: 0;
    border-bottom: 13px solid var(--color-cartographer-object-expression);
    border-left: 7px solid transparent;
    border-right: 7px solid transparent;
  }

  .object-placeholder[data-kind="unresolved"] > span {
    background: var(--color-cartographer-object-unresolved);
  }
</style>
