import { expect, test } from "webanvil/e2e"

test("previews scaled encounters without remounting the map", async ({ page }) => {
  await page.goto("/")

  const mapSearch = page.getByRole("combobox", { name: "Name or map section" })
  await mapSearch.fill("LakeOfRage")
  await page.getByRole("option", { name: /LakeOfRage_hns/ }).click()
  await page
    .getByRole("navigation", { name: "Cartographer views" })
    .getByRole("button", { name: "Encounters", exact: true })
    .click()

  const slider = page.getByRole("slider", { name: "Trainer Rating" })
  await expect(slider).toHaveAttribute("aria-valuenow", "0")
  const mapRoster = page.getByLabel("Encounter roster preview")
  await expect(mapRoster).toContainText(/Magikarp/i)
  await expect(mapRoster).not.toContainText(/Gyarados/i)
  const regionalMap = page.getByRole("region", { name: "Interactive regional map" })
  // Windows float over the map, and a focused map is fitted into the area they leave free:
  // between the left window and the inspector, above the layers stack.
  const populations = page.getByRole("navigation", { name: "Projected encounter populations" })
  const [mapBounds, leftBounds, inspectorBounds, layersBounds] = await Promise.all([
    regionalMap.boundingBox(),
    page.locator('[aria-labelledby="field-region-title"]').boundingBox(),
    page.getByLabel("Encounter inspector").boundingBox(),
    populations.boundingBox(),
  ])
  if (!mapBounds || !leftBounds || !inspectorBounds || !layersBounds)
    throw new Error("The regional map and its floating windows need visible bounds")
  await regionalMap.click({
    position: {
      x: (leftBounds.x + leftBounds.width + inspectorBounds.x) / 2 - mapBounds.x,
      y: (mapBounds.y + layersBounds.y) / 2 - mapBounds.y,
    },
  })
  const rosterPopup = page.getByRole("dialog", { name: /LakeOfRage_hns.*Water/ })
  await expect(rosterPopup).toBeVisible()
  // Lake of Rage is a Wilds place: at Trainer Rating 0 its place level is 9, so the Gyarados
  // slot steps down to Magikarp (level 7-11, one in five each).
  const popupDaySet = rosterPopup.locator(
    '[aria-label="Source encounter set gWildV2_Lake_Of_Rage_Hns_Day"]',
  )
  const gyaradosSlot = popupDaySet.getByLabel(/^Table slot 1 gyarados$/i)
  await expect(gyaradosSlot.getByText(/^Magikarp$/i)).toBeVisible()
  await expect(gyaradosSlot).toContainText("Lv. 7-11 · 100%")
  await expect(popupDaySet).toContainText("Wilds · place level 9 (rolls ±2) · day table")
  await expect(
    rosterPopup.locator('[aria-label="Source encounter set gWildV2_Lake_Of_Rage_Hns_Night"]'),
  ).toContainText("Wilds · place level 9 (rolls ±2) · night table")
  const dayTable = page.locator(
    'details[aria-label="Encounter table gWildV2_Lake_Of_Rage_Hns_Day"]',
  )
  const nightTable = page.locator(
    'details[aria-label="Encounter table gWildV2_Lake_Of_Rage_Hns_Night"]',
  )
  await dayTable.locator(":scope > summary").click()
  await nightTable.locator(":scope > summary").click()
  await expect(dayTable).toContainText("Wilds · place level 9 at Trainer Rating 0")
  const water = dayTable.locator('details[aria-label="Water encounter method"]')
  await expect(water.locator(":scope > summary")).toContainText("Encounter rate 4")
  await water.locator(":scope > summary").click()
  const nightWater = nightTable.locator('details[aria-label="Water encounter method"]')
  await nightWater.locator(":scope > summary").click()
  // The day and night tables differ in their third slot (the young stage rolls at level 9).
  const dayThird = water.locator("tbody tr").nth(2)
  const nightThird = nightWater.locator("tbody tr").nth(2)
  await expect(dayThird.getByText(/^Feraligatr$/i)).toHaveCount(1)
  await expect(dayThird.getByText(/^Totodile$/i)).toHaveCount(1)
  await expect(nightThird.getByText(/^Quagsire$/i)).toHaveCount(1)
  await expect(nightThird.getByText(/^Wooper$/i)).toHaveCount(1)
  const scalingRow = water.locator("tbody tr").nth(0)
  await expect(scalingRow.getByText(/^Gyarados$/i)).toHaveCount(1)
  await expect(scalingRow.getByText(/^Magikarp$/i)).toHaveCount(1)

  const viewport = page.getByLabel("Interactive cartographer")
  await viewport.evaluate((element) => element.setAttribute("data-scaling-e2e", "mounted"))
  await slider.focus()
  for (let rating = 0; rating < 30; rating += 1) await slider.press("ArrowRight")
  await expect(slider).toHaveAttribute("aria-valuenow", "30")
  await expect(page).toHaveURL(/rating=30/)
  await expect(viewport).toHaveAttribute("data-scaling-e2e", "mounted")
  await expect(mapRoster).toContainText(/Gyarados/i)
  // Place level 19 at Rating 30 rolls up to 21: Gyarados now joins its Magikarp stage.
  await expect(dayTable).toContainText("Wilds · place level 19 at Trainer Rating 30")
  await expect(scalingRow.getByText(/^Gyarados$/i)).toHaveCount(2)
  await expect(scalingRow.getByText(/^Magikarp$/i)).toHaveCount(1)
  await expect(rosterPopup).toBeVisible()
  await expect(rosterPopup).toContainText("Trainer Rating 30")
  await expect(popupDaySet).toContainText("place level 19 (rolls ±2)")
  await expect(gyaradosSlot.getByText(/^Gyarados$/i)).toBeVisible()
  await expect(gyaradosSlot.getByText(/^Magikarp$/i)).toBeVisible()
  await page.keyboard.press("Escape")
  await expect(rosterPopup).toHaveCount(0)
  const waterPopulationButton = populations.getByRole("button", { name: "Water" })
  await waterPopulationButton.focus()
  await waterPopulationButton.press("Enter")
  await expect(rosterPopup).toBeVisible()
  await page.keyboard.press("Escape")
  await expect(waterPopulationButton).toBeFocused()

  await page.getByRole("combobox", { name: "Game build" }).selectOption("firered")
  await mapSearch.fill("CeruleanCity_Frlg")
  await page.getByRole("option", { name: /CeruleanCity_Frlg/ }).click()
  // Wild encounters v2 are a Wayfarer-only table: a standalone FireRed map has none, and with a
  // single table source there is no game version to pick.
  await expect(page.getByRole("combobox", { name: "Game version" })).toHaveCount(0)
  await expect(page.getByText("No wild encounter tables", { exact: true })).toBeVisible()
  await expect(page.locator('details[aria-label^="Encounter table "]')).toHaveCount(0)
})

