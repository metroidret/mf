#include "globals.h"
#include "macros.h"
#include "gba.h"

#include "constants/audio.h"
#include "constants/samus.h"
#include "constants/sprite.h"

#include "data/sprites/gunship.h"
#include "data/sprites/gunship_end.h"
#include "data/samus_data.h"

#include "structs/samus.h"
#include "structs/sprite.h"

#define GUNSHIPEND_POSE_WAITINGTOENTER 0x17
#define GUNSHIPEND_POSE_ENTERING 0x18
#define GUNSHIPEND_POSE_WAITINGFORSAMUS 0x1A
#define GUNSHIPEND_POSE_LOCKINGSAMUS 0x37
#define GUNSHIPEND_POSE_MOVINGSAMUSUP 0x38
#define GUNSHIPEND_POSE_STARTINGENGINE1 0x39
#define GUNSHIPEND_POSE_STARTINGENGINE2 0x3A
#define GUNSHIPEND_POSE_TAKINGOFF 0x3B
#define GUNSHIPEND_POSE_DONE 0x3C
#define GUNSHIPEND_BEAM_POSE_MOVINGUP 0x18

void GunshipEndSpawnBeams(void)
{
    u16 yPosition;
    u16 xPosition;

    yPosition = gCurrentSprite.yPosition + BLOCK_TO_SUB_PIXEL(4.5f);
    xPosition = gCurrentSprite.xPosition;
    switch (gCurrentSprite.work2 - 6)
    {
    case 0:
        SpriteSpawnSecondary(0x79,
                             0,
                             gCurrentSprite.spritesetGfxSlot,
                             gCurrentSprite.primarySpriteRamSlot,
                             yPosition - BLOCK_TO_SUB_PIXEL(3.2f),
                             xPosition,
                             0);
        SoundPlay(SOUND_GUNSHIP_BEAM);
        break;
    case 3:
        SpriteSpawnSecondary(0x79,
                             1,
                             gCurrentSprite.spritesetGfxSlot,
                             gCurrentSprite.primarySpriteRamSlot,
                             yPosition - BLOCK_TO_SUB_PIXEL(2.75f),
                             xPosition,
                             0);
        break;
    case 6:
        SpriteSpawnSecondary(0x79,
                             3,
                             gCurrentSprite.spritesetGfxSlot,
                             gCurrentSprite.primarySpriteRamSlot,
                             yPosition - BLOCK_TO_SUB_PIXEL(2.375f),
                             xPosition,
                             0);
        break;
    case 9:
        SpriteSpawnSecondary(0x79,
                             5,
                             gCurrentSprite.spritesetGfxSlot,
                             gCurrentSprite.primarySpriteRamSlot,
                             yPosition - BLOCK_TO_SUB_PIXEL(2),
                             xPosition,
                             0);
        break;
    case 12:
        SpriteSpawnSecondary(0x79,
                             7,
                             gCurrentSprite.spritesetGfxSlot,
                             gCurrentSprite.primarySpriteRamSlot,
                             yPosition - BLOCK_TO_SUB_PIXEL(1.633f),
                             xPosition,
                             0);
        break;
    case 15:
        SpriteSpawnSecondary(0x79,
                             9,
                             gCurrentSprite.spritesetGfxSlot,
                             gCurrentSprite.primarySpriteRamSlot,
                             yPosition - BLOCK_TO_SUB_PIXEL(1.25f),
                             xPosition,
                             0);
    }
}


