#include "global.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "field_player_avatar.h"
#include "follower_npc.h"
#include "metatile_behavior.h"
#include "sprite.h"
#include "surf_passenger.h"
#include "constants/battle_partner.h"
#include "constants/event_objects.h"

// While the player surfs with a notable partner, the partner's object keeps following one tile behind as usual, but it
// is hidden together with its mount, reflection and ripples. A sprite of the partner sits on the player's mount
// instead, just behind the player and facing the same way. When the player lands, the partner stays hidden on their
// water tile until they jump ashore after the player.

#define sMountObjId data[2] // the object a surf mount carries, as field_effect_helpers.c sets it

static EWRAM_DATA u8 sPassengerSpriteId = 0;
static EWRAM_DATA bool8 sPassengerOut = FALSE;

static void SpriteCB_Passenger(struct Sprite *passenger);

static bool8 PartnerRidesWithPlayer(void)
{
    return PlayerHasFollowerNPC()
        && GetFollowerNPCData(FNPC_DATA_BATTLE_PARTNER) == PARTNER_NOTABLE
        && TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING)
        && GetFollowerNPCData(FNPC_DATA_CURRENT_SPRITE) == FOLLOWER_NPC_SPRITE_INDEX_SURF;
}

bool8 SurfPassenger_HidesObject(const struct ObjectEvent *objectEvent)
{
    if (objectEvent->localId != OBJ_EVENT_ID_NPC_FOLLOWER || !PlayerHasFollowerNPC()
     || objectEvent != &gObjectEvents[GetFollowerNPCObjectId()]
     || GetFollowerNPCData(FNPC_DATA_BATTLE_PARTNER) != PARTNER_NOTABLE)
        return FALSE;
    if (PartnerRidesWithPlayer())
        return TRUE;
    // The player has landed and the partner is still on the water: they come into view once they jump ashore, which
    // switches them to their normal sprite index.
    return GetFollowerNPCData(FNPC_DATA_CURRENT_SPRITE) == FOLLOWER_NPC_SPRITE_INDEX_SURF
        && MetatileBehavior_IsSurfableWaterOrUnderwater(objectEvent->currentMetatileBehavior);
}

static void TrySeatPassenger(void)
{
    struct Sprite *partner;
    u8 spriteId;

    if (sPassengerOut && gSprites[sPassengerSpriteId].inUse && gSprites[sPassengerSpriteId].callback == SpriteCB_Passenger)
        return;
    sPassengerOut = FALSE;
    if (!PartnerRidesWithPlayer())
        return;
    partner = &gSprites[gObjectEvents[GetFollowerNPCObjectId()].spriteId];
    spriteId = CreateObjectGraphicsSprite(GetFollowerNPCData(FNPC_DATA_GFX_ID), SpriteCB_Passenger, partner->x, partner->y, 0);
    if (spriteId == MAX_SPRITES)
        return;
    gSprites[spriteId].coordOffsetEnabled = TRUE;
    sPassengerSpriteId = spriteId;
    sPassengerOut = TRUE;
}

// Runs after the player's mount has bobbed the player this frame, so the passenger bobs in step.
static void SeatPassenger(struct Sprite *passenger)
{
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    struct Sprite *playerSprite = &gSprites[player->spriteId];
    s16 dx = 0, dy = 0;

    // Behind the player on the mount. Facing north the player would cover them whole, so they lean out to the side.
    switch (player->facingDirection)
    {
    case DIR_NORTH:
        dx = 6;
        dy = 1;
        break;
    case DIR_WEST:
        dx = 6;
        dy = -2;
        break;
    case DIR_EAST:
        dx = -6;
        dy = -2;
        break;
    default:
        dy = -5;
        break;
    }
    StartSpriteAnimIfDifferent(passenger, GetFaceDirectionAnimNum(player->facingDirection));
    passenger->x = playerSprite->x + dx;
    passenger->y = playerSprite->y + dy;
    passenger->x2 = playerSprite->x2;
    passenger->y2 = playerSprite->y2;
    passenger->oam.priority = playerSprite->oam.priority;
    passenger->subpriority = playerSprite->subpriority + 1;
    passenger->invisible = playerSprite->invisible || gObjectEvents[GetFollowerNPCObjectId()].invisible;
}

// Hides the partner's own mount, and seats the partner on the player's.
void SurfPassenger_UpdateMount(struct Sprite *mount)
{
    if (!PlayerHasFollowerNPC() || GetFollowerNPCData(FNPC_DATA_BATTLE_PARTNER) != PARTNER_NOTABLE)
        return;
    if (mount->sMountObjId == GetFollowerNPCObjectId())
    {
        if (SurfPassenger_HidesObject(&gObjectEvents[GetFollowerNPCObjectId()]))
            mount->invisible = TRUE;
    }
    else if (mount->sMountObjId == gPlayerAvatar.objectEventId)
    {
        TrySeatPassenger();
        if (sPassengerOut)
            SeatPassenger(&gSprites[sPassengerSpriteId]);
    }
}

static void SpriteCB_Passenger(struct Sprite *passenger)
{
    if (!PartnerRidesWithPlayer())
    {
        u8 paletteNum = passenger->oam.paletteNum;

        sPassengerOut = FALSE;
        DestroySprite(passenger);
        FieldEffectFreePaletteIfUnused(paletteNum);  // the walk may have ended while surfing
    }
}
