#include <globaldefs.h>
#include "Resource/StringList.h"

struct Struct_0201099c_3;
extern "C" void InitNoun_020e46c4(void* noun);
extern "C" void InitPartyMemberNoun_020e4bf4(void* noun, int partyMemberIndex);
extern "C" void* GetMessageWindow_020421a0(void);
extern "C" void ClearMessageParams_02046380(void* window);
extern "C" void func_02046608(void* arg0, int arg1, int arg2, void* arg3, int arg4, int arg5, unsigned char arg6);

struct Struct_ov000_02171a74 {
    char unknown_0_[4];
    void* pStringList_4_;
    char unknown_8_[0x28 - 8];
    int statusFlags_28_;
    char unknown_2c_[0x4c - 0x2c];
    int memberIndex_4c_;
};

// USA: PickIncapacitatedPanelStatusText_ov000_02171a74
extern "C" ARM int PickIncapacitatedPanelStatusText_ov000_02171a74(struct Struct_ov000_02171a74* panel
#if !defined(jpn)
    , int statusText
#endif
) {
#if !defined(jpn)
    if (panel->pStringList_4_ == 0) {
        return -1;
    }
#endif
    int statusFlags = panel->statusFlags_28_;
    int statusStringIndex = -1;
    if (statusFlags & 1) {
        statusStringIndex = 4;
    } else if (statusFlags & 8) {
        statusStringIndex = 2;
    } else if (statusFlags & 0x10) {
        statusStringIndex = 3;
    } else if (statusFlags & 0x80000) {
        statusStringIndex = 0x26;
    }
#if !defined(jpn)
    if (statusStringIndex < 0) {
        goto end;
    }
    {
        int statusString = ((int)((StringList*)((struct Struct_0201099c_3*)panel->pStringList_4_))->GetString(statusStringIndex));
        if (statusString == 0) {
            goto end;
        }
        char noun[0xc];
        InitNoun_020e46c4(noun);
        InitPartyMemberNoun_020e4bf4(noun, panel->memberIndex_4c_);
        void* messageWindow = GetMessageWindow_020421a0();
        ClearMessageParams_02046380(messageWindow);
        *(void**)messageWindow = noun;
        func_02046608(messageWindow, 0xa, statusString, (void*)statusText, 0x100, 0, 0);
    }
end:
#endif
    return statusStringIndex;
}
