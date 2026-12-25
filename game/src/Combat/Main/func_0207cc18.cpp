#include <globaldefs.h>

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


struct Struct_0207cc18 { char unknown_0_[0x8c]; unsigned char flags_8c_[1]; };
struct Struct_0207cc18_2 {
    char unknown_0_[8];
    unsigned int category_8_0_:4, unknown_8_4_:28;
    unsigned int unknown_c_0_:12, obtainedFlagNumber_d_4_:11, unknown_e_7_:9;
};
struct Struct_0206e424_4;
struct Struct_0207cc18_3;
struct Struct_0207cc18_4 { char unknown_0_[0xb0]; };
static inline int inline_0207cc18(unsigned char arg0) { return arg0 <= 7; }
static inline int inline_0207cc18_2(unsigned char arg0) { return arg0 >= 8 && arg0 <= 9; }
extern "C" Struct_0207cc18* func_0205ec34(void*);
extern "C" int func_0206dfb0(int, unsigned char*, int);
extern "C" void SetFlag_0206df6c(void*, unsigned char*, int, int);
extern "C" int GetBattleRecords_020ac4c0(void*);
extern "C" void AddWardrobeCount_020a04c8(Struct_0206e424_4*, unsigned int);
extern "C" void func_020a0494(Struct_0207cc18_3*, unsigned int);
extern "C" int SetBattleRecords_020ac494(void*);
// USA: RecordObtainedItem_0207cc18
extern "C" ARM void RecordObtainedItem_0207cc18(void* itemContext, Struct_0207cc18_2* item) {
    if (item) {
        Struct_0207cc18* flagManager = func_0205ec34(itemContext);
        int obtainedFlagNumber = (unsigned short)item->obtainedFlagNumber_d_4_;
        if (obtainedFlagNumber > 0) {
            int flagIndex = obtainedFlagNumber + 0xc76;
            if (!func_0206dfb0((int)flagManager, flagManager->flags_8c_, flagIndex)) {
                SetFlag_0206df6c(flagManager, flagManager->flags_8c_, flagIndex, 1);
                Struct_0207cc18_4 records;
                GetBattleRecords_020ac4c0(&records);
                unsigned char category = item->category_8_0_;
                if (inline_0207cc18(category))
                    AddWardrobeCount_020a04c8((Struct_0206e424_4*)&records, 1);
                else if (inline_0207cc18_2(category))
                    func_020a0494((Struct_0207cc18_3*)&records, 1);
                SetBattleRecords_020ac494(&records);
            }
        }
    }
}
