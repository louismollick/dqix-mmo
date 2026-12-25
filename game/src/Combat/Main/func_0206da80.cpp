#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_02108cec_7 {
    unsigned char storySubStep_0_;
    unsigned char storyStep_1_;
    unsigned char storyChapter_2_;
    unsigned char unknown_3_;
    short questStoryPlacementQuestId_4_;
    short npcId_6_;
    short questPlacementQuestId_8_;
    short placementCount_a_;
    short zoneId_c_;
    short unknown_e_;
    void* pPlacementList_10_;
    void* pAllocator_14_;
};
extern struct Struct_02108cec_7 gNPCPlacementParseState_02108cec;

struct Struct_0201f040;
struct Struct_0201f040_2;
struct Struct_02013fb4;
struct Struct_0201f040_3;
extern int gNPCPlacementOpcodes_020f0994;

// USA: ParseNPCPlacementFile_0206da80
extern "C" ARM int ParseNPCPlacementFile_0206da80(int* placementList, unsigned char arg1, unsigned char arg2, unsigned char arg3, int arg4, int arg5, struct Struct_02013fb4* arg6, int arg7) {
    char var0[0x430];
    if (gNPCPlacementParseState_02108cec.pPlacementList_10_ != 0) {
        *placementList = 0;
        gNPCPlacementParseState_02108cec.placementCount_a_ = 0;
        gNPCPlacementParseState_02108cec.questPlacementQuestId_8_ = -1;
        gNPCPlacementParseState_02108cec.questStoryPlacementQuestId_4_ = -1;
        gNPCPlacementParseState_02108cec.npcId_6_ = -1;
    }
    *placementList = 0;
    gNPCPlacementParseState_02108cec.storyChapter_2_ = arg1;
    gNPCPlacementParseState_02108cec.storyStep_1_ = arg2;
    gNPCPlacementParseState_02108cec.storySubStep_0_ = arg3;
    gNPCPlacementParseState_02108cec.zoneId_c_ = arg4;
    gNPCPlacementParseState_02108cec.pPlacementList_10_ = placementList;
    gNPCPlacementParseState_02108cec.pAllocator_14_ = (void*)arg5;
    ((Script*)((struct Struct_0201f040*)var0))->Initialize();
    ((Script*)((struct Struct_0201f040*)var0))->SetOpcodeLookup((Script::OpcodeLookupEntry*)&gNPCPlacementOpcodes_020f0994);
    ((Script*)((struct Struct_0201f040_2*)var0))->Load(arg6, arg7);
    ((Script*)((struct Struct_0201f040_3*)var0))->Execute();
    return 1;
}
