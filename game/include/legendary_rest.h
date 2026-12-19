#ifndef GUARD_LEGENDARY_REST_H
#define GUARD_LEGENDARY_REST_H

// Script result values for GetLegendaryResult.
#define LEGENDARY_PENDING 0
#define LEGENDARY_CAUGHT 1
#define LEGENDARY_DRIVEN_OFF 2

u16 GetLegendaryResult(void);
void ResetLegendaryRestDaily(void);
void LegendaryRest_OnMapLoad(void);

#endif
