<script lang="ts">
   /** The TR v0 model in one paragraph, shown below every sub-page. */
</script>

<section class="model-note window" aria-label="Assumptions">
  <h2>Assumptions</h2>
  <p>
    TR v0: each notable trainer grows with world progress from start TR to peak TR along their
    archetype’s growth scaler, the same rule for every archetype. Team level and team size are
    scalers of that trainer TR (anchor tables: team level linear between anchors, halves rounded up;
    team size a step table; both flat past the last anchor, the ceiling TR; TR itself is uncapped).
    The team is the first N roster slots at team level + offset (join order is list order). Battle
    order puts the filler slots first and the aces last, each in reverse list order, so roster slot
    1 comes last. Rosters author final stages; a member below its stage’s evolution level steps down
    its line (the shared evolution-level table covers non-level evolutions). Moves come from each
    trainer’s move pool: members start from their level-up moves, then the aces pick first. Items,
    AI and win rates are not simulated.
  </p>
</section>
