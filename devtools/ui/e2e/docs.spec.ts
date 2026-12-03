import { expect, test } from "webanvil/e2e"

test("shows product docs from the current checkout", async ({ page }) => {
  await page.goto("/#docs/specs/prowlers.md?section=scope")

  await expect(page.getByRole("link", { name: "Docs" })).toHaveAttribute("aria-current", "page")
  const navigation = page.getByRole("complementary", { name: "Product documents" })
  await expect(navigation).toBeVisible()
  await expect(navigation.getByRole("link", { name: "[Feature name]" })).toHaveCount(0)
  await expect(navigation.getByRole("link", { name: "[Spec name]" })).toHaveCount(0)
  await expect(
    page.getByRole("heading", { name: "Prowlers", exact: true, level: 1 }),
  ).toBeVisible()
  await expect(page.getByRole("heading", { name: "Scope", exact: true, level: 2 })).toBeFocused()
  await expect(page.getByRole("table").first()).toBeVisible()
})
