#include <globaldefs.h>

#include "Combat/WorkRecord.h"
#include "Combat/NodeLookup.h"

#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"
#include "GameState/GameState.h"

struct Struct_0201c1c8;

struct Struct_0201d530;
struct Vector3i;

struct Struct_0205faf4;

struct Struct_02108cec_3 {
    unsigned char storySubStep_0_;
    unsigned char storyStep_1_;
    unsigned char storyChapter_2_;
    unsigned char unknown_3_;
    unsigned short unknown_4_;
    unsigned short unknown_6_;
    unsigned short unknown_8_;
    unsigned short placementCount_a_;
    unsigned short zoneId_c_;
    unsigned short unknown_e_;
    void* pPlacementList_10_;
    void* pAllocator_14_;
};
extern struct Struct_02108cec_3 gNPCPlacementParseState_02108cec;

// USA: func_0206c2c0
extern "C" ARM int func_0206c2c0(void* arg0, int arg1) {
    struct NPCPlacement_0206bf2c* var0;
    struct Struct_0201d530* var1;
    int var2;
    int var3;
    int var4;
    int var5;
    int var6;
    int var7;
    int var8;
    int var9;
    int var10;
    int var11;
    int var12;
    int var13;

    gNPCPlacementParseState_02108cec.placementCount_a_ = gNPCPlacementParseState_02108cec.placementCount_a_ + 1;

    var2 = ((Script::Parameter*)((struct Struct_0201c1c8*)arg0))->ToInt();
    var3 = ((Script::Parameter*)((struct Struct_0201c1c8*)((char*)arg0 + 8)))->ToInt();
    var4 = ((Script::Parameter*)((struct Struct_0201c1c8*)((char*)arg0 + 0x10)))->ToInt();
    var5 = ((Script::Parameter*)((struct Struct_0201c1c8*)((char*)arg0 + 0x18)))->ToInt();
    var6 = ((Script::Parameter*)((struct Struct_0201c1c8*)((char*)arg0 + 0x20)))->ToInt();
    var7 = ((Script::Parameter*)((struct Struct_0201c1c8*)((char*)arg0 + 0x28)))->ToInt();

    var13 = var5 * 1000 + var6 * 10 + var7;
    var11 = gNPCPlacementParseState_02108cec.storySubStep_0_ + (gNPCPlacementParseState_02108cec.storyChapter_2_ * 1000 + gNPCPlacementParseState_02108cec.storyStep_1_ * 10);
    var12 = var2 * 1000 + var3 * 10 + var4;
    if (var11 < var12 || var13 < var11) {
        return 1;
    }

    var8 = ((Script::Parameter*)((struct Struct_0201c1c8*)((char*)arg0 + 0x30)))->ToInt();

    {
        struct Struct_0205faf4* var14 = (Struct_0205faf4*)GameState::GetInstance();
        if (var8 == 1) {
            if (((GameState*)var14)->IsMorningDayOrEvening()) return 1;
        } else if (var8 == 0) {
            if (!((GameState*)var14)->IsMorningDayOrEvening()) return 1;
        }
    }

    var9 = ((Script::Parameter*)((struct Struct_0201c1c8*)((char*)arg0 + 0x38)))->ToInt();
    var10 = ((Script::Parameter*)((struct Struct_0201c1c8*)((char*)arg0 + 0x40)))->ToInt();

    if (var9 != gNPCPlacementParseState_02108cec.zoneId_c_) {
        RemoveNPCPlacement_0206dd68(gNPCPlacementParseState_02108cec.pPlacementList_10_, var10);
        return 1;
    }

    var0 = (struct NPCPlacement_0206bf2c*)((SafeAllocator*)gNPCPlacementParseState_02108cec.pAllocator_14_)->Allocate(0x78);
    if (var0 == 0) return 0;

    InitNPCPlacement_0206bf2c(var0);

    var0->startStoryChapter_4_ = var2;
    var0->startStoryStep_5_ = var3;
    var0->startStorySubStep_6_ = var4;
    var0->endStoryChapter_7_ = var5;
    var0->endStoryStep_8_ = var6;
    var0->endStorySubStep_9_ = var7;
    var0->timeOfDayCondition_a_0_ = var8;
    var0->zoneId_2_ = var9;
    var0->npcId_0_ = var10;

    if (arg1 < 10) {
        RemoveNPCPlacement_0206dd68(gNPCPlacementParseState_02108cec.pPlacementList_10_, var10);
        return 1;
    }

    var1 = (Struct_0201d530*)((Script::Parameter*)((struct Struct_0201d530*)((char*)arg0 + 0x48)))->ToVec3fix((Vector3i*)var0->position_10_);
    var0->angle_1c_ = (unsigned short)(int)(4096.0f * ((Script::Parameter*)var1)->ToFloat());

    if (arg1 > 13) {
        var0->animationIndex_1e_ = (unsigned char)((Script::Parameter*)((struct Struct_0201c1c8*)((char*)var1 + 8)))->ToInt();
    }

    var0->scriptOrder_44_ = gNPCPlacementParseState_02108cec.placementCount_a_;
    AddNPCPlacement_0206db48(gNPCPlacementParseState_02108cec.pPlacementList_10_, var0);
    return 1;
}
