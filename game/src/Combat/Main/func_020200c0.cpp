#include <globaldefs.h>
#include <GameState/GameState.h>
#include "Combat/CombatantRecovery.h"
#include "Resource/GameResources.h"
#include "NitroSDK/Cache.h"
#include "Resource/GameStrings.h"

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

struct Struct_020200c0_3 {
    int characterOffset_0_;
    short x_4_;
    short y_6_;
    short width_8_;
    short height_a_;
};

struct Canvas_020200c0_4 {
    int pCharacterData_0_;
    int pRects_4_;
    unsigned char rectCount_8_;
};

struct Struct_020200c0_5 {
    char* pSingularText_0_;
    char* pPluralText_4_;
    unsigned int grammar_8_;
};

struct Struct_020200c0_6 {
    Struct_020200c0_5* pActorNoun_0_;
#if defined(jpn)
    char unknown_4_[0x2c - 0x4];
    void* pWorkBuffer_2c_;
#else
    char unknown_4_[0x60 - 0x4];
    void* pWorkBuffer_60_;
#endif
};

struct Struct_020200c0_7 {
    unsigned char unknown_0_[0x186];
    unsigned char revocationCounts_186_[13];
#if defined(jpn)
    unsigned char unknown_193_[0x8b8 - 0x193];
    int vocation_8b8_;
#else
    unsigned char unknown1_193_[0x950 - 0x193];
    int vocation_950_;
#endif
};

struct Struct_020200c0_8 : GameObject {
#if defined(jpn)
    unsigned char unknown_13c_[0x144 - 0x13c];
    Struct_020200c0_7* pPartyMemberData_144_;
#else
    unsigned char unknown1_13c_[0x150 - 0x13c];
    Struct_020200c0_7* pPartyMemberData_150_;
#endif
};

extern "C" Struct_020200c0_6* GetMessageWindow_020421a0(void);
extern "C" void* memcpy(void* arg0, const void* arg1, unsigned int arg2);
extern "C" void func_02020520(struct Struct_020200c0_3* arg0);
extern "C" void BuildCanvasRectsFromMetatile_0205b890(struct Struct_020200c0_3* rects, int rectCapacity, int metatile);
extern "C" void InitCanvas_0205b20c(struct Canvas_020200c0_4* canvas);
extern "C" void SetCanvasCharacterData_0205b220(void* canvas, int characterData);
extern "C" void SetCanvasRects_0205b228(void* canvas, int rects, unsigned char rectCount);
extern "C" void DrawCanvasText_0205b234(struct Canvas_020200c0_4* canvas, short x, short y, const char* text, int arg4, int arg5);
extern "C" int GetHaloObject_ov017_021bdbcc(GameResources* gameResources);
extern "C" unsigned short GetLevel_0202053c(void* gameObject);
extern "C" void WaitForVBlank_020c9820(void);
extern "C" void LoadToSubObjVRAM(const void* src, unsigned int offset, unsigned int size);

#if defined(jpn)
extern "C" int func_020d2ff0(const char* arg0);
extern "C" void func_0205c9ac(struct Canvas_020200c0_4* arg0, short arg1, short arg2, int arg3, int arg4, int arg5,
                              unsigned char arg6, unsigned char arg7);
extern char data_020ef464[];
extern char data_020ef469[];
extern char data_020ef46e[];
extern char data_020ef475[];
extern char data_020e795c[][5];

