# Wayfarer regional start choice

PRD: [Johto, Hoenn, and Kanto starting regions](../prds/wayfarer-regional-start-choice.md)
Implemented: Yes

## Scope

One Wayfarer-only professor choice that dispatches to native Johto,
Hoenn, or Kanto new-game initialization. This specification owns the choice,
saved origin, shared profile launch, minimum visitor adaptations, initial
recovery, and Hoenn-origin access to the existing Aqua circuit. The dedicated
[Kanto opening specification](wayfarer-kanto-origin-opening.md) owns Pallet's
authored scenes through Parcel delivery, Pokédex receipt, and five Poké Balls.

The runtime foundation continues to own the composite map catalog, persistent
namespaces, and active-region dispatch. Existing progression specifications
continue to own Trainer Rating (TR), encounters, field moves, and League rules.

This is the regional-start extension of the Hoenn integration and
League documents. Native Hoenn arrival scripts are allowed. The Hoenn
visitor rules apply to Johto-origin players, and the
maiden-voyage requirement applies to Johto-origin Aqua travel.

## Behavior

### Origin profiles and authoring boundary

Store an origin identity independently of geography. Register
`ORIGIN_NEW_BARK`, `ORIGIN_LITTLEROOT`, and `ORIGIN_PALLET`; their menu labels
are `JOHTO`, `HOENN`, and `KANTO`. References to Johto-origin, Hoenn-origin, and
Kanto-origin players below mean these specific profiles, not every future
origin located in those regions.

Each profile supplies the following contract through ordinary engine data,
script entry points, and C callbacks where needed:

| Profile responsibility | Contract |
| --- | --- |
| Identity | Stable origin ID and selection label; IDs do not depend on menu order or region enum values. |
| Entry | Initial map/warp and its region, plus a validated initial recovery destination. A house or home identity is optional. |
| Initialization | One-time origin setup after shared defaults, with explicitly owned state and declared regional baseline changes. |
| Opening | Its own script/callback entry and persistent progress, including any acquisition, scenes, and eventual handoff it needs. There is no fixed list or order of stages. |
| Regional integration | Explicit handling of relevant household, professor, rival, starter, and campaign entry points; it can use existing native/visitor handlers or authored alternatives. Geography alone never selects those handlers. |
| Shared services and travel | Its own handoffs and eligibility queries for equipment and travel. These need not depend on a starter or professor scene. |

The shared launcher resolves a confirmed ID, initializes the common world,
applies that profile once, and enters its opening. It must not orchestrate a
universal `house -> Mom -> rival -> professor -> starter` sequence or require
those actors to exist. The Oak menu is the v1 selection front end, separate
from the origin launcher; a later custom flow may replace that presentation
without duplicating the new-game save initialization.

A profile may start with an authored party, arrange acquisition later, omit
a conventional starter, or have no home. Empty-party openings must prevent
ordinary battles until the authored flow supplies a valid battle participant;
they need not fake a professor or starter-received flag to pass engine checks.
Recovery is always required and can be a camp, service, or other safe authored
destination. Optional home/family identity is not the recovery contract.

Persist origin-specific milestones in allocated Wayfarer-owned flags/variables
or a declared save-state extension. They have names and ownership tied to
that scenario; do not reuse Elm/Birch quest flags, FRLG constants that resolve
to zero in the HNS build, or HNS Pallet's late-game lab state as generic
opening stages.
No global `openingComplete` or `starterReceived` milestone is required to
unlock every custom origin. Each callback checks its own actual prerequisites.
Continue resumes saved map/script state and never reapplies profile setup.

Route shared questions through profile-backed helpers, such as initial
recovery, regional scene handling, and regular Aqua eligibility. Keep the
concrete New Bark, Littleroot, and Pallet policies in their profile handlers
rather than scattering origin-ID or starting-region comparisons across shared
systems.
Adding a future origin requires its registered profile, authored content,
state allocation, and integration tests. It must not fall through an
`else = Johto` or `else = Hoenn` default. This is an engine extension boundary,
not a new plugin loader, origin editor, or scripting language.

### Build and presentation

Guard the feature with `IS_WAYFARER`, including runtime origin dispatch inside
shared HNS or Emerald code. Wayfarer remains an HNS-engine build with both
content sets. Selecting Hoenn must not change a build version or engine rule.

Extend `game/src/oak_speech_hns.c` at the professor's return after challenge
setup, before printing `gText_Oak_YourePlayer`. Retain the existing appearance,
naming, and challenge menus. The presentation order is:

```text
Oak's welcome and Pokémon introduction
Appearance -> name -> name confirmation
Challenge setup -> existing challenge acknowledgement
Existing platform transition brings Oak and his Pokémon back
Origin question -> selection -> town confirmation -> travel remark
Existing "{PLAYER}{KUN}, are you ready?" and adventure send-off
Existing player transition, farewell, and shrink into the chosen opening
```

