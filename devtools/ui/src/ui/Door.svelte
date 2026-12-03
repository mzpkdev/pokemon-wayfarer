<script lang="ts">
  import { roomById, type RoomId } from "../shell/rooms.js"

  type Props = {
    /** Where the door leads, e.g. a URL built by the target room's own helper. */
    href: string
    /** The room the door opens into; sets its gem colour and caption. */
    room: RoomId
    title: string
    /** What waits behind the door, e.g. "Hoenn League rooms". */
    detail?: string
  }

  let { href, room, title, detail }: Props = $props()

  let target = $derived(roomById(room))
</script>

<!-- A door is a link that opens the related item in another room. -->
<a
  class="grid min-h-[54px] grid-cols-[10px_1fr_auto] items-center gap-3 border-2 border-ink bg-surface px-3 py-2.5 text-ink no-underline shadow-lift-sm hover:-translate-x-px hover:-translate-y-px hover:shadow-lift"
  {href}
>
  <span
    class="block size-2.5 outline-[1.5px] outline-ink outline-solid"
    style:background={target.color}
  ></span>
  <span class="min-w-0">
    <b class="block text-sm">{title}</b>
    <span class="block text-xs text-ink-3"
      >{target.label}{#if detail}&nbsp;· {detail}{/if}</span
    >
  </span>
  <svg
    class="size-3.5"
    viewBox="0 0 24 24"
    fill="none"
    stroke="currentColor"
    stroke-width="2.5"
    stroke-linecap="square"
    aria-hidden="true"><path d="M7 17 17 7M9 7h8v8" /></svg
  >
</a>
