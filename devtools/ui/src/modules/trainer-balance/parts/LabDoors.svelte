<script lang="ts">
  import { libraryDocHref } from "../../../shell/links.js"
  import Door from "../../../ui/Door.svelte"

  type Doc = { path: string; title: string }

  /** Doors into Library: the product documents behind what this sub-page shows. */
  let { docs }: { docs: readonly Doc[] } = $props()
</script>

<nav class="lab-doors" aria-label="Related documents">
  <h2>Doors</h2>
  <div class="lab-door-grid">
    {#each docs as doc (doc.path)}
      <Door href={libraryDocHref(doc.path)} room="library" title={doc.title} detail="Spec" />
    {/each}
  </div>
</nav>
