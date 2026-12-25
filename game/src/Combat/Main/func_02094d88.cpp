#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


struct Struct_0201c1c8 {
    int unknown_0_;
    union {
        int unknown_0_;
        float unknown1_0_;
    } unknown_4_;
};

extern "C" void* func_0205ec34(void);

struct FlagManager_0205faf4_3 {
    unsigned char unknown_0_[0x2CC];
    unsigned char questStates_2cc_[1];
};
extern "C" int GetQuestState_0206e120(struct FlagManager_0205faf4_3* flagManager, int questId);

extern "C" void ParseConditionsAndActions_0205ec70(SafeAllocator* allocator, int parameterCount, struct Struct_0201c1c8* parameters, void* outConditions, void* outActions);

struct Struct_02109418 { unsigned char unknown_0_[0xa0]; void* pQuestRecords_a0_; };
struct Struct_02094d88 {
    unsigned short unknown_0_;
    unsigned short unknown_2_0_ : 9;
    unsigned short unknown_3_1_  : 1;
    unsigned short unknown_3_2_ : 1;
    unsigned short unknown_3_3_ : 1;
    unsigned short unknown_3_4_ : 1;
    unsigned short unknown_3_5_ : 1;
    unsigned short unknown_3_6_  : 2;
    unsigned int   unknown_4_0_ : 8;
    unsigned int   unknown_5_0_ : 6;
    unsigned int   unknown_5_6_ : 5;
    unsigned int   unknown_6_3_   : 13;
    int unknown_8_;
    void* pNext_c_;
};
extern "C" void AddQuestRecord_020958fc(struct Struct_02109418* questManager, struct Struct_02094d88* record);

struct Struct_02109404_2 {
    unsigned char unknown_0_;
    unsigned char unknown_1_[2];
    unsigned char unknown_3_;
    unsigned char unknown_4_;
    unsigned char unknown_5_[3];
    unsigned short unknown_8_;
    unsigned char unknown_a_[2];
    SafeAllocator* pAllocator_c_;
};
extern Struct_02109404_2 data_02109404;
extern Struct_02109418 data_02109418;

// USA: func_02094d88
extern "C" ARM int func_02094d88(struct Struct_0201c1c8* arg0, int arg1) {
    int var0 = ((Script::Parameter*)&arg0[0])->ToInt();
    int var1 = ((Script::Parameter*)&arg0[1])->ToInt();
    if (var1 == data_02109404.unknown_8_) {
        goto tail;
    }
    if (data_02109404.unknown_8_ < 0xC3B5) {
        goto early;
    }
    if (data_02109404.unknown_8_ > 0xC3B5 + 0x130) {
        goto early;
    }
    if (var1 == 0xC3B5) {
        goto tail;
    }
    return 0;
early:
    return 1;
tail:
    int var2 = ((Script::Parameter*)&arg0[2])->ToInt();
    int var3 = ((Script::Parameter*)&arg0[3])->ToInt();
    int var4 = ((Script::Parameter*)&arg0[4])->ToInt();
    if (var3 * 100 + var4 > data_02109404.unknown_3_ * 100 + data_02109404.unknown_4_) {
        return 0;
    }
    int var5 = ((Script::Parameter*)&arg0[5])->ToInt();
    void* var6 = func_0205ec34();
    int var7 = ((Script::Parameter*)&arg0[6])->ToInt();
    if (var7 >= 0) {
        int var8 = (GetQuestState_0206e120((struct FlagManager_0205faf4_3*)var6, var7) == 3);
        if (var8 == 0) {
            return 0;
        }
    }

    struct Struct_02094d88* var9 = (struct Struct_02094d88*)data_02109404.pAllocator_c_->Allocate(0x10);
    var9->unknown_0_ = var1;
    var9->unknown_2_0_ = var0;
    var9->unknown_4_0_ = var2;
    var9->unknown_5_0_ = var3;
    var9->unknown_5_6_ = var4;
    var9->unknown_3_1_ = var5;

    int var10 = ((Script::Parameter*)&arg0[7])->ToInt();
    var9->unknown_3_3_ = var10;
    int var11 = ((Script::Parameter*)&arg0[8])->ToInt();
    var9->unknown_3_2_ = var11;
    int var12 = ((Script::Parameter*)&arg0[9])->ToInt();
    var9->unknown_3_4_ = var12;
    int var13 = ((Script::Parameter*)&arg0[10])->ToInt();
    var9->unknown_3_5_ = var13;

    var9->unknown_8_ = 0;
    var9->pNext_c_ = 0;

    int var14 = 0;
    ParseConditionsAndActions_0205ec70(data_02109404.pAllocator_c_, arg1 - 0xb, &arg0[11], &var9->unknown_8_, &var14);

    AddQuestRecord_020958fc(&data_02109418, var9);
    return 1;
}
