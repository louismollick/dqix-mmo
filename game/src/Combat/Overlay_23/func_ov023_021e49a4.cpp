#if !defined(jpn)
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/CharacterCreationUI.h"
#include "Resource/GameResources.h"
#include "Resource/GameStrings.h"
#include "Resource/StringList.h"

struct MessageWindow_02045cac;
struct Struct_ov023_021e49a4_2 {
    unsigned char unknown_0_[0xc00];
    Struct_0201099c_3 stringList_c00_;
};
struct Struct_ov023_021e49a4_3 {
    unsigned char unknown_0_[0x1f8];
    Struct_ov023_021e49a4_2 unknown_1f8_;
};
struct Struct_ov023_021e49a4_4 {
    Struct_ov023_021e49a4_3* pEquipMenuUI_0_;
    unsigned char unknown_4_[0x500 - 4];
    unsigned short nameGlyphs_500_[4][16];
    int nameX_580_[4];
    unsigned short conditionGlyphs_590_[4][10];
    unsigned short levelLabelGlyphs_5e0_[8];
    unsigned short revocationCountGlyphs_5f0_[4][8];
    unsigned char unknown_630_[0x10];
    char* pConditionNames_640_[2];
};
struct Struct_02000c9c_70 {
    unsigned int unknown_0_;
    unsigned short unknown_4_;
};
static inline int inline_ov023_021e49a4(Struct_02000c9c_70* arg0) { return arg0->unknown_4_; }
struct Struct_ov023_021e49a4_5 {
    unsigned char unknown_0_[0x49c];
    unsigned char gender_49c_0_ : 1;
    unsigned char unknown_49c_1_ : 7;
    unsigned char unknown_49d_[0x950 - 0x49d];
    int vocation_950_;
};
struct Struct_ov023_021e49a4 {
    unsigned char unknown_0_[0x130];
    Struct_02000c9c_70* pStatus_130_;
    char* pName_134_;
    unsigned char unknown_138_[0x18];
    Struct_ov023_021e49a4_5* pPartyMemberData_150_;
};
extern "C" MessageWindow_02045cac* GetMessageWindow_020421a0();
extern "C" void ClearMessageGlyphs_02045cac(MessageWindow_02045cac*);
extern "C" int func_ov023_021e4250(char*);
extern const char gRevocationCountTagFormat_ov023_021fdcd8[];
extern "C" {
void ConvertTextToMessageGlyphs_02045d14(MessageWindow_02045cac*, const char*, unsigned short*, int);
int func_020420e8(const char*, int);
int GetHaloObject_ov017_021bdbcc(GameResources*);
void __clear(void*, unsigned int);
int sprintf(char*, const char*, ...);
void UpdateMessageWindowGraphics_020439b0(MessageWindow_02045cac*, int);
}

// USA: ConvertEquipMenuMemberTexts_ov023_021e49a4
extern "C" ARM void ConvertEquipMenuMemberTexts_ov023_021e49a4(Struct_ov023_021e49a4_4* equipMenu) {
    Struct_ov023_021e49a4_2* var0;
    GameState* gameState = GameState::GetInstance();
    unsigned short (*revocationCountGlyphs)[8];
    unsigned short (*conditionGlyphs)[10];
    unsigned short (*nameGlyphs)[16];
    MessageWindow_02045cac* messageWindow = GetMessageWindow_020421a0();
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 16; j++) equipMenu->nameGlyphs_500_[i][j] = 0xffff;
        for (int j = 0; j < 10; j++) equipMenu->conditionGlyphs_590_[i][j] = 0xffff;
        for (int j = 0; j < 8; j++) equipMenu->revocationCountGlyphs_5f0_[i][j] = 0xffff;
        equipMenu->nameX_580_[i] = 0;
    }
    for (int i = 0; i < 8; i++) equipMenu->levelLabelGlyphs_5e0_[i] = 0xffff;
    ClearMessageGlyphs_02045cac(messageWindow);
    var0 = &equipMenu->pEquipMenuUI_0_->unknown_1f8_;
    ConvertTextToMessageGlyphs_02045d14(messageWindow, ((char*)GetGameString((eGameString)(0x3f3))), equipMenu->levelLabelGlyphs_5e0_, 0);
    for (int i = 0; i < 4; i++) {
        nameGlyphs = equipMenu->nameGlyphs_500_;
        conditionGlyphs = equipMenu->conditionGlyphs_590_;
        revocationCountGlyphs = equipMenu->revocationCountGlyphs_5f0_;
        Struct_ov023_021e49a4* partyMemberBase = (Struct_ov023_021e49a4*)GetPartyMemberBaseByIndex_0200ff1c(gameState, i);
        if (partyMemberBase != 0) {
            char* memberName = partyMemberBase->pName_134_;
            ConvertTextToMessageGlyphs_02045d14(messageWindow, memberName, nameGlyphs[i], 0);
            equipMenu->nameX_580_[i] = 35 - func_020420e8(memberName, 0) / 2;
            short vocationStringId = partyMemberBase->pPartyMemberData_150_->vocation_950_ + 500;
            if (GetHaloObject_ov017_021bdbcc(GetGameResources())) vocationStringId = 500;
            if (inline_ov023_021e49a4(partyMemberBase->pStatus_130_) <= 0) {
                ConvertTextToMessageGlyphs_02045d14(messageWindow, equipMenu->pConditionNames_640_[partyMemberBase->pPartyMemberData_150_->gender_49c_0_], conditionGlyphs[i], 0);
            } else {
                ConvertTextToMessageGlyphs_02045d14(messageWindow, (const char*)((int)((StringList*)(&var0->stringList_c00_))->GetString(vocationStringId)), conditionGlyphs[i], 0);
            }
            unsigned char revocationCount = func_ov023_021e4250((char*)partyMemberBase);
            char revocationCountTag[16];
            __clear(revocationCountTag, 16);
            if (revocationCount != 0) {
                sprintf(revocationCountTag, gRevocationCountTagFormat_ov023_021fdcd8, func_ov023_021e4250((char*)partyMemberBase));
            }
            ConvertTextToMessageGlyphs_02045d14(messageWindow, revocationCountTag, revocationCountGlyphs[i], 0);
            UpdateMessageWindowGraphics_020439b0(messageWindow, 0);
        }
    }
}
#endif
