<script lang="ts">
  import { ROSTER_SIZE } from "../engine.js"
  import { signed, tone } from "../format.js"
  import type { BalanceLab } from "../lab.svelte.js"
  import SectionLabel from "./SectionLabel.svelte"

  /** The selected trainer's team at the current TR, in battle order, with its stats. */
  let { lab }: { lab: BalanceLab } = $props()
</script>

<dl class="stat-grid">
  <div>
    <dt>Team level</dt>
    <dd data-testid="selected-level">Lv. {lab.selected.teamLevel}</dd>
  </div>
  <div>
    <dt>Team size</dt>
    <dd data-testid="team-size">{lab.selected.size}</dd>
  </div>
  <div>
    <dt>Lv − cap</dt>
    <dd class="gap-value {tone(lab.selected.teamLevel - lab.cap)}" data-testid="selected-gap">
      {signed(lab.selected.teamLevel - lab.cap)}
    </dd>
  </div>
  <div>
    <dt>Roster</dt>
    <dd data-testid="roster-length" class:risk-text={lab.selected.rosterLength < ROSTER_SIZE}>
      {lab.selected.rosterLength} / {ROSTER_SIZE}
    </dd>
  </div>
</dl>
<SectionLabel title={`Team at TR ${lab.selected.tr} (world progress ${lab.worldProgress})`}
  >Battle order: filler slots, then aces; roster slot 1 last</SectionLabel
>
{#if lab.selected.partners}<p class="hint doubles-split" data-testid="doubles-split">
    Members alternate between the leaders along the battle order, so each leader’s last Pokémon is
    an ace where the team has two:
    {#each lab.selected.partners as partner, index (partner.name)}{index ? " · " : ""}<strong
        >{partner.name}</strong
      >: {partner.members.map((member) => member.species).join(", ") || "none"}{/each}
  </p>{/if}
<ol class="party" data-testid="battle-order">
  {#each lab.selected.battleOrder as member (member.slot)}<li class:signature={member.slot === 1}>
      <span class="slot">#{member.slot}</span>
      <div class="member-name">
        {#if lab.selected.partners}{@const partner = lab.selected.partners.find((entry) =>
            entry.members.includes(member),
          )}<span class="partner-chip" data-testid={`partner-${member.slot}`}>{partner?.name}</span
          >{/if}
        <strong
          >{member.species}{#if member.authoredAt !== null}<span
              class="evolves-into"
              data-testid={`evolves-${member.slot}`}
              >→ {member.authoredSpecies} at Lv {member.authoredAt}</span
            >{/if}{#if member.isAce}<span class="ace-chip" data-testid={`ace-${member.slot}`}
              >Ace</span
            >{/if}</strong
        ><small>Offset {member.levelOffset}{member.item ? ` · ${member.item}` : ""}</small>
        <ul class="move-list" data-testid={`moves-${member.slot}`}>
          {#each member.moves as move, index (index)}<li
              class="move-chip"
              class:pool={move.source === "pool"}
            >
              {move.move}<span class="move-source">{move.source}</span>
            </li>{:else}<li class="muted">No moves</li>{/each}
        </ul>
      </div>
      <span class="member-level" class:over-cap={member.level > lab.cap}>Lv. {member.level}</span>
    </li>{/each}
</ol>
{#if lab.selected.warnings.length > 0}<ul class="warnings" data-testid="warnings">
    {#each lab.selected.warnings as warning}<li>{warning}</li>{/each}
  </ul>{/if}
