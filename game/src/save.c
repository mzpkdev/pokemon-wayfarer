#include "global.h"
#include "agb_flash.h"
#include "gba/flash_internal.h"
#include "fieldmap.h"
#include "save.h"
#include "task.h"
#include "decompress.h"
#include "load_save.h"
#include "overworld.h"
#include "hall_of_fame.h"
#include "league_circuit.h"
#include "league_events.h"
#include "pokemon_storage_system.h"
#include "trainer_hill.h"
#include "trainer_tower.h"
#include "link.h"
#include "constants/game_stat.h"
#include "constants/rematches.h"
#include "event_data.h"
#include "trainer_rating.h"
#include "wayfarer_persistence.h"
#include "config/league_circuit.h"
#include "wayfarer_world.h"
#include "notable_haunts.h"

static u16 CalculateChecksum(void *, u16);
static bool8 ReadFlashSector(u8, struct SaveSector *);
static u8 GetSaveValidStatus(const struct SaveSectorLocation *);
#if WAYFARER_LEAGUE_EVENTS
static bool32 TryLoadPreviousLeagueEventSlot(const struct SaveSectorLocation *);
#endif
static u8 CopySaveSlotData(u16, struct SaveSectorLocation *);
static u8 TryWriteSector(u8, u8 *);
static u8 HandleWriteSector(u16, const struct SaveSectorLocation *);
static u8 HandleReplaceSector(u16, const struct SaveSectorLocation *);
static u32 SaveBlock3Size(u32);
static void CopyToSaveBlock3(u32, struct SaveSector *);
static void CopyFromSaveBlock3(u32, struct SaveSector *);
#if IS_WAYFARER && !WAYFARER_LEAGUE_EVENTS
static u8 ReplaceSaveBlock3Chunk(u16);
#endif

// Divide save blocks into individual chunks to be written to flash sectors

/*
 * Sector Layout:
 *
 * Sectors 0 - 13:      Save Slot 1
 * Sectors 14 - 27:     Save Slot 2
 * Sectors 28 - 29:     Hall of Fame
 * Sector 30:           Trainer Hill
 * Sector 31:           Recorded Battle
 *
 * There are two save slots for saving the player's game data. We alternate between
 * them each time the game is saved, so that if the current save slot is corrupt,
 * we can load the previous one. We also rotate the sectors in each save slot
 * so that the same data is not always being written to the same sector. This
 * might be done to reduce wear on the flash memory, but I'm not sure, since all
 * 14 sectors get written anyway.
 *
 * See SECTOR_ID_* constants in save.h
 */

#define SAVEBLOCK_CHUNK(structure, chunkNum)                                   \
{                                                                              \
    chunkNum * SECTOR_DATA_SIZE,                                               \
    sizeof(structure) >= chunkNum * SECTOR_DATA_SIZE ?                         \
    min(sizeof(structure) - chunkNum * SECTOR_DATA_SIZE, SECTOR_DATA_SIZE) : 0 \
}

struct
{
    u16 offset;
    u16 size;
} static const sSaveSlotLayout[NUM_SECTORS_PER_SLOT] =
{
    SAVEBLOCK_CHUNK(struct SaveBlock2, 0), // SECTOR_ID_SAVEBLOCK2

    SAVEBLOCK_CHUNK(struct SaveBlock1, 0), // SECTOR_ID_SAVEBLOCK1_START
    SAVEBLOCK_CHUNK(struct SaveBlock1, 1),
    SAVEBLOCK_CHUNK(struct SaveBlock1, 2),
    SAVEBLOCK_CHUNK(struct SaveBlock1, 3), // SECTOR_ID_SAVEBLOCK1_END

    SAVEBLOCK_CHUNK(struct PokemonStorage, 0), // SECTOR_ID_PKMN_STORAGE_START
    SAVEBLOCK_CHUNK(struct PokemonStorage, 1),
    SAVEBLOCK_CHUNK(struct PokemonStorage, 2),
    SAVEBLOCK_CHUNK(struct PokemonStorage, 3),
    SAVEBLOCK_CHUNK(struct PokemonStorage, 4),
    SAVEBLOCK_CHUNK(struct PokemonStorage, 5),
    SAVEBLOCK_CHUNK(struct PokemonStorage, 6),
    SAVEBLOCK_CHUNK(struct PokemonStorage, 7),
    SAVEBLOCK_CHUNK(struct PokemonStorage, 8), // SECTOR_ID_PKMN_STORAGE_END
};

