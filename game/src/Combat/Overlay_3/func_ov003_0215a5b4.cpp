#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov003_0215a5b4_336 = 0x144 };
enum { Enum_ov003_0215a5b4_2464 = 0x870 };
enum { Enum_ov003_0215a5b4_2400 = 0x800 };
enum { Enum_ov003_0215a5b4_2144 = 0x700 };
#else
enum { Enum_ov003_0215a5b4_336 = 0x150 };
enum { Enum_ov003_0215a5b4_2464 = 0x9a0 };
enum { Enum_ov003_0215a5b4_2400 = 0x960 };
enum { Enum_ov003_0215a5b4_2144 = 0x860 };
#endif
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Resource/StringList.h"

struct Struct_ov003_0215a5b4 {
    char unknown_0_[0x56b];
    unsigned char npcCompanionKind_56b_0_ : 4;
};

struct Struct_ov003_0215a5b4_2 {
    char unknown_0_[Enum_ov003_0215a5b4_336];
    struct Struct_ov003_0215a5b4* pPartyMemberData_150_;
};

struct Struct_ov003_0215a5b4_3 {
    char unknown_0_[Enum_ov003_0215a5b4_2464];
    int messageState_9a0_;
};

struct Struct_ov003_0215a5b4_4 {
    char unknown_0_[0x64];
    char stringList_64_[0x7c - 0x64];
    char* pTextBuffer_7c_;
    char unknown_80_[0xf4 - 0x80];
    char windowManager_f4_[0x580 - 0xf4];
    unsigned char step_580_;
    char unknown_581_[0x588 - 0x581];
    unsigned char state_588_;
};

struct Struct_0201099c_3;
struct TextWindowManager_0205d81c;

extern "C" struct Struct_ov003_0215a5b4_3* GetMessageWindow_020421a0();
extern "C" void SetTextWindowPalette_0205deb4(struct TextWindowManager_0205d81c* windowManager, int windowId, int palette);
extern "C" int AppendText_02042058(char* buffer, const char* text);
extern "C" void __clear(void* arg0, int arg1);
extern "C" unsigned char GetPartyOrder_020114ec(char* gameState, void* outPartyOrder);
extern "C" void BuildChurchNextLevelText_ov003_021592d8(struct Struct_ov003_0215a5b4_4* church, struct Struct_ov003_0215a5b4_2* partyMember, char* textBuffer);
extern "C" void StartChurchMessage_ov003_02159250(struct Struct_ov003_0215a5b4_4* church, char* text);
extern "C" void RebuildChurchWindowText_ov003_0215c01c(struct Struct_ov003_0215a5b4_4* church, int windowId, int hasCursorMark);

// USA: UpdateChurchDivination_ov003_0215a5b4
extern "C" ARM void UpdateChurchDivination_ov003_0215a5b4(struct Struct_ov003_0215a5b4_4* church) {
    struct Struct_ov003_0215a5b4_3* messageWindow = GetMessageWindow_020421a0();
    unsigned char step = church->step_580_;
    if (step == 0) {
        GameState* gameState = GameState::GetInstance();
        SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c*)church->windowManager_f4_, 0, 1);
        SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c*)church->windowManager_f4_, 1, 1);
        SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c*)church->windowManager_f4_, 2, 1);
        memset(church->pTextBuffer_7c_, 0, Enum_ov003_0215a5b4_2400);
        AppendText_02042058(church->pTextBuffer_7c_,
                             (const char*)((int)((StringList*)((struct Struct_0201099c_3*)church->stringList_64_))->GetString(0x3fc)));
        unsigned char partyOrder[4];
        char* memberTextBuffer = church->pTextBuffer_7c_ + Enum_ov003_0215a5b4_2144;
        __clear(partyOrder, sizeof(partyOrder));
        int partyCount = GetPartyOrder_020114ec((char*)gameState, partyOrder);
        for (int i = 0; i < partyCount; i++) {
            struct Struct_ov003_0215a5b4_2* partyMember =
                (struct Struct_ov003_0215a5b4_2*)GetPartyMemberBaseByIndex_0200ff1c(gameState, partyOrder[i]);
            if (partyMember == NULL) {
                continue;
            }
            int isNPCCompanion;
            if (partyMember->pPartyMemberData_150_ != NULL) {
                isNPCCompanion = partyMember->pPartyMemberData_150_->npcCompanionKind_56b_0_ != 0;
            } else {
                isNPCCompanion = 0;
            }
            if (isNPCCompanion) {
                continue;
            }
            memset(memberTextBuffer, 0, 0x80);
            BuildChurchNextLevelText_ov003_021592d8(church, partyMember, memberTextBuffer);
            AppendText_02042058(church->pTextBuffer_7c_, memberTextBuffer);
        }
        AppendText_02042058(church->pTextBuffer_7c_,
                             (const char*)((int)((StringList*)((struct Struct_0201099c_3*)church->stringList_64_))->GetString(0x42e)));
        StartChurchMessage_ov003_02159250(church, church->pTextBuffer_7c_);
        church->step_580_++;
    }
    if (step == 1 && messageWindow->messageState_9a0_ == 3) {
        RebuildChurchWindowText_ov003_0215c01c(church, 1, 0);
        church->state_588_ = 2;
        church->step_580_ = 0;
    }
}
