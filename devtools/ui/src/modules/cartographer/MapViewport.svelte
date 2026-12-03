<script lang="ts">
  import { onMount } from "svelte"
  import Feature from "ol/Feature"
  import Point from "ol/geom/Point"
  import LineString from "ol/geom/LineString"
  import { fromExtent as polygonFromExtent } from "ol/geom/Polygon"
  import ImageLayer from "ol/layer/Image"
  import VectorLayer from "ol/layer/Vector"
  import OpenLayersMap from "ol/Map"
  import Overlay from "ol/Overlay"
  import Projection from "ol/proj/Projection"
  import ImageStatic from "ol/source/ImageStatic"
  import VectorSource from "ol/source/Vector"
  import Fill from "ol/style/Fill"
  import Icon from "ol/style/Icon"
  import RegularShape from "ol/style/RegularShape"
  import Stroke from "ol/style/Stroke"
  import Style from "ol/style/Style"
  import Text from "ol/style/Text"
  import View from "ol/View"
  import "ol/ol.css"

  import Button from "../../ui/Button.svelte"
  import MapToolbar from "./MapToolbar.svelte"
  import AtlasOverlapPanel from "./AtlasOverlapPanel.svelte"
  import EncounterRosterPopup from "./EncounterRosterPopup.svelte"
  import ObjectFilterPanel from "./ObjectFilterPanel.svelte"
  import TopologyConflictPanel from "./TopologyConflictPanel.svelte"
  import type {
    CatalogMap,
    CatalogObject,
    CatalogPlacement,
    CatalogDirectTopologyMismatch,
    CatalogMissingReverseConnection,
    CatalogTopologyDiagnostic,
    CatalogEncounterSprite,
    CatalogWildEncounterMethod,
    MapCatalog,
  } from "./catalog.js"
  import {
    effectiveRosterFor,
    resolveEncounterPopulation,
    resolveMapEncounters,
    type EncounterRosterMethodType,
  } from "./encounters.js"
  import {
    cartographerExtent,
    solveGeography,
    toOpenLayersExtent,
    visibleSurfaceMaps,
  } from "./geography.js"
  import type { FocusRequest, ObjectSelection, WarpSelection } from "./types.js"
  import { mapImageUrl, type CartographerViewState } from "./urls.js"
  import { objectPlaceholderFor, type ObjectPlaceholderKind } from "./object-placeholders.js"
  import { cartographerColor, cartographerColorWithAlpha } from "./palette.js"

  type Props = {
    catalog: MapCatalog
    maps: CatalogMap[]
    selectedMapName?: string | null
    selectedWarp?: WarpSelection | null
    selectedObject?: ObjectSelection | null
    initialView?: CartographerViewState | null
    focusRequest?: FocusRequest | null
    showExits?: boolean
    showObjects?: boolean
    showEncounterTrainers?: boolean
    encounterMode?: boolean
    trainerRating?: number
    preferredProduct?: string | null
    onSelectMap?: (name: string) => void
    onSelectWarp?: (selection: WarpSelection) => void
    onSelectObject?: (selection: ObjectSelection) => void
    onCameraChange?: (view: CartographerViewState) => void
    onToggleExits?: (value: boolean) => void
    onToggleObjects?: (value: boolean) => void
    onToggleEncounterTrainers?: (value: boolean) => void
    /** Space the floating panels cover, as [top, right, bottom, left] pixels; fits avoid it. */
    obscured?: readonly [number, number, number, number]
  }

  let {
    catalog,
    maps,
    selectedMapName = null,
    selectedWarp = null,
    selectedObject = null,
    initialView = null,
    focusRequest = null,
    showExits = false,
    showObjects = false,
    showEncounterTrainers = true,
    encounterMode = false,
    trainerRating = 0,
    preferredProduct = null,
    onSelectMap,
    onSelectWarp,
    onSelectObject,
    onCameraChange,
    onToggleExits,
    onToggleObjects,
    onToggleEncounterTrainers,
    obscured = [0, 0, 0, 0],
  }: Props = $props()

  /* Height of the floating layers stack; fits keep the map clear of it on wide screens. */
  let stackHeight = $state(0)

  const fitPadding = (base: number): number[] =>
    obscured.map(
      (edge, index) => (index === 2 && edge > 0 ? Math.max(edge, stackHeight) : edge) + base,
    )

  const baseStyle = new Style({
    fill: new Fill({ color: "rgba(0, 0, 0, 0)" }),
    stroke: new Stroke({ color: "rgba(0, 0, 0, 0)", width: 1 }),
  })
  const selectedStyle = new Style({
    fill: new Fill({ color: cartographerColorWithAlpha("signal", 0.2) }),
    stroke: new Stroke({
      color: cartographerColor("signal-strong"),
      lineDash: [10, 6],
      width: 4,
    }),
  })
  const selectedEncounterStyle = new Style({
    fill: new Fill({ color: "rgba(0, 0, 0, 0)" }),
    stroke: new Stroke({
      color: cartographerColor("signal-strong"),
      lineDash: [12, 8],
      width: 5,
    }),
  })
  const encounterStyles = new Map<string, { frame: Style; label: Style }>()
  const encounterStyleFor = (methods: string, labelled: boolean): Style => {
    const existing = encounterStyles.get(methods)
    if (existing) return labelled ? existing.label : existing.frame
    const frame = new Style({
      fill: new Fill({ color: cartographerColorWithAlpha("signal", 0.12) }),
      stroke: new Stroke({ color: cartographerColorWithAlpha("signal", 0.78), width: 2 }),
    })
    const label = new Style({
      fill: new Fill({ color: cartographerColorWithAlpha("signal", 0.12) }),
      stroke: new Stroke({ color: cartographerColorWithAlpha("signal", 0.78), width: 2 }),
      text: new Text({
        text: methods,
        font: "600 10px 'IBM Plex Mono', monospace",
        fill: new Fill({ color: cartographerColor("signal-strong") }),
        backgroundFill: new Fill({ color: cartographerColorWithAlpha("field", 0.84) }),
        padding: [3, 4, 3, 4],
        overflow: true,
      }),
    })
    encounterStyles.set(methods, { frame, label })
    return labelled ? label : frame
  }
  const hoverStyle = new Style({
    fill: new Fill({ color: cartographerColorWithAlpha("amber", 0.18) }),
    stroke: new Stroke({ color: cartographerColor("amber"), width: 2 }),
  })
  const encounterHabitatStyles = {
    land: new Style({
      fill: new Fill({ color: cartographerColorWithAlpha("habitat-land", 0.28) }),
      stroke: new Stroke({ color: cartographerColorWithAlpha("habitat-land", 0.7), width: 1 }),
    }),
    water: new Style({
      fill: new Fill({ color: cartographerColorWithAlpha("habitat-water", 0.2) }),
      stroke: new Stroke({ color: cartographerColorWithAlpha("habitat-water", 0.62), width: 1 }),
    }),
  } as const
  const exitStyle = new Style({
    image: new RegularShape({
      points: 4,
      radius: 6,
      angle: Math.PI / 4,
      fill: new Fill({ color: cartographerColorWithAlpha("field", 0.72) }),
      stroke: new Stroke({ color: cartographerColor("muted-soft"), width: 1.5 }),
    }),
  })
  const selectedExitStyle = new Style({
    image: new RegularShape({
      points: 4,
      radius: 8,
      angle: Math.PI / 4,
      fill: new Fill({ color: cartographerColorWithAlpha("signal", 0.32) }),
      stroke: new Stroke({ color: cartographerColor("signal-strong"), width: 2 }),
    }),
  })
  const selectedObjectStyle = new Style({
    image: new RegularShape({
      points: 4,
      radius: 9,
      angle: Math.PI / 4,
      fill: new Fill({ color: cartographerColorWithAlpha("signal", 0.24) }),
      stroke: new Stroke({ color: cartographerColor("ink"), width: 2 }),
    }),
  })
  const lightSourceStyle = new Style({
    image: new RegularShape({
      points: 4,
      radius: 5,
      angle: Math.PI / 4,
      fill: new Fill({ color: cartographerColor("signal-soft") }),
      stroke: new Stroke({ color: cartographerColor("border-strong"), width: 1 }),
    }),
  })
  const directMismatchStyles = new Map<string, Style>()
  const directMismatchStyleFor = (mapName: string): Style => {
    const existing = directMismatchStyles.get(mapName)
    if (existing) return existing
    const style = new Style({
      fill: new Fill({ color: cartographerColorWithAlpha("diagnostic", 0.1) }),
      stroke: new Stroke({ color: cartographerColor("diagnostic-ink"), width: 3 }),
      text: new Text({
        text: `Forward ${mapName}`,
        font: "600 11px 'IBM Plex Mono', monospace",
        fill: new Fill({ color: cartographerColor("diagnostic-ink") }),
        backgroundFill: new Fill({ color: cartographerColorWithAlpha("diagnostic-panel", 0.86) }),
        padding: [3, 5, 3, 5],
        textAlign: "left",
        textBaseline: "top",
        offsetX: 7,
        offsetY: 7,
        overflow: true,
      }),
      zIndex: 2,
    })
    directMismatchStyles.set(mapName, style)
    return style
  }
  const mismatchLineStyle = new Style({
    stroke: new Stroke({ color: cartographerColor("diagnostic-line"), width: 2, lineDash: [5, 5] }),
    zIndex: 1,
  })
  const atlasOverlapStyle = new Style({
    fill: new Fill({ color: cartographerColorWithAlpha("layout-overlap", 0.32) }),
    stroke: new Stroke({ color: cartographerColor("layout-overlap"), width: 3 }),
    zIndex: 1,
  })
  const placeholderStyles: Record<ObjectPlaceholderKind, Style> = {
    stateful: new Style({
      image: new RegularShape({
        points: 4,
        radius: 6,
        angle: Math.PI / 4,
        fill: new Fill({ color: cartographerColor("object-stateful") }),
        stroke: new Stroke({ color: cartographerColor("field"), width: 2 }),
      }),
    }),
    variable: new Style({
      image: new RegularShape({
        points: 4,
        radius: 6,
        angle: Math.PI / 4,
        fill: new Fill({ color: cartographerColor("object-variable") }),
        stroke: new Stroke({ color: cartographerColor("field"), width: 2 }),
      }),
    }),
    expression: new Style({
      image: new RegularShape({
        points: 3,
        radius: 7,
        fill: new Fill({ color: cartographerColor("object-expression") }),
        stroke: new Stroke({ color: cartographerColor("field"), width: 2 }),
      }),
    }),
    unresolved: new Style({
      image: new RegularShape({
        points: 4,
        radius: 6,
        angle: Math.PI / 4,
        fill: new Fill({ color: cartographerColor("object-unresolved") }),
        stroke: new Stroke({ color: cartographerColor("field"), width: 2 }),
      }),
    }),
  }
  const objectStyles = new Map<string, Style>()
  const encounterRosterStyles = new Map<string, Style>()
  const styleScales = new WeakMap<Style, number>()

  const scaleForResolution = (resolution: number): number => {
    const safeResolution = Math.max(resolution, 0.1)
    return Math.min(1.8, Math.max(0.5, (6 / safeResolution) ** 0.4))
  }

  const scaledStyle = (style: Style, resolution: number): Style => {
    const scale = scaleForResolution(resolution)
    if (styleScales.get(style) !== scale) {
      style.getImage()?.setScale(scale)
      styleScales.set(style, scale)
    }
    return style
  }

  let host = $state<HTMLDivElement | undefined>(undefined)
  let popupHost = $state<HTMLDivElement | undefined>(undefined)
  let encounterPopup = $state<{
    mapName: string
    method: EncounterRosterMethodType
    coordinate: [number, number]
  } | null>(null)
  let encounterPopupReturnFocus = $state<HTMLElement | undefined>(undefined)
  let instance = $state<
    | {
        map: OpenLayersMap
        view: View
        hitLayer: VectorLayer<VectorSource>
        exits: VectorLayer<VectorSource>
        objects: VectorLayer<VectorSource>
        trainers: VectorLayer<VectorSource>
        habitats: VectorLayer<VectorSource>
        encounterRosters: VectorLayer<VectorSource>
        encounterRosterSource: VectorSource
        encounterRosterOverlay: Overlay
        topologyConflicts: VectorLayer<VectorSource>
        atlasOverlaps: VectorLayer<VectorSource>
        imageLayers: ReadonlyMap<string, ImageLayer<ImageStatic>>
        geography: ReturnType<typeof solveGeography>
        extent: [number, number, number, number]
      }
    | undefined
  >(undefined)
  let hoveredMap = $state<string | null>(null)
  let showTopologyConflicts = $state(false)
  let showAtlasOverlaps = $state(false)

  let surfaceMaps = $derived(visibleSurfaceMaps(maps))
  let encounterMethodsByMap = $derived.by(() => {
    const methodCodes = {
      land_mons: "L",
      water_mons: "W",
      rock_smash_mons: "R",
      fishing_mons: "F",
    } as const
    return new Map(
      surfaceMaps.flatMap((map) => {
        const methods = new Set(
          resolveMapEncounters(
            map,
            preferredProduct,
            catalog.wildEncounterProjection.products,
          ).sets.flatMap((set) => set.methods.map((method) => method.type)),
        )
        const codes = Object.entries(methodCodes)
          .filter(([method]) => methods.has(method as keyof typeof methodCodes))
          .map(([, code]) => code)
          .join(" ")
        return codes ? [[map.name, codes] as const] : []
      }),
    )
  })
  let encounterMapCount = $derived(encounterMethodsByMap.size)
  let selectedSurfaceMap = $derived(
    surfaceMaps.find((candidate) => candidate.name === selectedMapName),
  )
  let selectedEncounterMethodTypes = $derived.by(() => {
    if (!selectedSurfaceMap) return []
    const methods = new Set(
      resolveMapEncounters(
        selectedSurfaceMap,
        preferredProduct,
        catalog.wildEncounterProjection.products,
      ).sets.flatMap((set) => set.methods.map((method) => method.type)),
    )
    return (["land_mons", "water_mons"] as const).filter((method) => {
      const habitat = method === "land_mons" ? "land" : "water"
      return methods.has(method) && selectedSurfaceMap.encounterHabitat[habitat].length > 0
    })
  })
  let selectedMapRoster = $derived.by(() => {
    const map = selectedSurfaceMap
    if (!map) return []
    const resolved = resolveMapEncounters(
      map,
      preferredProduct,
      catalog.wildEncounterProjection.products,
    )
    const outcomes = (["land_mons", "water_mons"] as const).flatMap((method) =>
      effectiveRosterFor(catalog.wildEncounterProjection, resolved, method, trainerRating),
    )
    return [
      ...new Map(outcomes.map((outcome) => [outcome.speciesId, outcome.speciesLabel])).values(),
    ]
  })
  let encounterPopupDetails = $derived.by(() => {
    if (!encounterPopup) return null
    const map = surfaceMaps.find((candidate) => candidate.name === encounterPopup?.mapName)
    if (!map) return null
    const resolved = resolveMapEncounters(
      map,
      preferredProduct,
      catalog.wildEncounterProjection.products,
    )
    const productName =
      resolved.availableProducts.find((product) => product.id === resolved.product)?.displayName ??
      resolved.product
    return {
      population: resolveEncounterPopulation(
        catalog.wildEncounterProjection,
        resolved,
        encounterPopup.method,
        trainerRating,
      ),
      productName,
    }
  })
  let geography = $derived(solveGeography(surfaceMaps))
  let extent = $derived(cartographerExtent(geography.placements, catalog.pixelsPerMetatile))
  const isDirectMismatch = (
    diagnostic: CatalogTopologyDiagnostic,
  ): diagnostic is CatalogDirectTopologyMismatch => {
    return diagnostic.code === "direct_connection_mismatch"
  }

  const isDirectDiagnostic = (
    diagnostic: CatalogTopologyDiagnostic,
  ): diagnostic is CatalogDirectTopologyMismatch | CatalogMissingReverseConnection => {
    return (
      diagnostic.code === "direct_connection_mismatch" ||
      diagnostic.code === "missing_reverse_connection"
    )
  }

  let topologyDiagnostics = $derived(
    catalog.topology.conflicts.filter((diagnostic) => {
      return (
        isDirectDiagnostic(diagnostic) &&
        geography.placements[diagnostic.connection.source.map] &&
        geography.placements[diagnostic.connection.destination.map]
      )
    }),
  )
  let directTopologyMismatches = $derived(topologyDiagnostics.filter(isDirectMismatch))
  let atlasOverlaps = $derived(geography.overlaps)
  let atlasOverlapMapNames = $derived(new Set(atlasOverlaps.flatMap((overlap) => overlap.maps)))
  let hiddenObjectKinds = $state<Set<string>>(new Set())
  let objectKinds = $derived.by(() => {
    const counts = new Map<string, number>()
    for (const map of surfaceMaps) {
      for (const object of map.objects ?? []) {
        counts.set(object.kind.label, (counts.get(object.kind.label) ?? 0) + 1)
      }
    }
    return [...counts]
      .sort(([left], [right]) => left.localeCompare(right, "en"))
      .map(([label, count]) => ({ label, count, visible: !hiddenObjectKinds.has(label) }))
  })
  let visibleObjectKinds = $derived(
    new Set(objectKinds.filter((kind) => kind.visible).map((kind) => kind.label)),
  )

  const hasEncounterMethod = (
    map: CatalogMap,
    method: CatalogWildEncounterMethod["type"],
  ): boolean => {
    return resolveMapEncounters(
      map,
      preferredProduct,
      catalog.wildEncounterProjection.products,
    ).sets.some((set) => set.methods.some((candidate) => candidate.type === method))
  }

  const hasAnyEncounterMethod = (
    map: CatalogMap,
    method: CatalogWildEncounterMethod["type"],
  ): boolean => {
    return map.wildEncounters.sets.some((set) =>
      set.methods.some((candidate) => candidate.type === method),
    )
  }

  const visualDirectMismatchFor = (
    diagnostic: CatalogDirectTopologyMismatch,
  ): { expected: CatalogPlacement; actual: CatalogPlacement } => {
    const source = geography.placements[diagnostic.connection.source.map]!
    return {
      expected: {
        ...diagnostic.forwardPlacement,
        x: source.x + diagnostic.forwardPlacement.x,
        y: source.y + diagnostic.forwardPlacement.y,
      },
      actual: {
        ...diagnostic.reversePlacement,
        x: source.x + diagnostic.reversePlacement.x,
        y: source.y + diagnostic.reversePlacement.y,
      },
    }
  }

  const placementsOverlap = (left: CatalogPlacement, right: CatalogPlacement): boolean => {
    return (
      left.x < right.x + right.width &&
      left.x + left.width > right.x &&
      left.y < right.y + right.height &&
      left.y + left.height > right.y
    )
  }

  const updateExitVisibility = (): void => {
    if (!instance) return
    instance.exits.setVisible(showExits)
  }

  const updateObjectVisibility = (): void => {
    if (!instance) return
    instance.objects.setVisible(showObjects && visibleObjectKinds.size > 0)
  }

  const toggleObjectKind = (label: string, visible: boolean): void => {
    const next = new Set(hiddenObjectKinds)
    if (visible) next.delete(label)
    else next.add(label)
    hiddenObjectKinds = next
    instance?.objects.changed()
  }

  $effect(() => {
    if (!selectedObject) return
    const map = maps.find((candidate) => candidate.name === selectedObject.sourceMapName)
    const object = map?.objects.find((candidate) => candidate.objectId === selectedObject.objectId)
    if (object && hiddenObjectKinds.has(object.kind.label))
      toggleObjectKind(object.kind.label, true)
  })

  const updateTopologyConflictVisibility = (): void => {
    if (!instance) return
    instance.topologyConflicts.setVisible(showTopologyConflicts)
  }

  const updateAtlasOverlapVisibility = (): void => {
    if (!instance) return
    instance.atlasOverlaps.setVisible(showAtlasOverlaps)
    for (const [name, layer] of instance.imageLayers) {
      layer.setOpacity(showAtlasOverlaps && atlasOverlapMapNames.has(name) ? 0.5 : 1)
    }
  }

  const updateEncounterVisibility = (): void => {
    if (!instance) return
    instance.habitats.setVisible(encounterMode)
    instance.encounterRosters.setVisible(encounterMode)
    instance.trainers.setVisible(encounterMode && showEncounterTrainers)
    instance.habitats.changed()
    instance.encounterRosters.changed()
  }

  const closeEncounterPopup = (restoreFocus = true): void => {
    const returnFocus = encounterPopupReturnFocus ?? host
    encounterPopup = null
    if (restoreFocus) queueMicrotask(() => returnFocus?.focus())
    encounterPopupReturnFocus = undefined
  }

  const objectStyleFor = (object: CatalogObject): Style => {
    if (object.graphicsId === "OBJ_EVENT_GFX_LIGHT_SPRITE") return lightSourceStyle
    const placeholder = objectPlaceholderFor(object)
    if (placeholder) return placeholderStyles[placeholder.kind]
    if (!object.sprite) return placeholderStyles.unresolved
    const existing = objectStyles.get(object.sprite.path)
    if (existing) return existing
    const style = new Style({
      image: new Icon({
        src: mapImageUrl(object.sprite.path),
        width: object.sprite.widthPixels,
        height: object.sprite.heightPixels,
        anchor: [object.sprite.anchor.xPixels, object.sprite.anchor.yPixels],
        anchorXUnits: "pixels",
        anchorYUnits: "pixels",
        crossOrigin: "anonymous",
      }),
    })
    objectStyles.set(object.sprite.path, style)
    return style
  }

  const encounterRosterStyleFor = (sprite: CatalogEncounterSprite): Style => {
    const existing = encounterRosterStyles.get(sprite.path)
    if (existing) return existing
    const style = new Style({
      image: new Icon({
        src: mapImageUrl(sprite.path),
        width: sprite.widthPixels,
        height: sprite.heightPixels,
        crossOrigin: "anonymous",
      }),
    })
    encounterRosterStyles.set(sprite.path, style)
    return style
  }

  const encounterPopupCoordinateFor = (
    map: CatalogMap,
    method: EncounterRosterMethodType,
  ): [number, number] | null => {
    const placement = geography.placements[map.name]
    const kind = method === "land_mons" ? "land" : "water"
    const largest = [...map.encounterHabitat[kind]].sort(
      (left, right) =>
        right.widthMetatiles * right.heightMetatiles - left.widthMetatiles * left.heightMetatiles,
    )[0]
    if (!placement || !largest) return null
    return [
      (placement.x + largest.xMetatiles + largest.widthMetatiles / 2) * catalog.pixelsPerMetatile,
      -(placement.y + largest.yMetatiles + largest.heightMetatiles / 2) * catalog.pixelsPerMetatile,
    ]
  }

  const openEncounterPopup = (
    mapName: string,
    method: EncounterRosterMethodType,
    coordinate: [number, number],
    returnFocus: HTMLElement,
  ): void => {
    encounterPopupReturnFocus = returnFocus
    encounterPopup = { mapName, method, coordinate }
    queueMicrotask(() => popupHost?.querySelector<HTMLElement>('[role="dialog"]')?.focus())
  }

  const populateEncounterRoster = (source: VectorSource): void => {
    source.clear()
    for (const map of surfaceMaps) {
      const placement = geography.placements[map.name]
      if (!placement) continue
      const resolved = resolveMapEncounters(
        map,
        preferredProduct,
        catalog.wildEncounterProjection.products,
      )
      for (const [kind, method] of [
        ["land", "land_mons"],
        ["water", "water_mons"],
      ] as const) {
        const largest = [...map.encounterHabitat[kind]].sort(
          (left, right) =>
            right.widthMetatiles * right.heightMetatiles -
            left.widthMetatiles * left.heightMetatiles,
        )[0]
        if (!largest) continue
        const roster = effectiveRosterFor(
          catalog.wildEncounterProjection,
          resolved,
          method,
          trainerRating,
        )
          .filter((outcome) => outcome.sprite)
          .slice(0, 3)
        const popupCoordinate = encounterPopupCoordinateFor(map, method)
        if (!popupCoordinate) continue
        for (const [index, outcome] of roster.entries()) {
          if (!outcome.sprite) continue
          source.addFeature(
            new Feature({
              geometry: new Point([
                (placement.x + largest.xMetatiles + largest.widthMetatiles / 2) *
                  catalog.pixelsPerMetatile +
                  (index - (roster.length - 1) / 2) * 18,
                -(placement.y + largest.yMetatiles + largest.heightMetatiles / 2) *
                  catalog.pixelsPerMetatile,
              ]),
              mapName: map.name,
              method,
              popupCoordinate,
              sprite: outcome.sprite,
            }),
          )
        }
      }
    }
  }

  const focusMap = (name: string): void => {
    if (!instance) return
    const placement = instance.geography.placements[name]
    if (!placement) return
    instance.view.fit(toOpenLayersExtent(placement, catalog.pixelsPerMetatile), {
      padding: fitPadding(72),
      maxZoom: 3,
    })
  }

  $effect(() => {
    if (!instance) return
    updateExitVisibility()
    updateObjectVisibility()
    updateEncounterVisibility()
    updateTopologyConflictVisibility()
    updateAtlasOverlapVisibility()
    instance.map.render()
  })

  $effect(() => {
    const currentPopup = encounterPopup
    if (!instance) return
    instance.encounterRosterOverlay.setPosition(currentPopup?.coordinate)
  })

  $effect(() => {
    if (encounterPopup && (!encounterMode || selectedMapName !== encounterPopup.mapName))
      closeEncounterPopup(false)
  })

  $effect(() => {
    const currentRating = trainerRating
    const currentProduct = preferredProduct
    if (!instance) return
    void currentRating
    void currentProduct
    populateEncounterRoster(instance.encounterRosterSource)
    instance.hitLayer.changed()
    instance.habitats.changed()
    instance.encounterRosters.changed()
    instance.map.render()
  })

  $effect(() => {
    const currentSelection = selectedMapName
    const currentEncounterMode = encounterMode
    if (!instance) return
    instance.habitats.setVisible(currentEncounterMode)
    instance.encounterRosters.setVisible(currentEncounterMode)
    instance.hitLayer.changed()
    if (currentSelection || currentEncounterMode) {
      instance.habitats.changed()
      instance.encounterRosters.changed()
    }
    instance.map.render()
  })

  $effect(() => {
    if (focusRequest) focusMap(focusRequest.mapName)
  })

  onMount(() => {
    if (!extent || !host || !popupHost) return
    const mapHost = host
    const rosterPopupHost = popupHost
    const projection = new Projection({
      code: "pokemon-wayfarer-cartographer-pixels",
      units: "pixels",
      extent,
    })
    const createImageSource = (
      map: CatalogMap,
      imageExtent: [number, number, number, number],
      overview: boolean,
    ): ImageStatic => {
      return new ImageStatic({
        url: mapImageUrl(overview ? map.image.overview.path : map.image.path),
        imageExtent,
        projection,
        interpolate: false,
      })
    }
    const imageRecords = surfaceMaps.map((map) => {
      const placement = geography.placements[map.name]!
      const imageExtent = toOpenLayersExtent(placement, catalog.pixelsPerMetatile)
      return {
        map,
        imageExtent,
        layer: new ImageLayer({ source: createImageSource(map, imageExtent, true) }),
      }
    })
    const hitSource = new VectorSource()
    const exitSource = new VectorSource()
    const objectSource = new VectorSource()
    const trainerSource = new VectorSource()
    const habitatSource = new VectorSource()
    const encounterRosterSource = new VectorSource()
    const conflictSource = new VectorSource()
    const overlapSource = new VectorSource()
    for (const map of surfaceMaps) {
      const placement = geography.placements[map.name]!
      hitSource.addFeature(
        new Feature({
          geometry: polygonFromExtent(toOpenLayersExtent(placement, catalog.pixelsPerMetatile)),
          mapName: map.name,
        }),
      )
      for (const warp of map.warps) {
        exitSource.addFeature(
          new Feature({
            geometry: new Point([
              (placement.x + warp.xMetatiles + 0.5) * catalog.pixelsPerMetatile,
              -(placement.y + warp.yMetatiles + 0.5) * catalog.pixelsPerMetatile,
            ]),
            mapName: map.name,
            warpId: warp.warpId,
          }),
        )
      }
      for (const object of map.objects ?? []) {
        const properties = {
          geometry: new Point([
            (placement.x + object.xMetatiles + 0.5) * catalog.pixelsPerMetatile,
            -(placement.y + object.yMetatiles + 1) * catalog.pixelsPerMetatile,
          ]),
          mapName: map.name,
          objectId: object.objectId,
          object,
        }
        objectSource.addFeature(new Feature(properties))
        if (object.kind.id === "trainer") trainerSource.addFeature(new Feature(properties))
      }
      for (const [kind, method] of [
        ["land", "land_mons"],
        ["water", "water_mons"],
      ] as const) {
        if (!hasAnyEncounterMethod(map, method)) continue
        for (const rectangle of map.encounterHabitat[kind]) {
          habitatSource.addFeature(
            new Feature({
              geometry: polygonFromExtent(
                toOpenLayersExtent(
                  {
                    x: placement.x + rectangle.xMetatiles,
                    y: placement.y + rectangle.yMetatiles,
                    width: rectangle.widthMetatiles,
                    height: rectangle.heightMetatiles,
                  },
                  catalog.pixelsPerMetatile,
                ),
              ),
              mapName: map.name,
              kind,
              method,
            }),
          )
        }
      }
    }
    populateEncounterRoster(encounterRosterSource)
    for (const diagnostic of directTopologyMismatches) {
      const visual = visualDirectMismatchFor(diagnostic)
      const expectedExtent = toOpenLayersExtent(visual.expected, catalog.pixelsPerMetatile)
      const actualExtent = toOpenLayersExtent(visual.actual, catalog.pixelsPerMetatile)
      conflictSource.addFeature(
        new Feature({
          geometry: polygonFromExtent(expectedExtent),
          kind: "forward",
          expectedMapName: diagnostic.connection.destination.map,
        }),
      )
      if (!placementsOverlap(visual.expected, visual.actual)) {
        conflictSource.addFeature(
          new Feature({
            geometry: new LineString([
              [
                (expectedExtent[0] + expectedExtent[2]) / 2,
                (expectedExtent[1] + expectedExtent[3]) / 2,
              ],
              [(actualExtent[0] + actualExtent[2]) / 2, (actualExtent[1] + actualExtent[3]) / 2],
            ]),
            kind: "connection",
          }),
        )
      }
    }
    for (const overlap of atlasOverlaps) {
      overlapSource.addFeature(
        new Feature({
          geometry: polygonFromExtent(toOpenLayersExtent(overlap.area, catalog.pixelsPerMetatile)),
        }),
      )
    }
    const hitLayer = new VectorLayer({
      source: hitSource,
      style: (feature, resolution) => {
        const name = feature.get("mapName") as string | undefined
        if (name === selectedMapName) return encounterMode ? selectedEncounterStyle : selectedStyle
        const encounterMethods = name ? encounterMethodsByMap.get(name) : undefined
        if (encounterMode && encounterMethods)
          return encounterStyleFor(encounterMethods, resolution <= 24)
        return name === hoveredMap ? hoverStyle : baseStyle
      },
    })
    const exits = new VectorLayer({
      source: exitSource,
      style: (feature, resolution) =>
        scaledStyle(
          selectedWarp?.sourceMapName === feature.get("mapName") &&
            selectedWarp?.warpId === feature.get("warpId")
            ? selectedExitStyle
            : exitStyle,
          resolution,
        ),
    })
    const objects = new VectorLayer({
      source: objectSource,
      style: (feature, resolution) => {
        const object = feature.get("object") as CatalogObject | undefined
        if (!object) return scaledStyle(placeholderStyles.unresolved, resolution)
        if (!visibleObjectKinds.has(object.kind.label)) return undefined
        const selected =
          selectedObject?.sourceMapName === feature.get("mapName") &&
          selectedObject?.objectId === feature.get("objectId")
        const objectStyle = objectStyleFor(object)
        if (!selected) return scaledStyle(objectStyle, resolution)
        return [scaledStyle(selectedObjectStyle, resolution), scaledStyle(objectStyle, resolution)]
      },
    })
    const trainers = new VectorLayer({
      source: trainerSource,
      style: (feature, resolution) => {
        const object = feature.get("object") as CatalogObject | undefined
        if (!object || !encounterMode || !showEncounterTrainers) return undefined
        const selected =
          selectedObject?.sourceMapName === feature.get("mapName") &&
          selectedObject?.objectId === feature.get("objectId")
        const trainerStyle = objectStyleFor(object)
        if (!selected) return scaledStyle(trainerStyle, resolution)
        return [scaledStyle(selectedObjectStyle, resolution), scaledStyle(trainerStyle, resolution)]
      },
      visible: encounterMode && showEncounterTrainers,
      declutter: true,
    })
    const habitats = new VectorLayer({
      source: habitatSource,
      style: (feature) => {
        if (!encounterMode || feature.get("mapName") !== selectedMapName) return undefined
        const mapName = feature.get("mapName") as string
        const method = feature.get("method") as CatalogWildEncounterMethod["type"]
        const map = surfaceMaps.find((candidate) => candidate.name === mapName)
        if (!map || !hasEncounterMethod(map, method)) return undefined
        const kind = feature.get("kind") as keyof typeof encounterHabitatStyles
        return encounterHabitatStyles[kind]
      },
      visible: encounterMode,
    })
    const encounterRosters = new VectorLayer({
      source: encounterRosterSource,
      style: (feature, resolution) => {
        if (!encounterMode || feature.get("mapName") !== selectedMapName || resolution > 16)
          return undefined
        const sprite = feature.get("sprite") as CatalogEncounterSprite | null
        return sprite ? scaledStyle(encounterRosterStyleFor(sprite), resolution) : undefined
      },
      visible: encounterMode,
      declutter: true,
    })
    const topologyConflicts = new VectorLayer({
      source: conflictSource,
      style: (feature) => {
        if (feature.get("kind") !== "forward") return mismatchLineStyle
        return directMismatchStyleFor(feature.get("expectedMapName") as string)
      },
      visible: showTopologyConflicts,
    })
    const atlasOverlapLayer = new VectorLayer({
      source: overlapSource,
      style: atlasOverlapStyle,
      visible: showAtlasOverlaps,
    })
    const view = new View({
      projection,
      center: [(extent[0] + extent[2]) / 2, (extent[1] + extent[3]) / 2],
      zoom: 0,
    })
    const map = new OpenLayersMap({
      target: mapHost,
      controls: [],
      layers: [
        ...imageRecords.map((record) => record.layer),
        habitats,
        hitLayer,
        encounterRosters,
        trainers,
        exits,
        objects,
        topologyConflicts,
        atlasOverlapLayer,
      ],
      view,
    })
    const encounterRosterOverlay = new Overlay({
      element: rosterPopupHost,
      positioning: "bottom-center",
      offset: [0, -24],
      stopEvent: true,
      autoPan: { animation: { duration: 180 }, margin: 24 },
    })
    map.addOverlay(encounterRosterOverlay)
    const closeEncounterPopupOnEscape = (event: KeyboardEvent): void => {
      if (event.key !== "Escape" || !encounterPopup) return
      event.preventDefault()
      closeEncounterPopup()
    }
    document.addEventListener("keydown", closeEncounterPopupOnEscape)
    let showingNative = false
    const reportCamera = (): void => {
      const center = view.getCenter()
      const zoom = view.getZoom()
      const [x, y] = center ?? []
      if (x !== undefined && y !== undefined && zoom !== undefined) {
        onCameraChange?.({ center: [x, y], zoom })
      }
      updateExitVisibility()
      updateObjectVisibility()
      updateEncounterVisibility()
      const shouldShowNative = (view.getResolution() ?? Number.POSITIVE_INFINITY) <= 16
      if (shouldShowNative === showingNative) return
      showingNative = shouldShowNative
      for (const record of imageRecords) {
        record.layer.setSource(createImageSource(record.map, record.imageExtent, !showingNative))
      }
    }
    map.on("moveend", reportCamera)
    map.on("pointermove", (event) => {
      if (event.dragging) return
      let name: string | null = null
      map.forEachFeatureAtPixel(event.pixel, (feature) => {
        const candidate = feature.get("mapName")
        if (typeof candidate === "string") name = candidate
      })
      if (hoveredMap !== name) {
        hoveredMap = name
        map.render()
      }
      mapHost.style.cursor = name ? "pointer" : ""
    })
    map.on("singleclick", (event) => {
      const rosterSelection: {
        value: {
          mapName: string
          method: EncounterRosterMethodType
          coordinate: [number, number]
        } | null
      } = { value: null }
      map.forEachFeatureAtPixel(
        event.pixel,
        (feature) => {
          const mapName = feature.get("mapName")
          const method = feature.get("method")
          const coordinate = feature.get("popupCoordinate")
          if (
            typeof mapName !== "string" ||
            (method !== "land_mons" && method !== "water_mons") ||
            !Array.isArray(coordinate) ||
            coordinate.length !== 2 ||
            typeof coordinate[0] !== "number" ||
            typeof coordinate[1] !== "number"
          )
            return undefined
          rosterSelection.value = { mapName, method, coordinate: [coordinate[0], coordinate[1]] }
          return feature
        },
        {
          hitTolerance: 12,
          layerFilter: (layer) => layer === encounterRosters,
        },
      )
      if (rosterSelection.value) {
        openEncounterPopup(
          rosterSelection.value.mapName,
          rosterSelection.value.method,
          rosterSelection.value.coordinate,
          mapHost,
        )
        return
      }
      closeEncounterPopup(false)
      const chosen: {
        value: { mapName: string; warpId?: string; objectId?: string } | null
      } = { value: null }
      map.forEachFeatureAtPixel(
        event.pixel,
        (feature) => {
          const mapName = feature.get("mapName")
          if (typeof mapName !== "string") return undefined
          const warpId = feature.get("warpId")
          const objectId = feature.get("objectId")
          chosen.value = {
            mapName,
            ...(typeof warpId === "string" ? { warpId } : {}),
            ...(typeof objectId === "string" ? { objectId } : {}),
          }
          return typeof warpId === "string" || typeof objectId === "string"
        },
        {
          hitTolerance: 12,
          layerFilter: (layer) =>
            layer === hitLayer || layer === exits || layer === objects || layer === trainers,
        },
      )
      if (!chosen.value) return
      onSelectMap?.(chosen.value.mapName)
      if (chosen.value.warpId)
        onSelectWarp?.({ sourceMapName: chosen.value.mapName, warpId: chosen.value.warpId })
      if (chosen.value.objectId)
        onSelectObject?.({ sourceMapName: chosen.value.mapName, objectId: chosen.value.objectId })
    })
    instance = {
      map,
      view,
      hitLayer,
      exits,
      objects,
      trainers,
      habitats,
      encounterRosters,
      encounterRosterSource,
      encounterRosterOverlay,
      topologyConflicts,
      atlasOverlaps: atlasOverlapLayer,
      imageLayers: new Map(imageRecords.map((record) => [record.map.name, record.layer])),
      geography,
      extent,
    }
    view.fit(extent, { padding: fitPadding(40), maxZoom: 3 })
    if (initialView) {
      view.setCenter(initialView.center)
      view.setZoom(initialView.zoom)
    }
    reportCamera()
    return () => {
      document.removeEventListener("keydown", closeEncounterPopupOnEscape)
      map.removeOverlay(encounterRosterOverlay)
      map.setTarget(undefined)
      instance = undefined
    }
  })