// These will produce an error if a save struct is larger than the space
// alloted for it in the flash.
STATIC_ASSERT(sizeof(struct SaveBlock3) <= SAVE_BLOCK_3_CHUNK_SIZE * NUM_SECTORS_PER_SLOT, SaveBlock3FreeSpace);
#if IS_WAYFARER
STATIC_ASSERT(sizeof(struct SaveBlock3) <= 1624, WayfarerSaveBlock3SectorAllocation);
STATIC_ASSERT(sizeof(struct LeagueSavedMon) == 44, LeagueSavedMonSerializedSize);
STATIC_ASSERT(sizeof(struct LeagueSavedTeam) == 288, LeagueSavedTeamSerializedSize);
STATIC_ASSERT(sizeof(struct LeagueSavedTeams) == 1456, LeagueSavedTeamsSerializedSize);
STATIC_ASSERT(LEAGUE_EVENT_LINEUP_SIZE == LEAGUE_LINEUP_SIZE, LeagueEventLineupCount);
STATIC_ASSERT(LEAGUE_EVENT_NOTABLE_COUNT == NOTABLE_TRAINER_COUNT, LeagueEventTrainerCount);
STATIC_ASSERT(sizeof(struct LeagueEventState) <= 256, LeagueEventStateSerializedBudget);
STATIC_ASSERT(NOTABLE_FRIENDSHIP_COUNT == NOTABLE_TRAINER_COUNT, NotableFriendshipTrainerCount);
// 38 score bytes, 5 first-win, 5 number-shown and 5 introduced bytes, and 2 story-beat bytes: 55, which the
// build pads to a whole number of words (56).
STATIC_ASSERT(sizeof(struct NotableFriendshipState) == 56, NotableFriendshipStateSize);
// Haunts (roadmap notable-haunts.md#saved-state): 16 open slots of 3 bytes (48); per trainer a 4-bit reward
// counter, a 4-bit eggs-given count and three bits (53); the courier state (2) and the quest in progress (2).
STATIC_ASSERT(NOTABLE_HAUNT_TRAINER_COUNT == NOTABLE_TRAINER_COUNT, NotableHauntTrainerCount);
STATIC_ASSERT(sizeof(struct NotableHauntSlot) == 3, NotableHauntSlotSize);
STATIC_ASSERT(sizeof(struct NotableHauntCourier) == 2, NotableHauntCourierSize);
STATIC_ASSERT(sizeof(struct NotableHauntQuestInProgress) == 2, NotableHauntQuestInProgressSize);
STATIC_ASSERT(sizeof(struct NotableHauntState) == 105, NotableHauntStateSize);
STATIC_ASSERT(NOTABLE_HAUNT_COUNT < 128, NotableHauntNumberBits);
// Traded-slot records (roadmap notable-haunts.md#saved-state): 37 bytes of fields and 3 reserved zero bytes.
STATIC_ASSERT(sizeof(struct NotableTradedSlot) == 40, NotableTradedSlotSize);
// TV world news: the deed snapshot (.product/specs/tv-world-news.md#saved-record).
STATIC_ASSERT(sizeof(struct TvWorldNewsRecord) == 12, TvWorldNewsRecordSize);
STATIC_ASSERT(sizeof(struct PokemonStorage) <= 35712, WayfarerPokemonStorageSectorAllocation);
STATIC_ASSERT(TOTAL_BOXES_COUNT == 13, WayfarerPcBoxCount);
STATIC_ASSERT(sizeof(struct WayfarerWorldRecord) == 8, WayfarerWorldRecordSize);
STATIC_ASSERT(sizeof(struct WayfarerWorldState) == WORLD_STATE_SIZE, WayfarerWorldStateSize);
// The daily state: stampDay, one cleared bit per item spot and trainer slot, one home-beaten bit per trainer slot and two
// 160-bit phone snapshots, padded to a word. It lives in the room the 13-box decision freed (daily world slots spec,
// Save state); SaveBlock1 does not grow.
STATIC_ASSERT(sizeof(struct WayfarerDailySlots) == ((2 + (DAILY_SLOT_COUNT + 7) / 8 + (WORLD_TRAINER_SLOT_COUNT + 7) / 8 + 2 * (DAILY_CONTACT_COUNT / 8) + 3) / 4) * 4, WayfarerDailySlotsSize);
STATIC_ASSERT(sizeof(struct WayfarerDailySlots) <= 330, WayfarerDailySlotsBudget);
// The ferry voyage state (S.S. ferries spec, Voyage state): packed, at most 16 bytes, saved after the daily slots.
STATIC_ASSERT(sizeof(struct WayfarerVoyage) == 12, WayfarerVoyageSize);
STATIC_ASSERT(sizeof(struct WayfarerVoyage) <= 16, WayfarerVoyageBudget);
STATIC_ASSERT(sizeof(((struct SaveBlock3 *)0)->wayfarerHoenn) < 1024, WayfarerHoennStateRuntimeBudget);
STATIC_ASSERT(sizeof(((struct SaveBlock3 *)0)->wayfarerHoenn.vars) == 512, WayfarerHoennVarBankSize);
STATIC_ASSERT(sizeof(((struct SaveBlock3 *)0)->wayfarerHoenn.persistentFlags) == 188, WayfarerHoennFlagBankSize);
STATIC_ASSERT(sizeof(((struct SaveBlock3 *)0)->wayfarerHoenn.trainerFlags) == 107, WayfarerHoennTrainerBankSize);
STATIC_ASSERT(sizeof(((struct SaveBlock3 *)0)->wayfarerHoenn.badges) * 8 == WAYFARER_HOENN_BADGE_COUNT, WayfarerHoennBadgeBankSize);
STATIC_ASSERT(sizeof(((struct SaveBlock3 *)0)->wayfarerHoenn.visitedLocations) * 8 == WAYFARER_HOENN_VISITED_COUNT, WayfarerHoennVisitedBankSize);
STATIC_ASSERT(sizeof(((struct SaveBlock3 *)0)->wayfarerSevii.flags) == WAYFARER_SEVII_FLAG_BYTES, WayfarerSeviiFlagBankSize);
STATIC_ASSERT(sizeof(((struct SaveBlock3 *)0)->wayfarerSevii.vars) / sizeof(u16) == WAYFARER_SEVII_VAR_COUNT, WayfarerSeviiVarBankSize);
STATIC_ASSERT(sizeof(((struct SaveBlock3 *)0)->wayfarerSevii.trainerFlags) == WAYFARER_SEVII_TRAINER_FLAG_BYTES, WayfarerSeviiTrainerBankSize);
STATIC_ASSERT(sizeof(((struct SaveBlock3 *)0)->wayfarerSevii.rematchStages) == WAYFARER_SEVII_REMATCH_STAGE_BYTES, WayfarerSeviiRematchStageBankSize);
STATIC_ASSERT(sizeof(((struct SaveBlock3 *)0)->wayfarerSevii.rematchPending) == WAYFARER_SEVII_REMATCH_PENDING_BYTES, WayfarerSeviiRematchPendingBankSize);
STATIC_ASSERT(sizeof(struct WayfarerSeviiTrainerTowerRecords) == 20, WayfarerSeviiTrainerTowerRecordsSize);
STATIC_ASSERT(sizeof(((struct SaveBlock3 *)0)->wayfarerCoast.flags) == WAYFARER_COAST_FLAG_BYTES, WayfarerCoastFlagBankSize);
STATIC_ASSERT(sizeof(((struct SaveBlock3 *)0)->wayfarerCoast.vars) / sizeof(u16) == WAYFARER_COAST_VAR_COUNT, WayfarerCoastVarBankSize);
#endif

// ChallengeSettings is a packed bitfield block living in SaveBlock3 ahead of
// registeredItemHold, so growing it shifts that member and silently corrupts
// existing saves. The size is pinned here to turn that into a build error.
// Note the ABI: CFLAGS uses -mabi=apcs-gnu, which rounds every struct up to a
// multiple of 4 bytes, so the 31 bytes of fields occupy 32 and the last byte is
// trailing padding. Headroom before the size actually moves (to 36, not 33):
// 13 spare bits scattered through the field bytes, wherever a wide bitfield had
// to skip the tail of a partly-filled byte, plus the 8 bits of trailing padding.
// If this fires, that headroom is gone and the new setting needs a save
// migration rather than another field.
STATIC_ASSERT(sizeof(struct ChallengeSettings) == 32, ChallengeSettingsLayoutPinned);
STATIC_ASSERT(sizeof(struct SaveBlock2) <= SECTOR_DATA_SIZE, SaveBlock2FreeSpace);
STATIC_ASSERT(sizeof(struct SaveBlock1) <= SECTOR_DATA_SIZE * (SECTOR_ID_SAVEBLOCK1_END - SECTOR_ID_SAVEBLOCK1_START + 1), SaveBlock1FreeSpace);
STATIC_ASSERT(sizeof(struct PokemonStorage) <= SECTOR_DATA_SIZE * (SECTOR_ID_PKMN_STORAGE_END - SECTOR_ID_PKMN_STORAGE_START + 1), PokemonStorageFreeSpace);

COMMON_DATA u16 gLastWrittenSector = 0;
#if WAYFARER_LEAGUE_EVENTS
enum WayfarerIncrementalSavePhase
{
    WAYFARER_INCREMENTAL_IDLE,
    WAYFARER_INCREMENTAL_WRITING,
    WAYFARER_INCREMENTAL_REPLACE_LAST,
    WAYFARER_INCREMENTAL_SEAL_LAST,
    WAYFARER_INCREMENTAL_DONE,
    WAYFARER_INCREMENTAL_FAILED,
};
static u8 sWayfarerIncrementalSavePhase;
#endif
COMMON_DATA u32 gLastSaveCounter = 0;
COMMON_DATA u16 gLastKnownGoodSector = 0;
COMMON_DATA u32 gDamagedSaveSectors = 0;
COMMON_DATA u32 gSaveCounter = 0;
COMMON_DATA struct SaveSector *gReadWriteSector = NULL; // Pointer to a buffer for reading/writing a sector
COMMON_DATA u16 gIncrementalSectorId = 0;
COMMON_DATA u16 gSaveUnusedVar = 0;
COMMON_DATA u16 gSaveFileStatus = 0;
COMMON_DATA MainCallback gGameContinueCallback = NULL;
COMMON_DATA struct SaveSectorLocation gRamSaveSectorLocations[NUM_SECTORS_PER_SLOT] = {0};
COMMON_DATA u16 gSaveUnusedVar2 = 0;
COMMON_DATA u16 gSaveAttemptStatus = 0;

EWRAM_DATA struct SaveSector gSaveDataBuffer = {0}; // Buffer used for reading/writing sectors

void ClearSaveData(void)
{
    u16 i;

    // Clear the full save two sectors at a time
    for (i = 0; i < SECTORS_COUNT / 2; i++)
    {
        EraseFlashSector(i);
        EraseFlashSector(i + SECTORS_COUNT / 2);
    }
}

void Save_ResetSaveCounters(void)
{
    gSaveCounter = 0;
    gLastWrittenSector = 0;
    gDamagedSaveSectors = 0;
}

static bool32 SetDamagedSectorBits(u8 op, u8 sectorId)
{
    bool32 retVal = FALSE;

    switch (op)
    {
    case ENABLE:
        gDamagedSaveSectors |= (1 << sectorId);
        break;
    case DISABLE:
        gDamagedSaveSectors &= ~(1 << sectorId);
        break;
    case CHECK: // unused
        if (gDamagedSaveSectors & (1 << sectorId))
            retVal = TRUE;
        break;
    }

    return retVal;
}

