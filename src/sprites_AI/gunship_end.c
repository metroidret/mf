#include "globals.h"
#include "macros.h"
#include "gba.h"

#include "constants/audio.h"
#include "constants/event.h"
#include "constants/samus.h"
#include "constants/sprite.h"

#include "data/sprites/gunship.h"
#include "data/sprites/gunship_end.h"
#include "data/samus_data.h"

#include "structs/samus.h"
#include "structs/sprite.h"

enum GunshipEndPose {
    GUNSHIP_END_POSE_WAITING_TO_ENTER = 0x17,
    GUNSHIP_END_POSE_ENTERING = 0x18,
    GUNSHIP_END_POSE_WAITING_FOR_SAMUS = 0x1A,
    GUNSHIP_END_POSE_LOCKING_SAMUS = 0x37,
    GUNSHIP_END_POSE_MOVING_LIFTING_SAMUS = 0x38,
    GUNSHIP_END_POSE_STARTING_ENGINE1 = 0x39,
    GUNSHIP_END_POSE_STARTING_ENGINE2 = 0x3A,
    GUNSHIP_END_POSE_TAKING_OFF = 0x3B,
    GUNSHIP_END_POSE_DONE = 0x3C,
    GUNSHIP_END_BEAM_POSE_MOVING_UP = 0x18,
};

void GunshipEndSpawnBeams(void)
{
    u16 yPosition;
    u16 xPosition;

    yPosition = gCurrentSprite.yPosition + BLOCK_TO_SUB_PIXEL(4.5f);
    xPosition = gCurrentSprite.xPosition;
    switch (gCurrentSprite.work2)
    {
        case 6:
            SpriteSpawnSecondary(SSPRITE_GUNSHIP_END_BEAM, 0, gCurrentSprite.spritesetGfxSlot, gCurrentSprite.primarySpriteRamSlot,
                yPosition - BLOCK_TO_SUB_PIXEL(3.2f), xPosition, 0);
            SoundPlay(SOUND_GUNSHIP_BEAM);
            break;
        case 9:
            SpriteSpawnSecondary(SSPRITE_GUNSHIP_END_BEAM, 1, gCurrentSprite.spritesetGfxSlot, gCurrentSprite.primarySpriteRamSlot,
                yPosition - BLOCK_TO_SUB_PIXEL(2.75f), xPosition, 0);
            break;
        case 12:
            SpriteSpawnSecondary(SSPRITE_GUNSHIP_END_BEAM, 3, gCurrentSprite.spritesetGfxSlot, gCurrentSprite.primarySpriteRamSlot,
                yPosition - BLOCK_TO_SUB_PIXEL(2.375f), xPosition, 0);
            break;
        case 15:
            SpriteSpawnSecondary(SSPRITE_GUNSHIP_END_BEAM, 5, gCurrentSprite.spritesetGfxSlot, gCurrentSprite.primarySpriteRamSlot,
                yPosition - BLOCK_TO_SUB_PIXEL(2), xPosition, 0);
            break;
        case 18:
            SpriteSpawnSecondary(SSPRITE_GUNSHIP_END_BEAM, 7, gCurrentSprite.spritesetGfxSlot, gCurrentSprite.primarySpriteRamSlot,
                yPosition - BLOCK_TO_SUB_PIXEL(1.633f), xPosition, 0);
            break;
        case 21:
            SpriteSpawnSecondary(SSPRITE_GUNSHIP_END_BEAM, 9, gCurrentSprite.spritesetGfxSlot,gCurrentSprite.primarySpriteRamSlot,
                yPosition - BLOCK_TO_SUB_PIXEL(1.25f), xPosition, 0);
    }
}

