# FRLG Cerulean beats on HNS Cerulean: roadmap

Implemented: No

Wayfarer's Cerulean City is the HNS map (`CeruleanCity_hns`). FRLG is Kanto's narrative baseline ([FRLG Kanto story on HNS maps](../../prds/frlg-kanto-story-on-hns-maps.md)), but most of FRLG's Cerulean content has not been placed on the HNS city. This PRD collects those beats so each can be restored, adapted, or dropped on purpose.

The Bike Voucher flow (Vermilion Fan Club and Cerulean Bike Shop) is owned by the origin-parity work and is out of scope here.

## Constraints

- **HNS geography stays.** The FRLG Cerulean exterior is not swapped in. Its size and tilesets differ from the HNS routes on all four sides, so a swap would need hand-authored seams and would replace the HNS Cerulean that Johto-origin players know.
- **No `map.bin` edits by default.** Restored beats use `wayfarer_only` object events, scripts, and existing doorways, as the [Nugget Bridge](../../specs/frlg-kanto-nugget-bridge.md) port does. An interior FRLG layout may be reused through the mapjson allow-list if a beat needs it.
- **HNS story is preserved.** The Machine Part sequence (`VAR_CERULEAN_CITY_STATE`, the Gym Rocket, the Cape Rocket, and Misty on Route 25) keeps working, and restored beats must not contradict it.
- **Wayfarer allocation, not FRLG IDs.** Raw FRLG flags, vars, and trainer IDs are stubbed or provenance-only in the Wayfarer build. Each restored beat allocates its own Wayfarer trainer IDs, flags, and vars, and follows [trainer party scaling](../../specs/trainer-party-scaling.md), [notable trainers](../../specs/notable-trainers.md), and [item givers](../../specs/item-givers.md) (guard and line, full Bag safe).
- **Every origin.** These are shared-world beats, available to every origin unless a beat is personal to Kanto-origin players, as Blue's rivalry is.

## Beats

| Beat | FRLG content | In Wayfarer today | Effort |
| --- | --- | --- | --- |
| Rival at the north exit | Blue ambushes the player before Nugget Bridge and gives the Fame Checker. | Missing. | Medium, mostly design. |
| Cerulean burglary | Robbed house with a hole in its wall; the Rocket in the backyard returns TM28 Dig. | Missing. Already listed in the [story roadmap](frlg-kanto-story-on-hns-maps.md#cerulean-burglary) and the [independent beats roadmap](frlg-kanto-independent-story-beats.md#cerulean-burglary). | Medium to large. |
| Dontae's trade | Trade a Poliwhirl for Zynx (Jynx). | Missing. The trade's data is already in the build. | Small. |
| Badge Guy | Explains each Kanto badge. | A one-line HNS Badge Man. | Small to medium. |
| Wonder News man | Berry rewards for Wonder News. | Missing. Needs Mystery Gift news. | Small if wanted. |
| Berry Powder man | Exchanges Berry Powder for items. | Missing. The Powder Jar already comes from Slateport. | Small if wanted. |
| Hidden Rare Candy | A hidden item in town. | Missing. HNS has a hidden Nugget daily slot. | Small. |

The policeman and exit blocks, the Slowbro joke, and the Cerulean Cave guard already have HNS equivalents.

## Open questions

1. **Rival:** restore Blue's Cerulean battle as one of his Kanto-origin chapters (which position?), as a manual NPC or a trigger. Do visitors get a no-battle introduction, as on the Tower and the S.S. Anne? Fame Checker: drop it, give a substitute, or build it?
2. **Burglary layout:** reuse the FRLG robbed-house interior with its hole exit leading to an HNS spot, build an HNS-only arrangement with the Rocket as a placed NPC, or fold the story into the HNS police house (House2)?
3. **One Rocket story or two:** HNS already has a thief in the Machine Part plot, and House2 talks about robbers. Is the burglary a separate incident, and how does House2's dialogue change?
4. **TM Dig:** keep it as the burglary reward, even though Dig is also found in National Park and the Fossil Maniac's house?
5. **Dontae:** host the trade in HNS House3 (the elderly couple's house) or drop it?
6. **Badge Guy:** rewrite him for Wayfarer's 24 badges and native HM field use, or keep the HNS one-liner?
7. **Wonder News and Berry Powder:** drop both, or add buildings for them? HNS Cerulean has no fourth or fifth house.
8. **Hidden Rare Candy:** add it as a world-item spot, or keep the HNS Nugget only?
9. **Capacity:** confirm that Cerulean's object-event limit (it already has 9 NPCs and 20 lights) and the Wayfarer coast flag and var budget fit the restored beats, and where the new trainer range goes.