static u8 WriteSaveSectorOrSlot(u16 sectorId, const struct SaveSectorLocation *locations)
{
    u32 status;
    u16 i;

    gReadWriteSector = &gSaveDataBuffer;

    if (sectorId != FULL_SAVE_SLOT)
    {
        // A sector was specified, just write that sector.
        // This is never reached, FULL_SAVE_SLOT is always used instead.
        status = HandleWriteSector(sectorId, locations);
    }
    else
    {
        // No sector was specified, write full save slot.
        gLastKnownGoodSector = gLastWrittenSector; // backup the current written sector before attempting to write.
        gLastSaveCounter = gSaveCounter;
        gLastWrittenSector++;
        gLastWrittenSector = gLastWrittenSector % NUM_SECTORS_PER_SLOT;
        gSaveCounter++;
        status = SAVE_STATUS_OK;

        for (i = 0; i < NUM_SECTORS_PER_SLOT; i++)
            HandleWriteSector(i, locations);

        if (gDamagedSaveSectors)
        {
            // At least one sector save failed
            status = SAVE_STATUS_ERROR;
            gLastWrittenSector = gLastKnownGoodSector;
            gSaveCounter = gLastSaveCounter;
        }
    }

    return status;
}

static u8 HandleWriteSector(u16 sectorId, const struct SaveSectorLocation *locations)
{
    u16 i;
    u16 sector;
    u8 *data;
    u16 size;

    // Adjust sector id for current save slot
    sector = sectorId + gLastWrittenSector;
    sector %= NUM_SECTORS_PER_SLOT;
    sector += NUM_SECTORS_PER_SLOT * (gSaveCounter % NUM_SAVE_SLOTS);

    // Get current save data
    data = locations[sectorId].data;
    size = locations[sectorId].size;

    // Clear temp save sector
    for (i = 0; i < SECTOR_SIZE; i++)
        ((u8 *)gReadWriteSector)[i] = 0;

    // Set footer data
    gReadWriteSector->id = sectorId;
    gReadWriteSector->signature = SECTOR_SIGNATURE;
    gReadWriteSector->counter = gSaveCounter;

    // Copy current data to temp buffer for writing
    for (i = 0; i < size; i++)
        gReadWriteSector->data[i] = data[i];

    CopyFromSaveBlock3(sectorId, gReadWriteSector);

    gReadWriteSector->checksum = CalculateChecksum(data, size);

    return TryWriteSector(sector, gReadWriteSector->data);
}

static u8 HandleWriteSectorNBytes(u8 sectorId, u8 *data, u16 size)
{
    u16 i;
    struct SaveSector *sector = &gSaveDataBuffer;

    // Clear temp save sector
    for (i = 0; i < SECTOR_SIZE; i++)
        ((u8 *)sector)[i] = 0;

    sector->signature = SECTOR_SIGNATURE;

    // Copy data to temp buffer for writing
    for (i = 0; i < size; i++)
        sector->data[i] = data[i];

    sector->id = CalculateChecksum(data, size); // though this appears to be incorrect, it might be some sector checksum instead of a whole save checksum and only appears to be relevent to HOF data, if used.
    return TryWriteSector(sectorId, sector->data);
}

static u8 TryWriteSector(u8 sector, u8 *data)
{
    if (ProgramFlashSectorAndVerify(sector, data)) // is damaged?
    {
        // Failed
        SetDamagedSectorBits(ENABLE, sector);
        return SAVE_STATUS_ERROR;
    }
    else
    {
        // Succeeded
        SetDamagedSectorBits(DISABLE, sector);
        return SAVE_STATUS_OK;
    }
}

static u32 RestoreSaveBackupVarsAndIncrement(const struct SaveSectorLocation *locations)
{
    gReadWriteSector = &gSaveDataBuffer;
    gLastKnownGoodSector = gLastWrittenSector;
    gLastSaveCounter = gSaveCounter;
    gLastWrittenSector++;
    gLastWrittenSector %= NUM_SECTORS_PER_SLOT;
    gSaveCounter++;
    gIncrementalSectorId = 0;
    gDamagedSaveSectors = 0;
    return 0;
}

#if !WAYFARER_LEAGUE_EVENTS
static u32 RestoreSaveBackupVars(const struct SaveSectorLocation *locations)
{
    gReadWriteSector = &gSaveDataBuffer;
    gLastKnownGoodSector = gLastWrittenSector;
    gLastSaveCounter = gSaveCounter;
    gIncrementalSectorId = 0;
    gDamagedSaveSectors = 0;
    return 0;
}
#endif

static u8 HandleWriteIncrementalSector(u16 numSectors, const struct SaveSectorLocation *locations)
{
    u8 status;

    if (gIncrementalSectorId < numSectors - 1)
    {
        status = SAVE_STATUS_OK;
        HandleWriteSector(gIncrementalSectorId, locations);
        gIncrementalSectorId++;
        if (gDamagedSaveSectors)
        {
            status = SAVE_STATUS_ERROR;
            gLastWrittenSector = gLastKnownGoodSector;
            gSaveCounter = gLastSaveCounter;
        }
    }
    else
    {
        // Exceeded max sector, finished
        status = SAVE_STATUS_ERROR;
    }

    return status;
}

static u8 HandleReplaceSectorAndVerify(u16 sectorId, const struct SaveSectorLocation *locations)
{
    u8 status = SAVE_STATUS_OK;

    HandleReplaceSector(sectorId - 1, locations);

    if (gDamagedSaveSectors)
    {
        status = SAVE_STATUS_ERROR;
        gLastWrittenSector = gLastKnownGoodSector;
        gSaveCounter = gLastSaveCounter;
    }
    return status;
}

// Similar to HandleWriteSector, but fully erases the sector first, and skips writing the first signature byte
static u8 HandleReplaceSector(u16 sectorId, const struct SaveSectorLocation *locations)
{
    u16 i;
    u16 sector;
    u8 *data;
    u16 size;
    u8 status;

    // Adjust sector id for current save slot
    sector = sectorId + gLastWrittenSector;
    sector %= NUM_SECTORS_PER_SLOT;
    sector += NUM_SECTORS_PER_SLOT * (gSaveCounter % NUM_SAVE_SLOTS);

    // Get current save data
    data = locations[sectorId].data;
    size = locations[sectorId].size;

    // Clear temp save sector.
    for (i = 0; i < SECTOR_SIZE; i++)
        ((u8 *)gReadWriteSector)[i] = 0;

    // Set footer data
    gReadWriteSector->id = sectorId;
    gReadWriteSector->signature = SECTOR_SIGNATURE;
    gReadWriteSector->counter = gSaveCounter;

    // Copy current data to temp buffer for writing
    for (i = 0; i < size; i++)
        gReadWriteSector->data[i] = data[i];

    CopyFromSaveBlock3(sectorId, gReadWriteSector);

    gReadWriteSector->checksum = CalculateChecksum(data, size);

    // Erase old save data
    EraseFlashSector(sector);

    status = SAVE_STATUS_OK;

    // Write new save data up to signature field
    for (i = 0; i < SECTOR_SIGNATURE_OFFSET; i++)
    {
        if (ProgramFlashByte(sector, i, ((u8 *)gReadWriteSector)[i]))
        {
            status = SAVE_STATUS_ERROR;
            break;
        }
    }

    if (status == SAVE_STATUS_ERROR)
    {
        // Writing save data failed
        SetDamagedSectorBits(ENABLE, sector);
        return SAVE_STATUS_ERROR;
    }
    else
    {
        // Writing save data succeeded, write signature and counter
        status = SAVE_STATUS_OK;

        // Write signature (skipping the first byte) and counter fields.
        // The byte of signature that is skipped is instead written by WriteSectorSignatureByte or WriteSectorSignatureByte_NoOffset
        for (i = 0; i < SECTOR_SIZE - (SECTOR_SIGNATURE_OFFSET + 1); i++)
        {
            if (ProgramFlashByte(sector, SECTOR_SIGNATURE_OFFSET + 1 + i, ((u8 *)gReadWriteSector)[SECTOR_SIGNATURE_OFFSET + 1 + i]))
            {
                status = SAVE_STATUS_ERROR;
                break;
            }
        }

        if (status == SAVE_STATUS_ERROR)
        {
            // Writing signature/counter failed
            SetDamagedSectorBits(ENABLE, sector);
            return SAVE_STATUS_ERROR;
        }
        else
        {
            // Succeeded
            SetDamagedSectorBits(DISABLE, sector);
            return SAVE_STATUS_OK;
        }
    }
}

