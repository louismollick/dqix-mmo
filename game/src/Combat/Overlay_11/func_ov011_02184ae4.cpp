#if defined(jpn)
#define R(j,u) (j)
#define func_ov024_021f6f10 func_ov024_021f5c80
#define data_ov023_021ff5b4 data_ov023_021fe83c
#define func_ov023_021fc518 func_ov023_021fb810
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

extern "C" int GetMessageWindow_020421a0();
extern "C" int GetMessageChoice_020457e0(char* window);
extern "C" void* StartMenuCallback_ov011_02184a40(void* menu, unsigned int callbackIndex);

struct Struct_ov011_02184ae4 {
    char unknown_0_[0xc0];
    unsigned short firstChoiceCallbackIndex_c0_;
    unsigned short secondChoiceCallbackIndex_c2_;
    unsigned short firstChoiceScriptEntryId_c4_;
    unsigned short secondChoiceScriptEntryId_c6_;
};

#define SUB(o) ((struct Struct_ov011_02184ae4*)((char*)(o) + 0x100))

// USA: RunMenuMessageChoice_ov011_02184ae4
extern "C" ARM void RunMenuMessageChoice_ov011_02184ae4(void* menu) {
    if (SUB(menu)->firstChoiceScriptEntryId_c4_ == 0 && SUB(menu)->secondChoiceScriptEntryId_c6_ == 0 && SUB(menu)->firstChoiceCallbackIndex_c0_ == 0 && SUB(menu)->secondChoiceCallbackIndex_c2_ == 0) return;

    char* messageWindow = (char*)GetMessageWindow_020421a0();
    if (*(int*)(messageWindow + R(0x868, 0x998)) != 0) return;

    int choice = GetMessageChoice_020457e0(messageWindow);
    switch (choice) {
    case 0: {
        unsigned short scriptEntryId = SUB(menu)->firstChoiceScriptEntryId_c4_;
        if (scriptEntryId != 0) {
            *(unsigned int*)((char*)menu + 0x10c) = scriptEntryId;
            SUB(menu)->firstChoiceScriptEntryId_c4_ = 0;
            SUB(menu)->secondChoiceScriptEntryId_c6_ = 0;
        }
        if (SUB(menu)->firstChoiceCallbackIndex_c0_ == 0) return;
        StartMenuCallback_ov011_02184a40(menu, SUB(menu)->firstChoiceCallbackIndex_c0_);
        SUB(menu)->firstChoiceCallbackIndex_c0_ = 0;
        SUB(menu)->secondChoiceCallbackIndex_c2_ = 0;
        return;
    }
    case 1: {
        unsigned short scriptEntryId = SUB(menu)->secondChoiceScriptEntryId_c6_;
        if (scriptEntryId != 0) {
            *(unsigned int*)((char*)menu + 0x10c) = scriptEntryId;
            SUB(menu)->firstChoiceScriptEntryId_c4_ = 0;
            SUB(menu)->secondChoiceScriptEntryId_c6_ = 0;
        }
        if (SUB(menu)->secondChoiceCallbackIndex_c2_ == 0) return;
        StartMenuCallback_ov011_02184a40(menu, SUB(menu)->secondChoiceCallbackIndex_c2_);
        SUB(menu)->firstChoiceCallbackIndex_c0_ = 0;
        SUB(menu)->secondChoiceCallbackIndex_c2_ = 0;
        return;
    }
    }
}
