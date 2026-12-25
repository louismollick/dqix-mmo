#include <globaldefs.h>

#if defined(jpn)
#define REGION_OFFSET_0 0x88
#define REGION_OFFSET_1 0x78
#define REGION_OFFSET_2 0x8b8
#define REGION_OFFSET_3 0x480
#define REGION_OFFSET_4 0x47f
#define REGION_OFFSET_5 0xc2
#define REGION_OFFSET_6 0xc4
#define REGION_OFFSET_7 0xc6
#else
#define REGION_OFFSET_0 0x68
#define REGION_OFFSET_1 0x5c
#define REGION_OFFSET_2 0x950
#define REGION_OFFSET_3 0x440
#define REGION_OFFSET_4 0x43f
#define REGION_OFFSET_5 0x82
#define REGION_OFFSET_6 0x84
#define REGION_OFFSET_7 0x86
#endif

#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

extern "C" int func_02053c6c(unsigned char* arg0);

struct Struct_0203c108_3;
extern "C" void SetSpriteText_0203c108(struct Struct_0203c108_3* spriteText, char* text);

extern "C" void ResetPanelCommandState_ov000_0216fe9c(void* commandState);

extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);

// USA: RefreshPartyMemberPanel_ov000_02171138
extern "C" ARM void RefreshPartyMemberPanel_ov000_02171138(void* panel) {
    char* panelBytes = (char*)panel;
    int memberIndex = *(int*)(panelBytes + 0x4c);
    if (memberIndex < 0) {
        return;
    }
    GameState* gameState = GameState::GetInstance();
    memberIndex = *(int*)(panelBytes + 0x4c);
    GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
    if (!member) {
        return;
    }
    char* memberData = (char*)(int)func_02053c6c((unsigned char*)member);
    if (!memberData) {
        return;
    }
    int name = *(int*)((char*)member + 0x134);
    SetSpriteText_0203c108((struct Struct_0203c108_3*)(panelBytes + REGION_OFFSET_0), (char*)name);
    *(int*)(panelBytes + REGION_OFFSET_1) = 2;
    int vocation = *(int*)(memberData + REGION_OFFSET_2);
    *(unsigned char*)(panelBytes + REGION_OFFSET_3) = (unsigned char)vocation;
    vocation = *(int*)(memberData + REGION_OFFSET_2);
    char* vocationLevelBase = memberData + vocation * 2 + 0x100;
    unsigned short level = *(unsigned short*)(vocationLevelBase + 0x6c);
    *(unsigned char*)(panelBytes + REGION_OFFSET_4) = (unsigned char)level;

    short currHP = *(short*)(panelBytes + 0xc);
    short maxHP = *(short*)(panelBytes + 0x8);
    short currMP = *(short*)(panelBytes + 0xe);
    short maxMP = *(short*)(panelBytes + 0xa);
    ResetPanelCommandState_ov000_0216fe9c(panelBytes + 8);
    *(short*)(panelBytes + 0xc) = currHP;
    *(short*)(panelBytes + 0x8) = maxHP;
    *(short*)(panelBytes + 0xe) = currMP;
    *(short*)(panelBytes + 0xa) = maxMP;

    *(int*)(panelBytes + 0x28) = *(int*)(memberData + 0xa8);
    *(unsigned char*)(panelBytes + 0x1c) = 0;
    *(unsigned short*)(panelBytes + REGION_OFFSET_5) = 0;
    *(unsigned short*)(panelBytes + REGION_OFFSET_6) = 0;
    *(unsigned char*)(panelBytes + REGION_OFFSET_7) = 0;
    int protagonistIndex = GetProtagonistObjectIndex_020100a8(gameState);
    if (*(int*)(panelBytes + 0x4c) == protagonistIndex) {
        *(unsigned char*)(panelBytes + 0x24) |= 2;
    }
    *(unsigned char*)(panelBytes + 0x24) &= ~1;
}