#if !WAYFARER_LEAGUE_EVENTS
static u8 WriteSectorSignatureByte_NoOffset(u16 sectorId, const struct SaveSectorLocation *locations)
{
    // Adjust sector id for current save slot
    // This first line lacking -1 is the only difference from WriteSectorSignatureByte
    u16 sector = sectorId + gLastWrittenSector;
    sector %= NUM_SECTORS_PER_SLOT;
    sector += NUM_SECTORS_PER_SLOT * (gSaveCounter % NUM_SAVE_SLOTS);

    // Write just the first byte of the signature field, which was skipped by HandleReplaceSector
    if (ProgramFlashByte(sector, SECTOR_SIGNATURE_OFFSET, SECTOR_SIGNATURE & 0xFF))
    {
        // Sector is damaged, so enable the bit in gDamagedSaveSectors and restore the last written sector and save counter.
        SetDamagedSectorBits(ENABLE, sector);
        gLastWrittenSector = gLastKnownGoodSector;
        gSaveCounter = gLastSaveCounter;
        return SAVE_STATUS_ERROR;
    }
    else
    {
        // Succeeded
        SetDamagedSectorBits(DISABLE, sector);
        return SAVE_STATUS_OK;
    }
}
#endif

static u8 CopySectorSignatureByte(u16 sectorId, const struct SaveSectorLocation *locations)
{
    // Adjust sector id for current save slot
    u16 sector = sectorId + gLastWrittenSector - 1;
    sector %= NUM_SECTORS_PER_SLOT;
    sector += NUM_SECTORS_PER_SLOT * (gSaveCounter % NUM_SAVE_SLOTS);

    // Copy just the first byte of the signature field from the read/write buffer
    if (ProgramFlashByte(sector, SECTOR_SIGNATURE_OFFSET, ((u8 *)gReadWriteSector)[SECTOR_SIGNATURE_OFFSET]))
    {
        // Sector is damaged, so enable the bit in gDamagedSaveSectors and restore the last written sector and save counter.
        SetDamagedSectorBits(ENABLE, sector);
        gLastWrittenSector = gLastKnownGoodSector;
        gSaveCounter = gLastSaveCounter;
        return SAVE_STATUS_ERROR;
    }
    else
    {
        // Succeeded
        SetDamagedSectorBits(DISABLE, sector);
        return SAVE_STATUS_OK;
    }
}

#if !WAYFARER_LEAGUE_EVENTS
static u8 WriteSectorSignatureByte(u16 sectorId, const struct SaveSectorLocation *locations)
{
    // Adjust sector id for current save slot
    u16 sector = sectorId + gLastWrittenSector - 1;
    sector %= NUM_SECTORS_PER_SLOT;
    sector += NUM_SECTORS_PER_SLOT * (gSaveCounter % NUM_SAVE_SLOTS);

    // Write just the first byte of the signature field, which was skipped by HandleReplaceSector
    if (ProgramFlashByte(sector, SECTOR_SIGNATURE_OFFSET, SECTOR_SIGNATURE & 0xFF))
    {
        // Sector is damaged, so enable the bit in gDamagedSaveSectors and restore the last written sector and save counter.
        SetDamagedSectorBits(ENABLE, sector);
        gLastWrittenSector = gLastKnownGoodSector;
        gSaveCounter = gLastSaveCounter;
        return SAVE_STATUS_ERROR;
    }
    else
    {
        // Succeeded
        SetDamagedSectorBits(DISABLE, sector);
        return SAVE_STATUS_OK;
    }
}
#endif

static u8 TryLoadSaveSlot(u16 sectorId, struct SaveSectorLocation *locations)
{
    u8 status;
    gReadWriteSector = &gSaveDataBuffer;
    if (sectorId != FULL_SAVE_SLOT)
    {
        // This function may not be used with a specific sector id
        status = SAVE_STATUS_ERROR;
    }
    else
    {
        status = GetSaveValidStatus(locations);
        CopySaveSlotData(FULL_SAVE_SLOT, locations);
    }

    return status;
}

// sectorId arg is ignored, this always reads the full save slot
static u8 CopySaveSlotData(u16 sectorId, struct SaveSectorLocation *locations)
{
    u16 i;
    u16 checksum;
    u16 slotOffset = NUM_SECTORS_PER_SLOT * (gSaveCounter % NUM_SAVE_SLOTS);
    u16 id;

    for (i = 0; i < NUM_SECTORS_PER_SLOT; i++)
    {
        ReadFlashSector(i + slotOffset, gReadWriteSector);

        id = gReadWriteSector->id;
        if (id >= NUM_SECTORS_PER_SLOT || gReadWriteSector->counter != gSaveCounter)
            continue;
        if (id == 0)
            gLastWrittenSector = i;

        checksum = CalculateChecksum(gReadWriteSector->data, locations[id].size);

        // Only copy data for sectors whose signature and checksum fields are correct
        if (gReadWriteSector->signature == SECTOR_SIGNATURE && gReadWriteSector->checksum == checksum)
        {
            u16 j;
            for (j = 0; j < locations[id].size; j++)
                ((u8 *)locations[id].data)[j] = gReadWriteSector->data[j];
            CopyToSaveBlock3(id, gReadWriteSector);
        }
    }

    return SAVE_STATUS_OK;
}

