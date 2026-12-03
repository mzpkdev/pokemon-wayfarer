<script lang="ts">
  import { LEAGUES } from "../engine.js"
  import { slug } from "../format.js"
  import { INVITATION_CHOICES, type BalanceLab } from "../lab.svelte.js"
  import { CHOICE_TEXT, championText, reasonText, resultText, trainerName } from "../league.js"

  /** Each simulated invitation with its league, lineup, answer, result and champion. */
  let { lab }: { lab: BalanceLab } = $props()
</script>

<ul class="aloof-list" data-testid="champions">
  {#each LEAGUES as league (league)}
    <li data-testid={`champion-${slug(league)}`}>
      {league} reigning champion after invitation {lab.invitationChoices.length}: {championText(
        lab.champions[league],
      )}
    </li>
  {/each}
</ul>
<ul class="aloof-list" data-testid="reigns">
  <li data-testid="reigned">
    Reigned after invitation {lab.invitationChoices.length}: Indigo {lab.simulation.reigned.Indigo.map(
      trainerName,
    ).join(", ") || "—"}; Hoenn {lab.simulation.reigned.Hoenn.map(trainerName).join(", ") || "—"}
  </li>
  <li data-testid="masters">
    Notable Masters: {lab.simulation.masters.map(trainerName).join(", ") || "none yet"}
  </li>
  <li data-testid="masters-gallery">
    Masters Gallery: {lab.simulation.invitations.some(
      (invitation) => invitation.league === "Sevii Masters",
    )
      ? lab.simulation.invitations
          .filter((invitation) => invitation.league === "Sevii Masters")
          .map((invitation) => `#${invitation.number} ${championText(invitation.champion)}`)
          .join(", ")
      : "no Masters event yet"}
  </li>
</ul>
<div class="entrant-scroll">
  <table class="entrant-table" data-testid="invitations">
    <thead
      ><tr
        ><th>Invitation</th><th>Day</th><th>League</th><th>Why</th><th
          >Lineup (battle order, league score)</th
        ><th>Fatigued from</th><th>Answer</th><th>Result</th><th>Reigning champion</th></tr
      ></thead
    >
    <tbody>
      {#each lab.simulation.invitations as invitation, index (invitation.number)}
        <tr
          class:in-lineup={index === lab.invitationIndex}
          data-testid={`invitation-${invitation.number}`}
          ><td
            ><button
              class="day-button"
              type="button"
              aria-label={`Show invitation ${invitation.number}`}
              aria-pressed={index === lab.invitationIndex}
              onclick={() => lab.selectInvitation(index)}>#{invitation.number}</button
            ></td
          ><td class="numeric">{invitation.day}</td><td
            data-testid={`invitation-${invitation.number}-league`}>{invitation.league}</td
          ><td data-testid={`invitation-${invitation.number}-reason`}
            >{reasonText(invitation, lab.simulation.badges)}</td
          ><td data-testid={`invitation-${invitation.number}-lineup`}
            >{invitation.ranking.lineup
              .map(
                (entrant) =>
                  `${entrant.trainer.name} ${entrant.score}${entrant.seat === "Master" ? " (Master)" : ""}`,
              )
              .join(", ")}</td
          ><td data-testid={`invitation-${invitation.number}-fatigue`}
            >{invitation.fatigueFrom
              ? `#${invitation.fatigueFrom.number} ${invitation.fatigueFrom.league}`
              : "—"}</td
          ><td
            ><select
              aria-label={`Answer invitation ${invitation.number}`}
              value={invitation.choice}
              onchange={(change) => lab.setInvitationChoice(index, change.currentTarget.value)}
              >{#each INVITATION_CHOICES as choice (choice)}<option value={choice}
                  >{CHOICE_TEXT[choice]}</option
                >{/each}</select
            ></td
          ><td data-testid={`invitation-${invitation.number}-result`}>{resultText(invitation)}</td
          ><td data-testid={`invitation-${invitation.number}-champion`}
            >{championText(invitation.champion)}</td
          ></tr
        >
      {/each}
    </tbody>
  </table>
</div>