void GunshipEndInit(void) {
    gCurrentSprite.status &= ~SPRITE_STATUS_NOT_DRAWN;
    gCurrentSprite.drawOrder = 12;
    gCurrentSprite.bgPriority = 3;
    gCurrentSprite.status |= SPRITE_STATUS_ROTATION_SCALING_WHOLE;
    gCurrentSprite.scaling = 144;
    gCurrentSprite.rotation = 0;
    gCurrentSprite.work4 = 0;
    gCurrentSprite.work3 = 0;
    gCurrentSprite.work1 = CONVERT_SECONDS(1.f);
    gCurrentSprite.samusCollision = 0;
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
    u8 tmp;
    u16 gunshipPosition;

    if (gCurrentSprite.work1 != 0)
    {
        gCurrentSprite.work1--;
        if (gCurrentSprite.work1 == 0)
        {
            SoundPlay_3b1c(SOUND_249);;
        }
    }
    tmp = 0;
    gunshipPosition = (gCurrentSprite.xPosition >> 2) - (gBg1XPosition >> 2);
    if (gunshipPosition <= 0x6F)
    {
        gCurrentSprite.xPosition++;
    }
    else if (gunshipPosition > 0x80)
    {
        gCurrentSprite.xPosition--;
    }
    else
    {
        tmp = 1;
    }

    gunshipPosition = (gCurrentSprite.yPosition >> 2) - (gBg1YPosition >> 2);
    if (gunshipPosition <= 0x2B)
    {
        gCurrentSprite.yPosition++;
    }
    else if (gunshipPosition > 0x3C)
    {
        gCurrentSprite.yPosition--;
    }
    else
    {
        tmp++;
    }

    if (tmp > 1)
    {
        gCurrentSprite.bgPriority = 2;
        gCurrentSprite.pose = GUNSHIPEND_POSE_WAITINGTOENTER;
        gCurrentSprite.work1 = CONVERT_SECONDS(1.f);
        gCurrentSprite.work4 = 0;
        gCurrentSprite.work3 = 0;
    }
}


void GunshipEndWaitingToEnter(void)
{
    s16 yPositionOffset;
    u8 tmp;

    tmp = gCurrentSprite.work4;
    yPositionOffset = sGunshipEnd_WaitingToEnter_YVelocity[gCurrentSprite.work4];
    if (yPositionOffset == SHORT_MAX)
    {
        yPositionOffset = sGunshipEnd_WaitingToEnter_YVelocity[0];
        tmp = 0;
    }

    gCurrentSprite.work4 = ++tmp;
    gCurrentSprite.yPosition += yPositionOffset;
    gCurrentSprite.work1--;

    if (gCurrentSprite.work1 == 0)
    {
        gCurrentSprite.pose = GUNSHIPEND_POSE_ENTERING;
        gCurrentSprite.work1 = 0;
    }
}