static u8 GetSaveValidStatus(const struct SaveSectorLocation *locations)
{
    u16 i;
    u16 checksum;
    u32 saveSlot1Counter = 0;
    u32 saveSlot2Counter = 0;
    u32 validSectorFlags = 0;
    bool8 signatureValid = FALSE;
    bool8 counterFound = FALSE;
    u8 saveSlot1Status;
    u8 saveSlot2Status;

    // Check save slot 1
    for (i = 0; i < NUM_SECTORS_PER_SLOT; i++)
    {
        ReadFlashSector(i, gReadWriteSector);
        if (gReadWriteSector->signature == SECTOR_SIGNATURE)
        {
            signatureValid = TRUE;
            if (gReadWriteSector->id >= NUM_SECTORS_PER_SLOT)
                continue;
            checksum = CalculateChecksum(gReadWriteSector->data, locations[gReadWriteSector->id].size);
            if (gReadWriteSector->checksum == checksum
             && (!counterFound || gReadWriteSector->counter == saveSlot1Counter))
            {
                if (!counterFound)
                {
                    saveSlot1Counter = gReadWriteSector->counter;
                    counterFound = TRUE;
                }
                validSectorFlags |= 1 << gReadWriteSector->id;
            }
        }
    }

    if (signatureValid)
    {
        if (validSectorFlags == (1 << NUM_SECTORS_PER_SLOT) - 1)
            saveSlot1Status = SAVE_STATUS_OK;
        else
            saveSlot1Status = SAVE_STATUS_ERROR;
    }
    else
    {
        // No sectors in slot 1 have the correct signature, treat it as empty
        saveSlot1Status = SAVE_STATUS_EMPTY;
    }

    validSectorFlags = 0;
    signatureValid = FALSE;
    counterFound = FALSE;

    // Check save slot 2
    for (i = 0; i < NUM_SECTORS_PER_SLOT; i++)
    {
        ReadFlashSector(i + NUM_SECTORS_PER_SLOT, gReadWriteSector);
        if (gReadWriteSector->signature == SECTOR_SIGNATURE)
        {
            signatureValid = TRUE;
            if (gReadWriteSector->id >= NUM_SECTORS_PER_SLOT)
                continue;
            checksum = CalculateChecksum(gReadWriteSector->data, locations[gReadWriteSector->id].size);
            if (gReadWriteSector->checksum == checksum
             && (!counterFound || gReadWriteSector->counter == saveSlot2Counter))
            {
                if (!counterFound)
                {
                    saveSlot2Counter = gReadWriteSector->counter;
                    counterFound = TRUE;
                }
                validSectorFlags |= 1 << gReadWriteSector->id;
            }
        }
    }

    if (signatureValid)
    {
        if (validSectorFlags == (1 << NUM_SECTORS_PER_SLOT) - 1)
            saveSlot2Status = SAVE_STATUS_OK;
        else
            saveSlot2Status = SAVE_STATUS_ERROR;
    }
    else
    {
        // No sectors in slot 2 have the correct signature, treat it as empty.
        saveSlot2Status = SAVE_STATUS_EMPTY;
    }

    if (saveSlot1Status == SAVE_STATUS_OK && saveSlot2Status == SAVE_STATUS_OK)
    {
        if ((saveSlot1Counter == -1 && saveSlot2Counter ==  0)
         || (saveSlot1Counter ==  0 && saveSlot2Counter == -1))
        {
            if ((unsigned)(saveSlot1Counter + 1) < (unsigned)(saveSlot2Counter + 1))
                gSaveCounter = saveSlot2Counter;
            else
                gSaveCounter = saveSlot1Counter;
        }
        else
        {
            if (saveSlot1Counter < saveSlot2Counter)
                gSaveCounter = saveSlot2Counter;
            else
                gSaveCounter = saveSlot1Counter;
        }
        return SAVE_STATUS_OK;
    }

    // One or both save slots are not OK

    if (saveSlot1Status == SAVE_STATUS_OK)
    {
        gSaveCounter = saveSlot1Counter;
        if (saveSlot2Status == SAVE_STATUS_ERROR)
            return SAVE_STATUS_ERROR; // Slot 2 errored
        return SAVE_STATUS_OK; // Slot 1 is OK, slot 2 is empty
    }

    if (saveSlot2Status == SAVE_STATUS_OK)
    {
        gSaveCounter = saveSlot2Counter;
        if (saveSlot1Status == SAVE_STATUS_ERROR)
            return SAVE_STATUS_ERROR; // Slot 1 errored
        return SAVE_STATUS_OK; // Slot 2 is OK, slot 1 is empty
    }

    // Neither slot is OK, check if both are empty
    if (saveSlot1Status == SAVE_STATUS_EMPTY
     && saveSlot2Status == SAVE_STATUS_EMPTY)
    {
        gSaveCounter = 0;
        gLastWrittenSector = 0;
        return SAVE_STATUS_EMPTY;
    }

    // Both slots errored
    gSaveCounter = 0;
    gLastWrittenSector = 0;
    return SAVE_STATUS_CORRUPT;
}

#if WAYFARER_LEAGUE_EVENTS
static bool32 TryLoadPreviousLeagueEventSlot(const struct SaveSectorLocation *locations)
{
    u32 previousCounter = gSaveCounter - 1;
    u16 slotOffset = NUM_SECTORS_PER_SLOT * (previousCounter % NUM_SAVE_SLOTS);
    u32 validIds = 0;
    u16 i, id;

    gReadWriteSector = &gSaveDataBuffer;
    for (i = 0; i < NUM_SECTORS_PER_SLOT; i++)
    {
        ReadFlashSector(slotOffset + i, gReadWriteSector);
        id = gReadWriteSector->id;
        if (id >= NUM_SECTORS_PER_SLOT || gReadWriteSector->signature != SECTOR_SIGNATURE
         || gReadWriteSector->counter != previousCounter
         || gReadWriteSector->checksum != CalculateChecksum(gReadWriteSector->data, locations[id].size))
            return FALSE;
        validIds |= 1 << id;
    }
    if (validIds != (1 << NUM_SECTORS_PER_SLOT) - 1)
        return FALSE;

    gSaveCounter = previousCounter;
    CopySaveSlotData(FULL_SAVE_SLOT, gRamSaveSectorLocations);
    CopyPartyAndObjectsFromSave();
    return gSaveBlock1Ptr->saveVersionMagic == SAVE_VERSION_MAGIC
        && gSaveBlock1Ptr->saveVersion == SAVE_VERSION
        && WayfarerPersistentStateIsValid()
        && ValidateLeagueEventState();
}
#endif

static u8 TryLoadSaveSector(u8 sectorId, u8 *data, u16 size)
{
    u16 i;
    struct SaveSector *sector = &gSaveDataBuffer;
    ReadFlashSector(sectorId, sector);
    if (sector->signature == SECTOR_SIGNATURE)
    {
        u16 checksum = CalculateChecksum(sector->data, size);
        if (sector->id == checksum)
        {
            // Signature and checksum are correct, copy data
            for (i = 0; i < size; i++)
                data[i] = sector->data[i];
            return SAVE_STATUS_OK;
        }
        else
        {
            // Incorrect checksum
            return SAVE_STATUS_CORRUPT;
        }
    }
    else
    {
        // Incorrect signature value
        return SAVE_STATUS_EMPTY;
    }
}

// Return value always ignored
static bool8 ReadFlashSector(u8 sectorId, struct SaveSector *sector)
{
    ReadFlash(sectorId, 0, sector->data, SECTOR_SIZE);
    return TRUE;
}

static u16 CalculateChecksum(void *data, u16 size)
{
    u16 i;
    u32 checksum = 0;

    for (i = 0; i < (size / 4); i++)
    {
        checksum += *((u32 *)data);
        data += sizeof(u32);
    }

    return ((checksum >> 16) + checksum);
}

static void UpdateSaveAddresses(void)
{
    int i = SECTOR_ID_SAVEBLOCK2;
    gRamSaveSectorLocations[i].data = (void *)(gSaveBlock2Ptr) + sSaveSlotLayout[i].offset;
    gRamSaveSectorLocations[i].size = sSaveSlotLayout[i].size;

    for (i = SECTOR_ID_SAVEBLOCK1_START; i <= SECTOR_ID_SAVEBLOCK1_END; i++)
    {
        gRamSaveSectorLocations[i].data = (void *)(gSaveBlock1Ptr) + sSaveSlotLayout[i].offset;
        gRamSaveSectorLocations[i].size = sSaveSlotLayout[i].size;
    }

    for (; i <= SECTOR_ID_PKMN_STORAGE_END; i++) //setting i to SECTOR_ID_PKMN_STORAGE_START does not match
    {
        gRamSaveSectorLocations[i].data = (void *)(gPokemonStoragePtr) + sSaveSlotLayout[i].offset;
        gRamSaveSectorLocations[i].size = sSaveSlotLayout[i].size;
    }
}