void GunshipEndInit(void) {
    gCurrentSprite.status &= ~SPRITE_STATUS_NOT_DRAWN;
    gCurrentSprite.drawOrder = 12;
    gCurrentSprite.bgPriority = 3;
    gCurrentSprite.status |= SPRITE_STATUS_ROTATION_SCALING_WHOLE;
    gCurrentSprite.scaling = Q_8_8(0.5625f);
    gCurrentSprite.rotation = 0;
    gCurrentSprite.work4 = 0;
    gCurrentSprite.work3 = 0;
    gCurrentSprite.work1 = CONVERT_SECONDS(1.f);
    gCurrentSprite.samusCollision = SSC_NONE;
    gCurrentSprite.drawDistanceTop = BLOCK_TO_PIXEL(8) - 1;
    gCurrentSprite.drawDistanceBottom = BLOCK_TO_PIXEL(4);
    gCurrentSprite.drawDistanceHorizontal = BLOCK_TO_PIXEL(11);
    gCurrentSprite.hitboxTop = -BLOCK_TO_SUB_PIXEL(1.f/16);
    gCurrentSprite.hitboxBottom = BLOCK_TO_SUB_PIXEL(1.f/16);
    gCurrentSprite.hitboxLeft = -BLOCK_TO_SUB_PIXEL(1.f/16);
    gCurrentSprite.hitboxRight = BLOCK_TO_SUB_PIXEL(1.f/16);
    gCurrentSprite.pose = SPRITE_POSE_IDLE_INIT;
    gCurrentSprite.pOam = (struct FrameData* )0x0839EC68; //todo: extract oam frames
    gCurrentSprite.animationDurationCounter = 0;
    gCurrentSprite.currentAnimationFrame = 0;
}

void GunshipEndWaiting(void)
{
    gCurrentSprite.work1--;
    if (gCurrentSprite.work1 == 0)
    {
        gCurrentSprite.pose = SPRITE_POSE_IDLE;
        PlayMusic(MUSIC_FINAL_ORDER, 0xE);
        gCurrentSprite.work1 = CONVERT_SECONDS(.5f);
    }
}

void GunshipEndMovingUp(void)
{
    u8 targetsReached;
    u16 gunshipXPosition;

    if (gCurrentSprite.work1 != 0)
    {
        gCurrentSprite.work1--;
        if (gCurrentSprite.work1 == 0)
        {
            SoundPlay_3b1c(SOUND_249);
        }
    }
    targetsReached = 0;
    gunshipXPosition = (gCurrentSprite.xPosition >> 2) - (gBg1XPosition >> 2);
    if (gunshipXPosition <= 0x6F)
    {
        gCurrentSprite.xPosition++;
    }
    else if (gunshipXPosition > 0x80)
    {
        gCurrentSprite.xPosition--;
    }
    else
    {
        targetsReached++;
    }

    gunshipXPosition = (gCurrentSprite.yPosition >> 2) - (gBg1YPosition >> 2);
    if (gunshipXPosition <= 0x2B)
    {
        gCurrentSprite.yPosition++;
    }
    else if (gunshipXPosition > 0x3C)
    {
        gCurrentSprite.yPosition--;
    }
    else
    {
        targetsReached++;
    }

    if (targetsReached > 1)
    {
        gCurrentSprite.bgPriority = 2;
        gCurrentSprite.pose = GUNSHIP_END_POSE_WAITING_TO_ENTER;
        gCurrentSprite.work1 = CONVERT_SECONDS(1.f);
        gCurrentSprite.work4 = 0;
        gCurrentSprite.work3 = 0;
    }
}

void GunshipEndWaitingToEnter(void)
{
    s16 yPositionOffset;
    u8 currentYVelocity;

    currentYVelocity = gCurrentSprite.work4;
    yPositionOffset = sGunshipEnd_WaitingToEnter_YVelocity[gCurrentSprite.work4];
    if (yPositionOffset == SHORT_MAX)
    {
        yPositionOffset = sGunshipEnd_WaitingToEnter_YVelocity[0];
        currentYVelocity = 0;
    }

    currentYVelocity++;
    gCurrentSprite.work4 = currentYVelocity;
    gCurrentSprite.yPosition += yPositionOffset;
    gCurrentSprite.work1--;

    if (gCurrentSprite.work1 == 0)
    {
        gCurrentSprite.pose = GUNSHIP_END_POSE_ENTERING;
        gCurrentSprite.work1 = 0;
    }
}