void GunshipEndEntering(void)
{
    s16 yPositionOffset;
    u8 newSecondarySpriteSlot;
    u8 tmp;

    tmp = gCurrentSprite.work4;
    yPositionOffset = sGunshipEnd_WaitingToEnter_YVelocity[gCurrentSprite.work4];
    if (yPositionOffset == SHORT_MAX)
    {
        yPositionOffset = sGunshipEnd_WaitingToEnter_YVelocity[0];
        tmp = 0;
    }
    gCurrentSprite.work4 = ++tmp;
    gCurrentSprite.yPosition += yPositionOffset;
    gCurrentSprite.scaling = sGunshipEnd_ApproachScaling[gCurrentSprite.work1 >> 2];
    if (gCurrentSprite.work1 < 0x70)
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
        gCurrentSprite.pose = GUNSHIPEND_POSE_WAITINGFORSAMUS;
        gCurrentSprite.pOam = (struct FrameData* )0x0839EB48; //todo: extract oam data
        gCurrentSprite.animationDurationCounter = 0;
        gCurrentSprite.currentAnimationFrame = 0;
        gCurrentSprite.work2 = 0;
        gCurrentSprite.properties = gCurrentSprite.properties | SP_ALWAYS_ACTIVE;
        newSecondarySpriteSlot = SpriteSpawnSecondary(
            SSPRITE_GUNSHIP_END_BOTTOM,
            gCurrentSprite.roomSlot,
            gCurrentSprite.spritesetGfxSlot,
            gCurrentSprite.primarySpriteRamSlot,
            gCurrentSprite.yPosition,
            gCurrentSprite.xPosition,
            0);
        gCurrentSprite.work4 = newSecondarySpriteSlot;
        gSpriteData[newSecondarySpriteSlot].status &= ~(SPRITE_STATUS_NOT_DRAWN);
        gSpriteData[newSecondarySpriteSlot].pOam = (struct FrameData*) 0x0839ec30; //todo: extract oam data
        gSpriteData[newSecondarySpriteSlot].animationDurationCounter = 0;
        gSpriteData[newSecondarySpriteSlot].currentAnimationFrame = 0;
        gSpriteData[newSecondarySpriteSlot].properties |= SP_ALWAYS_ACTIVE;
        gSpriteData[newSecondarySpriteSlot].drawOrder = 14;
        gSpriteData[newSecondarySpriteSlot].samusCollision = 0;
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
    s32 tmp;

    if (gCurrentSprite.work2 <= 0x23)
    {
        gCurrentSprite.work2++;
        GunshipEndSpawnBeams();
        return;
    }
    tmp = gCurrentSprite.xPosition - HALF_BLOCK_SIZE;
    if ((tmp < gSamusData.xPosition) &&
        ((tmp + BLOCK_SIZE) > gSamusData.xPosition) &&
        (gSamusData.yPosition == (BLOCK_TO_SUB_PIXEL(11) - 1)))
    {
        if (!SpriteUtilCheckSamusMorphed())
        {
            if (gSamusData.invincibilityTimer != 0)
            {
                gSamusData.invincibilityTimer = 0;
            }
            sSamusSetPoseFunctionPointer[gSamusData.unk_0](SPOSE_ON_SAVE_PAD);
            gSamusData.yPosition = gCurrentSprite.yPosition + BLOCK_TO_SUB_PIXEL(4.5f);
            gSamusData.xPosition = gCurrentSprite.xPosition;
            gCurrentSprite.pose = GUNSHIPEND_POSE_LOCKINGSAMUS;
            gCurrentSprite.work1 = CONVERT_SECONDS(.5f);
            gCurrentSprite.drawOrder = 4;
            EventCheckAdvance(0x6D);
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
        gCurrentSprite.pose = GUNSHIPEND_POSE_MOVINGSAMUSUP;
        gCurrentSprite.work1 = CONVERT_SECONDS(.99f);
    }
}


void GunshipEndMovingSamusUp(void)
{
    gCurrentSprite.work1--;
    if (gCurrentSprite.work1 == 0)    {
        gCurrentSprite.pose = GUNSHIPEND_POSE_STARTINGENGINE1;
        gDisableDrawingSamusAndScrollingFlag = 1;
        return;
    }
    gSamusData.yPosition -= 4;
}


void GunshipEndStartingEngine1(void)
{
    u8 tmp;
    const u16* pPal;

    tmp = gCurrentSprite.work4;
    if (SpriteUtilHasCurrentAnimationEnded())
    {
        gCurrentSprite.pose = GUNSHIPEND_POSE_STARTINGENGINE2;
        gCurrentSprite.pOam = (struct FrameData* )0x0839EC68; //todo: extract oam data
        gCurrentSprite.animationDurationCounter = 0;
        gCurrentSprite.currentAnimationFrame = 0;
        gCurrentSprite.work1 = CONVERT_SECONDS(1.f);
        gCurrentSprite.work2 = 0;
        gCurrentSprite.work4 = 0;
        gCurrentSprite.status |= SPRITE_STATUS_ROTATION_SCALING_WHOLE;
        gCurrentSprite.scaling = 256;
        gCurrentSprite.rotation = 0;
        gSpriteData[tmp].status = 0;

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
    u8 tmp;

    tmp = gCurrentSprite.work4;
    yPositionOffset = sGunshipEnd_VerticalHoverOffset[gCurrentSprite.work4];
    if (yPositionOffset == SHORT_MAX)
    {
        yPositionOffset = sGunshipEnd_VerticalHoverOffset[0];
        tmp = 0;
    }

    gCurrentSprite.work4 = ++tmp;
    gCurrentSprite.yPosition += yPositionOffset;
    if (gCurrentSprite.work2 == 0) {
        gCurrentSprite.work1--;
        if (gCurrentSprite.work1 == 0) {
            gCurrentSprite.pOam = (struct FrameData* )0x0839EC08;
            gCurrentSprite.animationDurationCounter = 0;
            gCurrentSprite.currentAnimationFrame = 0;
            gCurrentSprite.work1 = CONVERT_SECONDS(1.f);
            gCurrentSprite.work2 = 1;
        }
    }
    else if (gCurrentSprite.work2 == 1) {
        gCurrentSprite.work1--;
        if (gCurrentSprite.work1 == 0) {
            gCurrentSprite.pOam = (struct FrameData* )0x0839EC78;
            gCurrentSprite.animationDurationCounter = 0;
            gCurrentSprite.currentAnimationFrame = 0;
            gCurrentSprite.work1 = CONVERT_SECONDS(1.5f);
            gCurrentSprite.work2 = 2;
        }
    }
    else {
        gCurrentSprite.work1--;
        if (gCurrentSprite.work1 == 0) {
            gCurrentSprite.pose = GUNSHIPEND_POSE_TAKINGOFF;
            gCurrentSprite.work1 = 0;
            gCurrentSprite.work2 = 0;
            gCurrentSprite.work3 = 0;
            gCurrentSprite.status |= SPRITE_STATUS_DOUBLE_SIZE;
        }
    }
}


void GunshipEndTakingOff(void)
{
    u8 tmp;

    if (gCurrentSprite.work1 >= 64)
    {
        gCurrentSprite.yPosition -= BLOCK_TO_SUB_PIXEL(1.f/8);
        gCurrentSprite.pose = GUNSHIPEND_POSE_DONE;
        ColorFadingStartFinalEscape();
    }
    else
    {
        if (gCurrentSprite.work1 >= 56)
        {
            gCurrentSprite.yPosition -= BLOCK_TO_SUB_PIXEL(1.f/8);
            gCurrentSprite.work1 += 4;
        }
        else if (gCurrentSprite.work1 >= 48)
        {
            gCurrentSprite.yPosition -= BLOCK_TO_SUB_PIXEL(1.f/32);
            gCurrentSprite.work1 += 4;
        }
        else if (gCurrentSprite.work1 >= 32)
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
    if (gCurrentSprite.work1 >= 32)
    {
        tmp = (gCurrentSprite.work1 - 32) >> 2;
        gCurrentSprite.rotation = sGunshipEnd_Rotation[tmp];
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
    gCurrentSprite.samusCollision = 0;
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
    if (gSpriteData[primarySpriteSlot].pose == GUNSHIPEND_POSE_LOCKINGSAMUS)
    {
        gCurrentSprite.pose = GUNSHIPEND_BEAM_POSE_MOVINGUP;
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
    if (gSpriteData[primarySpriteSlot].pose == GUNSHIPEND_POSE_STARTINGENGINE1)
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
        case GUNSHIPEND_POSE_WAITINGTOENTER:
            GunshipEndWaitingToEnter();
            break;
        case GUNSHIPEND_POSE_ENTERING:
            GunshipEndEntering();
            break;
        case GUNSHIPEND_POSE_WAITINGFORSAMUS:
            GunshipEndWaitingForSamus();
            break;
        case GUNSHIPEND_POSE_LOCKINGSAMUS:
            GunshipEndLockingSamus();
            break;
        case GUNSHIPEND_POSE_MOVINGSAMUSUP:
            GunshipEndMovingSamusUp();
            break;
        case GUNSHIPEND_POSE_STARTINGENGINE1:
            GunshipEndStartingEngine1();
            break;
        case GUNSHIPEND_POSE_STARTINGENGINE2:
            GunshipEndStartingEngine2();
            break;
        case GUNSHIPEND_POSE_TAKINGOFF:
            GunshipEndTakingOff();
            break;
        case GUNSHIPEND_POSE_DONE:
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
        case GUNSHIPEND_BEAM_POSE_MOVINGUP:
            GunshipEndBeamMovingUp();
            break;
    }
    if ((gCurrentSprite.roomSlot == 0) && (gCurrentSprite.status == 0))
    {
        SoundStop(SOUND_GUNSHIP_BEAM);
    }
}
