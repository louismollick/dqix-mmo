#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/BGLayer.h"

#if defined(jpn)
#define func_0203bd08 func_0203b760
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct BGLayer_0204b010;
struct BGLayer_0204b8d0;
struct Struct_0204b878;
struct TextWindowManager_0205d1e0;
struct TextWindowManager_0205d228;
struct TextWindowManager_0205d274;
struct BGLayer_0204af14;
struct Struct_ov000_02173954;

extern "C" void ClearTextWindowManagerBGScreenData_0205d1e0(struct TextWindowManager_0205d1e0*);
extern "C" void DrawTextWindows_0205d228(struct TextWindowManager_0205d228*);
extern "C" void FlushTextWindowManagerBGScreenData_0205d274(struct TextWindowManager_0205d274*);
extern "C" void func_ov000_0217f5e4(struct Struct_ov000_02173954*, int);

extern "C" void* func_0202ae18(void*);
extern "C" void func_0203bd08(void*);
extern "C" void PositionPanelMenuWindows_ov000_0217a8f4(void*);
extern "C" void func_ov000_021750e4(void*);
extern "C" void func_ov000_02175544(void*);
extern "C" void func_ov000_02180bac(void*);
extern "C" void func_ov000_02170538(void*, int, int, int);
extern "C" int IsPanelShown_ov000_0217f5dc(void*);
extern "C" void DrawCoupDeGraceHighlight_ov000_021707f0(void*);
extern "C" void func_ov000_02181164(void*, int, int, int, int, int, int, int);
extern "C" int func_ov000_02174324(void*, int, int, int);
extern "C" void func_ov000_02180ca8(void*, void*, void*);
#if defined(jpn)
extern "C" void func_ov000_0218124c(void*, int, void*, int, short, short);
#else
extern "C" void func_ov000_0218124c(void*, int, void*, int, short, short, short, short);
#endif
extern "C" void func_ov000_021741e0(void* arg0, float arg1, float arg2, int arg3, int arg4,
    unsigned char arg5, unsigned char arg6, unsigned char arg7, unsigned char arg8, unsigned char arg9);
#if defined(jpn)
extern "C" void func_ov000_021811f4(void*, int, void*, int, short, short);
#else
extern "C" void func_ov000_021811f4(void*, int, short, short);
#endif

extern const int data_ov000_021833cc[][2];
extern const int gSelectedPartyMemberPanelGaugePositions_ov000_021833c8[][2];
extern const int gPartyMemberPanelGaugeMetatileIndices_ov000_02183390[];
extern const int gPartyMemberPanelGaugeOBJIndexBases_ov000_02183398[];
extern const int data_ov000_021833dc[][2];
extern const int gPartyMemberPanelGaugePositions_ov000_021833d8[][2];

struct Struct_ov000_02173954_2 {
    char unknown_0_[8];
    short maxHP_8_;
    short maxMP_a_;
    short currHP_c_;
    short currMP_e_;
    char unknown_10_[0x24 - 0x10];
    unsigned char flags_24_;
    char unknown_25_[0x44 - 0x25];
    int x_44_;
    int y_48_;
    int memberIndex_4c_;
#if defined(jpn)
    char unknown_50_[0x47f - 0x50];
    unsigned char level_47f_;
#else
    char unknown1_50_[0x440 - 0x50];
#endif
    unsigned char vocation_440_;
#if defined(jpn)
    char unknown_481_[0x488 - 0x481];
#else
    char unknown_441_[0x448 - 0x441];
#endif
};

static inline int inline_ov000_0215f57c(int arg0) { return arg0 >= 0 && arg0 <= 3; }