void GunshipEndEntering(void)
{
    s16 yPositionOffset;
    u8 newSecondarySpriteSlot;
    u8 velocityIndex;

    velocityIndex = gCurrentSprite.work4;
    yPositionOffset = sGunshipEnd_WaitingToEnter_YVelocity[gCurrentSprite.work4];
    if (yPositionOffset == SHORT_MAX)
    {
        yPositionOffset = sGunshipEnd_WaitingToEnter_YVelocity[0];
        velocityIndex = 0;
    }

    velocityIndex++;
    gCurrentSprite.work4 = velocityIndex;
    gCurrentSprite.yPosition += yPositionOffset;
    gCurrentSprite.scaling = sGunshipEnd_ApproachScaling[gCurrentSprite.work1 >> 2];
    if (gCurrentSprite.work1 < CONVERT_SECONDS(1.867f))
    {
        gCurrentSprite.work1++;
        if ((gCurrentSprite.work1) & 1)
        {
            gCurrentSprite.yPosition += 1;
        }
    }
    else
    {
        gCurrentSprite.status &= ~(SPRITE_STATUS_ROTATION_SCALING_WHOLE);
        gCurrentSprite.pose = GUNSHIP_END_POSE_WAITING_FOR_SAMUS;
        gCurrentSprite.pOam = (struct FrameData* )0x0839EB48; //todo: extract oam data
        gCurrentSprite.animationDurationCounter = 0;
        gCurrentSprite.currentAnimationFrame = 0;
        gCurrentSprite.work2 = 0;
        gCurrentSprite.properties = gCurrentSprite.properties | SP_ALWAYS_ACTIVE;
        newSecondarySpriteSlot = SpriteSpawnSecondary(SSPRITE_GUNSHIP_END_BOTTOM, gCurrentSprite.roomSlot, gCurrentSprite.spritesetGfxSlot,
            gCurrentSprite.primarySpriteRamSlot, gCurrentSprite.yPosition, gCurrentSprite.xPosition, 0);

        gCurrentSprite.work4 = newSecondarySpriteSlot;
        gSpriteData[newSecondarySpriteSlot].status &= ~(SPRITE_STATUS_NOT_DRAWN);
        gSpriteData[newSecondarySpriteSlot].pOam = (struct FrameData*) 0x0839ec30; //todo: extract oam data
        gSpriteData[newSecondarySpriteSlot].animationDurationCounter = 0;
        gSpriteData[newSecondarySpriteSlot].currentAnimationFrame = 0;
        gSpriteData[newSecondarySpriteSlot].properties |= SP_ALWAYS_ACTIVE;
        gSpriteData[newSecondarySpriteSlot].drawOrder = 14;
        gSpriteData[newSecondarySpriteSlot].samusCollision = SSC_NONE;
        gSpriteData[newSecondarySpriteSlot].drawDistanceTop = BLOCK_TO_PIXEL(.25f);
        gSpriteData[newSecondarySpriteSlot].drawDistanceBottom = BLOCK_TO_PIXEL(3.5f);
        gSpriteData[newSecondarySpriteSlot].drawDistanceHorizontal = BLOCK_TO_PIXEL(3);
        gSpriteData[newSecondarySpriteSlot].hitboxTop = -BLOCK_TO_SUB_PIXEL(1.f/16);
        gSpriteData[newSecondarySpriteSlot].hitboxBottom = BLOCK_TO_SUB_PIXEL(1.f/16);
        gSpriteData[newSecondarySpriteSlot].hitboxLeft = -BLOCK_TO_SUB_PIXEL(1.f/16);
        gSpriteData[newSecondarySpriteSlot].hitboxRight = BLOCK_TO_SUB_PIXEL(1.f/16);
        gSpriteData[newSecondarySpriteSlot].pose = SPRITE_POSE_IDLE;
        gSpriteData[newSecondarySpriteSlot].work1 = 0;
        gSpriteData[newSecondarySpriteSlot].work2 = 0;
        gSpriteData[newSecondarySpriteSlot].work3 = 0;
    }
}

void GunshipEndWaitingForSamus(void)
{
    s32 gunshipXPosition;

    if (gCurrentSprite.work2 <= 0x23)
    {
        gCurrentSprite.work2++;
        GunshipEndSpawnBeams();
        return;
    }
    gunshipXPosition = gCurrentSprite.xPosition - HALF_BLOCK_SIZE;
    if ((gunshipXPosition < gSamusData.xPosition) &&
        ((gunshipXPosition + BLOCK_SIZE) > gSamusData.xPosition) &&
        (gSamusData.yPosition == (BLOCK_TO_SUB_PIXEL(11) - 1)))
    {
        if (!SpriteUtilCheckSamusMorphed())
        {
            if (gSamusData.invincibilityTimer != 0)
            {
                gSamusData.invincibilityTimer = 0;
            }
            SAMUS_SET_POSE(SPOSE_ON_SAVE_PAD);
            gSamusData.yPosition = gCurrentSprite.yPosition + BLOCK_TO_SUB_PIXEL(4.5f);
            gSamusData.xPosition = gCurrentSprite.xPosition;
            gCurrentSprite.pose = GUNSHIP_END_POSE_LOCKING_SAMUS;
            gCurrentSprite.work1 = CONVERT_SECONDS(0.5f);
            gCurrentSprite.drawOrder = 4;
            EventCheckAdvance(EVENT_ESCAPED_ON_SHIP);
            return;
        }
    }
    gCurrentSprite.drawOrder = 12;
}

