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
    /** Accessible name of the tab navigation; defaults to "<Room> sections". */
    tabsLabel?: string
    /** Buttons on the right of the band. */
    actions?: Snippet
  }

  let { room, tabs = [], tabsLabel, actions }: Props = $props()

  const tabClass = (current: boolean): string[] => [
    "inline-flex cursor-pointer items-center border-2 border-b-0 px-3.5 text-sm font-semibold no-underline",
    current
      ? "-mb-0.5 h-10 border-ink bg-paper text-ink"
      : "h-[38px] border-transparent bg-transparent text-inherit hover:bg-white/25",
  ]

  let info = $derived(roomById(room))
</script>

<div
  class="sticky top-12 z-20 flex h-[52px] items-stretch gap-5 border-b-2 border-ink bg-room px-5 text-room-ink"
  data-testid="room-band"
>
  <h1 class="m-0 self-center font-display text-2xl leading-none font-semibold tracking-[0.01em]">
    {info.label}<small class="ml-2 font-pixel text-[11px] font-normal opacity-80" aria-hidden="true"
      >{info.version}</small
    >
  </h1>
  {#if tabs.length > 0}
    <nav class="flex items-end gap-1" aria-label={tabsLabel ?? `${info.label} sections`}>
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
    <div class="ml-auto flex items-center gap-2">{@render actions()}</div>
  {/if}
</div>
