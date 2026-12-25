#include <globaldefs.h>

#include "Combat/WorkRecord.h"
#include "Combat/NodeLookup.h"
#include "Memory/SafeAllocator.h"
#include "GameState/GameState.h"
#include "Resource/Script.h"

struct Struct_0201c1c8;

struct Struct_0201d530;
struct Vector3i;

struct Struct_0205faf4;

struct Struct_02108cec_2 {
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
extern struct Struct_02108cec_2 gNPCPlacementParseState_02108cec;

// USA: func_0206c0f8
extern "C" ARM int func_0206c0f8(void* arg0, int arg1) {
    struct NPCPlacement_0206bf2c* var0;
    struct Struct_0201d530* var1;
    int var2;
    int var3;
    int var4;
    int var5;
    int var6;
    int var7;

    gNPCPlacementParseState_02108cec.placementCount_a_ = gNPCPlacementParseState_02108cec.placementCount_a_ + 1;

    var2 = ((Script::Parameter*)((struct Struct_0201c1c8*)arg0))->ToInt();
    if (var2 != gNPCPlacementParseState_02108cec.storyChapter_2_) return 1;
    var3 = ((Script::Parameter*)((struct Struct_0201c1c8*)((char*)arg0 + 8)))->ToInt();
    if (var3 != gNPCPlacementParseState_02108cec.storyStep_1_) return 1;
    var4 = ((Script::Parameter*)((struct Struct_0201c1c8*)((char*)arg0 + 0x10)))->ToInt();
    if (var4 != gNPCPlacementParseState_02108cec.storySubStep_0_) return 1;
    var5 = ((Script::Parameter*)((struct Struct_0201c1c8*)((char*)arg0 + 0x18)))->ToInt();

    {
        struct Struct_0205faf4* var8 = (Struct_0205faf4*)GameState::GetInstance();
        if (var5 == 1) {
            if (((GameState*)var8)->IsMorningDayOrEvening()) return 1;
        } else if (var5 == 0) {
            if (!((GameState*)var8)->IsMorningDayOrEvening()) return 1;
        }
    }

    var6 = ((Script::Parameter*)((struct Struct_0201c1c8*)((char*)arg0 + 0x20)))->ToInt();
    var7 = ((Script::Parameter*)((struct Struct_0201c1c8*)((char*)arg0 + 0x28)))->ToInt();

    if (var6 != gNPCPlacementParseState_02108cec.zoneId_c_) {
        RemoveNPCPlacement_0206dd68(gNPCPlacementParseState_02108cec.pPlacementList_10_, var7);
        return 1;
    }

    var0 = (struct NPCPlacement_0206bf2c*)((SafeAllocator*)gNPCPlacementParseState_02108cec.pAllocator_14_)->Allocate(0x78);
    if (var0 == 0) return 0;

    InitNPCPlacement_0206bf2c(var0);

    var0->startStoryChapter_4_ = var2;
    var0->startStoryStep_5_ = var3;
    var0->startStorySubStep_6_ = var4;
    var0->timeOfDayCondition_a_0_ = (unsigned char)var5;
    var0->zoneId_2_ = var6;
    var0->npcId_0_ = var7;

    if (arg1 < 7) {
        RemoveNPCPlacement_0206dd68(gNPCPlacementParseState_02108cec.pPlacementList_10_, var7);
        return 1;
    }

    var1 = (Struct_0201d530*)((Script::Parameter*)((struct Struct_0201d530*)((char*)arg0 + 0x30)))->ToVec3fix((Vector3i*)var0->position_10_);
    var0->angle_1c_ = (int)(4096.0f * ((Script::Parameter*)var1)->ToFloat());

    if (arg1 > 10) {
        var0->animationIndex_1e_ = ((Script::Parameter*)((struct Struct_0201c1c8*)((char*)var1 + 8)))->ToInt();
    }

    var0->scriptOrder_44_ = gNPCPlacementParseState_02108cec.placementCount_a_;
    AddNPCPlacement_0206db48(gNPCPlacementParseState_02108cec.pPlacementList_10_, var0);
    return 1;
}
