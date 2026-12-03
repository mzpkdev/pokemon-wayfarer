<script lang="ts">
  import { LEVEL_OFFSET, MAX_ACES, ROSTER_SIZE } from "../engine.js"
  import { lineText, stageWarning, type BalanceLab } from "../lab.svelte.js"
  import SectionLabel from "./SectionLabel.svelte"

  /** The selected trainer's six roster slots: species, offset, item, ace flag and order. */
  let { lab }: { lab: BalanceLab } = $props()
</script>

<SectionLabel>
  {#snippet title()}Roster{#if lab.selected.rosterLength < ROSTER_SIZE}<span
        class="prototype-chip incomplete-chip"
        data-testid="roster-incomplete">Incomplete</span
      >{/if}{/snippet}
  First {lab.selected.size} play at this TR
</SectionLabel>
{#key lab.settings}
  <form
    class="roster-form"
    data-testid="roster-editor"
    onsubmit={(event) => {
      event.preventDefault()
      lab.applyRoster(event.currentTarget)
    }}
  >
    {#each lab.settings.roster as slot, index (index)}
      <fieldset class:in-team={index < lab.selected.size}>
        <legend
          >Roster slot {index + 1}{slot.isAce ? " · ace" : ""}{index < lab.selected.size
            ? " · in team"
            : ""}</legend
        >
        <div class="line-inputs">
          <label class="wide"
            >Species<input
              aria-label={`Roster slot ${index + 1} species`}
              name={`slot-${index}-species`}
              type="text"
              required
              value={slot.species}
            /></label
          ><label
            >Offset<input
              aria-label={`Roster slot ${index + 1} level offset`}
              name={`slot-${index}-offset`}
              type="number"
              min={LEVEL_OFFSET.min}
              max={LEVEL_OFFSET.max}
              step="1"
              required
              value={slot.levelOffset}
            /></label
          ><label class="ace-toggle"
            ><input
              aria-label={`Roster slot ${index + 1} ace`}
              type="checkbox"
              checked={slot.isAce}
              disabled={index === 0}
              title={index === 0
                ? "Roster slot 1 is the signature Pokémon and always an ace"
                : undefined}
              onchange={(event) => {
                const input = event.currentTarget
                if (!lab.setAce(index, input.checked)) input.checked = !input.checked
              }}
            />Ace</label
          ><label class="wide"
            >Item<input
              aria-label={`Roster slot ${index + 1} item`}
              name={`slot-${index}-item`}
              type="text"
              placeholder="none"
              value={slot.item ?? ""}
            /></label
          >
          <p class="slot-line" data-testid={`slot-line-${index + 1}`}>
            {lineText(slot.species)}{#if stageWarning(slot.species)}<span
                class="stage-warning"
                data-testid={`stage-warning-${index + 1}`}>{stageWarning(slot.species)}</span
              >{/if}
          </p>
          <div class="slot-tools">
            <button
              type="button"
              aria-label={`Move roster slot ${index + 1} up`}
              disabled={index === 0}
              onclick={() => lab.moveSlot(index, -1)}>↑</button
            ><button
              type="button"
              aria-label={`Move roster slot ${index + 1} down`}
              disabled={index === lab.settings.roster.length - 1}
              onclick={() => lab.moveSlot(index, 1)}>↓</button
            ><button
              type="button"
              aria-label={`Remove roster slot ${index + 1}`}
              disabled={lab.settings.roster.length === 1}
              onclick={() => lab.removeSlot(index)}>Remove</button
            >
          </div>
        </div>
      </fieldset>
    {/each}
    <div class="actions roster-actions">
      <button type="submit">Apply roster</button>
      {#if lab.settings.roster.length < ROSTER_SIZE}<button type="button" onclick={lab.addSlot}
          >Add roster slot</button
        >{/if}
    </div>
  </form>
{/key}
<p class="hint" data-testid="order-rule">
  Join order is list order: the team is always the first N roster slots. Battle order puts the
  filler slots first and the aces last, each in reverse list order, so roster slot 1 is fought last.
  Roster slot 1 is always an ace; a roster has 1–{MAX_ACES} aces ({lab.settings.roster.filter(
    (slot) => slot.isAce,
  ).length} now).
</p>
<p class="hint">
  Roster slot 1 must stay at offset 0; offsets run {LEVEL_OFFSET.min} to {LEVEL_OFFSET.max}. v0
  needs exactly {ROSTER_SIZE} roster slots. Author final stages: a member below its stage’s evolution
  level steps down its line (never forward). Roster slots carry no moves; members draw them from the move
  pool below, checked against their current species.
</p>
