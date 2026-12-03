<script lang="ts">
  type Props = {
    /** Small caption above the title, e.g. "Map inspector · Johto". */
    caption: string
    title: string
    onClose?: () => void
  }

  let { caption, title, onClose }: Props = $props()
</script>

<!-- The inspector's room-coloured title bar, with a close box that deselects the map. -->
<header class="relative border-b-2 border-ink bg-room py-3 pr-14 pl-4 text-room-ink">
  <p class="m-0 text-label text-room-ink">{caption}</p>
  <h2 class="mt-1 mb-0 font-mono text-xl leading-tight font-semibold break-all">{title}</h2>
  {#if onClose}
    <button
      type="button"
      class="absolute top-2.5 right-2.5 grid size-8 cursor-pointer place-items-center border-2 border-ink bg-surface text-ink hover:bg-room-soft"
      aria-label="Close inspector"
      onclick={onClose}
    >
      <svg
        class="size-3.5"
        viewBox="0 0 24 24"
        fill="none"
        stroke="currentColor"
        stroke-width="3"
        stroke-linecap="square"
        aria-hidden="true"><path d="M6 6l12 12M18 6 6 18" /></svg
      >
    </button>
  {/if}
</header>
