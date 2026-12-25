#include <globaldefs.h>
#include <NitroSDK/Cache.h>
#include <NitroSDK/LoadToVRAM.h>
#include <std_library_functions.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

struct Struct_ov000_02174738_2 {
    char unknown_0_[0x40];
    char* unknown_40_;
    char unknown_44_[0xa];
    unsigned short unknown_4e_;
};

extern "C" char* func_ov000_0216fe74(struct Struct_ov000_02174738_2* arg0, unsigned int arg1);

struct Struct_ov000_02174738_3 {
    char unknown_0_[0x24];
    unsigned char unknown_24_;
    char unknown_25_[0x4c - 0x25];
    int memberIndex_4c_;
#if defined(jpn)
    char unknown_50_[0x488 - 0x50];
#else
    char unknown1_50_[0x448 - 0x50];
#endif
};

struct Struct_ov000_02174738_4 {
    char unknown_0_[0x20];
    void* pCharacterData_20_;
    char unknown_24_[0x800 - 0x24];
    struct Struct_ov000_02174738_3 panels_800_[4];
};

struct Struct_ov000_02174738_5 {
    char unknown_0_[0x6c];
    signed char panelOrder_6c_[4];
    char unknown_70_[0x158 - 0x70];
    struct Struct_ov000_02174738_4 unknown_158_;
};

struct Struct_ov000_02174738_6 {
    int unknown_0_;
    int unknown_4_;
    unsigned char unknown_8_;
};

struct Struct_ov000_02174738_7 {
    int characterOffset_0_;
    short x_4_;
    short y_6_;
    short width_8_;
    short height_a_;
};

extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void InitCanvas_0205b20c(struct Struct_ov000_02174738_6* canvas);
extern "C" void SetCanvasCharacterData_0205b220(void* canvas, int characterData);
extern "C" void SetCanvasRects_0205b228(void* canvas, int rects, unsigned char rectCount);
extern "C" void* GetWindowTile_020421b0(int tileIndex);
extern "C" void func_ov000_02174a38(void* arg0, int arg1);

extern "C" void SetPartyMemberPanelMember_ov000_021710ac(struct Struct_ov000_02174738_3* panel, int memberIndex, int isProtagonist);
extern "C" void RefreshPartyMemberPanel_ov000_02171138(void* panel);
extern "C" void PositionPartyMemberPanels_ov000_02174b14(struct Struct_ov000_02174738_5* battleUI);
extern "C" int GetHaloObject_ov017_021bdbcc();
extern "C" int func_020420e8(char* arg0, int arg1);
extern "C" void DrawCanvasText_0205b234(struct Struct_ov000_02174738_6* canvas, short x, int y, void* text, unsigned char arg4, unsigned char arg5);

extern char gDecimalFormat_ov000_0218405b;
extern int data_ov000_02183ff0;

