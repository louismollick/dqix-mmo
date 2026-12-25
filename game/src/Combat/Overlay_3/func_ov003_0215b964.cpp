#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/CharacterCreationUI.h"
#include "std_library_functions.h"
#include "Resource/GameStrings.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct MessageWindow_020465c0 { void* unknown_0_; };
struct Struct_ov003_0215b964 { unsigned int statusFlags_0_; unsigned short currHP_4_; };
struct Struct_ov003_0215b964_2 {
    unsigned char unknown_0_[4];
    short memberIndex_4_;
    unsigned char unknown_6_[0x12a];
    Struct_ov003_0215b964* pStatus_130_;
    BaseCombatStats* pBaseStats_134_;
};
struct Struct_ov003_0215b964_3 {
    unsigned char unknown_0_[0x16c];
    unsigned short levels_16c_[13];
#if defined(jpn)
    unsigned char unknown_186_[0x8b8 - 0x186];
#else
    unsigned char unknown1_186_[0x950 - 0x186];
#endif
    int vocation_950_;
};
struct Struct_ov003_0215b964_4 {
    char unknown_0_[0x8e0];
    char entryText_8e0_[0x40];
    char entryFormat_920_[0x40];
};
struct Struct_ov003_0215b964_5 {
    unsigned char unknown_0_[0x64];
    Struct_0201099c_3 stringList_64_;
#if defined(jpn)
    unsigned char unknown1_6c_[0x585 - 0x64 - sizeof(Struct_0201099c_3)];
#else
    unsigned char unknown_6c_[0x10];
    Struct_ov003_0215b964_4* pTextBuffer_7c_;
    unsigned char unknown_80_[0x505];
#endif
    signed char memberCursor_585_;
    unsigned char unknown_586_[0xa];
    unsigned char memberCount_590_;
    unsigned char partyOrder_591_[1];
};
extern "C" int GetMessageWindow_020421a0();
extern "C" int func_02053c6c(unsigned char*);
#if defined(jpn)
extern "C" int func_02042638(char*, int, int);
#else
extern "C" int func_02041fac(char*, int, int);
#endif
extern "C" int AppendFrameTag_02041c08(char*, int, int, int, int, int);
extern "C" int AppendCursorTag_02041ea4(char*, int);
extern "C" int AppendTextColorTag_02041e70(char*, int);
extern "C" int AppendPositionTag_02041a90(char*, int, int);
extern "C" int AppendXPositionTag_02041a28(char*, int);
extern "C" int AppendText_02042058(char*, const char*);
extern "C" int AppendMenuEntry_02041b70(char*, int, const char*);
extern "C" void InitPartyMemberNoun_020e4bf4(void*, int);
extern "C" void ClearMessageParams_02046380(void*);
extern "C" void func_02046608(void*, int, void*, void*, int, int, unsigned char);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0*, int, int);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char*, int, unsigned char);
extern "C" void SetMessageNumberAlignment_020465d8(unsigned char*, int, unsigned char);

#if defined(jpn)
extern const char gMenuEntrySeparatorText_ov003_0217fe7f[];
extern "C" void __clear(void*, int);
extern "C" void func_020474a8(void*, int, char*, char*);
#endif

