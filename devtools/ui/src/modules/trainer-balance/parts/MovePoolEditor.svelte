<script lang="ts">
  import { MAX_MOVES, MAX_POOL_ENTRIES } from "../engine.js"
  import { moveNames, poolLearningHint, type BalanceLab } from "../lab.svelte.js"
  import SectionLabel from "./SectionLabel.svelte"

  /** The selected trainer's move pool: who takes each entry, and how the roster learns it. */
  let { lab }: { lab: BalanceLab } = $props()

  const addPoolEntry = (event: SubmitEvent): void => {
    event.preventDefault()
    const form = event.currentTarget as HTMLFormElement
    const data = new FormData(form)
    if (lab.addPoolEntry(String(data.get("move") ?? ""), String(data.get("fromLevel") ?? "")))
      form.reset()
  }
</script>

<SectionLabel>
  {#snippet title()}Move pool <span class="muted">{lab.settings.movePool.length} entries</span
    >{/snippet}
  Aces pick first, then fillers, each in list order
</SectionLabel>
<p class="hint" data-testid="pool-source">{lab.selected.trainer.movePoolSource}</p>
<datalist id="move-names"
  >{#each moveNames as name (name)}<option value={name}></option>{/each}</datalist
>
{#key lab.settings}
  <form
    class="pool-form"
    data-testid="pool-editor"
    novalidate
    onsubmit={(event) => {
      event.preventDefault()
      lab.applyPool(event.currentTarget)
    }}
  >
    <ol class="pool-list">
      {#each lab.settings.movePool as entry, index (index)}{@const status =
          lab.selected.pool[index]}{@const learning = poolLearningHint(entry, lab.settings.roster)}
        <li class:dormant={status?.slot === null} data-testid={`pool-entry-${index + 1}`}>
          <span class="slot">{index + 1}</span><input
            class="pool-move"
            aria-label={`Pool entry ${index + 1} move`}
            name={`pool-${index}-move`}
            type="text"
            list="move-names"
            autocomplete="off"
            required
            value={entry.move}
          /><label
            >From<input
              aria-label={`Pool entry ${index + 1} from level`}
              name={`pool-${index}-from`}
              type="number"
              min="1"
              max="100"
              step="1"
              placeholder="—"
              value={entry.fromLevel ?? ""}
            /></label
          ><span class="pool-status" data-testid={`pool-status-${index + 1}`}
            >{#if status?.slot != null}→ #{status.slot}
              {status.species}{:else}dormant{/if}</span
          >
          <div class="slot-tools">
            <button
              type="button"
              aria-label={`Move pool entry ${index + 1} up`}
              disabled={index === 0}
              onclick={() => lab.movePoolEntry(index, -1)}>↑</button
            ><button
              type="button"
              aria-label={`Move pool entry ${index + 1} down`}
              disabled={index === lab.settings.movePool.length - 1}
              onclick={() => lab.movePoolEntry(index, 1)}>↓</button
            ><button
              type="button"
              aria-label={`Remove pool entry ${index + 1}`}
              onclick={() => lab.removePoolEntry(index)}>Remove</button
            >
          </div>
          <small
            class="pool-learning"
            class:needs-from={learning.needsFrom}
            data-testid={`pool-learning-${index + 1}`}>{learning.text}</small
          >
        </li>
      {:else}<li class="muted pool-empty">
          The pool is empty: every member keeps its level-up moves.
        </li>{/each}
    </ol>
    {#if lab.settings.movePool.length}<div class="actions roster-actions">
        <button type="submit">Apply move pool</button>
      </div>{/if}
  </form>
{/key}
{#if lab.settings.movePool.length < MAX_POOL_ENTRIES}<form
    class="pool-add"
    data-testid="pool-add"
    novalidate
    onsubmit={addPoolEntry}
  >
    <label class="wide"
      >Add move<input
        aria-label="New pool move"
        name="move"
        type="text"
        list="move-names"
        autocomplete="off"
        placeholder="e.g. Earthquake"
      /></label
    ><label
      >From Lv<input
        aria-label="New pool from level"
        name="fromLevel"
        type="number"
        min="1"
        max="100"
        step="1"
        placeholder="—"
      /></label
    ><button type="submit">Add to pool</button>
  </form>{/if}
<p class="hint" data-testid="pool-rule">
  Each member starts from its level-up moves (the last {MAX_MOVES} learned by its level). Then the aces,
  then the fillers, each in list order, walk the pool top to bottom and take every unassigned entry they
  are eligible for, up to {MAX_MOVES}; a move a member already knows from level-up is claimed (it
  counts and stays). An entry without a from level goes only to a member whose current species or an
  earlier form learns it by level-up, once it reaches the lowest such learn level (evolution moves
  at once); a TM/tutor or egg move needs a from level. An entry with a from level goes to any
  learner (level-up, TM/tutor or the line's egg moves) from that level. Pool moves fill empty slots,
  then replace the oldest unclaimed level-up moves. An entry goes to one member; list a move twice
  for two, and put an ace's own moves above moves meant for later members.
</p>