void GunshipEndLockingSamus(void)
{
    gCurrentSprite.work1--;
    if (gCurrentSprite.work1 == 0)
    {
        gCurrentSprite.pose = GUNSHIP_END_POSE_MOVING_LIFTING_SAMUS;
        gCurrentSprite.work1 = CONVERT_SECONDS(0.99f);
    }
}

void GunshipEndMovingSamusUp(void)
{
    gCurrentSprite.work1--;
    if (gCurrentSprite.work1 == 0)
    {
        gCurrentSprite.pose = GUNSHIP_END_POSE_STARTING_ENGINE1;
        gDisableDrawingSamusAndScrollingFlag = 1;
        return;
    }
    gSamusData.yPosition -= 4;
}

void GunshipEndStartingEngine1(void)
{
    u8 gunshipBottomSlot;
    const u16* pPal;

    gunshipBottomSlot = gCurrentSprite.work4;
    if (SpriteUtilHasCurrentAnimationEnded())
    {
        gCurrentSprite.pose = GUNSHIP_END_POSE_STARTING_ENGINE2;
        gCurrentSprite.pOam = (struct FrameData* )0x0839EC68; //todo: extract oam data
        gCurrentSprite.animationDurationCounter = 0;
        gCurrentSprite.currentAnimationFrame = 0;
        gCurrentSprite.work1 = CONVERT_SECONDS(1.f);
        gCurrentSprite.work2 = 0;
        gCurrentSprite.work4 = 0;
        gCurrentSprite.status |= SPRITE_STATUS_ROTATION_SCALING_WHOLE;
        gCurrentSprite.scaling = Q_8_8(1.f);
        gCurrentSprite.rotation = 0;
        gSpriteData[gunshipBottomSlot].status = 0;

        pPal = &sGunshipFlashingPal[0xB];
        DMA3_COPY_16(
            pPal,
            PALRAM_OBJ + 0x136,
            5
        );
        SoundPlay_3b1c(SOUND_24A);
    }
}

void GunshipEndStartingEngine2(void)
{
    s16 yPositionOffset;
    u8 velocityIndex;

    velocityIndex = gCurrentSprite.work4;
    yPositionOffset = sGunshipEnd_VerticalHoverOffset[gCurrentSprite.work4];
    if (yPositionOffset == SHORT_MAX)
    {
        yPositionOffset = sGunshipEnd_VerticalHoverOffset[0];
        velocityIndex = 0;
    }

    velocityIndex++;
    gCurrentSprite.work4 = velocityIndex;
    gCurrentSprite.yPosition += yPositionOffset;
    if (gCurrentSprite.work2 == 0)
    {
        gCurrentSprite.work1--;
        if (gCurrentSprite.work1 == 0)
        {
            gCurrentSprite.pOam = (struct FrameData* )0x0839EC08;
            gCurrentSprite.animationDurationCounter = 0;
            gCurrentSprite.currentAnimationFrame = 0;
            gCurrentSprite.work1 = CONVERT_SECONDS(1.f);
            gCurrentSprite.work2 = 1;
        }
    }
    else if (gCurrentSprite.work2 == 1)
    {
        gCurrentSprite.work1--;
        if (gCurrentSprite.work1 == 0)
        {
            gCurrentSprite.pOam = (struct FrameData* )0x0839EC78;
            gCurrentSprite.animationDurationCounter = 0;
            gCurrentSprite.currentAnimationFrame = 0;
            gCurrentSprite.work1 = CONVERT_SECONDS(1.5f);
            gCurrentSprite.work2 = 2;
        }
    }
    else
    {
        gCurrentSprite.work1--;
        if (gCurrentSprite.work1 == 0)
        {
            gCurrentSprite.pose = GUNSHIP_END_POSE_TAKING_OFF;
            gCurrentSprite.work1 = 0;
            gCurrentSprite.work2 = 0;
            gCurrentSprite.work3 = 0;
            gCurrentSprite.status |= SPRITE_STATUS_DOUBLE_SIZE;
        }
    }
}

