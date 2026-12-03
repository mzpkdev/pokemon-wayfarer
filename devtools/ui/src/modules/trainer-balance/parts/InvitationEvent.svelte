<script lang="ts">
  import { ALOOF_MARGIN } from "../engine.js"
  import type { BalanceLab } from "../lab.svelte.js"
  import { locationRegions } from "../league.js"

  /** The selected invitation's event: aloof checks, the lineup's teams and every entrant's score. */
  let { event }: { event: NonNullable<BalanceLab["event"]> } = $props()
</script>

<div class="league-entry" data-testid="event">
  <h3>
    Invitation {event.number} (day {event.day}): {event.league}
    <span class="muted"
      >world progress {event.ranking.world} · {locationRegions(event.league)} · {event.ranking
        .aloofRule
        ? `base lineup Lv ${event.ranking.baseLineupLevel ?? "—"}`
        : `aloof rule off at the Masters · ${event.ranking.masterSeats} Master seat${event.ranking.masterSeats === 1 ? "" : "s"}`}
      · fatigued from {event.fatigueFrom
        ? `invitation ${event.fatigueFrom.number} (${event.fatigueFrom.league})`
        : "no earlier event"}</span
    >
  </h3>
  <ul class="aloof-list" data-testid="event-aloof">
    {#each event.ranking.entrants.filter((entrant) => entrant.aloof) as entrant (entrant.trainer.id)}
      <li class:skips={!entrant.joins} data-testid={`event-aloof-${entrant.trainer.id}`}>
        {#if event.ranking.aloofRule}
          {entrant.trainer.name} aloof: team Lv {entrant.teamLevel} vs base lineup Lv {event.ranking
            .baseLineupLevel ?? "—"} + {ALOOF_MARGIN} → {entrant.joins ? "joins" : "skips"}
        {:else}
          {entrant.trainer.name} aloof: team Lv {entrant.teamLevel}, aloof rule off at the Masters →
          joins
        {/if}
      </li>
    {/each}
  </ul>
  <ol class="league-grid" data-testid="event-lineup">
    {#each event.matches as row, index (row.trainer.id)}
      <li class="match-card" data-testid={`event-match-${index + 1}`}>
        <div class="match-heading">
          <h3>
            <span class="muted">Match {index + 1}</span>
            {row.trainer.name}{#if event.ranking.lineup[index]?.seat === "Master"}<span
                class="title-chip"
                data-testid={`event-match-${index + 1}-seat`}>Master seat</span
              >{/if}
          </h3>
          <span class="hint"
            >TR {row.tr} · score {event.ranking.lineup[index]?.score} · Lv. {row.teamLevel}
            · {row.team.length} Pokémon</span
          >
        </div>
        <ol class="league-team">
          {#each row.battleOrder as member (member.slot)}<li>
              <span>{member.species}</span><span class="member-level">Lv. {member.level}</span>
            </li>{/each}
        </ol>
      </li>
    {/each}
  </ol>
  <div class="entrant-scroll">
    <table class="entrant-table" data-testid="event-entrants">
      <thead
        ><tr
          ><th>Rank</th><th>Trainer</th><th>TR</th><th>Team level</th><th>Home region</th><th
            >Traveller</th
          ><th>Location</th><th>Travel cost</th><th>Fatigue</th><th>Willingness</th><th
            >League score</th
          ><th>Aloof</th><th>Reigned</th><th>Lineup</th></tr
        ></thead
      >
      <tbody>
        {#each event.ranking.entrants as entrant (entrant.trainer.id)}
          <tr
            class:in-lineup={entrant.inLineup}
            class:skips={!entrant.joins}
            data-testid={`event-entrant-${entrant.trainer.id}`}
            ><td class="numeric">{entrant.rank ?? "—"}</td><td>{entrant.trainer.name}</td><td
              class="numeric">{entrant.tr}</td
            ><td class="numeric">{entrant.teamLevel}</td><td>{entrant.homeRegion}</td><td
              >{entrant.traveller ? "traveller" : ""}</td
            ><td>{entrant.willingness.home ? "at home" : "away"}</td><td class="numeric"
              >{entrant.willingness.travelCost}</td
            ><td class="numeric">{entrant.willingness.fatigue}</td><td class="numeric"
              >{entrant.willingness.score}</td
            ><td class="numeric score">{entrant.score}</td><td
              >{entrant.aloof
                ? event.ranking.aloofRule
                  ? entrant.joins
                    ? "joins"
                    : "skips"
                  : "joins (aloof rule off at the Masters)"
                : ""}</td
            ><td
              >{entrant.master
                ? "Master"
                : entrant.reigned.Indigo
                  ? "Indigo"
                  : entrant.reigned.Hoenn
                    ? "Hoenn"
                    : ""}</td
            ><td
              >{entrant.seat === "Master"
                ? "in lineup (Master seat)"
                : entrant.inLineup
                  ? "in lineup"
                  : ""}</td
            ></tr
          >
        {/each}
      </tbody>
    </table>
  </div>
</div>
