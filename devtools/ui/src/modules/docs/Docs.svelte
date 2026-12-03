<script lang="ts">
  import { onMount, tick } from "svelte"

  import RoomBand from "../../shell/RoomBand.svelte"
  import Window from "../../ui/Window.svelte"
  import {
    docsHash,
    documentStatus,
    filterDocuments,
    groupDocuments,
    groupTabLabel,
    parseDocsHash,
    selectDocument,
    shelfSections,
    type ImplementedStatus,
  } from "./catalog.js"
  import { renderDocument } from "./content.js"
  import { productDocuments } from "./documents.js"

  type OutlineEntry = { id: string; level: number; text: string }

  /* Sticky navbar (48px) and room band (52px), plus breathing room. */
  const stickyOffset = 124

  const groups = groupDocuments(productDocuments)
  const documentPaths = new Set(productDocuments.map((document) => document.path))

  let shellRoot: HTMLElement | undefined = $state()
  let docsRoot: HTMLElement | undefined = $state()
  let route = $state(parseDocsHash(""))
  let query = $state("")
  let outline = $state<OutlineEntry[]>([])
  let currentSection = $state<string | null>(null)
  let jumpTarget: string | null = null

  let selectedDocument = $derived(selectDocument(route.path, groups))
  let activeGroup = $derived(
    groups.find((group) => group.id === selectedDocument?.group) ?? groups[0],
  )
  let tabs = $derived(
    groups.map((group) => ({
      label: groupTabLabel(group.id),
      href: docsHash(group.id),
      current: group.id === activeGroup?.id,
    })),
  )
  let shelfDocuments = $derived(filterDocuments(activeGroup?.documents ?? [], query))
  let sections = $derived(shelfSections(shelfDocuments))
  let status = $derived(selectedDocument ? documentStatus(selectedDocument.source) : null)
  let renderedDocument = $derived(
    selectedDocument
      ? renderDocument(selectedDocument.source, selectedDocument.path, documentPaths)
      : "",
  )

  const implementedLabel: Record<ImplementedStatus, string> = {
    yes: "Implemented: yes",
    partial: "Implemented: partial",
    no: "Implemented: no",
  }

  const implementedColor: Record<ImplementedStatus, string> = {
    yes: "bg-emerald",
    partial: "bg-gold",
    no: "bg-surface",
  }

  /* Agreed designs are emerald, drafts gold, parked ones empty. */
  const designColor = (design: string): string => {
    if (/approved|accepted|agreed|contract/.test(design)) return "bg-emerald"
    if (design.includes("draft")) return "bg-gold"
    return "bg-surface"
  }

  /* Keep the open document's row in view on the shelf. */
  $effect(() => {
    const path = selectedDocument?.path
    if (!path) return
    void tick().then(() => {
      const shelf = shellRoot?.querySelector<HTMLElement>(".shelf-list")
      const row = shelf?.querySelector<HTMLElement>('[aria-current="page"]')
      if (!shelf || !row) return
      const shelfBox = shelf.getBoundingClientRect()
      const rowBox = row.getBoundingClientRect()
      if (rowBox.top < shelfBox.top || rowBox.bottom > shelfBox.bottom) {
        shelf.scrollTop += rowBox.top - shelfBox.top - shelf.clientHeight / 3
      }
    })
  })

  const scrollToSection = async (section: string | null): Promise<void> => {
    if (!section) return
    await tick()
    /* Web fonts re-wrap the text (and long tables) when they arrive; scroll after. */
    await document.fonts?.ready
    const heading = [...(docsRoot?.querySelectorAll<HTMLElement>("[id]") ?? [])].find(
      (element) => element.id === section,
    )
    heading?.scrollIntoView({ block: "start" })
    heading?.focus({ preventScroll: true })
    if (heading) currentSection = jumpTarget = heading.id
  }

  /* The section being read: the last h2/h3 that has scrolled under the band. */
  const updateCurrentSection = (): void => {
    if (!docsRoot || outline.length === 0) return
    /* A section jumped to near the end can't reach the top; it stays current while in view. */
    if (jumpTarget) {
      const top = docsRoot
        .querySelector<HTMLElement>(`#${CSS.escape(jumpTarget)}`)
        ?.getBoundingClientRect().top
      if (top !== undefined && top >= 0 && top <= window.innerHeight / 2) {
        currentSection = jumpTarget
        return
      }
      jumpTarget = null
    }
    let current = outline[0]?.id ?? null
    for (const entry of outline) {
      const heading = docsRoot.querySelector<HTMLElement>(`#${CSS.escape(entry.id)}`)
      if (!heading) continue
      if (heading.getBoundingClientRect().top <= stickyOffset + 8) current = entry.id
      else break
    }
    currentSection = current
  }

  let scrollFrame = 0
  const handleScroll = (): void => {
    if (scrollFrame) return
    scrollFrame = requestAnimationFrame(() => {
      scrollFrame = 0
      updateCurrentSection()
    })
  }

  $effect(() => {
    void renderedDocument
    void tick().then(() => {
      outline = [...(docsRoot?.querySelectorAll<HTMLElement>("h2[id], h3[id]") ?? [])].map(
        (heading) => ({
          id: heading.id,
          level: Number(heading.tagName.slice(1)),
          text: heading.textContent?.trim() ?? heading.id,
        }),
      )
      if (route.section) currentSection = route.section
      else updateCurrentSection()
    })
  })

  const updateRoute = (): void => {
    const previousPath = selectDocument(route.path, groups)?.path
    route = parseDocsHash(window.location.hash)
    if (route.section) void scrollToSection(route.section)
    else if (selectDocument(route.path, groups)?.path !== previousPath) window.scrollTo(0, 0)
  }

  const handleContentClick = (event: MouseEvent): void => {
    const target = event.target
    if (!(target instanceof Element) || !shellRoot?.contains(target)) return
    const link = target.closest<HTMLAnchorElement>("a")
    const href = link?.getAttribute("href")
    if (!href?.startsWith("#docs/")) return

    event.preventDefault()
    if (window.location.hash === href) {
      route = parseDocsHash(href)
      void scrollToSection(route.section)
    } else {
      window.location.hash = href
    }
  }

  onMount(() => {
    updateRoute()
    window.addEventListener("hashchange", updateRoute)
    document.addEventListener("click", handleContentClick)
    return () => {
      window.removeEventListener("hashchange", updateRoute)
      document.removeEventListener("click", handleContentClick)
      cancelAnimationFrame(scrollFrame)
    }
  })