</script>

{#if extent}
  <section
    class="relative flex flex-col lg:absolute lg:inset-0"
    aria-label="Interactive cartographer"
  >
    <div
      class="map-field h-[60vh] min-h-88 border-y-2 border-ink lg:absolute lg:inset-0 lg:h-auto lg:min-h-0 lg:border-0"
      bind:this={host}
      aria-label="Interactive regional map"
      role="region"
      tabindex="-1"
    ></div>
    {#if encounterMode && selectedMapName}
      <p class="sr-only" aria-label="Encounter roster preview">
        {selectedMapName} at Trainer Rating {trainerRating}: {selectedMapRoster.length > 0
          ? selectedMapRoster.join(", ")
          : "unavailable"}
      </p>
    {/if}
    <div bind:this={popupHost} class:hidden={!encounterPopupDetails}>
      {#if encounterPopup && encounterPopupDetails}
        <EncounterRosterPopup
          mapName={encounterPopup.mapName}
          method={encounterPopup.method}
          population={encounterPopupDetails.population}
          {trainerRating}
          productName={encounterPopupDetails.productName}
          onClose={closeEncounterPopup}
        />
      {/if}
    </div>
    <!-- Layers, filters and diagnostics float bottom-centre, clear of the inspector. -->
    <div
      class="z-10 flex flex-col items-stretch gap-3 p-4 lg:pointer-events-none lg:absolute lg:bottom-0 lg:left-[19.5rem] lg:right-[var(--field-inspector,0px)] lg:pl-0 lg:items-center lg:*:pointer-events-auto"
      bind:clientHeight={stackHeight}
    >
      {#if encounterMode && selectedSurfaceMap && selectedEncounterMethodTypes.length > 0}
        <nav
          class="window flex flex-wrap items-center gap-2 px-3 py-2"
          aria-label="Projected encounter populations"
        >
          <span class="mr-2 text-label">Full projected population</span>
          {#each selectedEncounterMethodTypes as method (method)}
            <Button
              class="px-2.5 py-1 text-sm"
              aria-haspopup="dialog"
              onclick={(event) => {
                const coordinate = encounterPopupCoordinateFor(selectedSurfaceMap, method)
                if (coordinate)
                  openEncounterPopup(
                    selectedSurfaceMap.name,
                    method,
                    coordinate,
                    event.currentTarget,
                  )
              }}
            >
              {method === "land_mons" ? "Land" : "Water"}
            </Button>
          {/each}
        </nav>
      {/if}
      {#if showObjects && !encounterMode}
        <ObjectFilterPanel kinds={objectKinds} onToggle={toggleObjectKind} />
      {/if}
      {#if !encounterMode}
        <TopologyConflictPanel diagnostics={topologyDiagnostics} visible={showTopologyConflicts} />
        <AtlasOverlapPanel overlaps={atlasOverlaps} visible={showAtlasOverlaps} />
      {/if}
      <MapToolbar
        surfaceMapCount={surfaceMaps.length}
        componentCount={geography.components.length}
        topologyDiagnosticCount={topologyDiagnostics.length}
        atlasOverlapCount={atlasOverlaps.length}
        {showTopologyConflicts}
        {showAtlasOverlaps}
        {showExits}
        {showObjects}
        {showEncounterTrainers}
        {encounterMode}
        {encounterMapCount}
        {onToggleExits}
        {onToggleObjects}
        {onToggleEncounterTrainers}
        onToggleTopologyConflicts={(value) => (showTopologyConflicts = value)}
        onToggleAtlasOverlaps={(value) => (showAtlasOverlaps = value)}
        onZoomOut={() => instance?.view.setZoom((instance.view.getZoom() ?? 0) - 1)}
        onZoomIn={() => instance?.view.setZoom((instance.view.getZoom() ?? 0) + 1)}
        onFit={() => instance?.view.fit(extent, { padding: fitPadding(40), maxZoom: 3 })}
      />
    </div>
  </section>
{:else}
  <p class="window m-4 p-6 lg:absolute lg:top-1/2 lg:left-1/2 lg:m-0 lg:-translate-1/2">
    This region has no default-visible surface maps.
  </p>
{/if}

<style>
  /* The map's own dark ground: OpenLayers draws on it with the cartographer palette. */
  .map-field {
    background-color: var(--color-cartographer-field);
    background-image:
      linear-gradient(
        color-mix(in srgb, var(--color-cartographer-ink) 3%, transparent) 1px,
        transparent 1px
      ),
      linear-gradient(
        90deg,
        color-mix(in srgb, var(--color-cartographer-ink) 3%, transparent) 1px,
        transparent 1px
      ),
      radial-gradient(
        circle at center,
        var(--color-cartographer-slate-700) 0,
        var(--color-cartographer-field) 75%
      );
    background-size:
      32px 32px,
      32px 32px,
      auto;
  }

  .map-field :global(.ol-viewport) {
    font-family: var(--font-mono);
  }
</style>
