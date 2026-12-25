#include <globaldefs.h>
#include <Memory/SafeAllocator.h>
#include <Graphics/Vector.h>
#include <World/Object3D.h>
#include "Input/Input.h"

struct Struct_01ff8b48_26 {
    unsigned short unknown_0_;
    unsigned char unknown_2_;
    unsigned char unknown_3_;
};

struct Struct_01ff8b48_13 {
    int unknown_0_[0x18 / 4];
};

struct Struct_ov003_021594c4 {
    int unknown_0_[0x20 / 4];
};

struct Struct_02081870_2 {
    int unknown_0_[0xbc / 4];
};

struct Struct_ov006_02158478 {
    int unknown_0_[0xe0 / 4];
};

struct Struct_ov009_02186e00_2 {
    int unknown_0_[0x40 / 4];
};

struct Struct_ov008_021842a0_2 {
    SafeAllocator unknown_0_;
    SafeAllocator subBGAllocator_14_;
    SafeAllocator unknown_28_;
    SafeAllocator spriteAllocator_3c_;
    SafeAllocator subSpriteAllocator_50_;
    SafeAllocator unknown_64_;
    SafeAllocator workAllocator_78_;
    SafeAllocator accoladeTableAllocator_8c_;
    Struct_01ff8b48_13 unknown_a0_;
    char* unknown_b8_;
    char unknown_bc_[0x14];
    Struct_ov003_021594c4 unknown_d0_[3];
    Struct_02081870_2 unknown_130_;
    Struct_ov006_02158478 unknown_1ec_[6];
    void* unknown_72c_;
    void* unknown_730_;
    void* unknown_734_;
    void* unknown_738_;
    void* unknown_73c_;
    void* unknown_740_;
    unsigned char unknown_744_[8];
    unsigned char entryCount_74c_;
    Struct_ov009_02186e00_2 unknown_750_;
    Object3D obj3D_790_;
    char camera_83c_[0x2c8];
    void* pSelectionScript_b04_;
    void* pAccoladeDisplay_b08_;
    void* pDisplayEntry_b0c_;
    signed char state_b10_;
    unsigned char step_b11_;
    unsigned char loadStep_b12_;
    unsigned char unknown_b13_;
    short commentId_b14_;
    short commentFileId_b16_;
    int flags_b18_;
    int unknown_b1c_;
    int loadTaskId_b20_;
    int isSubScreenOnly_b24_;
    unsigned char listId_b28_;
    unsigned char firstVisibleIndex_b29_;
    unsigned char isHostDisconnectHandled_b2a_;
    int unknown_b2c_;
    const void* unknown_b30_;
    void* pRecordsSummary_b34_;
    void* unknown_b38_;
    void* pAccoladeNames_b3c_;
    Struct_01ff8b48_26 unknown_b40_[2];
};

// USA: UpdateBattleRecordsModelRotation_ov008_02186e4c
extern "C" ARM void UpdateBattleRecordsModelRotation_ov008_02186e4c(Struct_ov008_021842a0_2* battleRecords, unsigned int tickCount)
{
    int flags = battleRecords->flags_b18_;
    if (flags & 0x40)
    {
        Vector3fix rotation = battleRecords->obj3D_790_.rotation_;
        int isFacingFront = 0;
        int angle = rotation.y;
        int angleToFront = fix32ReduceAngle0To2Pi(0x5ccc - rotation.y);
        if (angleToFront >= 0 && angleToFront < 0x3244)
        {
            angle = rotation.y + angleToFront / 12;
            for (unsigned int i = 0; i < tickCount - 1; i++)
                angle += fix32ReduceAngle0To2Pi(0x5ccc - angle) / 12;
        }
        else if (angleToFront >= 0x3244 && angleToFront < 0x6488)
        {
            angle = rotation.y - (0x6488 - angleToFront) / 12;
            for (unsigned int i = 0; i < tickCount - 1; i++)
                angle -= (0x6488 - fix32ReduceAngle0To2Pi(0x5ccc - angle)) / 12;
        }
        rotation.y = fix32ReduceAngle0To2Pi(angle);
        battleRecords->obj3D_790_.rotation_ = rotation;
        int remainingAngle = fix32ReduceAngle0To2Pi(0x5ccc - rotation.y);
        int angleDistance = remainingAngle < 0 ? -remainingAngle : remainingAngle;
        if (angleDistance < 0x28)
        {
            isFacingFront = 1;
        }
        else
        {
            angleDistance = 0x6488 - remainingAngle;
            if (angleDistance < 0)
                angleDistance = -angleDistance;
            if (angleDistance < 0x28)
                isFacingFront = 1;
        }
        if (isFacingFront)
        {
            rotation.y = fix32ReduceAngle0To2Pi(0x5ccc);
            battleRecords->obj3D_790_.rotation_ = rotation;
            battleRecords->flags_b18_ &= ~0x40;
        }
    }
    else if (flags & 0x20)
    {
        int isLHeld = 0;
        int isRHeld = 0;
        if (g_keyManager.TestKeysHeld(0x200))
            isLHeld = 1;
        if (g_keyManager.TestKeysHeld(0x100))
            isRHeld = 1;
        if (isLHeld && isRHeld)
        {
            battleRecords->flags_b18_ |= 0x40;
            return;
        }
        if (!isLHeld && !isRHeld)
            return;
        Vector3fix newRotation = battleRecords->obj3D_790_.rotation_;
        if (isLHeld)
            newRotation.y += (int)(4096.0f * (0.08f * tickCount));
        if (isRHeld)
            newRotation.y -= (int)(4096.0f * (0.08f * tickCount));
        newRotation.y = fix32ReduceAngle0To2Pi(newRotation.y);
        battleRecords->obj3D_790_.rotation_ = newRotation;
    }
}
