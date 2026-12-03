<script lang="ts">
  import { LAB_SECTIONS, labHash, type LabSection } from "../routes.js"

  /** Links between the Lab's sub-pages; each keeps the selected trainer in the hash. */
  let { section, trainerId }: { section: LabSection; trainerId: string } = $props()
</script>

<nav class="lab-nav" aria-label="Lab sections">
  {#each LAB_SECTIONS as entry (entry.id)}
    <a href={labHash(entry.id, trainerId)} aria-current={entry.id === section ? "page" : undefined}
      >{entry.label}</a
    >
  {/each}
</nav>

<style>
  .lab-nav {
    display: flex;
    flex-wrap: wrap;
    gap: 6px;
    margin: 0 0 24px;
    border-bottom: 1px solid var(--line);
  }
  a {
    margin-bottom: -1px;
    padding: 9px 14px;
    border-bottom: 2px solid transparent;
    color: var(--color-cartographer-muted);
    font-size: 13px;
    font-weight: 500;
    text-decoration: none;
  }
  a:hover {
    color: var(--color-cartographer-ink);
  }
  a[aria-current="page"] {
    border-bottom-color: var(--accent);
    color: var(--color-cartographer-ink);
  }
  a:focus-visible {
    outline: 2px solid var(--accent);
    outline-offset: 3px;
  }
</style>