`Task_NewGameHnsSpeech_ReshowProfessorMon` restores the professor
and Pokémon. In Wayfarer it then runs the origin question (`NewGameHnsSpeech_AskOrigin`) instead of printing `gText_Oak_YourePlayer`. Wait for the sprite fade and
question printing to finish before opening the list. Keep Oak and his Pokémon
visible through selection, confirmation, and the travel remark. Only then
print `gText_Oak_YourePlayer` once and resume
`Task_NewGameHnsSpeech_WaitForSpriteFadeInAndTextPrinter` and the original
send-off. Do not start that task's outgoing fade while a choice is pending.

Leave `Task_NewGameHnsSpeech_WaitForTextAfterChallengeMenu`'s existing
transition back to Oak intact; do not place the question on the player/settings
return screen. Do not replay the welcome or invoke the standalone Birch
speech after selecting Hoenn.

| Step | Required behavior |
| --- | --- |
| Question | Print `Now, tell me...` followed by `Where will your journey begin?` in the existing speech textbox. |
| List | Show `JOHTO`, then `HOENN`, then `KANTO`. First entry into this list highlights Johto. Up/Down select; A opens confirmation. B keeps the list open without committing. |
| Johto confirmation | Print `Ah, JOHTO! You'll begin in NEW BARK TOWN, then?` and open the existing Yes/No menu after printing finishes. |
| Hoenn confirmation | Print `Ah, HOENN! You'll begin in LITTLEROOT TOWN, then?` and open the same Yes/No menu after printing finishes. |
| Kanto confirmation | Print `Ah, KANTO! You'll begin in PALLET TOWN, then?` and open the same Yes/No menu after printing finishes. |
| Reconsider | No or B restores the question and list with the candidate still highlighted; add no rejection dialogue or earlier speech replay. |
| Commit | Yes records the confirmed pending origin, closes the menu, and prints `Perhaps your travels will take you to other regions, too!` before the existing send-off. |

Use these two-line textbox breaks for the new dialogue, with the existing
font and ordinary text-printer behavior:

```text
Now, tell me...
Where will your journey begin?

Ah, JOHTO! You'll begin in
NEW BARK TOWN, then?

Ah, HOENN! You'll begin in
LITTLEROOT TOWN, then?

Ah, KANTO! You'll begin in
PALLET TOWN, then?

Perhaps your travels will take
you to other regions, too!
```

Each blank-separated block is one textbox page; only the selected origin's
confirmation appears. Validate the actual rendered font/window bounds and
Yes/No placement. Retain the existing music, textbox frame, text speed,
sprites, and menu styling, with no separate selection scene or new assets.
Consume each menu selection before opening the next menu so the same A press
cannot choose a region and confirm it. Advance dialogue using the existing
speech controls; pending choices require their defined menu input.

Do not display technical region IDs, initialization state, a difficulty claim,
or the old UI-style `Begin in...` / `You can visit other regions later.` text.
Fast-intro settings may shorten existing presentation but must still expose
this mandatory choice. Resetting or abandoning new-game setup clears the
pending choice. Continue and saved-game recovery never show the list.

### State ownership

Use a dedicated Wayfarer new-game context in RAM to carry the candidate and
confirmed origin across speech callbacks. Reset it when entering a fresh
new-game flow, rather than relying on power-on zeroing. Do not use a menu task
slot that naming/challenge callbacks destroy, or read origin from a previous
save. The normal UI cannot start field initialization without confirmation.
Test/debug new-game entry points must supply an explicit valid origin.

Add a saved `u16 startingOriginId` under the Wayfarer SaveBlock3 state. Reserve
0 as invalid/unconfirmed, assign 1 to `ORIGIN_NEW_BARK`, 2 to
`ORIGIN_LITTLEROOT`, and 3 to `ORIGIN_PALLET`; append stable IDs for later
origins. Never renumber or reuse an assigned ID. Validate saved IDs against
registered profiles.
The ID is immutable after new-game initialization. Read starting geography
from its profile using existing `REGION_*` constants, rather than persisting
a redundant starting-region field. Current map region, `currentRegion`, and
visited-region bits remain separate and continue to change during travel.

Remove Wayfarer's unconditional Johto result from `GetRegionVisitedState`.
For Wayfarer, both the Johto getter and setter must use the Johto bit of
`visitedRegions`, as Hoenn already uses its bit. Retain the existing Kanto
flag contract and its current callers. Initialize the bitset to only the
selected profile's entry region after baseline setup; the first real Johto
map entry then marks Johto visited through current-region dispatch. Merely setting the
latent HNS context must not count as visiting Johto. Standalone HNS keeps
its existing unconditional Johto result.

