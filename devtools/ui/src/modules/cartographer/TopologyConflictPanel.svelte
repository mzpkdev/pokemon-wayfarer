<script lang="ts">
  import type {
    CatalogDirectTopologyMismatch,
    CatalogTopologyConnection,
    CatalogTopologyDiagnostic,
  } from "./catalog.js"

  type Props = {
    diagnostics: readonly CatalogTopologyDiagnostic[]
    visible: boolean
  }

  let { diagnostics, visible }: Props = $props()

  const connectionLabel = (connection: CatalogTopologyConnection): string => {
    return `${connection.source.map} → ${connection.destination.map} (${connection.direction}, ${connection.offsetMetatiles})`
  }

  const directKey = (diagnostic: CatalogDirectTopologyMismatch): string => {
    return `${diagnostic.connection.source.map}:${diagnostic.connection.source.header.pointer}`
  }

  const diagnosticKey = (diagnostic: CatalogTopologyDiagnostic): string => {
    if (diagnostic.code === "direct_connection_mismatch") return directKey(diagnostic)
    return `missing:${diagnostic.connection.source.map}:${diagnostic.connection.source.header.pointer}`
  }
</script>

{#if visible && diagnostics.length > 0}
  <section class="window w-full max-w-[40rem] px-3 py-2.5" aria-label="Topology diagnostic details">
    <h2 class="m-0 flex items-center gap-2 text-label">
      <span class="size-2.5 border-2 border-ink bg-ruby" aria-hidden="true"></span>Topology
      diagnostics
    </h2>
    <p class="mt-1 mb-2 text-xs leading-5 text-ink-2">
      Diagnostics identify a direct disagreement between reciprocal records or a missing reverse
      record.
    </p>
    <ul class="m-0 grid max-h-40 list-none gap-1.5 overflow-y-auto p-0">
      {#each diagnostics as diagnostic (diagnosticKey(diagnostic))}
        <li class="border-2 border-line bg-paper px-3 py-2 text-xs">
          {#if diagnostic.code === "direct_connection_mismatch"}
            <p class="m-0 font-mono text-ink">
              Direct connection mismatch · {connectionLabel(diagnostic.connection)}
            </p>
            <p class="mb-0 mt-1 text-ink-2">
              Expected reverse: {diagnostic.expectedReverse.direction} · offset {diagnostic
                .expectedReverse.offsetMetatiles}. Recorded reverse: {connectionLabel(
                diagnostic.reverseConnection,
              )}.
            </p>
            <p class="mb-0 mt-1 text-ink-2">{diagnostic.explanation}</p>
            <p class="mb-0 mt-1 break-all font-mono text-[0.68rem] text-ink-3">
              Inspect {diagnostic.connection.source.header.path}{diagnostic.connection.source.header
                .pointer} and {diagnostic.reverseConnection.source.header.path}{diagnostic
                .reverseConnection.source.header.pointer}
            </p>
          {:else}
            <p class="m-0 font-mono text-ink">
              Missing reverse connection · {connectionLabel(diagnostic.connection)}
            </p>
            <p class="mb-0 mt-1 text-ink-2">
              Expected reverse: {diagnostic.expectedReverse.direction} · offset {diagnostic
                .expectedReverse.offsetMetatiles}. No reciprocal source record was found.
            </p>
            <p class="mb-0 mt-1 text-ink-2">{diagnostic.explanation}</p>
            <p class="mb-0 mt-1 break-all font-mono text-[0.68rem] text-ink-3">
              Inspect {diagnostic.connection.source.header.path}{diagnostic.connection.source.header
                .pointer}
            </p>
          {/if}
        </li>
      {/each}
    </ul>
  </section>
{/if}