</script>

<svelte:window onscroll={handleScroll} />

<RoomBand room="library" titleTag="p" {tabs} />

<div
  bind:this={shellRoot}
  class="library mx-auto grid max-w-[1500px] gap-7 px-6 pt-7 pb-20"
  data-testid="library"
>
  <Window
    as="aside"
    aria-label="Product documents"
    class="shelf flex flex-col self-start px-2.5 py-3.5"
  >
    <label
      class="mx-1 mb-2 flex h-[38px] flex-none items-center gap-2 border-2 border-ink bg-paper px-2.5 text-sm text-ink-3 focus-within:outline-3 focus-within:outline-offset-2 focus-within:outline-sapphire"
    >
      <svg
        class="size-3.5 flex-none"
        viewBox="0 0 24 24"
        fill="none"
        stroke="currentColor"
        stroke-width="2.5"
        stroke-linecap="square"
        aria-hidden="true"><circle cx="11" cy="11" r="7" /><path d="m20 20-3.5-3.5" /></svg
      >
      <span class="sr-only">Filter documents</span>
      <input
        class="min-w-0 flex-1 border-0 bg-transparent text-ink outline-none placeholder:text-ink-3"
        type="search"
        placeholder={`Filter ${activeGroup?.documents.length ?? 0} ${activeGroup ? groupTabLabel(activeGroup.id) : "documents"}`}
        bind:value={query}
      />
    </label>

    <div class="shelf-list min-h-0 flex-1 overflow-y-auto">
      {#if activeGroup}
        <h2 class="text-label mx-2 mt-4 mb-1.5">{activeGroup.label}</h2>
      {/if}
      {#each sections as section (section.id)}
        {#if section.label}
          <h3 class="mx-2 mt-4 mb-1.5 text-xs font-semibold text-ink-3">{section.label}</h3>
        {/if}
        <ul class="m-0 list-none p-0">
          {#each section.documents as document (document.path)}
            {@const current = selectedDocument?.path === document.path}
            <li>
              <a
                class={[
                  "flex min-h-8 items-start gap-2 px-2 py-1.5 text-sm leading-snug no-underline hover:bg-room-soft hover:text-ink",
                  current ? "bg-room-soft font-semibold text-ink" : "text-ink-2",
                ]}
                href={docsHash(document.path)}
                aria-current={current ? "page" : undefined}
              >
                <span
                  class={[
                    "mt-[0.45em] size-1.5 flex-none",
                    current && "bg-room outline-1 outline-ink outline-solid",
                  ]}
                  aria-hidden="true"
                ></span>
                {document.title}
              </a>
            </li>
          {/each}
        </ul>
      {:else}
        <p class="mx-2 my-3 text-sm text-ink-3">No documents match “{query}”.</p>
      {/each}
    </div>
  </Window>

  <Window as="div" class="min-w-0 px-[clamp(24px,5vw,72px)] pt-11 pb-16">
    {#if selectedDocument}
      <div class="mx-auto max-w-[66ch]">
        <p class="mt-0 mb-3.5 text-[13px] text-ink-3">
          <a class="text-ink-2" href={docsHash(selectedDocument.group)}
            >{groupTabLabel(selectedDocument.group)}</a
          >
          / <span class="font-mono text-xs break-all">.product/{selectedDocument.path}</span>
        </p>
        <article
          bind:this={docsRoot}
          class="docs-content flex flex-col"
          aria-label={selectedDocument.title}
        >
          {@html renderedDocument}
          {#if status?.implemented || status?.design}
            <div class="docs-status flex flex-wrap gap-2">
              {#if status.implemented}
                <span class="status-chip"
                  ><i class={implementedColor[status.implemented]}></i>{implementedLabel[
                    status.implemented
                  ]}</span
                >
              {/if}
              {#if status.design}
                <span class="status-chip"
                  ><i class={designColor(status.design)}></i>Design: {status.design}</span
                >
              {/if}
            </div>
          {/if}
        </article>
      </div>
    {:else}
      <div class="mx-auto max-w-[66ch]">
        <h2 class="mt-0 font-display text-4xl">No product documents found</h2>
        <p class="text-lg">
          Add a Markdown file below <code class="font-mono">.product/</code> and restart the development
          server.
        </p>
      </div>
    {/if}
  </Window>

  <div class="margin self-start">
    {#if outline.length > 0}
      <Window as="nav" aria-label="On this page" class="overflow-y-auto p-3.5">
        <h2 class="text-label m-0">On this page</h2>
        <ul class="mt-2 mb-0 list-none p-0">
          {#each outline as entry (entry.id)}
            {@const current = currentSection === entry.id}
            <li>
              <a
                class={[
                  "block py-[5px] pr-2 text-[13px] leading-snug no-underline",
                  entry.level === 3 ? "pl-5" : "pl-2",
                  current
                    ? "bg-room font-semibold text-room-ink"
                    : "text-ink-2 hover:bg-room-soft hover:text-ink",
                ]}
                href={selectedDocument ? docsHash(selectedDocument.path, entry.id) : undefined}
                aria-current={current ? "location" : undefined}>{entry.text}</a
              >
            </li>
          {/each}
        </ul>
      </Window>
    {/if}
  </div>
</div>

<style>
  .library {
    grid-template-columns: 270px minmax(0, 1fr) 260px;
  }

  /* Both side columns stay in view under the navbar and the room band. */
  .library :global(.shelf),
  .margin {
    max-height: calc(100vh - 150px);
    position: sticky;
    top: 128px;
  }

  .margin {
    display: grid;
  }

  .margin :global(nav) {
    max-height: inherit;
  }

  @media (max-width: 1100px) {
    .library {
      grid-template-columns: 240px minmax(0, 1fr);
    }

    .margin {
      display: none;
    }
  }

  @media (max-width: 760px) {
    .library {
      grid-template-columns: minmax(0, 1fr);
      padding-inline: 16px;
    }

    .library :global(.shelf) {
      max-height: 18rem;
      position: static;
    }
  }

  .status-chip {
    align-items: center;
    background: var(--color-paper);
    border: 1.5px solid var(--color-ink);
    display: inline-flex;
    font-family: var(--font-pixel);
    font-size: 11px;
    gap: 7px;
    padding: 4px 9px;
    text-transform: uppercase;
  }

  .status-chip i {
    border: 1px solid var(--color-ink);
    display: block;
    height: 8px;
    width: 8px;
  }

  /* ── Rendered Markdown ─────────────────────────────────────────────
     The article is a flex column so the status chips can sit between the
     document's own title and its body without touching the rendered HTML. */

  .docs-content {
    color: var(--color-ink);
    font-family: var(--font-ui);
    font-size: 18px;
    line-height: 1.65;
  }

  /* Low specificity on purpose: the element rules below set the real margins. */
  :global(.docs-content > *) {
    margin-bottom: 0;
    margin-top: 0;
  }

  :global(.docs-content > h1:first-child) {
    order: -2;
  }

  .docs-status {
    margin-bottom: 32px;
    order: -1;
  }

  :global(.docs-content h1),
  :global(.docs-content h2),
  :global(.docs-content h3),
  :global(.docs-content h4),
  :global(.docs-content h5),
  :global(.docs-content h6) {
    color: var(--color-ink);
    font-weight: 600;
    line-height: 1.2;
    scroll-margin-top: 124px;
  }

  :global(.docs-content > h1) {
    font-family: var(--font-display);
    font-size: clamp(2.25rem, 4vw, 3.5rem);
    letter-spacing: 0;
    line-height: 1;
    margin-bottom: 18px;
  }

  :global(.docs-content > h2),
  :global(.docs-content > h3) {
    align-items: center;
    display: flex;
    gap: 12px;
  }

  :global(.docs-content > h2::before),
  :global(.docs-content > h3::before) {
    background: var(--room);
    border: 2px solid var(--color-ink);
    content: "";
    flex: none;
    height: 12px;
    width: 12px;
  }

  :global(.docs-content > h2) {
    font-size: 28px;
    margin: 40px 0 12px;
  }

  :global(.docs-content > h3) {
    font-size: 22px;
    margin: 30px 0 10px;
  }

  :global(.docs-content > h3::before) {
    height: 9px;
    width: 9px;
  }

  :global(.docs-content > h4),
  :global(.docs-content > h5),
  :global(.docs-content > h6) {
    font-size: 18px;
    margin: 24px 0 8px;
  }

  :global(.docs-heading-link) {
    color: inherit !important;
    text-decoration: none !important;
  }

  :global(.docs-heading-link:hover)::after {
    color: var(--color-ink-3);
    content: " #";
    font-weight: 400;
  }

  :global(.docs-content > p),
  :global(.docs-content > ul),
  :global(.docs-content > ol),
  :global(.docs-content > blockquote),
  :global(.docs-content > pre),
  :global(.docs-content > table) {
    margin-bottom: 18px;
  }

  :global(.docs-content strong) {
    font-weight: 600;
  }

  :global(.docs-content ul),
  :global(.docs-content ol) {
    padding-left: 1.5em;
  }

  :global(.docs-content ul) {
    list-style: square;
  }

  :global(.docs-content li::marker) {
    color: var(--room-text);
  }

  :global(.docs-content li + li),
  :global(.docs-content li > ul),
  :global(.docs-content li > ol) {
    margin-top: 6px;
  }

  :global(.docs-content a) {
    color: var(--room-text);
    text-decoration-line: underline;
    text-decoration-thickness: 2px;
    text-underline-offset: 3px;
  }

  :global(.docs-content a:hover) {
    color: var(--color-ink);
  }

  :global(.docs-content code) {
    background: var(--color-paper);
    border: 1px solid var(--color-line);
    color: var(--color-ink);
    font-family: var(--font-mono);
    font-size: 0.82em;
    overflow-wrap: anywhere;
    padding: 0.05em 0.3em;
  }

  :global(.docs-content pre) {
    background: var(--color-paper);
    border: 2px solid var(--color-ink);
    font-size: 15px;
    line-height: 1.5;
    overflow-x: auto;
    padding: 14px 16px;
  }

  :global(.docs-content pre code) {
    background: transparent;
    border: 0;
    font-size: inherit;
    overflow-wrap: normal;
    padding: 0;
  }

  :global(.docs-content blockquote) {
    background: var(--room-soft);
    border-left: 4px solid var(--room);
    color: var(--color-ink-2);
    margin-left: 0;
    margin-right: 0;
    padding: 10px 16px;
  }

  :global(.docs-content blockquote > :last-child) {
    margin-bottom: 0;
  }

  :global(.docs-content hr) {
    border: 0;
    border-top: 2px dashed var(--color-line);
    margin: 32px 0;
  }

  :global(.docs-content table) {
    border: 2px solid var(--color-ink);
    border-collapse: collapse;
    display: block;
    font-size: 14px;
    line-height: 1.45;
    max-width: 100%;
    overflow-x: auto;
    width: max-content;
  }

  :global(.docs-content th),
  :global(.docs-content td) {
    border: 1px solid var(--color-line);
    min-width: 8rem;
    padding: 7px 10px;
    text-align: left;
    vertical-align: top;
  }

  :global(.docs-content th) {
    background: var(--color-paper);
    border-bottom: 2px solid var(--color-ink);
    font-weight: 600;
  }

  :global(.docs-content tbody tr:nth-child(even)) {
    background: color-mix(in srgb, var(--color-paper) 55%, transparent);
  }

  :global(.docs-content img) {
    height: auto;
    max-width: 100%;
  }
</style>
