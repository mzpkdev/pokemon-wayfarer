#include "global.h"
#include "event_data.h"
#include "test/test.h"
#include "constants/flags.h"

#if IS_WAYFARER

// The retired flag is a special flag, kept in EWRAM, never in a save.
STATIC_ASSERT(FLAG_WAYFARER_RETIRED_OBJECT >= SPECIAL_FLAGS_START, RetiredFlagIsSpecial)
STATIC_ASSERT(FLAG_WAYFARER_RETIRED_OBJECT <= SPECIAL_FLAGS_END, RetiredFlagIsInTheSpecialBank)

TEST("A retired object's flag always reads as set, whatever a script does to it")
{
    EXPECT(FlagGet(FLAG_WAYFARER_RETIRED_OBJECT));
    FlagClear(FLAG_WAYFARER_RETIRED_OBJECT);
    EXPECT(FlagGet(FLAG_WAYFARER_RETIRED_OBJECT));
    FlagToggle(FLAG_WAYFARER_RETIRED_OBJECT);
    EXPECT(FlagGet(FLAG_WAYFARER_RETIRED_OBJECT));
    FlagSet(FLAG_WAYFARER_RETIRED_OBJECT);
    EXPECT(FlagGet(FLAG_WAYFARER_RETIRED_OBJECT));
}

TEST("The retired flag takes no save bit, so the save's flags don't change for it")
{
    u8 before[sizeof(gSaveBlock1Ptr->flags)];

    memcpy(before, gSaveBlock1Ptr->flags, sizeof(before));
    FlagClear(FLAG_WAYFARER_RETIRED_OBJECT);
    FlagSet(FLAG_WAYFARER_RETIRED_OBJECT);
    EXPECT(memcmp(before, gSaveBlock1Ptr->flags, sizeof(before)) == 0);
    EXPECT(GetFlagPointer(FLAG_WAYFARER_RETIRED_OBJECT) != NULL);
    EXPECT(GetFlagPointer(FLAG_WAYFARER_RETIRED_OBJECT) < gSaveBlock1Ptr->flags
        || GetFlagPointer(FLAG_WAYFARER_RETIRED_OBJECT) >= gSaveBlock1Ptr->flags + sizeof(gSaveBlock1Ptr->flags));
}

#endif // IS_WAYFARER