Capture the confirmed value before `ClearSav3()` in `NewGameInitData`, then
write it after clearing/initializing persistent storage, alongside the existing
preservation of challenge settings. Audit any call that resets the full
Wayfarer persistent structure so Continue cannot overwrite the selected ID
with the New Bark default.
Use the repository's save-version policy for the new layout; do not add a
prerelease migration or infer origin from the player's saved map. An invalid
origin in a current-version save is invalid data, not a request to run a new
opening or repair it by resetting regional progress.
Reject that save through the game's corrupt/incompatible-save handling before
field entry. In particular, the current invalid-magic fallback through
`WayfarerInitPersistentStateFromSavedMap` must not invent an origin or clear
the current-version save's state. Keep new-game initialization separate from
Continue validation.

Keep the existing Hoenn choice and receipt state. Add a Johto starter-choice
committed flag and a Johto starter-received flag in the Wayfarer-owned state
or allocated Wayfarer flag namespace. `VAR_STARTER_MON` remains the Johto
choice value used by Silver; the explicit committed flag distinguishes an
unchosen zero from a valid first slot. Hoenn uses `VAR_HOENN_STARTER_CHOICE`
and `FLAG_HOENN_STARTER_RECEIVED`. Kanto uses separately allocated choice,
receipt, rival, and Parcel-opening state owned by its dedicated specification;
it must not reuse `VAR_STARTER_MON` or `VAR_PALLETTOWN_LABSTATE`. Region travel
never edits any origin's choice.

### New-game initialization order

Perform shared initialization exactly once. Refactor the current ordering
where necessary so later blanket clears cannot erase regional initialization:

1. Capture confirmed origin and challenge settings; clear the ordinary new-game
   save state, party, inventory, records, and event storage as today.
2. Initialize shared Wayfarer state, TR, money, PC items, berries,
   and other global defaults once. Preserve the current default money of 3,000.
3. Establish the HNS world baseline once for all origins. Initialize the
   separate Hoenn bank as uninitialized with no starter choice or receipt.
4. Store origin and apply the selected profile below. Hoenn-origin visitors get no
   Elm errand, and Hoenn's profile hides the New Bark Silver; see
   [Johto independent story beats](johto-independent-story-beats.md). Native
   Hoenn baseline writes stay in the Hoenn bank. Shared equipment/system flags change only when
   their authored handoffs occur.
5. Set the initial map, current-region state, visited-region bit, and initial
   recovery destination before any map callback can execute. Then enter the
   map and let its authored opening run.

These profile values and shared starting defaults define the three registered
origins.
They do not require future origins to begin at home or with an empty party.
Any later profile's initial grants and regional state adjustments must be
declared and applied once after shared defaults, never through a second reset.

`EventScript_ResetAllMapFlagsHnS` runs from `NewGameInitData`; Wayfarer does not call `WarpToTruck` there, and the selected regional profile sets the warp and recovery. Its shared item and berry setup still executes once;
do not also repeat it in the common initializer. No late HNS reset may
overwrite Hoenn's home, visited bits, or opening variables.

| State before first map scripts | Johto | Hoenn | Kanto |
| --- | --- | --- | --- |
| Initial map | `MAP_NEW_BARK_TOWN_PLAYERS_HOUSE_2F_HNS`, existing warp 1 | `MAP_INSIDE_OF_TRUCK`, existing native truck entry | `MAP_PALLET_TOWN_REDS_HOUSE_2F_HNS`, bedroom entry selected by the Kanto opening |
| Saved current region | Johto | Hoenn | Kanto |
| Visited regions | Johto only | Hoenn only | Kanto only |
| HNS region context | Johto | Johto as a latent HNS context, without marking it visited | Kanto |
| Hoenn initialized | False | True, after its native baseline has been installed | False |
| Home recovery | Existing New Bark home heal location | Existing gender-appropriate Littleroot player-house heal location | Existing HNS Pallet/Red's House heal location |
| Party, badges, league wins | Empty party; zero badges and league wins | Empty party; zero badges and league wins | Empty party; zero badges and league wins |
| Starter state | All choices uncommitted; all receipts false | All choices uncommitted; all receipts false | All choices uncommitted; all receipts false |
| Aqua maiden-voyage state | Existing fresh HNS value | Same fresh value; do not write 8 | Existing fresh HNS value; Kanto travel policy is outside this opening |

Use source-fixed Hoenn script operands for its baseline, as
`WayfarerHoennEntry_EventScript_InitializeBaseline` already does. Calling the
generic Emerald reset while the current map is HNS can write the wrong bank.
No origin initializer may rerun the shared berry initializer or clear
the other region's story state later.