// JPN: DrawPartyMemberPanelText_020200c0
extern "C" ARM void DrawPartyMemberPanelText_020200c0(int partyMemberIndex, int metatile) {
    GameState* gameState = GameState::GetInstance();
    int isPartyMemberIndex;
    if (partyMemberIndex >= 0 && partyMemberIndex <= 3) isPartyMemberIndex = 1;
    else isPartyMemberIndex = 0;
    if (!isPartyMemberIndex || metatile == 0) return;
    GameResources* gameResources = GetGameResources();
    if (gameResources == NULL || gameResources->unknown_ptr_36d0 == NULL) return;
    unsigned int vramOffset = (partyMemberIndex + 1) << 11;
    Struct_020200c0_6* messageWindow = GetMessageWindow_020421a0();
    if (messageWindow->pWorkBuffer_2c_ == NULL) return;
    void* characterData = messageWindow->pWorkBuffer_2c_;
    memcpy(characterData, (void*)0x06600000, 0x800);

    Struct_020200c0_3 rects;
    func_02020520(&rects);
    BuildCanvasRectsFromMetatile_0205b890(&rects, 1, metatile);
    Canvas_020200c0_4 canvas;
    InitCanvas_0205b20c(&canvas);
    SetCanvasCharacterData_0205b220(&canvas, (int)characterData);
    SetCanvasRects_0205b228(&canvas, (int)&rects, 1);

    Struct_020200c0_8* partyMemberBase = (Struct_020200c0_8*)GetPartyMemberBaseByIndex_0200ff1c(gameState, partyMemberIndex);
    if (partyMemberBase == NULL) return;
    char* name = partyMemberBase->baseStats_->unk;
    int var10 = func_020d2ff0(name) >> 1;
    DrawCanvasText_0205b234(&canvas, (short)((0x40 - var10 * 10) >> 1), 3, name, 10, 0xf);

    unsigned char var11;
    int var12;
    int var13;
    unsigned char var14;
    Struct_020200c0_7* var15 = partyMemberBase->pPartyMemberData_144_;
    var11 = var15->vocation_8b8_;
    var14 = var15->revocationCounts_186_[var15->vocation_8b8_];
    if (GetHaloObject_ov017_021bdbcc(gameResources)) var11 = 0xd;
    unsigned int var16 = partyMemberBase->unknown_ac_.unknown_84_->unknown_0_;
    if (var16 & 1) {
        DrawCanvasText_0205b234(&canvas, 0x16, 0x2b, data_020ef464, 10, 8);
    } else if (var16 & 2) {
        DrawCanvasText_0205b234(&canvas, 0x16, 0x2b, data_020ef469, 10, 3);
    } else if (var16 & 4) {
        DrawCanvasText_0205b234(&canvas, 0x11, 0x2b, data_020ef46e, 10, 0xf);
    } else {
        if (var14 != 0) {
            static const unsigned char data_020e78c0 = 10;
            var12 = 5;
            var13 = 1;
            if (var14 == data_020e78c0) {
                var12 = 0xd;
                var13 = 0;
            }
            char var17[3] = "\xe8\x40";
            var17[1] += var14 - 1;
            DrawCanvasText_0205b234(&canvas, 5, 0x2b, data_020e795c[var11], 10, 0xf);
            DrawCanvasText_0205b234(&canvas, 0x22, 0x2b, data_020ef475, 10, 0xf);
            func_0205c9ac(&canvas, 0x2c, 0x2d, GetLevel_0202053c(partyMemberBase), 8, 0xf, 2, 1);
            DrawCanvasText_0205b234(&canvas, 0x1a, var13 + 0x2e, var17, 8, var12);
        } else {
            DrawCanvasText_0205b234(&canvas, 8, 0x2b, data_020e795c[var11], 10, 0xf);
            DrawCanvasText_0205b234(&canvas, 0x1e, 0x2b, data_020ef475, 10, 0xf);
            func_0205c9ac(&canvas, 0x28, 0x2d, GetLevel_0202053c(partyMemberBase), 8, 0xf, 2, 1);
        }
    }
    WaitForVBlank_020c9820();
    CleanInvalidateCacheRange((const void*)(characterData), 0x800);
    LoadToSubObjVRAM(characterData, vramOffset, 0x800);
}
#else
struct Struct_020200c0_2;

extern "C" void FillCanvasRect_0205b734(struct Canvas_020200c0_4* canvas, int left, int top, int right, int bottom, int pixelValue);
extern "C" int func_020420e8(const char* arg0, int arg1);
extern "C" void* GetWindowTile_020421b0(int tileIndex);
extern "C" void func_0205b530(struct Canvas_020200c0_4* arg0, void* arg1, short arg2, short arg3, int arg4, int arg5);
extern "C" void func_0205b674(struct Struct_020200c0_2* arg0, short arg1, int arg2, int arg3,
                                         unsigned char arg4, unsigned char arg5, unsigned char arg6, unsigned char arg7);
extern "C" void __clear(void* arg0, int arg1);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern "C" void InitNoun_020e46c4(void* noun);
extern "C" void InitPartyMemberNoun_020e4bf4(void* noun, int partyMemberIndex);
extern "C" void func_02046608(Struct_020200c0_6* arg0, int arg1, const char* arg2, char* arg3, int arg4, int arg5, unsigned char arg6);
extern char gRevocationCountTagFormat_020ef580[];

