#include <globaldefs.h>

extern "C" short func_ov004_02166684(int arg0);

struct Struct_ov004_021666bc {
    short questNumber_0_;
    unsigned short unknown_2_0_ : 2;
    unsigned short isExtraQuest_2_2_ : 1;
    unsigned short unknown_2_3_ : 13;
    char unknown_4_[4];
    struct Struct_ov004_021666bc* pNext_8_;
};
extern struct Struct_ov004_021666bc* gQuestList_ov004_0217101c;

#if defined(jpn)
enum { Enum_ov004_021666bc_0 = 1 };
#else
enum { Enum_ov004_021666bc_0 = 0 };
#endif

// USA: GetSelectedQuestNumber_ov004_021666bc
#pragma optimize_for_size off
extern "C" ARM short GetSelectedQuestNumber_ov004_021666bc(int menu, char* isExtraQuest) {
    short stepsLeft = func_ov004_02166684(menu);
    struct Struct_ov004_021666bc* quest = (&gQuestList_ov004_0217101c)[Enum_ov004_021666bc_0]->pNext_8_;
    *isExtraQuest = 0;
    while (quest != 0 && stepsLeft != 0) {
        stepsLeft--;
        quest = quest->pNext_8_;
    }
    if (quest != 0) {
        *isExtraQuest = quest->isExtraQuest_2_2_ != 0;
        return quest->questNumber_0_;
    } else {
        return -1;
    }
}