Hoenn's native profile must establish the truck/house/rival pre-arrival state,
not the visitor arrival profile. Reuse baseline code only where its results
match that state; isolate any native-versus-visitor differences. Mark Hoenn
initialized last, after all native baseline writes succeed. Subsequent calls
to `WayfarerPrepareHoennEntry` update arrival region and local recovery only,
preserving the native campaign.

### Native Hoenn content and starter flow

`InsideOfTruck` is classified as required native-opening content in
`game/tools/wayfarer_hoenn_content/classification.json`. Its layout, graphics, step callback, dynamic
exit, scripts, source aliases, and heal-location dependencies in the generated
Wayfarer content closure. Retain existing map IDs; append any genuinely new
catalog entries. Regenerate manifests and audit expectations through the
existing tools rather than editing generated output or weakening exclusions.

Keep the truck arrival, household introduction, clock interaction, rival
meeting, and default native reward order. Run appearance/name/challenge setup
only in the shared professor flow. The household clock is the native clock
interaction; it must not invoke a second new-game reset, clear played time,
or restart global RTC initialization. Check both existing appearance/gender
branches and preserve the selected Wayfarer player graphics throughout.

Dispatch Route 101's rescue on saved origin and local rescue state:

- A Hoenn-origin player without a starter uses the native bag selection and
  first-battle flow. The selection gives one level-5 partner under default
  settings and records the Hoenn choice and successful receipt.
- A Hoenn-origin player resuming after that grant uses the already granted
  partner. Resuming must not permit another grant or a changed choice.
- A Johto-origin visitor never plays the rescue; Birch thanks them in his lab with no gift. His later Norman gift is defined by [Regional starter gifts](regional-starter-gifts.md).

`ChooseStarter`/`CB2_GiveStarter` and their callbacks are Wayfarer-aware. The C
callback writes `VAR_STARTER_MON` for HNS starters, outside the Hoenn script alias
boundary. For native Hoenn in Wayfarer, it writes the dedicated Hoenn choice
(`VAR_HOENN_STARTER_CHOICE`) and `FLAG_HOENN_STARTER_RECEIVED`, never the HNS starter variable. The choice is the selected
local slot even if a configured challenge substitutes the actual species.
Keep the existing challenge restrictions and first-battle presentation; do
not create a new challenge mode or permit the menu to silently select an origin.

Commit starter receipt only after successful delivery. Retrying, saving and
reloading at any permitted point, or re-entering the lab must not duplicate
the Pokémon. Native first-battle return keeps the authored continuation: the
Route 101 script heals the party and takes the player to Birch's lab, including
after a loss. `CB2_EndFirstBattle` returns to that script; it does not itself
heal the party. Preserve that native first-battle exception rather than
applying the visitor's non-win retry branch. If an existing challenge ends
the run instead of returning to the script, retain that policy. Never grant
another partner as part of recovery or continuation.

In Birch's lab, native Hoenn follows the acknowledgement/nickname branch for
the already received partner, then continues the local rival/Pokédex story.
It bypasses Wayfarer's visitor starter-choice/gift branch. The Route 103 rival
becomes available from the committed Hoenn choice; all later Hoenn starter
consumers use that same choice. Johto's choice remains unset until Elm's
local choice occurs.

### Johto opening and Hoenn-origin visitors

A Hoenn-origin visitor to Johto meets an ordinary Elm: no errand, no starter choice, and no lab-state reset. Elm's regional starter gift for a hatched Pokémon is defined by [Regional starter gifts](regional-starter-gifts.md). Mr. Pokémon gives no Mystery Egg, no Silver scene exists for a visitor, and Jessica's trade and the starter preview use the visitor's own origin starter (see [Johto independent story beats](johto-independent-story-beats.md)).

Johto-origin players keep the existing Mom, Elm, first starter, Mr. Pokémon,
Silver, police, and related local scenes. Native starter acquisition
sets the Johto committed/received markers at their actual commit points.

Hoenn-origin players do not initialize the Johto opening: New Bark's Elm lab is not reset and no Johto starter choice is made.

The shared `FLAG_SYS_POKEMON_GET` is the global flag for party availability; the Johto-local committed/received flags (not that flag) prove Elm starter selection in the opening's lab, starter-ball, and rival scripts.

Hoenn-origin visitors bypass New Bark household intro triggers, including
the upstairs clock setup, before those triggers can move the player, change
the shared clock, or write town/lab state. A visitor-safe
household interaction and any existing healing service remain, and Mom's
savings or family tutorial does not start for a visitor. Johto-origin visitors likewise
retain Hoenn's visitor household behavior. Audit Norman, Mom, Oak, and rival
dialogue that assumes home origin and adapt only affected passages. Shared
Pokédex receipt is idempotent and never clears, replaces, or downgrades records.