u8 HandleSavingData(u8 saveType)
{
    u8 i;
    u32 *backupVar = gTrainerHillVBlankCounter;

    gTrainerHillVBlankCounter = NULL;
    UpdateSaveAddresses();
    switch (saveType)
    {
    case SAVE_HALL_OF_FAME_ERASE_BEFORE:
        // Unused. Erases the special save sectors (HOF, Trainer Hill, Recorded Battle)
        // before overwriting HOF.
        for (i = SECTOR_ID_HOF_1; i < SECTORS_COUNT; i++)
            EraseFlashSector(i);
        // fallthrough
    case SAVE_HALL_OF_FAME:
#if IS_WAYFARER && WAYFARER_LEAGUE_CIRCUIT_ENABLED
        if (!TryIncrementIndigoHallOfFameSaveCount()
         && GetGameStat(GAME_STAT_ENTERED_HOF) < 999)
            IncrementGameStat(GAME_STAT_ENTERED_HOF);
#else
        if (GetGameStat(GAME_STAT_ENTERED_HOF) < 999)
            IncrementGameStat(GAME_STAT_ENTERED_HOF);
#endif

#if IS_WAYFARER && WAYFARER_LEAGUE_CIRCUIT_ENABLED
        if (IsIndigoHallOfFameSaveTransactionActive() && gHoFSaveBuffer != NULL)
        {
            u8 *tempAddr = (void *) gHoFSaveBuffer;
            // The canonical clear must never reach a valid full slot before
            // its required Hall of Fame record. A retry overwrites the orphan
            // record at the saved game-stat index if power is lost here.
            HandleWriteSectorNBytes(SECTOR_ID_HOF_1, tempAddr, SECTOR_DATA_SIZE);
            HandleWriteSectorNBytes(SECTOR_ID_HOF_2, tempAddr + SECTOR_DATA_SIZE, SECTOR_DATA_SIZE);
            if (!gDamagedSaveSectors)
            {
                CopyPartyAndObjectsToSave();
                WriteSaveSectorOrSlot(FULL_SAVE_SLOT, gRamSaveSectorLocations);
            }
        }
        else
#endif
        {
            // Preserve the source ordering for ordinary Hall of Fame saves.
            CopyPartyAndObjectsToSave();
            WriteSaveSectorOrSlot(FULL_SAVE_SLOT, gRamSaveSectorLocations);
            if (gHoFSaveBuffer != NULL)
            {
                u8 *tempAddr = (void *) gHoFSaveBuffer;
                HandleWriteSectorNBytes(SECTOR_ID_HOF_1, tempAddr, SECTOR_DATA_SIZE);
                HandleWriteSectorNBytes(SECTOR_ID_HOF_2, tempAddr + SECTOR_DATA_SIZE, SECTOR_DATA_SIZE);
            }
        }
        break;
    case SAVE_NORMAL:
    default:
        CopyPartyAndObjectsToSave();
        WriteSaveSectorOrSlot(FULL_SAVE_SLOT, gRamSaveSectorLocations);
        break;
    case SAVE_LINK:
    case SAVE_EREADER: // Dummied, now duplicate of SAVE_LINK
#if WAYFARER_LEAGUE_EVENTS
        // League event metadata and frozen teams span SaveBlock3 and PC
        // storage. They must commit in the same complete save slot.
        CopyPartyAndObjectsToSave();
        WriteSaveSectorOrSlot(FULL_SAVE_SLOT, gRamSaveSectorLocations);
#else
        // Used by link / Battle Frontier
        // Write only SaveBlocks 1 and 2 (skips the PC)
        CopyPartyAndObjectsToSave();
        for (i = SECTOR_ID_SAVEBLOCK2; i <= SECTOR_ID_SAVEBLOCK1_END; i++)
            HandleReplaceSector(i, gRamSaveSectorLocations);
        for (i = SECTOR_ID_SAVEBLOCK2; i <= SECTOR_ID_SAVEBLOCK1_END; i++)
            WriteSectorSignatureByte_NoOffset(i, gRamSaveSectorLocations);
#if IS_WAYFARER
        // SaveBlock3 is larger than the five chunks carried by SaveBlocks 1
        // and 2. Preserve the PC data while updating its remaining chunks.
        for (i = SECTOR_ID_PKMN_STORAGE_START;
             i <= SECTOR_ID_PKMN_STORAGE_END && SaveBlock3Size(i) != 0;
             i++)
            ReplaceSaveBlock3Chunk(i);
#endif
#endif
        break;
    case SAVE_OVERWRITE_DIFFERENT_FILE:
        // Erase Hall of Fame
        for (i = SECTOR_ID_HOF_1; i < SECTORS_COUNT; i++)
            EraseFlashSector(i);

        // Overwrite save slot
        CopyPartyAndObjectsToSave();
        WriteSaveSectorOrSlot(FULL_SAVE_SLOT, gRamSaveSectorLocations);
        break;
    }
    gTrainerHillVBlankCounter = backupVar;
    return 0;
}

u8 TrySavingData(u8 saveType)
{
    if (gMapLayoutLoadError.active)
    {
        gSaveAttemptStatus = SAVE_STATUS_ERROR;
        return SAVE_STATUS_ERROR;
    }
    if (gFlashMemoryPresent != TRUE)
    {
        gSaveAttemptStatus = SAVE_STATUS_ERROR;
        return SAVE_STATUS_ERROR;
    }

    HandleSavingData(saveType);
    if (!gDamagedSaveSectors)
    {
#if WAYFARER_LEAGUE_EVENTS
        if (saveType == SAVE_NORMAL || saveType == SAVE_HALL_OF_FAME
         || saveType == SAVE_OVERWRITE_DIFFERENT_FILE || saveType == SAVE_LINK
         || saveType == SAVE_EREADER)
            AcknowledgeLeagueProgressSave();
#endif
        gSaveAttemptStatus = SAVE_STATUS_OK;
        return SAVE_STATUS_OK;
    }
    else
    {
        DoSaveFailedScreen(saveType);
        gSaveAttemptStatus = SAVE_STATUS_ERROR;
        return SAVE_STATUS_ERROR;
    }
}

bool8 LinkFullSave_Init(void)
{
    if (gFlashMemoryPresent != TRUE)
        return TRUE;
    UpdateSaveAddresses();
    CopyPartyAndObjectsToSave();
    RestoreSaveBackupVarsAndIncrement(gRamSaveSectorLocations);
    return FALSE;
}

bool8 LinkFullSave_WriteSector(void)
{
    u8 status = HandleWriteIncrementalSector(NUM_SECTORS_PER_SLOT, gRamSaveSectorLocations);
    if (gDamagedSaveSectors)
        DoSaveFailedScreen(SAVE_NORMAL);

    // In this case "error" either means that an actual error was encountered
    // or that the given max sector has been reached (meaning it has finished successfully).
    // If there was an actual error the save failed screen above will also be shown.
    if (status == SAVE_STATUS_ERROR)
        return TRUE;
    else
        return FALSE;
}

bool8 LinkFullSave_ReplaceLastSector(void)
{
    HandleReplaceSectorAndVerify(NUM_SECTORS_PER_SLOT, gRamSaveSectorLocations);
    if (gDamagedSaveSectors)
        DoSaveFailedScreen(SAVE_NORMAL);
    return FALSE;
}

bool8 LinkFullSave_SetLastSectorSignature(void)
{
    CopySectorSignatureByte(NUM_SECTORS_PER_SLOT, gRamSaveSectorLocations);
    if (gDamagedSaveSectors)
        DoSaveFailedScreen(SAVE_NORMAL);
    return FALSE;
}

bool8 WriteSaveBlock2(void)
{
#if WAYFARER_LEAGUE_EVENTS
    // Keep link callers' one-sector-per-frame cadence while committing the
    // event metadata and its PC-storage team payload in a complete slot.
    sWayfarerIncrementalSavePhase = WAYFARER_INCREMENTAL_FAILED;
    if (LinkFullSave_Init())
    {
        gSaveAttemptStatus = SAVE_STATUS_ERROR;
        return TRUE;
    }
    if (LinkFullSave_WriteSector() || gDamagedSaveSectors)
    {
        gSaveAttemptStatus = SAVE_STATUS_ERROR;
        return TRUE;
    }
    sWayfarerIncrementalSavePhase = WAYFARER_INCREMENTAL_WRITING;
    return FALSE;
#else
    if (gFlashMemoryPresent != TRUE)
        return TRUE;

    UpdateSaveAddresses();
    CopyPartyAndObjectsToSave();
    RestoreSaveBackupVars(gRamSaveSectorLocations);

    // Because RestoreSaveBackupVars is called immediately prior, gIncrementalSectorId will always be 0 below,
    // so this function only saves the first sector (SECTOR_ID_SAVEBLOCK2)
    HandleReplaceSectorAndVerify(gIncrementalSectorId + 1, gRamSaveSectorLocations);
    return FALSE;
#endif
}

