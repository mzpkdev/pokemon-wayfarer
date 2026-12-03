import { describe, expect, it } from "vitest"

import {
  buildDocumentCatalog,
  docsHash,
  documentStatus,
  filterDocuments,
  groupDocuments,
  groupTabLabel,
  parseDocsHash,
  resolveMarkdownHref,
  selectDocument,
  shelfSections,
} from "./catalog.js"

describe("product document catalog", () => {
  it("finds documents, skips templates, and derives readable titles", () => {
    const documents = buildDocumentCatalog({
      "../../../../../.product/prds/__PRD_TEMPLATE__.md": "# [Feature name]",
      "../../../../../.product/specs/fallback-title.md": "No heading here.",
      "../../../../../.product/roadmap/specs/audit.md": "# **Traversal audit**\n\nBody.",
      "../../../../../README.md": "# Ignore me",
    })

    expect(documents).toEqual([
      {
        group: "specs",
        path: "specs/fallback-title.md",
        source: "No heading here.",
        title: "Fallback title",
      },
      {
        group: "roadmap/specs",
        path: "roadmap/specs/audit.md",
        source: "# **Traversal audit**\n\nBody.",
        title: "Traversal audit",
      },
    ])
  })

  it("groups the standard product folders in a stable order", () => {
    const groups = groupDocuments(
      buildDocumentCatalog({
        "/repo/.product/roadmap/specs/notes.md": "# Notes",
        "/repo/.product/roadmap/prds/plan.md": "# Plan",
        "/repo/.product/specs/behavior.md": "# Behavior",
        "/repo/.product/prds/need.md": "# Need",
      }),
    )

    expect(groups.map(({ id, label }) => ({ id, label }))).toEqual([
      { id: "prds", label: "Product requirements" },
      { id: "specs", label: "Specifications" },
      { id: "roadmap/prds", label: "Roadmap: product requirements" },
      { id: "roadmap/specs", label: "Roadmap: specifications" },
    ])
  })
})

describe("Docs URLs", () => {
  it("round-trips a document path and heading", () => {
    const hash = docsHash("research/player journey.md", "story-gates")

    expect(hash).toBe("#docs/research/player%20journey.md?section=story-gates")
    expect(parseDocsHash(hash)).toEqual({
      path: "research/player journey.md",
      section: "story-gates",
    })
  })

  it("rewrites same-document and relative Markdown links", () => {
    const paths = new Set(["research/audit.md", "specs/traversal.md"])

    expect(resolveMarkdownHref("research/audit.md", "#Known limits", paths)).toBe(
      "#docs/research/audit.md?section=known-limits",
    )
    expect(resolveMarkdownHref("research/audit.md", "../specs/traversal.md#Rules", paths)).toBe(
      "#docs/specs/traversal.md?section=rules",
    )
    expect(resolveMarkdownHref("research/audit.md", "https://example.com", paths)).toBe(
      "https://example.com",
    )
  })
})

describe("Library shelf", () => {
  const documents = buildDocumentCatalog({
    "/repo/.product/roadmap/specs/audit.md": "# Traversal audit",
    "/repo/.product/roadmap/specs/native-hm-windows/revisions/nearby-access/route.md": "# Route",
    "/repo/.product/roadmap/specs/native-hm-windows/summary.md": "# Summary",
    "/repo/.product/roadmap/prds/plan.md": "# Plan",
    "/repo/.product/specs/leagues.md": "# Leagues",
    "/repo/.product/prds/leagues.md": "# Leagues PRD",
  })
  const groups = groupDocuments(documents)
  const research = groups.find((group) => group.id === "roadmap/specs")!.documents

  it("names the band tabs after the folders", () => {
    expect(groups.map((group) => groupTabLabel(group.id))).toEqual([
      "PRDs",
      "Specs",
      "Roadmap PRDs",
      "Roadmap specs",
    ])
  })

  it("splits a folder by sub-folder, its own documents first", () => {
    expect(
      shelfSections(research).map(({ label, documents }) => ({
        label,
        paths: documents.map((document) => document.path),
      })),
    ).toEqual([
      { label: null, paths: ["roadmap/specs/audit.md"] },
      { label: "Native hm windows", paths: ["roadmap/specs/native-hm-windows/summary.md"] },
      {
        label: "Native hm windows / Revisions / Nearby access",
        paths: ["roadmap/specs/native-hm-windows/revisions/nearby-access/route.md"],
      },
    ])
  })

  it("filters by every word of the query, over titles and paths", () => {
    expect(filterDocuments(research, "").length).toBe(3)
    expect(filterDocuments(research, "AUDIT").map((document) => document.title)).toEqual([
      "Traversal audit",
    ])
    expect(filterDocuments(research, "nearby route").map((document) => document.title)).toEqual([
      "Route",
    ])
    expect(filterDocuments(research, "audit route")).toEqual([])
  })

  it("opens a document, a folder's first document, or the first PRD", () => {
    expect(selectDocument("specs/leagues.md", groups)?.title).toBe("Leagues")
    expect(selectDocument("roadmap/specs", groups)?.title).toBe("Route")
    expect(selectDocument("roadmap/specs/", groups)?.title).toBe("Route")
    expect(selectDocument(null, groups)?.path).toBe("prds/leagues.md")
    expect(selectDocument("prds/missing.md", groups)?.path).toBe("prds/leagues.md")
  })
})

describe("document status", () => {
  it("reads the implemented and design status lines before the first section", () => {
    expect(
      documentStatus(
        "# Leagues\n\nImplemented: Partial. Teams are playable.\nDesign status: v0 approved: once the player qualifies.\n\n## Intent\n",
      ),
    ).toEqual({ implemented: "partial", design: "v0 approved" })
    expect(documentStatus("# Spec\n\nImplemented: Yes (Wayfarer)\n")).toEqual({
      implemented: "yes",
      design: null,
    })
    expect(documentStatus("# Spec\n\nImplemented in [PR #112](https://example.com).\n")).toEqual({
      implemented: "yes",
      design: null,
    })
    expect(documentStatus("# Spec\n\nDesign status: Parked until later.\n")).toEqual({
      implemented: null,
      design: "parked",
    })
  })

  it("ignores status words later in the document and free-form design notes", () => {
    expect(
      documentStatus(
        "# Audit\n\nDesign status: the everyday layer of the roster.\n\n## Notes\n\nImplemented: No\n",
      ),
    ).toEqual({ implemented: null, design: null })
  })
})
