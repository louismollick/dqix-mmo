#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov003_021672e4_96 = 0x30 };
#else
enum { Enum_ov003_021672e4_96 = 0x60 };
#endif


extern "C" unsigned short GetSubBGVRAMBanks(void);
extern "C" unsigned short GetSubObjVRAMBanks(void);

struct BGControlSave_02074b64;
extern "C" void SaveSubBGControl_02074b64(struct BGControlSave_02074b64* save);

struct Struct_ov003_021672e4 {
    int unknown_0_;
    int pAllocators_4_;
    int pBGLayers_8_;
    int pTextWindows_c_;
    int pMenuLayout_10_;
    int savedSubBGVRAMBanks_14_;
    int savedSubObjVRAMBanks_18_;
    char unknown_1c_[Enum_ov003_021672e4_96 - 0x1c];
    int savedSubScreenLayers_60_;
    int loadTaskId_64_;
    int scrollX_68_;
    int scrollY_6c_;
    int drawMethodIndex_70_;
    unsigned char unknown_74_;
    unsigned char unknown_75_;
    unsigned char pattyMemberId_76_;
};

// USA: func_ov003_021672e4
extern "C" ARM void func_ov003_021672e4(struct Struct_ov003_021672e4* arg0, int arg1, int arg2) {
    arg0->unknown_0_ = 0;
    arg0->pAllocators_4_ = 0;
    arg0->pBGLayers_8_ = 0;
    arg0->pTextWindows_c_ = 0;
    arg0->pMenuLayout_10_ = 0;
    arg0->savedSubBGVRAMBanks_14_ = GetSubBGVRAMBanks();
    arg0->savedSubObjVRAMBanks_18_ = GetSubObjVRAMBanks();
    *((unsigned char*)arg0 + 0x2c) = 0;
    *((unsigned char*)arg0 + 0x2d) = 0;
    SaveSubBGControl_02074b64((struct BGControlSave_02074b64*)((char*)arg0 + 0x1c));
    arg0->savedSubScreenLayers_60_ = (*(volatile unsigned int*)0x4001000 & 0x1f00) >> 8;
    arg0->loadTaskId_64_ = -1;
    arg0->scrollX_68_ = arg0->scrollY_6c_ = 0;
    arg0->drawMethodIndex_70_ = arg1;
    arg0->unknown_74_ = 0;
    arg0->unknown_75_ = 0;
    arg0->pattyMemberId_76_ = (unsigned char)arg2;
}