### Origin-neutral townsfolk

People met along the way don't guess where the player started. These lines
assumed a Johto, New Bark Town or Littleroot start, and each has one Wayfarer
version, true for any origin and order of play, with no origin check:

| Who | Text label | Wayfarer line, in short |
| --- | --- | --- |
| Saffron north gate guard | `Route5_Text_SaffronGateOfficer` (`Gate_SaffronCity_Route5_hns`) | Saffron is the heart of Kanto; how do you like it here? |
| Saffron City PokéFan | `SaffronCity_Text_PokefanM`, `SaffronCity_Text_PokefanM_ReturnedPart` (`SaffronCity_hns`) | The Magnet Train zips over to Goldenrod (when it's running / hop on) |
| Vermilion dockside fisher | `VermilionCity_PortOutside_Text_Fisher` | He asks every sailor about the fishing back home; Johto has red Gyarados?! |
| Vermilion Pokémon Center Bug Catcher | `VermilionCity_PokemonCenter1F_Text_BugCatcher` | Trainers from all over come through on the ships, some with badges he's never seen |
| Professor Oak, no Kanto badges | `PalletTown_Lab_Text_OakNoKantoBadges` | Kanto's Gym Leaders are as tough as any in the world |
| Biker Riley, Route 17 | `Route17_Text_BikerRileySeen`, `Route17_Text_BikerRileyAfterBattle`, `Route17_Text_RileyRematchIntro`, `Route17_Text_RileyRegister` | "Who said you could ride on our road?" / "you punk!" / "Punks like you can only win once!" / "Not bad, kid!" |
| Biker Harris, Route 8 | `Route8_Text_BikerHarrisAfter` | "Wiped out by some punk kid…" |
| Route 38 gate officer | `Route38_Text_EcruteakGateOfficer` (`Gate_EcruteakCity_Route38_hns`) | Ecruteak is right next door; you look like you've been on the road a while |
| New Sinjoh Celebi request | `NewSinjoh_House1_Text_Looking4Celebi` (first page) | "You look like you've come a long way!" |
| Vermilion port Super Nerd | `VermilionPortIndoor_EventScript_Nerd` | Always `VermilionPort_Text_SuperNerdNotJohto` ("Thinking of sailing off somewhere?…"); no origin check |
| Gramps, Pewter (before the Wing) | `PewterCity_EventScript_GrampsSpeech` | Always `PewterCity_Text_GrampsAway`, opening "you've got the look of a well-traveled young trainer!"; no origin check |
| Rydel, Mauville | `MauvilleCity_BikeShop_Text_ExplainBikesChooseWhichOne` (first page) | "You came all this way in those SHOES?" in place of "from LITTLEROOT?" |

Standalone builds keep the original text.

### Shared equipment and local recovery

Every origin gets the Pokégear and the Running Shoes at the start of its own
opening, through the shared helpers `WayfarerGrantSharedEquipment` (the
menu and Match Call system flags) and `WayfarerGrantRunningShoes`:

| Origin | Pokégear | Running Shoes |
| --- | --- | --- |
| Johto | Mom, on the first trip downstairs | Mom, in the same scene |
| Kanto | Mom, on the first trip downstairs ([Kanto opening](wayfarer-kanto-origin-opening.md#home-and-pallet-entry)) | Mom, in the same scene |
| Hoenn | Birch's native starter acknowledgement | Mom, at the trigger row at Littleroot's exit |

Region-specific contacts register through their own story events; Birch must
not fabricate an introduction to Silver. Elm's visitor flow does not repeat
either gift.

Audit Hoenn's native Pokédex and running-shoes scripts against the shared HNS
system flags after source aliasing. Their handoffs must enable the actual
Wayfarer UI/actions, not just Hoenn-local receipt flags. Conversely, do not
grant Hoenn-local campaign rewards merely because a shared feature is already
available. National/regional catalog behavior remains owned by the Pokédex
specifications.

### Home phone contacts

The Pokégear's Mom and professor entries follow the player's own home:

- **Mom** is always listed. Her area is the home town (Pallet, New Bark or
  Littleroot). Her lines follow the home: the Johto line for New Bark, a Pallet
  line for Kanto, and Emerald's lines for Hoenn (Norman's Gym line after the
  Petalburg Gym). Every home ends on the Running Shoes line after the game is
  cleared.
- **The home professor** is one entry (`MC_HEADER_PROF_BIRCH`, listed by the
  HnS `FLAG_ENABLE_PROF_BIRCH_MATCH_CALL`). It is named PROF. OAK, PROF. ELM or
  PROF. BIRCH by origin, shows the home town as its area, and opens its Pokédex
  rating call with that professor's greeting. Elm registers in his lab during
  the Johto errand. Oak registers at the end of the Kanto lab presentation, or
  the next time a Kanto-origin player talks to him if the opening is already
  over. Birch registers at the end of his native starter acknowledgement, through
  `WayfarerRegisterHomeProfessor`, because a Hoenn script's `setflag` would
  write the Hoenn bank's copy. Elm's Mr. Pokémon and robbery lines play only
  for the Johto origin.

### Mom's savings bank

The player's own Mom, in every home, offers the same savings bank after she
heals the party. During the Pokémon Center challenge she offers it without
healing. The menu is one shared script, `MomSavings_EventScript_Menu` in
`data/scripts/mom_savings.inc`, and the bank is one save struct
(`src/mom_savings.c`). Balance, gift ladder and auto-deposit therefore work the
same for every origin. With saving on, Mom keeps 25% of trainer battle winnings.
Her gift purchases go to the PC, and her gift call rings only once the player has
the phone (`FLAG_HAS_MATCH_CALL`). Visitors' Moms only heal.

### Home recovery

A whiteout that returns the player home counts as home for every origin:
`IsLastHealLocationPlayerHouse` lists the Pallet, New Bark and Littleroot homes.
The Johto and Kanto homes have no healer on their recovery points, so the
player wakes healed in place: the New Bark bedroom, or the Pallet first floor.
The Hoenn homes keep Emerald's scene, where Mom heals the party. Her line names
the origin's own professor. At a Pokémon Center, the nurse's Potions advice
lasts until the player beats their own region's first Gym: Falkner, Brock or
Roxanne (`WayfarerHasDefeatedOriginFirstGym`).

Pallet, New Bark and Littleroot each set their visited flag on map entry, so a
visitor can fly to New Bark once they have been there.

Initialize home recovery before the first map scripts, even though the truck
later sets its own gender-specific home warp. Verify the home healer and
whiteout cutscene can execute under the HNS engine on Hoenn maps. Early loss
or Teleport must not fall back to New Bark for a Hoenn starter. The empty
last-heal fallback in `overworld.c` must ask the selected profile for its
initial recovery destination (the home for these three profiles) only
when there is no valid established local heal destination. Normal local
recovery and the existing Hoenn whiteout exceptions remain unchanged.

After travel, set destination recovery before returning control, as the Aqua
specification already requires. A normal blackout in Hoenn after an Olivine
or Vermilion visit still uses the established Hoenn local heal destination;
origin is never a blanket override for a valid local heal warp.

### Aqua travel for Johto and Hoenn origins

Introduce a single Wayfarer predicate for regular-circuit eligibility that
delegates to the selected profile's policy:

```text
CanUseRegularAqua() = GetStartingOriginProfile().CanUseRegularAqua()

New Bark policy:   HNS VAR_SSAQUA_STATE >= 8
Littleroot policy: Hoenn starter successfully received
```

These are the two established stock travel policies. A custom origin can
supply a different eligibility condition without setting either stock
opening's milestone.
Ticket acquisition is likewise selected by the profile's port interaction
policy; the Littleroot rule below is not inferred from its entry region.
The Kanto origin's required profile callbacks return ineligible
for regular Aqua service and offer no Slateport Ticket grant; its bounded
opening does not fabricate either stock milestone.

Every regular leg also requires `ITEM_SS_TICKET` in the Bag. This predicate
is derived from existing origin/receipt/voyage state; do not store another
mutable circuit-unlocked flag. Implement the HNS voyage read in a C helper
so a Hoenn script cannot alias it into the Hoenn bank. Replace the raw HNS
`0x408B` check at Slateport and the corresponding regular-service checks at
Olivine and Vermilion with the common predicate under `IS_WAYFARER`.

For a Hoenn-origin player with a received starter and no Ticket, the dedicated
Slateport Aqua attendant explains the circuit and grants one free Ticket
before offering departure. A failed item grant leaves the player at the port
and is retryable. If the Ticket is already in the Bag, skip the grant. Do not
consume the Ticket on travel. Canceling departure after accepting the Ticket
keeps it. This is not a general ticket replacement service for Johto starters.

At Olivine, Hoenn-origin players enter the regular destination menu and use
the existing Vermilion route. They never enter the maiden-voyage boarding or
resume branches, even though `VAR_SSAQUA_STATE` retains its fresh value. At
Vermilion they use the existing Slateport route, which recognizes Hoenn is
already initialized. No helper may write maiden-voyage completion, reveal
its quest NPCs, or award its quest rewards to make regular travel work.

Audit other consumers of the maiden-voyage variable that affect required
port access or the wider League journey. For those access checks, use the
same origin-aware travel contract. Keep actual ship quest progression and
optional destination entitlement checks attached to their existing states.
Hoenn-origin maiden-voyage play/replay is excluded from this feature.

Keep existing port maps, attendant positions, travel direction, safe landing
coordinates, and destination heal locations. Do not route through S.S. Tidal,
change its flags or requirements, or set Hoenn Champion state to open travel.

### Integration and verification

The implementation must include an audit of affected script entry points and
generated operands, with source paths and before/after state ownership. Cover
native and visitor profiles separately; compilation alone cannot establish
that a mixed-region script writes the intended bank.

| Area | Required evidence |
| --- | --- |
| Intro | All three choices, confirmation cancellation, callback round trips, fresh setup after abandoning a previous choice, fast intro, and Continue without a prompt. Oak and his Pokémon are visible during the exchange; each town confirmation fits the window; the travel remark precedes one uninterrupted send-off; no input carries from list selection into confirmation. |
| New-game state | All three origins, all four appearance/gender mappings, preserved challenge settings, zero TR/badges/clears, correct visited bits, correct home, and correct initialized marker. |
| Native starters | All three local choices in each region, exact-once delivery, native first-battle loss continuation versus visitor rescue retry, correct local rival branch, and no writes to the other starter choice. |
| Shared services | Each origin's owned running-shoes, Pokégear, Pokédex, later-professor, and pre-Center recovery behavior works through the actual Wayfarer UI and scripts. A Kanto start can run and place a call right after Mom's handoff. Every origin's own Mom offers the savings bank, and a visitor can fly to New Bark after visiting it. Kanto grants its Pokédex and five Poké Balls during Parcel delivery but not Daisy's deferred Town Map. |
| Visitor stories | A Johto- or Kanto-origin visitor to Hoenn never plays the Route 101 rescue; Birch thanks them in his lab with no gift. A visitor to Johto meets an ordinary Elm and Mr. Pokémon, with no errand, starter, gift, or Silver scene. |
| Persistence | Save/reload at permitted opening checkpoints, after starter choice, after local rewards, in another region, and after completing the full circuit; no opening replay or origin change. |
| Travel | Fresh Hoenn reaches Slateport, obtains Ticket, visits Olivine and Vermilion, and returns to progressed Hoenn with zero badges/clears; Johto still completes its maiden voyage and all three regular legs. |
| Recovery | Early first-battle loss, ordinary blackout before first Center, local blackout after each travel leg, Teleport where available, and existing Hoenn special whiteout cases. |
| Progression | Hoenn-origin access to all 24 badges and the existing League circuit, including return journeys; no hidden Johto-origin or maiden-voyage gate. |
| Build isolation | Wayfarer includes truck closure and all three runtime profiles, fits its save-block limits and the 32 MiB ROM budget; standalone HNS/Emerald/FRLG retain their existing flow and compile without Wayfarer-only state references. |
| Authoring boundary | A test-only custom profile in the same region as a stock profile can enter a non-house map, use its own milestones and recovery, and resume without invoking Mom, rival, professor, or stock starter setup. Its own travel predicate works with both stock starter/voyage milestones unset. Unknown IDs are rejected, and menu reordering preserves IDs. |

Add targeted mechanics/state tests for origin initialization, helper predicates,
starter isolation, and repeated arrival. Extend the existing E2E new-game
playbook to take an explicit origin and assert the resulting map/state rather
than relying only on a fixed sequence of A presses. The ROM
and Hoenn content/source-boundary audits cover the profiles, and supported starter-changing
challenge settings for both the displayed choice and the resulting rival slot.

## Open questions

### Task-worktree implementation decisions

`wayfarer_origin.h` is the registration and launcher boundary. This section
records its concrete API.

- `WayfarerOriginProfile` owns entry map/warp, initial recovery, one-time
  initialization, a field opening callback, four regional scene policies, and
  Aqua eligibility and ticket predicates. Opening presentation is independent
  of the regional rescue policy. The Oak front end maps its three menu entries
  to stable IDs explicitly.
- Scene interception points are Johto household, Johto professor, Hoenn
  household, and Hoenn rescue. `WayfarerDispatchOriginScene` reads the scene
  from `VAR_0x8004`. Native and visitor results select the corresponding stock
  handler. An authored result transfers to the profile's selected script, or
  ends that stock interaction when the callback returns no script. Authors
  own the saved first-contact/retry state and must explicitly yield to a stock
  policy when its prerequisites are established.
- The launcher validates registered IDs, map and warp bounds, entry geography,
  recovery, and required callbacks. It applies initialization only to an
  unassigned save. Test registration is compiled only with `TESTING`; test
  profiles are absent from Oak's menu and release builds.
- Johto choice commitment and successful delivery use
  `FLAG_JOHTO_STARTER_CHOICE_COMMITTED` and `FLAG_JOHTO_STARTER_RECEIVED` at
  HNS flag IDs `0x930` and `0x931`, only in Wayfarer. Hoenn retains its existing
  dedicated bank. A selected local slot remains independent of substituted
  challenge species and the other region's choice.
- Reward scripts own separate receipts for independently successful grants.
  Pokémon and item receipts commit after the delivery API reports success;
  retry uses the committed choice and does not rewind campaign state. Shared
  equipment helpers only set availability flags, and Pokédex acknowledgement
  preserves existing records and unlocked modes. There is no generic reward
  transaction engine or universal starter milestone.
- Trainer-only has no origin-wide battle-safety policy. Its explicit temporary
  flag only enables the authored empty-party wild mechanic; trainer, scripted,
  and other unsupported entries remain native. Authored openings must prevent
  inappropriate access with their own map logic.
- `WayfarerReplaceRecoveryDestination` replaces both active and fallback
  recovery before an opening location becomes unavailable. Ordinary recovery
  retains a valid local destination; only an invalid destination uses the
  saved fallback. New Bark's initial destination uses its actual bedroom
  heal location, rather than the legacy town heal point outside Elm's lab.
- Stock profile initialization selects the matching initial Pokédex catalog
  after the shared reset: Johto for New Bark, Hoenn for Littleroot, and Kanto
  for Pallet. Later professors, travel, and Continue preserve catalog selection
  and extensions. Once [Home Pokédex lists](home-pokedex-lists.md) lands, the
  Johto and Kanto values both select the Kanto–Johto home list and Hoenn the
  Hoenn home list.
  This per-origin selection is the default for playable starts
  in the regional Pokédex specification.
- Shared defaults and the explicitly HNS-sourced baseline run before profile
  setup. Hoenn baseline scripts use fixed Hoenn operands. Save version 7
  rejects incompatible prerelease layouts and unknown origin IDs before
  Continue; no origin is inferred from a saved map.

The decisions above define the engine
interfaces; each future origin still needs authored content, stock-campaign
prerequisite handling, and integration tests. These questions are review
criteria for that work, not additional playable origins:

- What are the named regional scene interception points and handler results,
  including precedence between custom first-contact scenes, visitor handlers,
  and later normal campaign progression?
- What transaction and retry contract covers arbitrary grants, including
  independently successful parts of a multi-reward handoff?
- How does a profile replace both its active recovery point and fallback
  before making an opening-only location unavailable?
- How are profiles exposed to selection front ends or restricted to tests,
  and how does each front end confirm a validated ID for the shared launcher?

## References

- [HNS professor speech](../../game/src/oak_speech_hns.c): challenge return and final send-off.
- [Oak's existing dialogue](../../game/data/text/oak_speech_hns.inc): the world introduction, name confirmation, challenge acknowledgement, and closing lines.
- [New-game initialization](../../game/src/new_game.c): `NewGameInitData`, `WarpToTruck`.
- [Wayfarer persistence](../../game/src/wayfarer_persistence.c): initialization, validation, and `WayfarerPrepareHoennEntry`.
- [Save state](../../game/include/global.h): `WayfarerHoennPersistentState`.
- [Native starter callbacks](../../game/src/battle_setup.c): `ChooseStarter`, `CB2_GiveStarter`, first-battle callbacks.
- [Starter choices](../../game/src/starter_choose.c): local slots and challenge substitutions.
- [Truck scripts](../../game/data/maps/InsideOfTruck/scripts.inc) and [Hoenn content classification](../../game/tools/wayfarer_hoenn_content/classification.json).
- [Route 101 rescue](../../game/data/maps/Route101/scripts.inc) and [Birch lab](../../game/data/maps/LittlerootTown_ProfessorBirchsLab/scripts.inc).
- [Elm lab](../../game/data/maps/NewBarkTown_Lab_hns/scripts.inc), [New Bark household](../../game/data/maps/NewBarkTown_PlayersHouse_1F_hns/scripts.inc), and [Silver's opening](../../game/data/maps/CherrygroveCity_hns/scripts.inc).
- [Slateport Aqua attendant](../../game/data/maps/SlateportCity_Harbor/scripts.inc), [Olivine port](../../game/data/maps/OlivineCity_PortInside_hns/scripts.inc), and [Vermilion port](../../game/data/maps/VermilionCity_PortInside_hns/scripts.inc).
- [Runtime foundation](wayfarer-runtime-foundation.md), [Hoenn content port](wayfarer-hoenn-content-port.md), [Aqua circuit](wayfarer-hoenn-entry.md), and [League circuit](wayfarer-interregional-league-circuit.md).