// Used in conjunction with WriteSaveBlock2 to write both for certain link saves.
// This will be called repeatedly in a task, writing each sector of SaveBlock1 incrementally.
// It returns TRUE when finished.
bool8 WriteSaveBlock1Sector(void)
{
#if WAYFARER_LEAGUE_EVENTS
    switch (sWayfarerIncrementalSavePhase)
    {
    case WAYFARER_INCREMENTAL_WRITING:
        if (LinkFullSave_WriteSector())
            sWayfarerIncrementalSavePhase = gDamagedSaveSectors
                ? WAYFARER_INCREMENTAL_FAILED : WAYFARER_INCREMENTAL_REPLACE_LAST;
        break;
    case WAYFARER_INCREMENTAL_REPLACE_LAST:
        LinkFullSave_ReplaceLastSector();
        sWayfarerIncrementalSavePhase = gDamagedSaveSectors
            ? WAYFARER_INCREMENTAL_FAILED : WAYFARER_INCREMENTAL_SEAL_LAST;
        break;
    case WAYFARER_INCREMENTAL_SEAL_LAST:
        LinkFullSave_SetLastSectorSignature();
        sWayfarerIncrementalSavePhase = gDamagedSaveSectors
            ? WAYFARER_INCREMENTAL_FAILED : WAYFARER_INCREMENTAL_DONE;
        if (sWayfarerIncrementalSavePhase == WAYFARER_INCREMENTAL_DONE)
        {
            AcknowledgeLeagueProgressSave();
            gSaveAttemptStatus = SAVE_STATUS_OK;
        }
        break;
    default:
        break;
    }
    if (sWayfarerIncrementalSavePhase == WAYFARER_INCREMENTAL_FAILED)
        gSaveAttemptStatus = SAVE_STATUS_ERROR;
    return sWayfarerIncrementalSavePhase == WAYFARER_INCREMENTAL_DONE;
#else
    bool32 finished = FALSE;
    u16 sectorId = ++gIncrementalSectorId; // Because WriteSaveBlock2 will have been called prior, this will be SECTOR_ID_SAVEBLOCK1_START
    if (sectorId <= SECTOR_ID_SAVEBLOCK1_END)
    {
        // Write a single sector of SaveBlock1
        HandleReplaceSectorAndVerify(gIncrementalSectorId + 1, gRamSaveSectorLocations);
        WriteSectorSignatureByte(sectorId, gRamSaveSectorLocations);
    }
#if IS_WAYFARER
    else if (sectorId <= SECTOR_ID_PKMN_STORAGE_END && SaveBlock3Size(sectorId) != 0)
    {
        // These partial/link saves intentionally do not save PC contents.
        // The first sidecar iteration also commits the preceding SaveBlock1
        // sector, matching the original fallthrough that ended the partial
        // save before SaveBlock3 extended into storage sectors.
        if (sectorId == SECTOR_ID_PKMN_STORAGE_START)
            WriteSectorSignatureByte(sectorId, gRamSaveSectorLocations);
        ReplaceSaveBlock3Chunk(sectorId);
    }
#endif
    else
    {
        // Beyond SaveBlock1, don't write the sector.
        // Does write 1 byte of the next sector's signature field, but as these
        // are the same for all valid sectors it doesn't matter.
        WriteSectorSignatureByte(sectorId, gRamSaveSectorLocations);
        finished = TRUE;
    }

    if (gDamagedSaveSectors)
        DoSaveFailedScreen(SAVE_LINK);

    return finished;
#endif
}

u8 LoadGameSave(u8 saveType)
{
    u8 status;

    if (gFlashMemoryPresent != TRUE)
    {
        gSaveFileStatus = SAVE_STATUS_NO_FLASH;
        return SAVE_STATUS_ERROR;
    }

    UpdateSaveAddresses();
    switch (saveType)
    {
    case SAVE_NORMAL:
    default:
        status = TryLoadSaveSlot(FULL_SAVE_SLOT, gRamSaveSectorLocations);
        CopyPartyAndObjectsFromSave();
        gSaveFileStatus = status;
        gGameContinueCallback = NULL;
        break;
    case SAVE_HALL_OF_FAME:
        if (gHoFSaveBuffer != NULL)
        {
            u8 *hofData = (u8 *) gHoFSaveBuffer;
            status = TryLoadSaveSector(SECTOR_ID_HOF_1, hofData, SECTOR_DATA_SIZE);
            if (status == SAVE_STATUS_OK)
                status = TryLoadSaveSector(SECTOR_ID_HOF_2, &hofData[SECTOR_DATA_SIZE], SECTOR_DATA_SIZE);
        }
        else
        {
            status = SAVE_STATUS_ERROR;
        }
        break;
    }

#if IS_WAYFARER
    if (saveType != SAVE_HALL_OF_FAME)
    {
        WayfarerTrainerTowerResetTransientState();
#if WAYFARER_LEAGUE_EVENTS
        ResetLeagueCircuitTransientState();
#endif
    }

    // Prerelease layouts have no compatibility baseline. Reject before any
    // migration or regional repair can mutate the loaded story state.
    if (saveType != SAVE_HALL_OF_FAME && (status == SAVE_STATUS_OK || status == SAVE_STATUS_ERROR))
    {
        if (gSaveBlock1Ptr->saveVersionMagic != SAVE_VERSION_MAGIC
         || gSaveBlock1Ptr->saveVersion != SAVE_VERSION
         || !WayfarerPersistentStateIsValid())
        {
            gSaveFileStatus = SAVE_STATUS_CORRUPT;
            return SAVE_STATUS_CORRUPT;
        }
#if WAYFARER_LEAGUE_EVENTS
        if (!ValidateLeagueEventState())
        {
            if (!TryLoadPreviousLeagueEventSlot(gRamSaveSectorLocations))
            {
                gSaveFileStatus = SAVE_STATUS_CORRUPT;
                return SAVE_STATUS_CORRUPT;
            }
            status = SAVE_STATUS_ERROR;
            gSaveFileStatus = status;
        }
#endif
        WayfarerValidatePersistentState();
        // Haunt load validation, then its step 4 (today's placement from the current inputs) before the world
        // applies its derived states: a placed trainer is Pinned at today's haunt, not yesterday's.
        if (!NotableHaunts_OnLoad())
        {
            gSaveFileStatus = SAVE_STATUS_CORRUPT;
            return SAVE_STATUS_CORRUPT;
        }
        NotableHaunts_RecomputePlacement();
        if (!WayfarerWorld_OnLoad())
        {
            gSaveFileStatus = SAVE_STATUS_CORRUPT;
            return SAVE_STATUS_CORRUPT;
        }
    }
    return status;
#endif

    // Save version migration: detect pre-versioned saves and run upgrades
    if (gSaveBlock1Ptr->saveVersionMagic != SAVE_VERSION_MAGIC)
    {
        gSaveBlock1Ptr->saveVersion = 0;
        gSaveBlock1Ptr->saveVersionMagic = SAVE_VERSION_MAGIC;
    }
    if (gSaveBlock1Ptr->saveVersion < 1)
    {
#if IS_HNS
        FlagSet(FLAG_ENABLE_CONDITION);
#endif
        gSaveBlock1Ptr->saveVersion = 1;
    }
    if (gSaveBlock1Ptr->saveVersion < 2)
    {
#if IS_HNS
        FlagClear(FLAG_ITEM_ICEPATH4_TM_AVALANCHE);
        FlagClear(FLAG_ITEM_VICTORYROAD1_TM_EARTHQUAKE);
#endif
        gSaveBlock1Ptr->saveVersion = 2;
    }

    if (gSaveBlock1Ptr->saveVersion < 4)
    {
#if FREE_MATCH_CALL == FALSE
        // Irwin, Derek and Beverly used to fill all five rematch slots with their
        // first-battle trainer ID, so SetRematchIdForTrainer counted every slot as
        // already beaten and stored REMATCHES_COUNT. Now that they have real tiers,
        // knock any pending rematch back to the first one so it lines up with the
        // tier the player will actually be handed. Harmless on non-HnS builds, where
        // these slots are Brooke/Jessica/John & Jay and the value is only ever
        // tested against zero.
        static const u8 sRematchIdsToReset[] = {
            REMATCH_BROOKE,       // Irwin
            REMATCH_JESSICA,      // Derek
            REMATCH_JOHN_AND_JAY, // Beverly
        };
        u32 i;

        for (i = 0; i < ARRAY_COUNT(sRematchIdsToReset); i++)
        {
            if (gSaveBlock1Ptr->trainerRematches[sRematchIdsToReset[i]] != 0)
                gSaveBlock1Ptr->trainerRematches[sRematchIdsToReset[i]] = 1;
        }
#endif //FREE_MATCH_CALL
        gSaveBlock1Ptr->saveVersion = 4;
    }
    if (gSaveBlock1Ptr->saveVersion < 5)
    {
        FlagSet(FLAG_HIDE_VERMILION_CITY_SAMSON);
        FlagSet(FLAG_HIDE_ROUTE28_SCIENTIST);
        VarSet(VAR_VERMILION_CITY_SAMSON, 0);
        VarSet(VAR_ROUTE28_SCIENTIST, 0);
        gSaveBlock1Ptr->saveVersion = 5;
    }

    if (gSaveBlock1Ptr->saveVersion < 5)
    {
#if IS_WAYFARER
        // Trainer Rating is unreleased Wayfarer state. It has no local-badge
        // compatibility derivation; the later League circuit owns advancement.
        InitializeTrainerRatingForNewGame();
#else
        InitializeTrainerRatingForSaveMigration();
#endif
        gSaveBlock1Ptr->saveVersion = 5;
    }

    // Add version migration steps here:
    // if (gSaveBlock1Ptr->saveVersion < 1)
    // {
    //     /* migration code */
    //     gSaveBlock1Ptr->saveVersion = 1;
    // }
    return status;
}

