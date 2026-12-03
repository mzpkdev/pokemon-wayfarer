import { expect, test } from "webanvil/e2e"

test("shows product docs from the current checkout", async ({ page }) => {
  await page.goto("/#docs/specs/prowlers.md?section=scope")

  await expect(page.getByRole("link", { name: "Library" })).toHaveAttribute("aria-current", "page")
  const navigation = page.getByRole("complementary", { name: "Product documents" })
  await expect(navigation).toBeVisible()
  await expect(navigation.getByRole("link", { name: "[Feature name]" })).toHaveCount(0)
  await expect(navigation.getByRole("link", { name: "[Spec name]" })).toHaveCount(0)
  await expect(page.getByRole("heading", { name: "Prowlers", exact: true, level: 1 })).toBeVisible()
  await expect(page.getByRole("heading", { name: "Scope", exact: true, level: 2 })).toBeFocused()
  await expect(page.getByRole("heading", { name: "Scope", exact: true, level: 2 })).toBeInViewport()
  await expect(page.getByRole("table").first()).toBeVisible()

  const sections = page.getByRole("navigation", { name: "Library sections" })
  await expect(sections.getByRole("link", { name: "Specs", exact: true })).toHaveAttribute(
    "aria-current",
    "page",
  )
  const outline = page.getByRole("navigation", { name: "On this page" })
  await expect(outline.getByRole("link", { name: "Scope", exact: true })).toHaveAttribute(
    "aria-current",
    "location",
  )
})

test("band tabs switch the shelf between product folders", async ({ page }) => {
  await page.goto("/#docs/prds/leagues.md")

  const shelf = page.getByRole("complementary", { name: "Product documents" })
  const sections = page.getByRole("navigation", { name: "Library sections" })
  await expect(sections.getByRole("link", { name: "PRDs", exact: true })).toHaveAttribute(
    "aria-current",
    "page",
  )
  await expect(shelf.getByRole("link", { name: "Leagues", exact: true })).toHaveAttribute(
    "aria-current",
    "page",
  )
  await expect(page.getByText("Implemented: partial", { exact: true })).toBeVisible()

  await sections.getByRole("link", { name: "Specs", exact: true }).click()
  await expect(page).toHaveURL(/#docs\/specs$/)
  await expect(sections.getByRole("link", { name: "Specs", exact: true })).toHaveAttribute(
    "aria-current",
    "page",
  )
  await expect(shelf.getByRole("link", { name: "Leagues", exact: true })).toHaveAttribute(
    "href",
    "#docs/specs/leagues.md",
  )
  await expect(shelf.getByRole("link").first()).toHaveAttribute("aria-current", "page")
})

test("the shelf filter narrows the current folder", async ({ page }) => {
  await page.goto("/#docs/prds/leagues.md")

  const shelf = page.getByRole("complementary", { name: "Product documents" })
  const filter = shelf.getByRole("searchbox", { name: "Filter documents" })
  await expect(filter).toHaveAttribute("placeholder", /^Filter \d+ PRDs$/)

  await filter.fill("interregional circuit")
  await expect(shelf.getByRole("link")).toHaveText(["Wayfarer interregional League circuit"])

  await filter.fill("no such document")
  await expect(shelf.getByRole("link")).toHaveCount(0)
  await expect(shelf.getByText("No documents match")).toBeVisible()
})

test("the margin outline jumps to a section", async ({ page }) => {
  await page.goto("/#docs/prds/leagues.md")

  const outline = page.getByRole("navigation", { name: "On this page" })
  await outline.getByRole("link", { name: "Boundaries", exact: true }).click()

  await expect(page).toHaveURL(/#docs\/prds\/leagues\.md\?section=boundaries$/)
  await expect(page.getByRole("heading", { name: "Boundaries", exact: true })).toBeFocused()
  await expect(outline.getByRole("link", { name: "Boundaries", exact: true })).toHaveAttribute(
    "aria-current",
    "location",
  )
})
