<script lang="ts">
  import type { BalanceLab } from "../lab.svelte.js"

  /** The source party the catalog entry was drawn from, and the JSON editor for its settings. */
  let { lab }: { lab: BalanceLab } = $props()
</script>

<details class="reference-panel">
  <summary>Compare source party <span>{lab.selected.trainer.source.label}</span></summary>
  <p>{lab.selected.trainer.source.note}</p>
  <ul>
    {#each lab.selected.trainer.referenceParty as member}<li>
        <strong>{member.species}</strong><span>Lv. {member.level}</span
        >{#if member.moves.length}<small
            >{member.moves.join(" · ")}{member.item ? ` · Item: ${member.item}` : ""}</small
          >{/if}
      </li>{/each}
  </ul>
  <p class="source-path">
    {lab.selected.trainer.source.path}<br />{lab.selected.trainer.source.trainerId}
  </p>
  <p class="hint">Roster provenance: {lab.selected.trainer.rosterSource}</p>
</details>

<details class="advanced-panel">
  <summary>Edit settings as JSON</summary>
  <p class="hint">
    Edit the growth, every roster slot setting (including ability and nature) and the move pool: a
    list of <code>{"{"} "move": …, "fromLevel": … {"}"}</code> entries, from level optional.
  </p>
  <label class="visually-hidden" for="team-editor">Trainer settings JSON</label><textarea
    id="team-editor"
    spellcheck="false"
    bind:value={lab.editor}></textarea>
  <div class="actions roster-actions">
    <button type="button" onclick={lab.applyTeam}>Apply settings</button><button
      type="button"
      onclick={lab.resetTrainer}>Restore this trainer’s defaults</button
    >
  </div>
</details>
