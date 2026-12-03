<script lang="ts">
  import { onMount } from "svelte"

  import {
    MetatileCatalogValidationError,
    loadMetatileCatalog,
    loadMetatileContext,
    type CatalogMetatile,
    type MetatileCatalog,
    type MetatileCatalogContext,
    type MetatileRenderContext,
    type MetatileTileset,
  } from "./catalog.js"
  import MetatileCatalogGrid from "./MetatileCatalogGrid.svelte"
  import MetatileContextPicker from "./MetatileContextPicker.svelte"
  import { loadFieldMapIndex, type FieldMapIndex } from "./fieldDoors.js"
  import MetatileInspector from "./MetatileInspector.svelte"
  import RoomBand from "../../shell/RoomBand.svelte"
  import Checkbox from "../../ui/Checkbox.svelte"
  import Window from "../../ui/Window.svelte"
  import { cn } from "../../lib/cn.js"

  type LoadState =
    | { kind: "loading" }
    | { kind: "ready"; catalog: MetatileCatalog }
    | { kind: "error"; message: string; details: string[] }

  type TilesetKind = "primary" | "secondary"

  type ContextLoadState =
    | { kind: "idle" }
    | { kind: "loading"; id: string }
    | { kind: "ready"; context: MetatileRenderContext }
    | { kind: "error"; id: string; message: string; details: string[] }

  let loadState = $state<LoadState>({ kind: "loading" })
  let activeContextId = $state<string | null>(null)
  let activeTilesetKind = $state<TilesetKind>("primary")
  let query = $state("")
  let includeUnused = $state(false)
  let selectedSourceId = $state<string | null>(null)
  let contextLoadState = $state<ContextLoadState>({ kind: "idle" })
  let renderedContext = $state<MetatileRenderContext | null>(null)
  let fieldMaps = $state<FieldMapIndex | "loading" | "unavailable">("loading")
  let contextController: AbortController | null = null

  const filterMetatiles = (
    metatiles: readonly CatalogMetatile[],
    value: string,
  ): CatalogMetatile[] => {
    const search = value.trim().toLocaleLowerCase("en")
    if (!search) return [...metatiles]
    const hexadecimal = search.replace(/^0x/, "")
    return metatiles.filter((metatile) => {
      return (
        metatile.sourceId.toLocaleLowerCase("en").includes(search) ||
        metatile.displayName.toLocaleLowerCase("en").includes(search) ||
        metatile.id.toString(10).includes(search) ||
        metatile.id.toString(16).toLocaleLowerCase("en").includes(hexadecimal)
      )
    })
  }

  const usageCount = (metatile: CatalogMetatile): number => {
    return metatile.usedBy.reduce((total, usage) => total + usage.count, 0)
  }

  const sortMetatilesByUsage = (metatiles: readonly CatalogMetatile[]): CatalogMetatile[] => {
    return [...metatiles].toSorted((left, right) => {
      const difference = usageCount(right) - usageCount(left)
      return difference || left.id - right.id
    })
  }

  const requestContext = (entry: MetatileCatalogContext): void => {
    contextController?.abort()
    const controller = new AbortController()
    contextController = controller
    contextLoadState = { kind: "loading", id: entry.id }
    loadMetatileContext(entry, controller.signal)
      .then((context) => {
        if (controller.signal.aborted) return
        renderedContext = context
        activeTilesetKind = "primary"
        selectedSourceId = null
        query = ""
        contextLoadState = { kind: "ready", context }
      })
      .catch((error: unknown) => {
        if (controller.signal.aborted) return
        contextLoadState = {
          kind: "error",
          id: entry.id,
          message:
            error instanceof Error ? error.message : "The metatile context could not be read.",
          details: error instanceof MetatileCatalogValidationError ? [...error.details] : [],
        }
      })
  }

  onMount(() => {
    const controller = new AbortController()
    loadMetatileCatalog(controller.signal)
      .then((catalog) => {
        loadState = { kind: "ready", catalog }
        const initialContext =
          catalog.contexts.find(
            (context) =>
              context.primaryTileset === "gTileset_General" &&
              context.secondaryTileset === "gTileset_Cave",
          ) ?? catalog.contexts[0]
        activeContextId = initialContext?.id ?? null
        if (initialContext) requestContext(initialContext)
        // Field's map list only feeds the inspector's doors, so it loads after the atlas.
        loadFieldMapIndex(controller.signal)
          .then((index) => (fieldMaps = index))
          .catch(() => {
            if (!controller.signal.aborted) fieldMaps = "unavailable"
          })
      })
      .catch((error: unknown) => {
        if (controller.signal.aborted) return
        loadState = {
          kind: "error",
          message:
            error instanceof Error ? error.message : "The metatile catalog could not be read.",
          details: error instanceof MetatileCatalogValidationError ? [...error.details] : [],
        }
      })
    return () => {
      controller.abort()
      contextController?.abort()
    }
  })

  let catalog = $derived(loadState.kind === "ready" ? loadState.catalog : null)
  let activeContextEntry = $derived(
    catalog?.contexts.find((context) => context.id === activeContextId) ??
      catalog?.contexts[0] ??
      null,
  )
  let activeContext = $derived(renderedContext)
  let renderedContextEntry = $derived(
    catalog?.contexts.find((context) => context.id === activeContext?.id) ?? null,
  )
  let activeTileset = $derived<MetatileTileset | null>(
    activeContext ? activeContext[activeTilesetKind] : null,
  )
  let usedMetatiles = $derived(
    (activeTileset?.metatiles ?? []).filter((metatile) => metatile.usedBy.length > 0),
  )
  let browsableMetatiles = $derived(
    sortMetatilesByUsage(includeUnused ? (activeTileset?.metatiles ?? []) : usedMetatiles),
  )
  let filteredMetatiles = $derived(filterMetatiles(browsableMetatiles, query))
  let selectedMetatile = $derived(
    activeTileset?.metatiles.find((metatile) => metatile.sourceId === selectedSourceId) ?? null,
  )
  const contextLabel = (context: MetatileCatalogContext): string => {
    return `${context.primaryTileset} + ${context.secondaryTileset}`
  }

  const selectContext = (id: string): void => {
    const nextContext = catalog?.contexts.find((context) => context.id === id)
    if (!nextContext || nextContext.id === activeContextId) return
    activeContextId = id
    requestContext(nextContext)
  }

  const tilesetKinds: readonly TilesetKind[] = ["primary", "secondary"]

  const selectTileset = (kind: TilesetKind): void => {
    activeTilesetKind = kind
    selectedSourceId = null
  }

  const setIncludeUnused = (value: boolean): void => {
    includeUnused = value
    if (!value && selectedMetatile?.usedBy.length === 0) selectedSourceId = null
  }