#if defined(jpn)
// JPN: AddPartyMemberPanel_ov000_02174738
extern "C" ARM void AddPartyMemberPanel_ov000_02174738(struct Struct_ov000_02174738_5* battleUI, int memberIndex) {
    int isPartyMemberIndex;
    if (memberIndex >= 0) {
        if (memberIndex <= 3) {
            isPartyMemberIndex = 1;
            goto checkvalid;
        }
    }
    isPartyMemberIndex = 0;
checkvalid:
    if (!isPartyMemberIndex) {
        return;
    }

    for (int i = 0; i < 4; i++) {
        signed char* panelOrderStart = (signed char*)((int)battleUI + 0x6c);
        signed char* panelOrder = panelOrderStart;
        struct Struct_ov000_02174738_3* panel = &battleUI->unknown_158_.panels_800_[panelOrder[i]];
        if (memberIndex == panel->memberIndex_4c_) {
            RefreshPartyMemberPanel_ov000_02171138(panel);
            PositionPartyMemberPanels_ov000_02174b14(battleUI);
            return;
        }
    }

    GameState* gameState = GameState::GetInstance();
    for (int i = 0; i < 4; i++) {
        struct Struct_ov000_02174738_3* panel = &battleUI->unknown_158_.panels_800_[battleUI->panelOrder_6c_[i]];
        if (battleUI->panelOrder_6c_[i] != memberIndex) {
            continue;
        }
        if (panel->memberIndex_4c_ >= 0) {
            continue;
        }
        SetPartyMemberPanelMember_ov000_021710ac(panel, memberIndex, memberIndex == GetProtagonistObjectIndex_020100a8(gameState));
        func_ov000_02174a38(panel, memberIndex == GetProtagonistObjectIndex_020100a8(gameState));
        RefreshPartyMemberPanel_ov000_02171138(panel);
        data_ov000_02183ff0 = data_ov000_02183ff0 + 1;
        PositionPartyMemberPanels_ov000_02174b14(battleUI);
        if (data_ov000_02183ff0 > 4) {
            data_ov000_02183ff0 = 4;
        }
        return;
    }
}
#else
// USA: AddPartyMemberPanel_ov000_02174738
extern "C" ARM void AddPartyMemberPanel_ov000_02174738(struct Struct_ov000_02174738_5* battleUI, int memberIndex) {
    int isPartyMemberIndex;
    if (memberIndex >= 0) {
        if (memberIndex <= 3) {
            isPartyMemberIndex = 1;
            goto checkvalid;
        }
    }
    isPartyMemberIndex = 0;
checkvalid:
    if (!isPartyMemberIndex) {
        return;
    }

    for (int i = 0; i < 4; i++) {
        signed char* panelOrderStart = (signed char*)((int)battleUI + 0x6c);
        signed char* panelOrder = panelOrderStart;
        struct Struct_ov000_02174738_3* panel = &battleUI->unknown_158_.panels_800_[panelOrder[i]];
        if (memberIndex == panel->memberIndex_4c_) {
            RefreshPartyMemberPanel_ov000_02171138(panel);
            PositionPartyMemberPanels_ov000_02174b14(battleUI);
            return;
        }
    }

    void* characterData = battleUI->unknown_158_.pCharacterData_20_;
    char* vocationOAMEntry;
    char* levelOAMEntry;
    GameObject* partyMember = GameState::GetInstance()->GetPartyMemberByIndex(memberIndex);
    if (partyMember != NULL) {
        char* vocationMetatile = func_ov000_0216fe74((struct Struct_ov000_02174738_2*)((char*)battleUI + 0x11c),
                                                (unsigned short)(memberIndex + 0x20));
        if (vocationMetatile != NULL) {
          vocationOAMEntry = *(char**)(vocationMetatile + 8);
          if (vocationOAMEntry != NULL) {
            int vocation = *(int*)(*(char**)((char*)partyMember + 0x150) + 0x950);
            unsigned char tileIndex = (unsigned char)(vocation * 4 + 0x28);
            GetGameResources();
            if (GetHaloObject_ov017_021bdbcc() != 0) {
                tileIndex = 0x28;
            }
            memcpy(characterData, GetWindowTile_020421b0(tileIndex), 0x80);

            unsigned short tileNumber = *(unsigned short*)(vocationOAMEntry + 4) & 0x3ff;
            unsigned int vramOffset = tileNumber << 7;
            CleanInvalidateCacheRange((const void*)(characterData), 0x80);
            LoadToSubObjVRAM(characterData, vramOffset, 0x80);
            CleanCacheRange(characterData, 0x80);
          }
        }
        {
            char* levelMetatile = func_ov000_0216fe74((struct Struct_ov000_02174738_2*)((char*)battleUI + 0x11c),
                                                     (unsigned short)(memberIndex + 0x24));
            if (levelMetatile != NULL) {
              levelOAMEntry = *(char**)(levelMetatile + 8);
              if (levelOAMEntry != NULL) {
                memset(characterData, 0, 0x80);
                struct Struct_ov000_02174738_6 canvas;
                struct Struct_ov000_02174738_7 canvasRect;
                canvasRect.characterOffset_0_ = 0;
                canvasRect.x_4_ = 0;
                canvasRect.y_6_ = 0;
                canvasRect.width_8_ = 0x10;
                canvasRect.height_a_ = 0x10;
                InitCanvas_0205b20c(&canvas);
                SetCanvasCharacterData_0205b220(&canvas, (int)characterData);
                SetCanvasRects_0205b228(&canvas, (int)&canvasRect, 1);
                char* memberData = *(char**)((char*)partyMember + 0x150);
                int vocation = *(int*)(memberData + 0x950);
                char* vocationLevelBase = memberData + vocation * 2 + 0x100;
                unsigned short level = *(unsigned short*)(vocationLevelBase + 0x6c);
                char levelText[8];
                sprintf(levelText, &gDecimalFormat_ov000_0218405b, level);
                short x = (short)(0x10 - func_020420e8(levelText, 0));
                DrawCanvasText_0205b234(&canvas, x, 0, levelText, 0xf, 0);

                unsigned short tileNumber = *(unsigned short*)(levelOAMEntry + 4) & 0x3ff;
                unsigned int vramOffset = tileNumber << 7;
                CleanInvalidateCacheRange((const void*)(characterData), 0x80);
                LoadToSubObjVRAM(characterData, vramOffset, 0x80);
                CleanCacheRange(characterData, 0x80);
              }
            }
        }
    }

    GameState* gameState = GameState::GetInstance();
    for (int i = 0; i < 4; i++) {
        struct Struct_ov000_02174738_3* panel = &battleUI->unknown_158_.panels_800_[battleUI->panelOrder_6c_[i]];
        if (battleUI->panelOrder_6c_[i] != memberIndex) {
            continue;
        }
        if (panel->memberIndex_4c_ >= 0) {
            continue;
        }
        SetPartyMemberPanelMember_ov000_021710ac(panel, memberIndex, memberIndex == GetProtagonistObjectIndex_020100a8(gameState));
        func_ov000_02174a38(panel, memberIndex == GetProtagonistObjectIndex_020100a8(gameState));
        RefreshPartyMemberPanel_ov000_02171138(panel);
        data_ov000_02183ff0 = data_ov000_02183ff0 + 1;
        PositionPartyMemberPanels_ov000_02174b14(battleUI);
        if (data_ov000_02183ff0 > 4) {
            data_ov000_02183ff0 = 4;
        }
        return;
    }
}
#endif
