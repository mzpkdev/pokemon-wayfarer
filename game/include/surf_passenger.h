#ifndef GUARD_SURF_PASSENGER_H
#define GUARD_SURF_PASSENGER_H

// A notable partner walking with the player rides on the player's surf Pokemon instead of surfing on their own.
bool8 SurfPassenger_HidesObject(const struct ObjectEvent *objectEvent);
void SurfPassenger_UpdateMount(struct Sprite *mount);

#endif // GUARD_SURF_PASSENGER_H