</script>

{#snippet notice(tone: "info" | "error", eyebrow: string, message: string, details: string[] = [])}
  <Window class="mx-auto mt-[14vh] max-w-xl">
    <div
      class={cn(
        "border-b-2 border-ink px-4 py-2.5",
        tone === "error" ? "bg-ruby text-white" : "bg-room text-room-ink",
      )}
    >
      <span class="text-label text-current">{eyebrow}</span>
    </div>
    <div class="p-5">
      <p class="m-0 text-sm text-ink-2" role={tone === "error" ? "alert" : "status"}>{message}</p>
      {#if details.length > 0}
        <ul class="mb-0 mt-3 text-sm text-ink-2">
          {#each details as detail}<li>{detail}</li>{/each}
        </ul>
      {/if}
    </div>
  </Window>
{/snippet}

<RoomBand room="workbench">
  {#snippet actions()}
    {#if catalog}
      <span class="font-mono text-xs opacity-90"
        >{catalog.contexts.length} contexts · {catalog.pixelsPerMetatile} px per metatile</span
      >
    {/if}
  {/snippet}
</RoomBand>

{#if loadState.kind === "loading"}
  {@render notice("info", "Loading", "Loading metatile catalog…")}
{:else if loadState.kind === "error"}
  {@render notice("error", "Catalog unavailable", loadState.message, loadState.details)}
{:else if !catalog || !activeContextEntry}
  {@render notice(
    "info",
    "Empty catalog",
    "The generated catalog has no render contexts to browse.",
  )}
{:else if (contextLoadState.kind === "loading" || contextLoadState.kind === "idle") && !activeContext}
  {@render notice("info", "Loading render context", contextLabel(activeContextEntry))}
{:else if contextLoadState.kind === "error" && !activeContext}
  {@render notice(
    "error",
    "Context unavailable",
    contextLoadState.message,
    contextLoadState.details,
  )}
{:else if !activeContext || !activeTileset || !renderedContextEntry}
  {@render notice(
    "error",
    "Context incomplete",
    "The selected render context did not provide both source tilesets.",
  )}
{:else}
  <div
    class="mx-auto grid max-w-[1560px] gap-6 px-6 pt-4 pb-16 lg:grid-cols-[17rem_minmax(0,1fr)] xl:grid-cols-[17rem_minmax(0,1fr)_20rem]"
  >
    <p class="m-0 text-sm text-ink-3 lg:col-span-2 xl:col-span-3">
      Metatiles render in their primary and secondary tileset pair; IDs are scoped to their tileset
      and colors are not assumed to be universal.
    </p>
    <div
      class="grid min-w-0 grid-cols-[minmax(0,1fr)] content-start gap-6 lg:row-span-2 xl:row-span-1"
    >
      <MetatileContextPicker
        contexts={catalog.contexts}
        activeContextId={activeContextEntry.id}
        loadingContextId={contextLoadState.kind === "loading" ? contextLoadState.id : null}
        onSelectContext={selectContext}
      />
      <Window class="grid gap-2 p-3" aria-label="Metatile search">
        <h2 class="m-0 text-label">Find a metatile</h2>
        <label class="text-xs text-ink-2" for="metatile-search">Scoped or local ID</label>
        <input
          id="metatile-search"
          class="h-8 w-full border-2 border-ink bg-surface px-2 text-sm text-ink placeholder:text-ink-3"
          bind:value={query}
          placeholder="e.g. 0x012 or 18"
          type="search"
        />
        <p class="m-0 font-mono text-[0.7rem] text-ink-3">
          {filteredMetatiles.length} shown · {usedMetatiles.length} used in this context
        </p>
        <div class="mt-1 border-t-2 border-line pt-3">
          <Checkbox checked={includeUnused} onCheckedChange={setIncludeUnused}
            >Include unused source metatiles</Checkbox
          >
          <p class="mb-0 mt-1 text-xs leading-5 text-ink-3">
            Shows declared rows that no map in this render context places.
          </p>
        </div>
      </Window>
    </div>
    <Window class="min-w-0 self-start" aria-label="Metatile browser">
      <div
        class="flex flex-wrap items-center gap-x-4 gap-y-2 border-b-2 border-ink px-3.5 py-2.5"
        aria-busy={contextLoadState.kind === "loading"}
      >
        <div class="min-w-0 flex-1">
          <p class="m-0 text-sm font-semibold break-words text-ink">
            {contextLabel(renderedContextEntry)}
          </p>
          <p class="m-0 mt-0.5 font-mono text-[0.7rem] text-ink-3">
            {activeTileset.tilesetId} · {filteredMetatiles.length} shown · {usedMetatiles.length} used
            · {activeTileset.atlas.columns} columns
          </p>
          {#if contextLoadState.kind === "loading"}
            <span class="sr-only" role="status">Loading {contextLabel(activeContextEntry)}…</span>
          {/if}
        </div>
        <div class="flex shrink-0 border-2 border-ink" role="group" aria-label="Tileset">
          {#each tilesetKinds as kind (kind)}
            <button
              type="button"
              class={cn(
                "h-[30px] px-3 font-pixel text-[11px] uppercase [&+&]:border-l-2 [&+&]:border-ink",
                activeTilesetKind === kind
                  ? "bg-room text-room-ink"
                  : "bg-surface text-ink hover:bg-room-soft",
              )}
              aria-pressed={activeTilesetKind === kind}
              onclick={() => selectTileset(kind)}
              >{kind === "primary" ? "Primary" : "Secondary"}</button
            >
          {/each}
        </div>
      </div>
      {#if activeTileset.atlas.unresolvedTileReferences > 0}
        <p class="m-0 border-b-2 border-line bg-paper px-3.5 py-2 text-xs text-ink-2">
          {activeTileset.atlas.unresolvedTileReferences} source tile references use a diagnostic checker.
        </p>
      {/if}
      <MetatileCatalogGrid
        {includeUnused}
        metatiles={filteredMetatiles}
        selectedId={selectedMetatile?.id ?? null}
        tileset={activeTileset}
        onSelect={(metatile) => (selectedSourceId = metatile.sourceId)}
      />
    </Window>
    <MetatileInspector metatile={selectedMetatile} tileset={activeTileset} {fieldMaps} />
  </div>
{/if}
