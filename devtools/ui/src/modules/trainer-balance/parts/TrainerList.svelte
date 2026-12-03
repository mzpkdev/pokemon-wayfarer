<script lang="ts">
  import { ROSTER_SIZE, archetypeName } from "../engine.js"
  import { signed, tone } from "../format.js"
  import { catalog, type BalanceLab } from "../lab.svelte.js"

  let { lab }: { lab: BalanceLab } = $props()
</script>

<section class="pool-panel" aria-label="Trainer pool">
  <div class="panel-title">
    <h2>Notable trainers <span>{catalog.length}</span></h2>
    <span class="hint"
      >TR at world progress {lab.worldProgress} · gap vs level cap Lv. {lab.cap}</span
    >
  </div>
  <div class="filters">
    <input
      type="search"
      aria-label="Search trainers"
      placeholder="Find a trainer…"
      bind:value={lab.query}
    />
    <select aria-label="Filter region" bind:value={lab.region}
      >{#each ["All regions", "Kanto", "Johto", "Hoenn"] as region}<option>{region}</option
        >{/each}</select
    >
    <select aria-label="Filter role" bind:value={lab.role}
      >{#each ["All trainers", "Gym Leaders", "Elite Four", "Champion"] as role}<option
          >{role}</option
        >{/each}</select
    >
  </div>
  <div class="pool-scroll cartographer-scrollbar">
    <table class="pool-table">
      <thead
        ><tr
          ><th>Trainer</th><th>TR</th><th>Start → peak</th><th>Archetype</th><th>Team level</th><th
            >Size</th
          ><th>Lv − cap</th><th>Roster</th></tr
        ></thead
      >
      <tbody>
        {#each lab.rows as row (row.trainer.id)}
          <tr class:selected={row.trainer.id === lab.selectedId}>
            <td
              ><button
                class="trainer-select"
                type="button"
                aria-pressed={row.trainer.id === lab.selectedId}
                onclick={() => lab.select(row.trainer.id)}
                ><strong
                  >{row.trainer.name}{#if row.trainer.doubleBattle}<span
                      class="prototype-chip double-chip">Double battle</span
                    >{/if}</strong
                ><span>{row.trainer.region} · {row.trainer.role}</span></button
              ></td
            >
            <td class="numeric current-tr" data-testid={`tr-${row.trainer.id}`}>{row.tr}</td>
            <td class="numeric muted" data-testid={`growth-${row.trainer.id}`}
              >{row.startTR} → {row.peakTR}</td
            >
            <td class="muted" data-testid={`archetype-${row.trainer.id}`}
              >{archetypeName(row.archetype)}</td
            >
            <td
              ><span class="level-pill" data-testid={`level-${row.trainer.id}`}
                >Lv. {row.teamLevel}</span
              ></td
            >
            <td class="numeric" data-testid={`size-${row.trainer.id}`}>{row.size}</td>
            <td
              ><span
                class="gap-chip {tone(row.teamLevel - lab.cap)}"
                data-testid={`gap-${row.trainer.id}`}>{signed(row.teamLevel - lab.cap)}</span
              ></td
            >
            <td class="numeric" class:incomplete={row.rosterLength < ROSTER_SIZE}
              >{row.rosterLength}<span class="muted"> / {ROSTER_SIZE}</span></td
            >
          </tr>
        {/each}
      </tbody>
    </table>
    {#if lab.rows.length === 0}<div class="empty">
        No trainers match these filters.<button
          type="button"
          onclick={() => {
            lab.query = ""
            lab.region = "All regions"
            lab.role = "All trainers"
          }}>Clear filters</button
        >
      </div>{/if}
  </div>
  <div class="pool-footer">
    {lab.rows.length} trainers shown
    <span>Red excluded · Tate & Liza fight doubles and skip leagues</span>
  </div>
</section>
