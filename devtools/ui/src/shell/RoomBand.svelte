<script lang="ts">
  import type { Snippet } from "svelte"

  import { roomById, type RoomId } from "./rooms.js"

  /**
   * A section of the room. Route-backed sections are links (`href`); in-page
   * views are toggle buttons (`onselect`), optionally naming the panel they show.
   */
  export type RoomTab = { label: string; current: boolean } & (
    | { href: string }
    | { onselect: () => void; controls?: string }
  )

  type Props = {
    room: RoomId
    /** The room's own sections, drawn as folder tabs. */
    tabs?: readonly RoomTab[]
    /**
     * The room name's element. It is the page's h1 unless the module's content
     * brings its own, like a Library document's title.
     */
    titleTag?: "h1" | "p"
    /** Accessible name of the tab navigation; defaults to "<Room> sections". */
    tabsLabel?: string
    /** Buttons on the right of the band. */
    actions?: Snippet
  }

  let { room, tabs = [], titleTag = "h1", tabsLabel, actions }: Props = $props()

  const tabClass = (current: boolean): string[] => [
    "inline-flex cursor-pointer items-center border-2 border-b-0 px-3.5 text-sm font-semibold no-underline",
    current
      ? "-mb-0.5 h-10 border-ink bg-paper text-ink"
      : "h-[38px] border-transparent bg-transparent text-inherit hover:bg-white/25",
  ]

  let info = $derived(roomById(room))
</script>

<div
  class="sticky top-12 z-20 flex h-[52px] items-stretch gap-3 border-b-2 border-ink bg-room px-3 text-room-ink sm:gap-5 sm:px-5"
  data-testid="room-band"
>
  <svelte:element
    this={titleTag}
    class="m-0 shrink-0 self-center font-display text-2xl leading-none font-semibold tracking-[0.01em]"
  >
    {info.label}<small
      class="ml-2 hidden font-pixel text-[11px] font-normal opacity-80 sm:inline"
      aria-hidden="true">{info.version}</small
    >
  </svelte:element>
  {#if tabs.length > 0}
    <nav
      class="flex min-w-0 items-end gap-1 overflow-x-auto [scrollbar-width:none] md:overflow-visible"
      aria-label={tabsLabel ?? `${info.label} sections`}
    >
      {#each tabs as tab (tab.label)}
        {#if "href" in tab}
          <a
            class={tabClass(tab.current)}
            href={tab.href}
            aria-current={tab.current ? "page" : undefined}>{tab.label}</a
          >
        {:else}
          <button
            class={tabClass(tab.current)}
            type="button"
            aria-pressed={tab.current}
            aria-controls={tab.controls}
            onclick={tab.onselect}>{tab.label}</button
          >
        {/if}
      {/each}
    </nav>
  {/if}
  {#if actions}
    <div class="ml-auto flex shrink-0 items-center gap-2">{@render actions()}</div>
  {/if}
</div>