test("shows the cartographer", async ({ page }) => {
  await page.goto("/")

  await expect(page.getByRole("link", { name: "Field" })).toBeVisible()
  await expect(page.getByRole("navigation", { name: "Regions" })).toBeVisible()
  await expect
    .poll(() =>
      page.evaluate(() =>
        getComputedStyle(document.documentElement)
          .getPropertyValue("--color-cartographer-habitat-land")
          .trim(),
      ),
    )
    .toBe("#7f9875")
  await expect
    .poll(() =>
      page.evaluate(() =>
        getComputedStyle(document.documentElement)
          .getPropertyValue("--color-cartographer-signal-strong")
          .trim(),
      ),
    )
    .toBe("#d7e0e7")

  const alolaOverview = page.waitForResponse(
    (response) =>
      response.url().endsWith("/maps/alola/routes/MelemeleIsle_hns.png") &&
      response.status() === 200,
  )
  await page.getByRole("button", { name: /Alola 7 maps/ }).click()
  await expect(page.getByRole("heading", { name: "Wayfarer · Alola", exact: true })).toBeVisible()
  await alolaOverview
  await expect(page.getByLabel("Interactive cartographer").locator("canvas").first()).toBeVisible()

  const mapSearch = page.getByRole("combobox", { name: "Name or map section" })
  await mapSearch.fill("Route29")
  await page.getByRole("option", { name: /Route29_hns/ }).click()
  await expect(page.getByRole("heading", { name: "Route29_hns" })).toBeVisible()

  const exits = page.getByRole("checkbox", { name: "Exits" })
  await expect(exits).not.toBeChecked()
  await page.getByLabel("Interactive cartographer").getByText("Exits", { exact: true }).click()
  await expect(exits).toBeChecked()

  const objects = page.getByRole("checkbox", { name: "Objects" })
  await expect(objects).not.toBeChecked()
  await page.getByLabel("Interactive cartographer").getByText("Objects", { exact: true }).click()
  await expect(objects).toBeChecked()
  const trainers = page.getByRole("checkbox", { name: /Trainer/ })
  await expect(trainers).toBeChecked()
  await page
    .getByLabel("Object filters")
    .getByText(/Trainer/)
    .click()
  await expect(trainers).not.toBeChecked()

  await mapSearch.fill("Route15")
  await page.getByRole("option", { name: /Route15_hns/ }).click()
  await expect(page.getByRole("heading", { name: "Route15_hns" })).toBeVisible()
  await page
    .getByRole("complementary")
    .last()
    .locator('details[aria-label="Objects"] summary')
    .click()
  await page.getByRole("button", { name: /OBJ_EVENT_GFX_ITEM_BALL/ }).click()
  await expect(page.getByText("Object inspector")).toBeVisible()
  await expect(page.getByText("Gives PP Up")).toBeVisible()
  await expect(page.getByText("Route15_EventScript_PPup")).toBeVisible()
  await expect(page.getByText("Sprite", { exact: true })).toBeVisible()

  await mapSearch.fill("Route20")
  await page.getByRole("option", { name: /Route20_Frlg/ }).click()
  await expect(page.getByRole("heading", { name: "Route20_Frlg" })).toBeVisible()
  const route20Inspector = page.getByRole("complementary").last()
  await route20Inspector.locator('details[aria-label="Objects"] summary').click()
  await expect
    .poll(() =>
      route20Inspector.evaluate((inspector) => inspector.scrollWidth <= inspector.clientWidth),
    )
    .toBe(true)
  await expect
    .poll(() => page.evaluate(() => document.body.scrollWidth === document.body.clientWidth))
    .toBe(true)

  await mapSearch.fill("Route32")
  await page.getByRole("option", { name: /Route32_hns/ }).click()
  await expect(page.getByRole("checkbox", { name: /Topology diagnostics/ })).toHaveCount(0)

  await mapSearch.fill("RuinsOfAlph_Outside")
  await page.getByRole("option", { name: /RuinsOfAlph_Outside_hns/ }).click()
  const inspector = page.getByRole("complementary").last()
  await inspector.locator('details[aria-label="Exits"] summary').click()
  const exitCards = inspector.getByRole("button", { name: /Warp \d/ })
  await expect(exitCards).toHaveCount(10)
  await expect
    .poll(async () => {
      const inspectorBounds = await inspector.evaluate((element) => {
        const bounds = element.getBoundingClientRect()
        return { left: bounds.left, right: bounds.right }
      })
      const exitBounds = await exitCards.evaluateAll(
        (elements, bounds) =>
          elements.map((element) => {
            const cardBounds = element.getBoundingClientRect()
            return {
              contained: cardBounds.left >= bounds.left && cardBounds.right <= bounds.right,
              fits: element.scrollWidth <= element.clientWidth,
            }
          }),
        inspectorBounds,
      )
      return exitBounds.every((bounds) => bounds.contained && bounds.fits)
    })
    .toBe(true)

  await mapSearch.fill("Route32")
  await page.getByRole("option", { name: /Route32_hns/ }).click()
  const cartographerViews = page.getByRole("navigation", { name: "Cartographer views" })
  await cartographerViews.getByRole("button", { name: "Encounters", exact: true }).click()
  await expect(page.getByLabel("Interactive cartographer")).toBeVisible()
  await expect(page.getByText("encounter maps", { exact: false })).toBeVisible()
  await expect(page.getByText("runtime-valid land and water tiles", { exact: false })).toBeVisible()
  const trainerEventsToggle = page.getByRole("checkbox", { name: "Trainer events" })
  await expect(trainerEventsToggle).toBeChecked()
  const trainerEvents = page.locator('details[aria-label="Trainer events"]')
  await trainerEvents.locator("summary").click()
  await expect(trainerEvents.getByText("Battles Albert", { exact: true })).toBeVisible()
  await trainerEvents.getByRole("button", { name: /Battles Albert/ }).click()
  await expect(trainerEvents.getByRole("button", { name: /Battles Albert/ })).toHaveAttribute(
    "aria-pressed",
    "true",
  )
  await page
    .getByLabel("Interactive cartographer")
    .getByText("Trainer events", { exact: true })
    .click()
  await expect(trainerEventsToggle).not.toBeChecked()
  await expect
    .poll(() => page.evaluate(() => document.body.scrollWidth))
    .toBe(await page.evaluate(() => document.body.clientWidth))
  const runtimeTimes = page.locator('details[aria-label="Runtime encounter times"]')
  await runtimeTimes.locator("summary").click()
  await expect(runtimeTimes).toBeVisible()
  await expect(runtimeTimes.getByText("Night", { exact: true })).toBeVisible()
  // Morning and Day use the day table, Evening and Night the night table: four methods each.
  await expect(runtimeTimes.getByText("gWildV2_Route32_Hns_Day", { exact: true })).toHaveCount(8)
  await expect(runtimeTimes.getByText("gWildV2_Route32_Hns_Night", { exact: true })).toHaveCount(8)
  await expect(runtimeTimes.getByText("Falls back", { exact: false })).toHaveCount(0)
  const route32Set = page.locator('details[aria-label="Encounter table gWildV2_Route32_Hns_Day"]')
  await route32Set.locator(":scope > summary").click()
  // Route 32 is a Road: the place level is 5 at Rating 0, and walking and surfing roll 60% of
  // the table rate (land 20 -> 12, surf 4 -> 2) while Rock Smash and fishing keep theirs.
  await expect(route32Set).toContainText("Road · place level 5 at Trainer Rating 0")
  for (const [method, rate] of [
    ["Land", 12],
    ["Water", 2],
    ["Rock Smash", 60],
    ["Fishing", 30],
  ] as const) {
    await expect(
      route32Set.locator(`details[aria-label="${method} encounter method"] > summary`),
    ).toContainText(`Encounter rate ${rate}`)
  }
  const fishing = route32Set.locator('details[aria-label="Fishing encounter method"]')
  await fishing.locator(":scope > summary").click()
  await route32Set.locator('details[aria-label="Land encounter method"] > summary').click()
  await route32Set.locator('details[aria-label="Water encounter method"] > summary').click()
  await expect
    .poll(() => route32Set.evaluate((section) => section.scrollWidth <= section.clientWidth))
    .toBe(true)
  await expect
    .poll(() => page.evaluate(() => document.body.scrollWidth === document.body.clientWidth))
    .toBe(true)
  await expect(route32Set.getByLabel("Old Rod fishing")).toBeVisible()
  await expect(route32Set.getByLabel("Good Rod fishing")).toBeVisible()
  await expect(route32Set.getByLabel("Super Rod fishing")).toBeVisible()
  await expect(route32Set.getByText(/^Qwilfish$/i).first()).toBeVisible()
  const encounterSprite = fishing.locator('img[src*="pokemon-icons/"]').first()
  await expect(encounterSprite).toBeVisible()
  await expect
    .poll(() => encounterSprite.evaluate((image) => image.naturalWidth))
    .toBeGreaterThan(0)

  await cartographerViews.getByRole("button", { name: "World", exact: true }).click()
  const atlasOverlaps = page.getByRole("checkbox", { name: /Overlaps/ })
  await expect(atlasOverlaps).toBeVisible()
  await page
    .getByLabel("Interactive cartographer")
    .getByText(/Overlaps/)
    .click()
  await expect(atlasOverlaps).toBeChecked()
  await expect(page.getByLabel("Overlap details")).toBeVisible()

  await page.getByRole("link", { name: "Workbench" }).click()
  await expect(page.getByRole("heading", { name: "Workbench", exact: true })).toBeVisible()
  await expect(
    page.getByText("colors are not assumed to be universal", { exact: false }),
  ).toBeVisible()
  const unusedMetatiles = page.getByRole("checkbox", { name: "Include unused source metatiles" })
  await expect(unusedMetatiles).not.toBeChecked()
  const unusedMetatilesControl = unusedMetatiles.locator("xpath=..")

  const metatileBrowser = page.getByLabel("Metatile browser")
  const firstMetatile = metatileBrowser.locator('button[aria-label*=":0x"]').first()
  await expect(firstMetatile).toBeVisible()
  const metatileSourceId = await firstMetatile.getAttribute("aria-label")
  if (!metatileSourceId) throw new Error("A metatile needs a scoped source ID")
  await firstMetatile.click()

  const metatileInspector = page.getByLabel("Metatile inspector")
  await expect(metatileInspector.getByText(metatileSourceId, { exact: true })).toBeVisible()
  await expect(metatileInspector.getByText("Source tiles", { exact: true })).toBeVisible()
  await metatileInspector.locator('details[aria-label="Used by maps"] > summary').click()
  await expect(metatileInspector.getByRole("link", { name: /Field/ }).first()).toHaveAttribute(
    "href",
    /[?&]map=[^&#]+.*#cartographer$/,
  )
  await expect
    .poll(() =>
      metatileInspector.evaluate((inspector) => inspector.scrollWidth <= inspector.clientWidth),
    )
    .toBe(true)
  await expect
    .poll(() => page.evaluate(() => document.body.scrollWidth === document.body.clientWidth))
    .toBe(true)

  const metatileSearch = page.getByRole("searchbox", { name: "Scoped or local ID" })
  await metatileSearch.fill(metatileSourceId)
  await expect(metatileBrowser.locator('button[aria-label*=":0x"]').first()).toBeVisible()

  await page.getByRole("searchbox", { name: "Find a render context" }).fill("BattleDome")
  await page.route(
    "**/metatiles/contexts/emerald--building--battle-dome/catalog.json",
    async (route) => {
      await new Promise((resolve) => setTimeout(resolve, 250))
      await route.continue()
    },
  )
  const battleDomeContext = page.getByRole("button", {
    name: /gTileset_Building \+ gTileset_BattleDome/,
  })
  const renderContextCard = metatileBrowser.locator(":scope > div").first()
  const renderContextCardHeight = await renderContextCard.evaluate(
    (card) => card.getBoundingClientRect().height,
  )
  await battleDomeContext.click()
  await expect(battleDomeContext).toHaveAttribute("aria-current", "true")
  await expect(battleDomeContext).toHaveAttribute("aria-busy", "true")
  await expect
    .poll(() => renderContextCard.evaluate((card) => card.getBoundingClientRect().height))
    .toBe(renderContextCardHeight)
  await expect(metatileBrowser.getByText("gTileset_General + gTileset_Cave")).toBeVisible()
  await expect(metatileBrowser.getByText("gTileset_Building + gTileset_BattleDome")).toBeVisible()
  await expect(metatileBrowser.getByText(/1 shown · 1 used/)).toBeVisible()
  const unusedMetatilesControlY = await unusedMetatilesControl.evaluate(
    (control) =>
      control.getBoundingClientRect().y - control.parentElement!.getBoundingClientRect().y,
  )
  await page.getByText("Include unused source metatiles", { exact: true }).click()
  await expect(unusedMetatiles).toBeChecked()
  await expect
    .poll(() =>
      unusedMetatilesControl.evaluate(
        (control) =>
          control.getBoundingClientRect().y - control.parentElement!.getBoundingClientRect().y,
      ),
    )
    .toBe(unusedMetatilesControlY)
  await expect(metatileBrowser.getByText(/8 shown · 1 used/)).toBeVisible()
  await metatileBrowser.getByRole("button", { name: "Secondary", exact: true }).click()
  await expect(
    metatileBrowser.locator('button[aria-label*="gTileset_BattleDome:"]').first(),
  ).toHaveAttribute("aria-label", "gTileset_BattleDome:0x140")
})

test("exposes Sinnoh through Wayfarer developer map tools", async ({ page }) => {
  await page.goto("/?build=wayfarer&region=sinnoh")
  const build = page.getByRole("combobox", { name: "Game build" })
  const regions = page.getByRole("navigation", { name: "Regions" })
  const mapSearch = page.getByRole("combobox", { name: "Name or map section" })

  await expect(build).toHaveValue("wayfarer")
  await expect(page.getByRole("heading", { name: "Wayfarer · Sinnoh", exact: true })).toBeVisible()
  await expect(regions.getByRole("button", { name: "Sinnoh 59 maps" })).toBeVisible()

  await mapSearch.fill("LakeValor")
  await page.getByRole("option", { name: /LakeValor/ }).click()
  await expect(page.getByRole("heading", { name: "Wayfarer · Sinnoh", exact: true })).toBeVisible()
  await expect(page.getByRole("heading", { name: "LakeValor", exact: true })).toBeVisible()
  const sinnohInspector = page.getByRole("complementary").last()
  await expect(sinnohInspector.getByText("MAP_LAKE_VALOR", { exact: true })).toBeVisible()
  await expect(sinnohInspector.getByText("MAPSEC_SINNOH_LAKE_VALOR", { exact: true })).toBeVisible()
  await sinnohInspector.locator('details[aria-label="Exits"] summary').click()
  await sinnohInspector.getByRole("button", { name: /Warp 0.*ValorLakefront/ }).click()
  await sinnohInspector.getByRole("button", { name: "Focus ValorLakefront" }).click()
  await expect(page.getByRole("heading", { name: "ValorLakefront", exact: true })).toBeVisible()
  await expect(page).toHaveURL(/build=wayfarer.*region=sinnoh.*map=ValorLakefront/)
})

test("browses a region within the selected game build", async ({ page }) => {
  await page.goto("/?region=hoenn")

  const build = page.getByRole("combobox", { name: "Game build" })
  const regions = page.getByRole("navigation", { name: "Regions" })
  const mapSearch = page.getByRole("combobox", { name: "Name or map section" })

  await expect(build).toHaveValue("wayfarer")
  await expect(page.getByRole("heading", { name: "Wayfarer · Hoenn", exact: true })).toBeVisible()

  await build.selectOption("emerald")
  await expect(page.getByRole("heading", { name: "Emerald · Hoenn", exact: true })).toBeVisible()
  await expect(regions.getByRole("button")).toHaveCount(1)
  await expect(regions.getByRole("button", { name: /Hoenn \d+ maps/ })).toBeVisible()
  await expect(page).toHaveURL(/build=emerald.*region=hoenn/)

  await mapSearch.fill("LakeOfRage")
  await expect(page.getByRole("option", { name: /LakeOfRage_hns/ })).toHaveCount(0)

  await build.selectOption("hns")
  await expect(page.getByRole("heading", { name: "HNS · Hoenn", exact: true })).toBeVisible()
  await expect(page).toHaveURL(/build=hns.*region=hoenn/)
  await mapSearch.fill("Route29")
  await page.getByRole("option", { name: /Route29_hns/ }).click()
  await expect(page.getByRole("heading", { name: "HNS · Johto", exact: true })).toBeVisible()
  await expect(page.getByRole("heading", { name: "Route29_hns", exact: true })).toBeVisible()

  await build.selectOption("emerald")
  await expect(page.getByRole("heading", { name: "Emerald · Hoenn", exact: true })).toBeVisible()
  await expect(page.getByRole("heading", { name: "No map selected", exact: true })).toBeVisible()
  await expect(page).toHaveURL(/build=emerald.*region=hoenn/)
  await expect(page).not.toHaveURL(/map=Route29_hns/)

  await page.reload()
  await expect(build).toHaveValue("emerald")
  await expect(page.getByRole("heading", { name: "Emerald · Hoenn", exact: true })).toBeVisible()

  await page.goto("/?build=not-a-build&region=johto")
  await expect(build).toHaveValue("wayfarer")
  await expect(page.getByRole("heading", { name: "Wayfarer · Johto", exact: true })).toBeVisible()
})