void GunshipEndTakingOff(void)
{
    u8 index;

    if (gCurrentSprite.work1 >= CONVERT_SECONDS(1.067f))
    {
        gCurrentSprite.yPosition -= BLOCK_TO_SUB_PIXEL(1.f/8);
        gCurrentSprite.pose = GUNSHIP_END_POSE_DONE;
        ColorFadingStartFinalEscape();
    }
    else
    {
        if (gCurrentSprite.work1 >= CONVERT_SECONDS(0.934f))
        {
            gCurrentSprite.yPosition -= BLOCK_TO_SUB_PIXEL(1.f/8);
            gCurrentSprite.work1 += 4;
        }
        else if (gCurrentSprite.work1 >= CONVERT_SECONDS(0.8f))
        {
            gCurrentSprite.yPosition -= BLOCK_TO_SUB_PIXEL(1.f/32);
            gCurrentSprite.work1 += 4;
        }
        else if (gCurrentSprite.work1 >= CONVERT_SECONDS(0.534f))
        {
            gCurrentSprite.yPosition -= 1;
            gCurrentSprite.work1 += 2;
        }
        else
        {
            gCurrentSprite.work1++;
        }

    }

    gCurrentSprite.scaling = sGunshipEnd_TakeoffScaling[gCurrentSprite.work1];
    if (gCurrentSprite.work1 >= CONVERT_SECONDS(0.534f))
    {
        index = (gCurrentSprite.work1 - CONVERT_SECONDS(0.534f)) >> 2;
        gCurrentSprite.rotation = sGunshipEnd_Rotation[index];
    }
}

void GunshipEndDone(void)
{
    return;
}

void GunshipEndBottomIdle(void)
{
    const u16* pPal;

    gCurrentSprite.work3++;
    if (!(gCurrentSprite.work3 & 7))
    {
        pPal = &sGunshipFlashingPal[(gCurrentSprite.work1 * PAL_ROW) + 0xB];
        DMA3_COPY_16(
            pPal,
            PALRAM_OBJ + 0x136,
            5
        );

        if (gCurrentSprite.work2 != 0)
        {
            if (gCurrentSprite.work1 != 0)
            {
                gCurrentSprite.work1--;
            }
            else
            {
                gCurrentSprite.work2 = 0;
                gCurrentSprite.work1 = 1;
            }
        }
        else
        {
            if (gCurrentSprite.work1 > 5)
            {
                gCurrentSprite.work2 = 1;
                gCurrentSprite.work1 = 5;
            }
            else
            {
                gCurrentSprite.work1++;
            }
        }
    }
}

void GunshipEndBeamInit(void)
{
    gCurrentSprite.status = gCurrentSprite.status & ~SPRITE_STATUS_NOT_DRAWN;
    gCurrentSprite.properties = gCurrentSprite.properties | SP_ALWAYS_ACTIVE;
    gCurrentSprite.samusCollision = SSC_NONE;
    gCurrentSprite.drawDistanceTop = BLOCK_TO_PIXEL(0.25f);
    gCurrentSprite.drawDistanceBottom = BLOCK_TO_PIXEL(0.25f);
    gCurrentSprite.drawDistanceHorizontal = BLOCK_TO_PIXEL(1);
    gCurrentSprite.hitboxTop = -BLOCK_TO_SUB_PIXEL(1.f/16);
    gCurrentSprite.hitboxBottom = BLOCK_TO_SUB_PIXEL(1.f/16);
    gCurrentSprite.hitboxLeft = -BLOCK_TO_SUB_PIXEL(1.f/16);
    gCurrentSprite.hitboxRight = BLOCK_TO_SUB_PIXEL(1.f/16);
    gCurrentSprite.pOam = (struct FrameData*) 0x0839EBB8;
    gCurrentSprite.animationDurationCounter = 0;
    gCurrentSprite.currentAnimationFrame = 0;
    gCurrentSprite.pose = SPRITE_POSE_IDLE;
    gCurrentSprite.drawOrder = 13;
    gCurrentSprite.work1 = 9;
}

