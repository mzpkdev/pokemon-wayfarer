<script lang="ts">
  import type { Snippet } from "svelte"

  /** A sub-heading in a trainer panel, with a short note on the right. */
  let {
    title,
    noteTestId,
    children,
  }: {
    /** The h3's text, or a snippet for a heading with chips. */
    title: string | Snippet
    noteTestId?: string
    /** The note. */
    children: Snippet
  } = $props()
</script>

<div class="section-label">
  <h3>
    {#if typeof title === "string"}{title}{:else}{@render title()}{/if}
  </h3>
  <span data-testid={noteTestId}>{@render children()}</span>
</div>