// USA: DrawBattleUI_ov000_02173954
extern "C" ARM void DrawBattleUI_ov000_02173954(char* battleUI) {
#if defined(jpn)
    if (*(unsigned short*)(battleUI + 0x1faa) & 0x80) {
#else
    if (*(unsigned short*)(battleUI + 0x1d72) & 0x80) {
#endif
        ((BGLayer*)((struct BGLayer_0204b010*)(battleUI + 0x8a4)))->PrepareIndexBuffer((void*)(0));
        ((BGLayer*)((struct BGLayer_0204b8d0*)(battleUI + 0x8c4)))->BlitSpriteByIndex(0, 0, 0, 0, 0, 0x20, 0x19, 0xffff);
        ClearTextWindowManagerBGScreenData_0205d1e0((struct TextWindowManager_0205d1e0*)(battleUI + 0x188));
        ((BGLayer*)(battleUI + 0x8c4))->CleanIndexBufferCache((const void*)(0));
        return;
    }
    PositionPanelMenuWindows_ov000_0217a8f4(battleUI);
    func_ov000_021750e4(battleUI);
    ((BGLayer*)((struct BGLayer_0204b010*)(battleUI + 0x8a4)))->PrepareIndexBuffer((void*)(0));
    ((BGLayer*)((struct BGLayer_0204b8d0*)(battleUI + 0x8c4)))->BlitSpriteByIndex(0, 0, 0, 0, 0, 0x20, 0x19, 0xffff);
    ClearTextWindowManagerBGScreenData_0205d1e0((struct TextWindowManager_0205d1e0*)(battleUI + 0x188));
#if defined(jpn)
    if (*(unsigned char*)(battleUI + 0x1fb8) == 0 && (*(unsigned short*)(battleUI + 0x1faa) & 0x600)) {
#else
    if (*(unsigned char*)(battleUI + 0x1d80) == 0 && (*(unsigned short*)(battleUI + 0x1d72) & 0x600)) {
#endif
        DrawTextWindows_0205d228((struct TextWindowManager_0205d228*)(battleUI + 0x188));
        func_ov000_02175544(battleUI);
        ((BGLayer*)(battleUI + 0x8a4))->CleanIndexBufferCache((const void*)(0));
        ((BGLayer*)(battleUI + 0x8c4))->CleanIndexBufferCache((const void*)(0));
        FlushTextWindowManagerBGScreenData_0205d274((struct TextWindowManager_0205d274*)(battleUI + 0x188));
        func_ov000_02180bac(battleUI);
        return;
    }
    func_0203bd08(func_0202ae18(GameState::GetInstance()));
    signed char* panelOrder;
#if defined(jpn)
    int x, y;
#endif
    int tileX, tileY;
    int expandedMemberIndex;
    int j, k;
#if defined(jpn)
    int memberIndex, currHP;
#endif
    short maxHP, maxMP;
    unsigned char vocation;
#if defined(jpn)
    unsigned char level;
#else
    int x, y;
#endif
    struct Struct_ov000_02173954_2* panel;
#if defined(jpn)
    int i, currMP;
#else
    int i, memberIndex, currHP, currMP;
#endif
    expandedMemberIndex = -1;
    for (i = 0; i < 4; i++) {
        panelOrder = (signed char*)(battleUI + 0x6c);
        panel = (struct Struct_ov000_02173954_2*)(battleUI + 0x958) + panelOrder[i];
        memberIndex = panel->memberIndex_4c_;
        if (memberIndex < 0) continue;
        currHP = panel->currHP_c_;
        currMP = panel->currMP_e_;
        maxHP = panel->maxHP_8_;
        maxMP = panel->maxMP_a_;
        vocation = panel->vocation_440_;
#if defined(jpn)
        level = panel->level_47f_;
#endif
        if (panel->flags_24_ & 8) {
            func_ov000_02170538(panel, *(int*)(battleUI + 0x940), *(int*)(battleUI + 0x944), *(unsigned char*)(battleUI + 0x954));
        } else {
            func_ov000_02170538(panel, 0, 0, *(unsigned char*)(battleUI + 0x954));
        }
        x = panel->x_44_;
        y = panel->y_48_;
        tileX = x >> 3;
        tileY = y >> 3;
        if (!IsPanelShown_ov000_0217f5dc(panel)) continue;
        func_ov000_0217f5e4((struct Struct_ov000_02173954*)battleUI, (int)panel);
        if (panel->flags_24_ & 4) {
            expandedMemberIndex = memberIndex;
            int values[2];
            int digitXs[2] = { x + 0x37, x + 0x37 };
            int digitYs[2] = { y + 0x1c, y + 0x2c };
#if defined(jpn)
            int digitObjIndexes[2] = { i * 3 + 0x60, i * 3 + 0x6c };
#else
            int digitObjIndexes[2] = { i * 3 + 0x64, i * 3 + 0x70 };
#endif
            int digitMetatiles = *(int*)(battleUI + 0x170) + 0x118;
            j = 0;
            int digitMetatileSets[2];
            values[0] = currHP;
            values[1] = currMP;
            digitMetatileSets[0] = digitMetatiles;
            digitMetatileSets[1] = digitMetatiles;
            for (; j < 2; j++) {
                func_ov000_02181164(battleUI, values[j], digitMetatileSets[j], digitXs[j], digitYs[j], 1, digitObjIndexes[j], 0xa);
            }
            float barScales[2];
            barScales[0] = (1.52f * (float)currHP) / (float)maxHP;
            barScales[1] = (1.52f * (float)currMP) / (float)maxMP;
            int barValues[2] = { currHP, currMP };
            int barIndex = 0;
#if defined(jpn)
#else
            int firstRotScaleDataIndex = i * 2 + 1;
#endif
            for (; barIndex < 2; barIndex++) {
                if (barValues[barIndex] > 0) {
                    int barY = y + data_ov000_021833cc[barIndex][0];
                    unsigned char barMetatileIndex = gPartyMemberPanelGaugeMetatileIndices_ov000_02183390[barIndex];
                    unsigned char barObjIndex = i + gPartyMemberPanelGaugeOBJIndexBases_ov000_02183398[barIndex];
#if defined(jpn)
                    unsigned char barRotScaleDataIndex = (i * 2 + 1) - (-barIndex);
#else
                    unsigned char barRotScaleDataIndex = firstRotScaleDataIndex + barIndex;
#endif
                    func_ov000_021741e0(battleUI, barScales[barIndex], 1.52f, x + gSelectedPartyMemberPanelGaugePositions_ov000_021833c8[barIndex][0], barY, barMetatileIndex, barObjIndex, barRotScaleDataIndex, 1, 0);
                }
            }
            ((BGLayer*)((struct BGLayer_0204b8d0*)(battleUI + 0x8c4)))->BlitSpriteByIndex(1, 0, 0, tileX, tileY, 0x20, 0x19, memberIndex + 2);
#if defined(jpn)
            if (!func_ov000_02174324(battleUI, panelOrder[i], x + 0x25, y + 0x17)) {
                func_ov000_021811f4(battleUI, memberIndex, battleUI + 0x8c4, level, tileX + 7, tileY + 3);
                func_ov000_0218124c(battleUI, memberIndex, battleUI + 0x8c4, vocation, tileX + 2, tileY + 2);
#else
            if (!func_ov000_02174324(battleUI, panelOrder[i], x + 0x24, y + 0x16)) {
                func_ov000_021811f4(battleUI, memberIndex, x + 0x2c, y + 0x16);
                func_ov000_0218124c(battleUI, memberIndex, battleUI + 0x8c4, vocation, tileX + 2, tileY + 2, x + 0xc, y + 0x16);
#endif
            }
            DrawCoupDeGraceHighlight_ov000_021707f0(panel);
        } else {
            int shakeOffsetX = 0;
            int shakeOffsetY = 0;
            if (panel->flags_24_ & 8) {
                shakeOffsetX = *(int*)(battleUI + 0x940);
                shakeOffsetY = *(int*)(battleUI + 0x944);
            }
            int values[2];
#if defined(jpn)
            int digitXs[2] = { x + 0x72 + shakeOffsetX, x + 0x72 + shakeOffsetX };
#else
            int digitXs[2] = { x + 0x6a + shakeOffsetX, x + 0x6a + shakeOffsetX };
#endif
            int digitYs[2] = { y + 1 + shakeOffsetY, y + 0xf + shakeOffsetY };
#if defined(jpn)
            int digitObjIndexes[2] = { i * 3 + 0x60, i * 3 + 0x6c };
#else
            int digitObjIndexes[2] = { i * 3 + 0x64, i * 3 + 0x70 };
#endif
            int digitMetatiles = *(int*)(battleUI + 0x170) + 0x118;
            k = 0;
            int digitMetatileSets[2] = { digitMetatiles, digitMetatiles };
            values[0] = currHP;
            values[1] = currMP;
            for (; k < 2; k++) {
                func_ov000_02181164(battleUI, values[k], digitMetatileSets[k], digitXs[k], digitYs[k], 1, digitObjIndexes[k], 9);
            }
            float barScales[2];
            barScales[0] = (1.28f * (float)currHP) / (float)maxHP;
            barScales[1] = (1.28f * (float)currMP) / (float)maxMP;
            int barValues[2] = { currHP, currMP };
            int barIndex = 0;
#if defined(jpn)
#else
            int firstRotScaleDataIndex = i * 2 + 1;
#endif
            for (; barIndex < 2; barIndex++) {
                if (barValues[barIndex] > 0) {
                    int barY = y + data_ov000_021833dc[barIndex][0];
                    unsigned char barMetatileIndex = gPartyMemberPanelGaugeMetatileIndices_ov000_02183390[barIndex];
                    unsigned char barObjIndex = i + gPartyMemberPanelGaugeOBJIndexBases_ov000_02183398[barIndex];
#if defined(jpn)
                    unsigned char barRotScaleDataIndex = (i * 2 + 1) - (-barIndex);
#else
                    unsigned char barRotScaleDataIndex = firstRotScaleDataIndex + barIndex;
#endif
                    func_ov000_021741e0(battleUI, barScales[barIndex], 1.28f, x + gPartyMemberPanelGaugePositions_ov000_021833d8[barIndex][0], barY, barMetatileIndex, barObjIndex, barRotScaleDataIndex, 1, 1);
                }
            }
            char* bgLayer = battleUI + 0x8c4;
            if (panel->flags_24_ & 8) bgLayer = battleUI + 0x8a4;
            void* panelSprite = ((void*)((BGLayer*)((struct BGLayer_0204af14*)(battleUI + 0x8c4)))->GetSprite(2));
#if defined(jpn)
            ((BGLayer*)((struct Struct_0204b878*)bgLayer))->BlitSprite((const BGLayer::Sprite*)((int)panelSprite), 0, 0, tileX + 2, tileY, 0x20, 0x19, memberIndex + 2);
#else
            ((BGLayer*)((struct Struct_0204b878*)bgLayer))->BlitSprite((const BGLayer::Sprite*)((int)panelSprite), 0, 0, tileX + 1, tileY, 0x20, 0x19, memberIndex + 2);
#endif
            func_ov000_02180ca8(battleUI, panel, bgLayer);
#if defined(jpn)
            if (!func_ov000_02174324(battleUI, memberIndex, x + 0x30, y + 0x16)) {
                func_ov000_021811f4(battleUI, memberIndex, bgLayer, level, tileX + 8, tileY + 3);
                func_ov000_0218124c(battleUI, memberIndex, bgLayer, vocation, tileX + 3, tileY + 2);
#else
            if (!func_ov000_02174324(battleUI, memberIndex, x + 0x28, y + 0x16)) {
                func_ov000_021811f4(battleUI, memberIndex, x + 0x2c, y + 0x16);
                func_ov000_0218124c(battleUI, memberIndex, bgLayer, vocation, tileX + 2, tileY + 2, x + 0x14, y + 0x16);
#endif
            }
        }
    }
    if (inline_ov000_0215f57c(expandedMemberIndex)) {
        DrawTextWindows_0205d228((struct TextWindowManager_0205d228*)(battleUI + 0x188));
        func_ov000_02175544(battleUI);
    }
    ((BGLayer*)(battleUI + 0x8a4))->CleanIndexBufferCache((const void*)(0));
    ((BGLayer*)(battleUI + 0x8c4))->CleanIndexBufferCache((const void*)(0));
    FlushTextWindowManagerBGScreenData_0205d274((struct TextWindowManager_0205d274*)(battleUI + 0x188));
}