// JPN: BuildChurchMemberListText_ov003_0215b964 (0215cd60)
// USA: BuildChurchMemberListText_ov003_0215b964
extern "C" ARM void BuildChurchMemberListText_ov003_0215b964(Struct_ov003_0215b964_5* church, char* buffer, int hasFrame) {
#if !defined(jpn)
    Struct_ov003_0215b964_4* textBuffer;
#endif
    if (!buffer) return;
    MessageWindow_020465c0* messageWindow = (MessageWindow_020465c0*)GetMessageWindow_020421a0();
    int cursorIndex = church->memberCursor_585_;
#if !defined(jpn)
    textBuffer = church->pTextBuffer_7c_;
#endif
    if (cursorIndex == -1) {
#if defined(jpn)
        func_02042638(buffer, ((int)((StringList*)(&church->stringList_64_))->GetString(10)), 14);
#else
        func_02041fac(buffer, ((int)((StringList*)(&church->stringList_64_))->GetString(10)), 14);
#endif
    } else {
#if defined(jpn)
        func_02042638(buffer, ((int)((StringList*)(&church->stringList_64_))->GetString(11)), 14);
#else
        func_02041fac(buffer, ((int)((StringList*)(&church->stringList_64_))->GetString(11)), 14);
#endif
        if (hasFrame) AppendFrameTag_02041c08(buffer, cursorIndex, 8, 5, 5, 5);
        AppendCursorTag_02041ea4(buffer, cursorIndex);
    }
    GameState* gameState = GameState::GetInstance();
    for (int i = 0; i < church->memberCount_590_; ++i) {
        Struct_ov003_0215b964_2* member = (Struct_ov003_0215b964_2*)GetPartyMemberBaseByIndex_0200ff1c(gameState, church->partyOrder_591_[i]);
        Struct_ov003_0215b964_3* memberData = (Struct_ov003_0215b964_3*)func_02053c6c((unsigned char*)member);
        float hpRatio;
        int maxHP;
        Struct_ov003_0215b964* status = member->pStatus_130_;
        unsigned int statusFlags = status->statusFlags_0_;
        maxHP = member->pBaseStats_134_->primaryStats.maxHP;
        if (0.0f == (float)maxHP) hpRatio = 0.0f;
        else {
            float currHP = (float)(int)status->currHP_4_;
            hpRatio = currHP / (float)maxHP;
        }
        if (statusFlags & 1) AppendTextColorTag_02041e70(buffer, 9);
        else if (hpRatio <= 0.08f) AppendTextColorTag_02041e70(buffer, 11);
        else if (hpRatio <= 0.25f) AppendTextColorTag_02041e70(buffer, 13);
        else AppendTextColorTag_02041e70(buffer, 15);
#if defined(jpn)
        AppendXPositionTag_02041a28(buffer, 12);
#else
        AppendPositionTag_02041a90(buffer, 12, i * 14 + 20);
#endif
        const char* name;
        if (cursorIndex == -1) {
            name = member->pBaseStats_134_->unk;
            AppendText_02042058(buffer, name);
        } else {
            name = member->pBaseStats_134_->unk;
            AppendMenuEntry_02041b70(buffer, i, name);
        }
#if defined(jpn)
        if (member->pStatus_130_->statusFlags_0_ & 1)
            AppendText_02042058(buffer, ((const char*)(((int)((StringList*)(&church->stringList_64_))->GetString(13)))));
        else if (statusFlags & 2)
            AppendText_02042058(buffer, ((const char*)(((int)((StringList*)(&church->stringList_64_))->GetString(14)))));
        else if (statusFlags & 4)
            AppendText_02042058(buffer, ((const char*)(((int)((StringList*)(&church->stringList_64_))->GetString(15)))));
        if (!(member->pStatus_130_->statusFlags_0_ & 1) && !(statusFlags & 6)) {
            ClearMessageParams_02046380(messageWindow);
            SetMessageNumber_020465c0(messageWindow, 0, memberData->levels_16c_[memberData->vocation_950_]);
            SetMessageNumberWidth_020465f0(((unsigned char*)(messageWindow)), 0, 2);
            SetMessageNumberAlignment_020465d8(((unsigned char*)(messageWindow)), 0, 1);
            char var13[0x40];
            __clear(var13, sizeof(var13));
            func_020474a8(messageWindow, 10, ((char*)(((int)((StringList*)(&church->stringList_64_))->GetString(12)))), var13);
            AppendText_02042058(buffer, var13);
        }
        if (i != church->memberCount_590_ - 1) AppendText_02042058(buffer, gMenuEntrySeparatorText_ov003_0217fe7f);
#else
        memset(textBuffer->entryText_8e0_, 0, 0x40);
        memset(textBuffer->entryFormat_920_, 0, 0x40);
        AppendXPositionTag_02041a28(textBuffer->entryFormat_920_, 0x40);
        if (member->pStatus_130_->statusFlags_0_ & 1)
            AppendText_02042058(textBuffer->entryFormat_920_, (const char*)((int)((StringList*)(&church->stringList_64_))->GetString(13)));
        else if (statusFlags & 2)
            AppendText_02042058(textBuffer->entryFormat_920_, (const char*)((int)((StringList*)(&church->stringList_64_))->GetString(14)));
        else if (statusFlags & 4)
            AppendText_02042058(textBuffer->entryFormat_920_, (const char*)((int)((StringList*)(&church->stringList_64_))->GetString(15)));
        unsigned int memberNoun[3];
        InitPartyMemberNoun_020e4bf4(memberNoun, member->memberIndex_4_);
        ClearMessageParams_02046380(messageWindow);
        messageWindow->unknown_0_ = memberNoun;
        func_02046608(messageWindow, 10, textBuffer->entryFormat_920_, textBuffer->entryText_8e0_, 0x100, 0, 0);
        AppendText_02042058(buffer, textBuffer->entryText_8e0_);
        if (!(member->pStatus_130_->statusFlags_0_ & 1) && !(statusFlags & 6)) {
            ClearMessageParams_02046380(messageWindow);
            SetMessageNumber_020465c0(messageWindow, 0, memberData->levels_16c_[memberData->vocation_950_]);
            SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 0, 2);
            SetMessageNumberAlignment_020465d8((unsigned char*)messageWindow, 0, 1);
            memset(textBuffer->entryText_8e0_, 0, 0x40);
            memset(textBuffer->entryFormat_920_, 0, 0x40);
            AppendXPositionTag_02041a28(textBuffer->entryFormat_920_, 0x40);
            AppendText_02042058(textBuffer->entryFormat_920_, (const char*)((int)GetGameString((eGameString)(0x3f3))));
            AppendText_02042058(textBuffer->entryFormat_920_, (const char*)((int)((StringList*)(&church->stringList_64_))->GetString(12)));
            func_02046608(messageWindow, 10, textBuffer->entryFormat_920_, textBuffer->entryText_8e0_, 0x100, 0, 0);
            AppendText_02042058(buffer, textBuffer->entryText_8e0_);
        }
#endif
    }
}
