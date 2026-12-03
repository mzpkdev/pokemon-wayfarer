<script lang="ts">
  import { cubicOut } from "svelte/easing"
  import { fade } from "svelte/transition"
  import { onMount } from "svelte"

  import EncounterPanel from "./EncounterPanel.svelte"
  import RoomBand, { type RoomTab } from "../../shell/RoomBand.svelte"
  import MapDetails from "./MapDetails.svelte"
  import MapSearch from "./MapSearch.svelte"
  import MapViewport from "./MapViewport.svelte"
  import BuildPicker from "./BuildPicker.svelte"
  import RegionPicker from "./RegionPicker.svelte"
  import {
    CatalogValidationError,
    loadCatalog,
    mapsForBuild,
    type CatalogMap,
    type CatalogWarp,
    type CatalogObject,
    type MapCatalog,
  } from "./catalog.js"
  import { visibleSurfaceMaps } from "./geography.js"
  import { resolveMapEncounters } from "./encounters.js"
  import type { ObjectSelection, WarpSelection } from "./types.js"
  import Slider from "../../ui/Slider.svelte"
  import {
    MAX_TRAINER_RATING,
    MIN_TRAINER_RATING,
    cartographerUrlWithState,
    parseCartographerUrlState,
    type CartographerViewState,
  } from "./urls.js"

  type LoadState =
    | { kind: "loading" }
    | { kind: "ready"; catalog: MapCatalog }
    | { kind: "error"; message: string; details: string[] }

  type CartographerTab = "map" | "encounters"

  const fadeIn = { delay: 75, duration: 125, easing: cubicOut }

  let loadState = $state<LoadState>({ kind: "loading" })
  let requestedRegion = $state<string | null>(null)
  let requestedMap = $state<string | null>(null)
  let requestedBuild = $state<string | null>(null)
  let initialView = $state<CartographerViewState | null>(null)
  let currentView = $state<CartographerViewState | null>(null)
  let searchQuery = $state("")
  let selectedWarp = $state<WarpSelection | null>(null)
  let selectedObject = $state<ObjectSelection | null>(null)
  let showExits = $state(false)
  let showObjects = $state(false)
  let showEncounterTrainers = $state(true)
  let focusToken = $state(0)
  let activeTab = $state<CartographerTab>("map")
  let trainerRating = $state(MIN_TRAINER_RATING)
  let requestedProduct = $state<string | null>(null)

  onMount(() => {
    const state = parseCartographerUrlState(window.location.href)
    requestedRegion = state.region
    requestedMap = state.selectedMap
    requestedBuild = state.build
    initialView = state.view
    trainerRating = state.trainerRating
    requestedProduct = state.product
    const controller = new AbortController()
    loadCatalog(controller.signal)
      .then((catalog) => {
        loadState = { kind: "ready", catalog }
      })
      .catch((error: unknown) => {
        if (controller.signal.aborted) return
        loadState = {
          kind: "error",
          message: error instanceof Error ? error.message : "The map catalog could not be read.",
          details: error instanceof CatalogValidationError ? [...error.details] : [],
        }
      })
    return () => controller.abort()
  })

  let catalog = $derived(loadState.kind === "ready" ? loadState.catalog : null)
  let activeBuild = $derived(
    catalog
      ? (catalog.builds.find((build) => build.id === requestedBuild) ??
          catalog.builds.find((build) => build.id === "wayfarer") ??
          catalog.builds[0] ??
          null)
      : null,
  )
  let buildMaps = $derived(catalog && activeBuild ? mapsForBuild(catalog, activeBuild.id) : [])
  let selectedCandidate = $derived(
    buildMaps.find((map) => map.name === requestedMap || map.id === requestedMap) ?? null,
  )
  let regions = $derived(
    catalog
      ? catalog.regions
          .map((region) => {
            const maps = buildMaps.filter((map) => map.region === region.id)
            return { ...region, mapCount: maps.length, maps: maps.map((map) => map.name) }
          })
          .filter((region) => region.mapCount > 0)
      : [],
  )
  let activeRegion = $derived(
    activeBuild
      ? (selectedCandidate && regions.find((region) => region.id === selectedCandidate.region)) ||
          regions.find((region) => region.id === requestedRegion) ||
          regions[0] ||
          null
      : null,
  )
  let maps = $derived(activeRegion ? buildMaps.filter((map) => map.region === activeRegion.id) : [])
  let selectedMap = $derived(
    selectedCandidate?.region === activeRegion?.id ? selectedCandidate : null,
  )
  let renderedMapNames = $derived(new Set(visibleSurfaceMaps(buildMaps).map((map) => map.name)))
  let activeEncounters = $derived(
    selectedMap && catalog
      ? resolveMapEncounters(
          selectedMap,
          requestedProduct,
          catalog.wildEncounterProjection.products,
        )
      : null,
  )

  /* Floating panels on wide screens: the left window and the inspector cover the map's sides. */
  const LEFT_WINDOW_PX = 280 + 32
  const TOOLBAR_PX = 80
  const inspectorFrame =
    "min-w-0 m-4 mt-0 lg:pointer-events-none lg:absolute lg:top-4 lg:right-4 lg:bottom-4 lg:m-0 lg:flex lg:w-(--inspector-width) lg:flex-col lg:*:pointer-events-auto"

  let wide = $state(false)
  let inspectorRem = $derived(activeTab === "map" ? 22 : 30)
  let obscured = $derived<[number, number, number, number]>(
    wide ? [16, (inspectorRem + 2) * 16, TOOLBAR_PX, LEFT_WINDOW_PX] : [0, 0, 0, 0],
  )
  let views = $derived<RoomTab[]>([
    {
      label: "World",
      current: activeTab === "map",
      controls: "cartographer-map",
      onselect: () => (activeTab = "map"),
    },
    {
      label: "Encounters",
      current: activeTab === "encounters",
      controls: "cartographer-encounters",
      onselect: () => (activeTab = "encounters"),
    },
  ])

  onMount(() => {
    const query = window.matchMedia("(min-width: 64rem)")
    const update = (): void => {
      wide = query.matches
    }
    update()
    query.addEventListener("change", update)
    return () => query.removeEventListener("change", update)
  })

  const replaceUrl = (): void => {
    if (!activeBuild || !activeRegion) return
    const next = cartographerUrlWithState(window.location.href, {
      build: activeBuild.id,
      region: activeRegion.id,
      selectedMap: selectedMap?.name ?? null,
      view: currentView,
      trainerRating,
      product: activeEncounters?.product ?? requestedProduct,
    })
    const current = `${window.location.pathname}${window.location.search}${window.location.hash}`
    if (next !== current) window.history.replaceState(window.history.state, "", next)
  }

  const selectMap = (name: string, focus = false): void => {
    const map = buildMaps.find((candidate) => candidate.name === name) ?? null
    if (!map) return
    if (map.region !== activeRegion?.id) {
      initialView = null
      currentView = null
    }
    requestedRegion = map.region
    requestedMap = map.name
    selectedWarp = null
    selectedObject = null
    if (focus && renderedMapNames.has(map.name)) focusToken += 1
    queueMicrotask(replaceUrl)
  }

  const clearMap = (): void => {
    requestedMap = null
    selectedWarp = null
    selectedObject = null
    queueMicrotask(replaceUrl)
  }

  const selectRegion = (region: string): void => {
    requestedRegion = region
    requestedMap = null
    selectedWarp = null
    selectedObject = null
    initialView = null
    currentView = null
    queueMicrotask(replaceUrl)
  }

  const selectBuild = (build: string): void => {
    requestedBuild = build
    requestedMap = null
    selectedWarp = null
    selectedObject = null
    initialView = null
    currentView = null
    queueMicrotask(replaceUrl)
  }

  const selectWarp = (warp: CatalogWarp): void => {
    if (!selectedMap) return
    selectedWarp = { sourceMapName: selectedMap.name, warpId: warp.warpId }
    selectedObject = null
    showExits = true
  }

  const selectObject = (object: CatalogObject): void => {
    if (!selectedMap) return
    selectedObject = { sourceMapName: selectedMap.name, objectId: object.objectId }
    selectedWarp = null
    showObjects = true
  }

  const handleCameraChange = (view: CartographerViewState): void => {
    currentView = view
    replaceUrl()
  }

  const selectProduct = (product: string): void => {
    requestedProduct = product
    queueMicrotask(replaceUrl)
  }

  const selectTrainerRating = (rating: number): void => {
    trainerRating = rating
    queueMicrotask(replaceUrl)
  }
