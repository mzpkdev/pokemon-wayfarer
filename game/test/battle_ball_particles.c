#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_gfx_sfx_util.h"
#include "main.h"
#include "palette.h"
#include "sprite.h"
#include "task.h"
#include "constants/pokeball.h"
#include "test/test.h"

// Tate & Liza's double (Mossdeep Gym) halted with "Out of sprite slots" as the
// player's POKéMON came out: four balls opened within one particle lifetime,
// and their particles took every slot the send-out needed. These numbers are
// that battle's, measured in the E2E build: 32 of its own sprites in use when
// the balls open, and 8 more (the POKéMON, their balls and controller
// sprites) created while the particles are still on screen.
#define BATTLE_SPRITES_AT_SEND_OUT 32
#define SEND_OUT_SPRITES 8
#define FRAMES_WHILE_BALLS_OPEN 24
// Long enough for every burst to end and every particle to die.
#define FRAMES_UNTIL_PARTICLES_END 90

static u32 CountSpritesInUse(void)
{
    u32 i, count = 0;

    for (i = 0; i < MAX_SPRITES; i++)
    {
        if (gSprites[i].inUse)
            count++;
    }
    return count;
}

// Particles keep the x they were created at (they move with x2), and the
// battle's stand-in sprites sit at 0.
static u32 CountParticlesFrom(s16 x)
{
    u32 i, count = 0;

    for (i = 0; i < MAX_SPRITES; i++)
    {
        if (gSprites[i].inUse && gSprites[i].x == x)
            count++;
    }
    return count;
}

static void RunFrames(u32 frames)
{
    while (frames--)
    {
        RunTasks();
        AnimateSprites();
    }
}

static void StartBattleSpriteScene(u32 battleTypeFlags, u32 battleSprites)
{
    u32 i;

    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();
    gMain.inBattle = TRUE;
    gBattleTypeFlags = battleTypeFlags;
    AllocateBattleSpritesData();
    for (i = 0; i < battleSprites; i++)
        CreateSprite(&gDummySpriteTemplate, 0, 0, 0);
}

static void EndBattleSpriteScene(void)
{
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();
    FreeBattleSpritesData();
    gBattleTypeFlags = 0;
    gMain.inBattle = FALSE;
}

TEST("Ball-open particles from a double battle's four balls leave room for the send-out")
{
    u32 i, particles;
    u32 fewestFree = MAX_SPRITES;

    StartBattleSpriteScene(BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLE, BATTLE_SPRITES_AT_SEND_OUT);

    // The opponent's two balls open, then the player's two, as the twins'
    // Great Ball-style bursts do: 16 particles each, alive for 51 frames.
    AnimateBallOpenParticles(200, 61, 1, 28, BALL_GREAT);
    AnimateBallOpenParticles(152, 53, 1, 28, BALL_GREAT);
    RunFrames(4);
    AnimateBallOpenParticles(72, 80, 1, 28, BALL_GREAT);
    AnimateBallOpenParticles(32, 86, 1, 28, BALL_GREAT);
    for (i = 0; i < FRAMES_WHILE_BALLS_OPEN; i++)
    {
        u32 free;

        RunFrames(1);
        free = MAX_SPRITES - CountSpritesInUse();
        if (free < fewestFree)
            fewestFree = free;
    }

    particles = CountSpritesInUse() - BATTLE_SPRITES_AT_SEND_OUT;
    EXPECT_GT(particles, 0);
    EXPECT_GE(fewestFree, BALL_PARTICLE_RESERVED_SPRITES);
    for (i = 0; i < SEND_OUT_SPRITES; i++)
        EXPECT_LT(CreateSpriteUnchecked(&gDummySpriteTemplate, 0, 0, 0), MAX_SPRITES);

    EndBattleSpriteScene();
}

TEST("Ball-open particles: a double's second ball gets particles when it opens after the first")
{
    StartBattleSpriteScene(BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLE, BATTLE_SPRITES_AT_SEND_OUT);

    // A Poké Ball creates its 16 particles one a frame, each alive for about
    // 25 frames. The partner's opens once the first has made all it will,
    // while those are still on screen.
    AnimateBallOpenParticles(72, 80, 1, 28, BALL_POKE);
    RunFrames(17);
    AnimateBallOpenParticles(32, 86, 1, 28, BALL_POKE);
    RunFrames(6);

    EXPECT_GT(CountParticlesFrom(72), 0);
    EXPECT_GT(CountParticlesFrom(32), 0);
    EXPECT_GE(MAX_SPRITES - CountSpritesInUse(), BALL_PARTICLE_RESERVED_SPRITES);

    EndBattleSpriteScene();
}

TEST("Ball-open particles: a single battle's ball keeps all its particles")
{
    StartBattleSpriteScene(BATTLE_TYPE_TRAINER, BATTLE_SPRITES_AT_SEND_OUT);

    AnimateBallOpenParticles(72, 80, 1, 28, BALL_GREAT);
    RunFrames(12);
    EXPECT_EQ(CountParticlesFrom(72), 16);

    EndBattleSpriteScene();
}

TEST("Ball-open particles: a burst with no room frees the particle graphics when it ends")
{
    StartBattleSpriteScene(BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLE, MAX_SPRITES - BALL_PARTICLE_RESERVED_SPRITES);

    AnimateBallOpenParticles(72, 80, 1, 28, BALL_GREAT);
    EXPECT(IsBallParticleGfxLoaded(BALL_GREAT));
    RunFrames(FRAMES_UNTIL_PARTICLES_END);

    EXPECT_EQ(CountParticlesFrom(72), 0);
    EXPECT(!IsBallParticleGfxLoaded(BALL_GREAT));

    EndBattleSpriteScene();
}

TEST("Ball-open particles: a mixed-ball double send-out frees every particle graphic")
{
    StartBattleSpriteScene(BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLE, BATTLE_SPRITES_AT_SEND_OUT);

    // Four balls of three kinds; bursts end and particles die interleaved.
    AnimateBallOpenParticles(200, 61, 1, 28, BALL_ULTRA);
    AnimateBallOpenParticles(152, 53, 1, 28, BALL_GREAT);
    RunFrames(40);
    AnimateBallOpenParticles(72, 80, 1, 28, BALL_POKE);
    AnimateBallOpenParticles(32, 86, 1, 28, BALL_GREAT);
    RunFrames(FRAMES_UNTIL_PARTICLES_END);

    EXPECT_EQ(CountSpritesInUse(), BATTLE_SPRITES_AT_SEND_OUT);
    EXPECT(!IsBallParticleGfxLoaded(BALL_ULTRA));
    EXPECT(!IsBallParticleGfxLoaded(BALL_GREAT));
    EXPECT(!IsBallParticleGfxLoaded(BALL_POKE));

    EndBattleSpriteScene();
}

TEST("Ball-open particles fill the sprite table freely outside battle")
{
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();
    gMain.inBattle = FALSE;

    AnimateBallOpenParticles(120, 80, 1, 28, BALL_GREAT);
    RunFrames(12);
    EXPECT_EQ(CountSpritesInUse(), 16);

    RunFrames(60);
    EXPECT_EQ(CountSpritesInUse(), 0);

    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();
}