void GunshipEndBeamMovingDown(void)
{
    u8 primarySpriteSlot = gCurrentSprite.primarySpriteRamSlot;

    if (gCurrentSprite.roomSlot != 0)
    {
        gCurrentSprite.roomSlot -= 1;
        gCurrentSprite.yPosition += BLOCK_TO_SUB_PIXEL(1.f/16);
        return;
    }
    gCurrentSprite.work1--;
    if ((gCurrentSprite.work1) != 0)
    {
        gCurrentSprite.yPosition += BLOCK_TO_SUB_PIXEL(1.f/16);
    }
    else
    {
        gCurrentSprite.yPosition -= BLOCK_TO_SUB_PIXEL(0.5f);
        gCurrentSprite.work1 = 9;
    }
    if (gSpriteData[primarySpriteSlot].pose == GUNSHIP_END_POSE_LOCKING_SAMUS)
    {
        gCurrentSprite.pose = GUNSHIP_END_BEAM_POSE_MOVING_UP;
        gCurrentSprite.drawOrder = 5;
    }
}

void GunshipEndBeamMovingUp(void)
{
    u8 primarySpriteSlot = gCurrentSprite.primarySpriteRamSlot;

    gCurrentSprite.work1++;
    if (gCurrentSprite.work1 > 8)
    {
        gCurrentSprite.work1 = 0;
        gCurrentSprite.yPosition += BLOCK_TO_SUB_PIXEL(0.5f);
    }
    else
    {
        gCurrentSprite.yPosition -= BLOCK_TO_SUB_PIXEL(1.f/16);
    }
    if (gSpriteData[primarySpriteSlot].pose == GUNSHIP_END_POSE_STARTING_ENGINE1)
    {
        gCurrentSprite.status = 0;
    }
}

void GunshipEnd(void)
{
    gCurrentSprite.ignoreSamusCollisionTimer = 1;
    switch (gCurrentSprite.pose)
    {
        case SPRITE_POSE_UNINITIALIZED:
            GunshipEndInit();
            break;
        case SPRITE_POSE_IDLE_INIT:
            GunshipEndWaiting();
            break;
        case SPRITE_POSE_IDLE:
            GunshipEndMovingUp();
            break;
        case GUNSHIP_END_POSE_WAITING_TO_ENTER:
            GunshipEndWaitingToEnter();
            break;
        case GUNSHIP_END_POSE_ENTERING:
            GunshipEndEntering();
            break;
        case GUNSHIP_END_POSE_WAITING_FOR_SAMUS:
            GunshipEndWaitingForSamus();
            break;
        case GUNSHIP_END_POSE_LOCKING_SAMUS:
            GunshipEndLockingSamus();
            break;
        case GUNSHIP_END_POSE_MOVING_LIFTING_SAMUS:
            GunshipEndMovingSamusUp();
            break;
        case GUNSHIP_END_POSE_STARTING_ENGINE1:
            GunshipEndStartingEngine1();
            break;
        case GUNSHIP_END_POSE_STARTING_ENGINE2:
            GunshipEndStartingEngine2();
            break;
        case GUNSHIP_END_POSE_TAKING_OFF:
            GunshipEndTakingOff();
            break;
        case GUNSHIP_END_POSE_DONE:
            GunshipEndDone();
    }
}

void GunshipEndBottom(void)
{
    gCurrentSprite.ignoreSamusCollisionTimer = 1;
    if (gCurrentSprite.pose == SPRITE_POSE_IDLE)
    {
        GunshipEndBottomIdle();
    }
}

void GunshipEndBeam(void)
{
    gCurrentSprite.ignoreSamusCollisionTimer = 1;

    switch (gCurrentSprite.pose)
    {
        case SPRITE_POSE_UNINITIALIZED:
            GunshipEndBeamInit();

        case SPRITE_POSE_IDLE:
            GunshipEndBeamMovingDown();
            break;
        case GUNSHIP_END_BEAM_POSE_MOVING_UP:
            GunshipEndBeamMovingUp();
            break;
    }
    if ((gCurrentSprite.roomSlot == 0) && (gCurrentSprite.status == 0))
    {
        SoundStop(SOUND_GUNSHIP_BEAM);
    }
}
