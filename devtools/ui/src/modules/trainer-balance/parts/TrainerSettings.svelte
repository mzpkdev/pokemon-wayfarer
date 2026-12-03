<script lang="ts">
  import {
    ALOOF_MARGIN,
    ARCHETYPES,
    AWAY_COST,
    HOME_REGIONS,
    PLAY_STYLES,
    PLAY_STYLE_INFO,
    TRAVELLER_AWAY_COST,
    archetypeName,
  } from "../engine.js"
  import type { BalanceLab } from "../lab.svelte.js"
  import SectionLabel from "./SectionLabel.svelte"

  /** The selected trainer's growth, home region and traits, play style and resolved AI. */
  let { lab }: { lab: BalanceLab } = $props()
</script>

{#key lab.settings}
  <form
    class="growth-form"
    data-testid="growth-editor"
    novalidate
    onsubmit={(event) => {
      event.preventDefault()
      lab.applyGrowth(event.currentTarget)
    }}
  >
    <label
      >Start TR<input
        aria-label="Start TR"
        name="startTR"
        type="number"
        min="0"
        step="1"
        required
        value={lab.settings.startTR}
      /></label
    ><label
      >Archetype<select aria-label="Archetype" name="archetype" value={lab.settings.archetype}
        >{#each ARCHETYPES as archetype}<option value={archetype}>{archetypeName(archetype)}</option
          >{/each}</select
      ></label
    ><label
      >Peak TR<input
        aria-label="Peak TR"
        name="peakTR"
        type="number"
        min="0"
        step="1"
        required
        value={lab.settings.peakTR}
      /></label
    >
    <button type="submit">Apply growth</button>
  </form>
{/key}
{#key lab.settings}
  <div class="growth-form" data-testid="home-trait-editor">
    <label
      >Home region<select
        aria-label="Home region"
        value={lab.settings.homeRegion}
        onchange={(event) => lab.setHomeRegion(event.currentTarget.value)}
        >{#each HOME_REGIONS as region}<option>{region}</option>{/each}</select
      ></label
    ><label class="trait-toggle"
      ><input
        type="checkbox"
        aria-label="Traveller"
        checked={lab.settings.traveller}
        onchange={(event) => lab.setTraveller(event.currentTarget.checked)}
      />Traveller<span class="hint"
        >away travel cost {TRAVELLER_AWAY_COST} instead of {AWAY_COST}</span
      ></label
    ><label class="trait-toggle"
      ><input
        type="checkbox"
        aria-label="Aloof"
        checked={lab.settings.aloof}
        onchange={(event) => lab.setAloof(event.currentTarget.checked)}
      />Aloof<span class="hint"
        >joins a league only when their team level is at most the base lineup level + {ALOOF_MARGIN}</span
      ></label
    >
  </div>
{/key}
{#key lab.settings}
  <div class="growth-form ai-form" data-testid="trainer-ai-editor">
    <label
      >Play style<select
        aria-label="Play style"
        value={lab.settings.playStyle}
        title={PLAY_STYLE_INFO[lab.settings.playStyle].playsLike}
        onchange={(event) => lab.setPlayStyle(event.currentTarget.value)}
        >{#each PLAY_STYLES as style}<option
            value={style}
            title={`${PLAY_STYLE_INFO[style].flags.join(", ")}: ${PLAY_STYLE_INFO[style].playsLike}`}
            >{PLAY_STYLE_INFO[style].name}</option
          >{/each}</select
      ></label
    ><span class="hint" data-testid="play-style-description"
      >{PLAY_STYLE_INFO[lab.settings.playStyle].name}: {PLAY_STYLE_INFO[lab.settings.playStyle]
        .playsLike} Adds {PLAY_STYLE_INFO[lab.settings.playStyle].flags.join(", ")} on top of Basic.</span
    >
  </div>
{/key}
<SectionLabel title={`Trainer AI at TR ${lab.selected.tr}`} noteTestId="ai-skill"
  >AI skill {lab.selected.ai.skill.name} (tier {lab.selected.ai.skill.tier}, TR {lab.selected.ai
    .skill.fromTR}+) · {lab.selected.ai.aces}
  {lab.selected.ai.aces === 1 ? "ace" : "aces"} in the team{lab.selected.trainer.bossOmniscient
    ? " · boss"
    : ""}</SectionLabel
>
<ul class="ai-flags" data-testid="ai-flags">
  {#each lab.selected.ai.flags as flag (flag)}<li class="move-chip">{flag}</li>{/each}
</ul>