// USA: DrawPartyMemberPanelText_020200c0
extern "C" ARM void DrawPartyMemberPanelText_020200c0(int partyMemberIndex, int metatile) {
    GameState* gameState = GameState::GetInstance();
    int isPartyMemberIndex;
    if (partyMemberIndex >= 0 && partyMemberIndex <= 3) isPartyMemberIndex = 1;
    else isPartyMemberIndex = 0;
    if (!isPartyMemberIndex || metatile == 0) return;
    GameResources* gameResources = GetGameResources();
    if (gameResources == NULL || gameResources->unknown_ptr_36d0 == NULL) return;
    unsigned int vramOffset = (partyMemberIndex + 1) << 11;
    Struct_020200c0_6* messageWindow = GetMessageWindow_020421a0();
    void* characterData = messageWindow->pWorkBuffer_60_;
    if (characterData == NULL) return;
    memcpy(characterData, (void*)0x06600000, 0x800);

    Struct_020200c0_3 rects;
    func_02020520(&rects);
    BuildCanvasRectsFromMetatile_0205b890(&rects, 1, metatile);
    Canvas_020200c0_4 canvas;
    InitCanvas_0205b20c(&canvas);
    SetCanvasCharacterData_0205b220(&canvas, (int)characterData);
    SetCanvasRects_0205b228(&canvas, (int)&rects, 1);
    FillCanvasRect_0205b734(&canvas, 7, 0x10, 0x17, 0x18, 1);
    DrawCanvasText_0205b234(&canvas, 7, 0xe, GetGameString((eGameString)(0xc9)), 0xf, 0);
    FillCanvasRect_0205b734(&canvas, 7, 0x1c, 0x17, 0x24, 1);
    DrawCanvasText_0205b234(&canvas, 7, 0x1a, GetGameString((eGameString)(0xca)), 0xf, 0);

    Struct_020200c0_8* partyMemberBase = (Struct_020200c0_8*)GetPartyMemberBaseByIndex_0200ff1c(gameState, partyMemberIndex);
    if (partyMemberBase == NULL) return;
    char* name = partyMemberBase->baseStats_->unk;
    DrawCanvasText_0205b234(&canvas, (short)((0x40 - func_020420e8(name, 0)) >> 1), 3, name, 0xf, 0);

    int var10;
    int var11;
    short var12;
    int var13;
    int var14;
    unsigned char var15;
    Struct_020200c0_7* var16 = partyMemberBase->pPartyMemberData_150_;
    var15 = var16->revocationCounts_186_[var16->vocation_950_];
    var12 = var16->vocation_950_;
    if (GetHaloObject_ov017_021bdbcc(gameResources)) var12 = 0xd;
    if (var12 == 0) var12 = -1;
    if (var12 == 0xd) var12 = 0;
    var10 = 0xf;
    unsigned int var17 = partyMemberBase->unknown_ac_.unknown_84_->unknown_0_;
    var11 = -1;
    if (var17 & 1) {
        var11 = 0xe;
        var10 = 8;
    } else if (var17 & 2) {
        var11 = var10;
        var10 = 3;
    } else if (var17 & 4) {
        var11 = 0x10;
    } else {
        int revocationColor = 5;
        if (var15 == 10) revocationColor = 0xd;
        const char* levelLabel = GetGameString((eGameString)(0x3f3));
        int levelLabelWidth = func_020420e8(levelLabel, 0);
        if (var12 >= 0) {
            char* vocationIconTile = (char*)GetWindowTile_020421b0((unsigned char)(var12 * 4 + 0x28));
            for (var14 = 0; var14 < 2; var14++) {
                for (var13 = 0; var13 < 2; var13++) {
                    func_0205b530(&canvas, vocationIconTile, var13 * 8 + 6, var14 * 8 + 0x29, 8, 0xf);
                    vocationIconTile += 0x20;
                }
            }
        }
        DrawCanvasText_0205b234(&canvas, 0x20, 0x2b, levelLabel, 0xf, 0);
        func_0205b674((Struct_020200c0_2*)&canvas, levelLabelWidth + 0x1b, 0x2b, GetLevel_0202053c(partyMemberBase), 0xf, 2, 1, 0);
        if (var15 != 0) {
            char revocationTag[7];
            __clear(revocationTag, 7);
            sprintf(revocationTag, gRevocationCountTagFormat_020ef580, var15);
            DrawCanvasText_0205b234(&canvas, 0x13, 0x2b, revocationTag, revocationColor, 0);
        }
    }
    if (var11 >= 0) {
        Struct_020200c0_5 noun;
        InitNoun_020e46c4(&noun);
        InitPartyMemberNoun_020e4bf4(&noun, partyMemberIndex);
        const char* statusString = GetGameString((eGameString)(var11));
        char statusText[0x80];
        __clear(statusText, 0x80);
        messageWindow->pActorNoun_0_ = &noun;
        func_02046608(messageWindow, 10, statusString, statusText, 0x100, 0, 0);
        DrawCanvasText_0205b234(&canvas, (short)((0x40 - func_020420e8(statusText, 0)) >> 1), 0x2b, statusText, var10, 0);
    }
    WaitForVBlank_020c9820();
    CleanInvalidateCacheRange((const void*)(characterData), 0x800);
    LoadToSubObjVRAM(characterData, vramOffset, 0x800);
}
#endif