u16 GetSaveBlocksPointersBaseOffset(void)
{
    u16 i, slotOffset;
    struct SaveSector *sector;

    sector = gReadWriteSector = &gSaveDataBuffer;
    if (gFlashMemoryPresent != TRUE)
        return 0;
    UpdateSaveAddresses();
    GetSaveValidStatus(gRamSaveSectorLocations);
    slotOffset = NUM_SECTORS_PER_SLOT * (gSaveCounter % NUM_SAVE_SLOTS);
    for (i = 0; i < NUM_SECTORS_PER_SLOT; i++)
    {
        ReadFlashSector(i + slotOffset, gReadWriteSector);

        // Base offset for SaveBlock2 is calculated using the trainer id
        if (gReadWriteSector->id == SECTOR_ID_SAVEBLOCK2)
            return sector->data[offsetof(struct SaveBlock2, playerTrainerId[0])] +
                   sector->data[offsetof(struct SaveBlock2, playerTrainerId[1])] +
                   sector->data[offsetof(struct SaveBlock2, playerTrainerId[2])] +
                   sector->data[offsetof(struct SaveBlock2, playerTrainerId[3])];
    }
    return 0;
}

u32 TryReadSpecialSaveSector(u8 sector, u8 *dst)
{
    s32 i;
    s32 size;
    u8 *savData;

    if (sector != SECTOR_ID_TRAINER_HILL && sector != SECTOR_ID_RECORDED_BATTLE)
        return SAVE_STATUS_ERROR;

    ReadFlash(sector, 0, (u8 *)&gSaveDataBuffer, SECTOR_SIZE);
    if (*(u32 *)(&gSaveDataBuffer.data[0]) != SPECIAL_SECTOR_SENTINEL)
        return SAVE_STATUS_ERROR;

    // Copies whole save sector except u32 counter
    i = 0;
    size = SECTOR_COUNTER_OFFSET - 1;
    savData = &gSaveDataBuffer.data[4]; // data[4] to skip past SPECIAL_SECTOR_SENTINEL
    for (; i <= size; i++)
        dst[i] = savData[i];
    return SAVE_STATUS_OK;
}

u32 TryWriteSpecialSaveSector(u8 sector, u8 *src)
{
    s32 i;
    s32 size;
    u8 *savData;
    void *savDataBuffer;

    if (sector != SECTOR_ID_TRAINER_HILL && sector != SECTOR_ID_RECORDED_BATTLE)
        return SAVE_STATUS_ERROR;

    savDataBuffer = &gSaveDataBuffer;
    *(u32 *)(savDataBuffer) = SPECIAL_SECTOR_SENTINEL;

    // Copies whole save sector except u32 counter
    i = 0;
    size = SECTOR_COUNTER_OFFSET - 1;
    savData = &gSaveDataBuffer.data[4]; // data[4] to skip past SPECIAL_SECTOR_SENTINEL
    for (; i <= size; i++)
        savData[i] = src[i];
    if (ProgramFlashSectorAndVerify(sector, savDataBuffer) != 0)
        return SAVE_STATUS_ERROR;
    return SAVE_STATUS_OK;
}

#define tState         data[0]
#define tTimer         data[1]
#define tInBattleTower data[2]

// Note that this is very different from TrySavingData(SAVE_LINK).
// Most notably it does save the PC data.
void Task_LinkFullSave(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    switch (tState)
    {
    case 0:
        gSoftResetDisabled = TRUE;
        tState = 1;
        break;
    case 1:
        SetLinkStandbyCallback();
        tState = 2;
        break;
    case 2:
        if (IsLinkTaskFinished())
        {
            if (!tInBattleTower)
                SaveMapView();
            tState = 3;
        }
        break;
    case 3:
        if (!tInBattleTower)
            SetContinueGameWarpStatusToDynamicWarp();
        LinkFullSave_Init();
        tState = 4;
        break;
    case 4:
        if (++tTimer == 5)
        {
            tTimer = 0;
            tState = 5;
        }
        break;
    case 5:
        if (LinkFullSave_WriteSector())
            tState = 6;
        else
            tState = 4; // Not finished, delay again
        break;
    case 6:
        LinkFullSave_ReplaceLastSector();
        tState = 7;
        break;
    case 7:
        if (!tInBattleTower)
            ClearContinueGameWarpStatus2();
        SetLinkStandbyCallback();
        tState = 8;
        break;
    case 8:
        if (IsLinkTaskFinished())
        {
            LinkFullSave_SetLastSectorSignature();
            tState = 9;
        }
        break;
    case 9:
        SetLinkStandbyCallback();
        tState = 10;
        break;
    case 10:
        if (IsLinkTaskFinished())
            tState++;
        break;
    case 11:
        if (++tTimer > 5)
        {
            gSoftResetDisabled = FALSE;
            DestroyTask(taskId);
        }
        break;
    }
}

static u32 SaveBlock3Size(u32 sectorId)
{
    s32 begin = sectorId * SAVE_BLOCK_3_CHUNK_SIZE;
    s32 end = (sectorId + 1) * SAVE_BLOCK_3_CHUNK_SIZE;
    return max(0, min(end, (s32)sizeof(gSaveblock3)) - begin);
}

static void CopyToSaveBlock3(u32 sectorId, struct SaveSector *sector)
{
    u32 size = SaveBlock3Size(sectorId);
    if (size == 0)
        return;
    memcpy((u8 *)&gSaveblock3 + (sectorId * SAVE_BLOCK_3_CHUNK_SIZE), sector->saveBlock3Chunk, size);
}

static void CopyFromSaveBlock3(u32 sectorId, struct SaveSector *sector)
{
    u32 size = SaveBlock3Size(sectorId);
    if (size == 0)
        return;
    memcpy(sector->saveBlock3Chunk, (u8 *)&gSaveblock3 + (sectorId * SAVE_BLOCK_3_CHUNK_SIZE), size);
}

#if TESTING
u32 Test_GetSaveBlock3ChunkSize(u32 sectorId)
{
    return SaveBlock3Size(sectorId);
}

void Test_CopySaveBlock3FromSector(u32 sectorId, struct SaveSector *sector)
{
    CopyToSaveBlock3(sectorId, sector);
}

void Test_CopySaveBlock3ToSector(u32 sectorId, struct SaveSector *sector)
{
    CopyFromSaveBlock3(sectorId, sector);
}
#endif

#if IS_WAYFARER && !WAYFARER_LEAGUE_EVENTS
static u8 ReplaceSaveBlock3Chunk(u16 sectorId)
{
    u16 sector = sectorId + gLastWrittenSector;

    sector %= NUM_SECTORS_PER_SLOT;
    sector += NUM_SECTORS_PER_SLOT * (gSaveCounter % NUM_SAVE_SLOTS);

    ReadFlashSector(sector, gReadWriteSector);
    CopyFromSaveBlock3(sectorId, gReadWriteSector);
    return TryWriteSector(sector, gReadWriteSector->data);
}
#endif