</script>

<RoomBand room="field" tabs={views} tabsLabel="Cartographer views" />

{#if loadState.kind === "loading"}
  <section class="window mx-auto mt-[18vh] max-w-md p-6" aria-live="polite">
    <p class="m-0 text-label">Loading catalog…</p>
    <div class="mt-4 h-3 w-full border-2 border-ink bg-paper">
      <div class="h-full w-2/5 bg-room"></div>
    </div>
  </section>
{:else if loadState.kind === "error"}
  <section class="window mx-auto mt-[12vh] max-w-2xl p-7" role="alert">
    <p class="m-0 flex items-center gap-2 text-label">
      <span class="size-2.5 border-2 border-ink bg-ruby" aria-hidden="true"></span>Catalog
      unavailable
    </p>
    <h2 class="mt-3 mb-3 font-display text-3xl font-semibold">Cartographer unavailable</h2>
    <p class="text-ink-2">{loadState.message}</p>
    {#if loadState.details.length > 0}
      <ul class="font-mono text-sm text-ink-2">
        {#each loadState.details as detail}<li>{detail}</li>{/each}
      </ul>
    {/if}
  </section>
{:else if !catalog || !activeBuild || !activeRegion}
  <section class="window mx-auto mt-[12vh] max-w-2xl p-8">
    <p class="m-0">The catalog has no regions.</p>
  </section>
{:else}
  <!-- The map is the page: a dark canvas under the band, light windows floating over it. -->
  <div
    class="relative flex flex-col lg:block lg:h-[calc(100dvh-100px)] lg:overflow-hidden"
    style:--field-inspector={`${inspectorRem + 2}rem`}
  >
    <section
      class="window z-20 m-4 flex flex-col lg:absolute lg:top-0 lg:left-0 lg:max-h-[calc(100%-2rem)] lg:w-[17.5rem]"
      aria-labelledby="field-region-title"
    >
      <header class="grid gap-3.5 p-3.5 pb-3">
        <div>
          <p class="m-0 text-label">World maps</p>
          <h2
            id="field-region-title"
            class="mt-0.5 mb-0 font-display text-2xl leading-tight font-semibold"
          >
            {activeBuild.label} · {activeRegion.label}
          </h2>
        </div>
        <MapSearch maps={buildMaps} bind:query={searchQuery} onSelectMap={selectMap} />
      </header>
      <!-- Only the lower part scrolls, so the search results are never clipped. -->
      <div class="grid min-h-0 gap-3.5 overflow-y-auto p-3.5 pt-0 [scrollbar-width:thin]">
        <BuildPicker
          builds={catalog.builds}
          activeBuildId={activeBuild.id}
          onSelectBuild={selectBuild}
        />
        <RegionPicker {regions} activeRegionId={activeRegion.id} onSelectRegion={selectRegion} />
        {#if activeTab === "encounters"}
          <div
            class="grid gap-3 border-t-2 border-line pt-3"
            role="group"
            aria-label="Encounter scaling controls"
          >
            <Slider
              label="Trainer Rating"
              minimum={MIN_TRAINER_RATING}
              maximum={MAX_TRAINER_RATING}
              value={trainerRating}
              onValueChange={selectTrainerRating}
            />
            {#if activeEncounters && activeEncounters.availableProducts.length > 1}
              <label class="grid gap-1.5">
                <span class="text-label">Game version</span>
                <select
                  class="w-full border-2 border-ink bg-surface px-2.5 py-1.5 text-sm text-ink"
                  value={activeEncounters.product ?? ""}
                  onchange={(event) => selectProduct(event.currentTarget.value)}
                >
                  {#each activeEncounters.availableProducts as product (product.id)}
                    <option value={product.id}>{product.displayName}</option>
                  {/each}
                </select>
              </label>
            {/if}
            <p class="m-0 text-xs leading-5 text-ink-3">
              Preview of normal non-randomized ordinary encounters.
            </p>
          </div>
        {/if}
        <div class="grid gap-1.5 border-t-2 border-line pt-3">
          <h3 class="m-0 text-label">Reading the map</h3>
          <p class="m-0 text-xs leading-5 text-ink-2">
            {activeTab === "encounters"
              ? "Blue frames mark maps with source encounter sets. Selected-map tints mark runtime-valid land and water tiles; grouped icons preview each method roster, not exact encounters. Select an icon to inspect its full projected population. Trainer event sprites mark source trainer locations. L, W, R, and F mean land, water, Rock Smash, and fishing."
              : "Pan, scroll, or pinch to inspect. Select a map for source details. Toggle exits and object kinds when you need them."}
          </p>
        </div>
        <p class="m-0 border-t-2 border-line pt-2.5 text-xs leading-5 text-ink-3">
          <span class="font-mono">{maps.length}</span> source maps · only default-visible surface maps
          are shown
        </p>
      </div>
    </section>

    {#if activeTab === "map"}
      <div id="cartographer-map" class="min-w-0 lg:absolute lg:inset-0" in:fade={fadeIn}>
        {#key `${activeBuild.id}-${activeRegion.id}`}
          <MapViewport
            {catalog}
            {maps}
            selectedMapName={selectedMap?.name}
            {selectedWarp}
            {selectedObject}
            {initialView}
            {obscured}
            focusRequest={focusToken > 0 && selectedMap
              ? { mapName: selectedMap.name, token: focusToken }
              : null}
            {showExits}
            {showObjects}
            {showEncounterTrainers}
            onSelectMap={selectMap}
            onSelectWarp={(selection) => {
              selectMap(selection.sourceMapName)
              selectedWarp = selection
              selectedObject = null
              showExits = true
            }}
            onSelectObject={(selection) => {
              selectMap(selection.sourceMapName)
              selectedObject = selection
              selectedWarp = null
              showObjects = true
            }}
            onCameraChange={handleCameraChange}
            onToggleExits={(value) => (showExits = value)}
            onToggleObjects={(value) => (showObjects = value)}
            onToggleEncounterTrainers={(value) => (showEncounterTrainers = value)}
          />
        {/key}
      </div>
      <div class={inspectorFrame} style:--inspector-width={`${inspectorRem}rem`} in:fade={fadeIn}>
        <MapDetails
          maps={buildMaps}
          {selectedMap}
          {selectedWarp}
          {selectedObject}
          {renderedMapNames}
          regionLabel={activeRegion.label}
          onSelectWarp={selectWarp}
          onSelectObject={selectObject}
          onFocusMap={(name) => selectMap(name, true)}
          onClose={clearMap}
        />
      </div>
    {:else}
      <div id="cartographer-encounters" class="min-w-0 lg:absolute lg:inset-0" in:fade={fadeIn}>
        {#key `${activeBuild.id}-${activeRegion.id}`}
          <MapViewport
            {catalog}
            {maps}
            selectedMapName={selectedMap?.name}
            {initialView}
            {obscured}
            focusRequest={focusToken > 0 && selectedMap
              ? { mapName: selectedMap.name, token: focusToken }
              : null}
            encounterMode
            {trainerRating}
            preferredProduct={activeEncounters?.product ?? requestedProduct}
            {showEncounterTrainers}
            onSelectMap={selectMap}
            onSelectObject={(selection) => {
              selectMap(selection.sourceMapName)
              selectedObject = selection
            }}
            onCameraChange={handleCameraChange}
            onToggleEncounterTrainers={(value) => (showEncounterTrainers = value)}
          />
        {/key}
      </div>
      <div class={inspectorFrame} style:--inspector-width={`${inspectorRem}rem`} in:fade={fadeIn}>
        <EncounterPanel
          {selectedMap}
          {selectedObject}
          encounters={activeEncounters}
          projection={catalog.wildEncounterProjection}
          {trainerRating}
          regionLabel={activeRegion.label}
          onClose={clearMap}
          onSelectTrainer={(trainer) => {
            if (!selectedMap) return
            selectedObject = { sourceMapName: selectedMap.name, objectId: trainer.objectId }
          }}
        />
      </div>
    {/if}
  </div>
{/if}
