#include <globaldefs.h>
#include "GameState/GameState.h"

typedef unsigned char Type_020b1300;
typedef signed char Type_ov002_0215ab60;
typedef unsigned short Type_020b0a1c;
typedef unsigned int Type_020b11c8;

struct TextWindow_0204c610 {
    Type_020b1300 unknown_0_[0xc];
    short entryXs_c_[18];
    short entryYs_30_[18];
    short entryWidths_54_[18];
    short entryHeights_78_[18];
};
struct TextWindow_0205d0e0 : TextWindow_0204c610 {
    Type_020b1300 unknown_9c_[0xac - 0x9c];
    short tileX_ac_;
    short tileY_ae_;
    Type_020b1300 unknown_b0_[0xc5 - 0xb0];
    Type_020b1300 unknown_c5_;
    Type_020b1300 unknown_c6_[0xe0 - 0xc6];
};
struct TextWindowManager_0205d81c {
    Type_020b1300 unknown_0_[0x98];
    int unknown_98_;
    TextWindow_0205d0e0* pTextWindows_9c_;
    Type_020b1300 unknown_a0_[0xb3 - 0xa0];
    Type_020b1300 textWindowCapacity_b3_;
    Type_020b1300 unknown_b4_;
    Type_020b1300 unknown_b5_[3];
};
#if defined(jpn)
enum { Enum_ov002_0215ab60_3784 = 0xe20, Enum_ov002_0215ab60_6760 = 0x19c0, Enum_ov002_0215ab60_7278 = 0x1b32,
       Enum_ov002_0215ab60_25 = 0x1a, Enum_ov002_0215ab60_24 = 0x19, Enum_ov002_0215ab60_18 = 0x14, Enum_ov002_0215ab60_21 = 0x17 };
#else
enum { Enum_ov002_0215ab60_3784 = 0xec8, Enum_ov002_0215ab60_6760 = 0x1a68, Enum_ov002_0215ab60_7278 = 0x1c6e,
       Enum_ov002_0215ab60_25 = 0x19, Enum_ov002_0215ab60_24 = 0x18, Enum_ov002_0215ab60_18 = 0x12, Enum_ov002_0215ab60_21 = 0x15 };
#endif

struct Struct_ov002_0215ab60 {
    Type_020b1300 unknown_0_[Enum_ov002_0215ab60_3784];
    TextWindowManager_0205d81c windowManager_ec8_;
    Type_020b1300 unknown_f80_[Enum_ov002_0215ab60_6760 - Enum_ov002_0215ab60_3784 - sizeof(TextWindowManager_0205d81c)];
    void* pSpriteSet_1a68_;
    Type_020b1300 unknown_1a6c_[Enum_ov002_0215ab60_7278 - Enum_ov002_0215ab60_6760 - 4];
    Type_ov002_0215ab60 memberList_1c6e_[5];
    Type_020b1300 memberCount_1c73_;
#if !defined(jpn)
    Type_020b1300 unknown_1c74_[0x245c - 0x1c74];
    short headerIconX_245c_;
#endif
};
struct Struct_ov002_0215ab60_2 {
    Type_020b1300 unknown_0_[0x3c];
    Type_020b11c8 : 30;
    Type_020b11c8 unknown_3f_6_ : 1;
    Type_020b11c8 : 1;
};
extern "C" TextWindow_0205d0e0* FindTextWindow_0205d81c(TextWindowManager_0205d81c*, int);
extern "C" void GetTextWindowEntryRect_0204c610(TextWindow_0204c610*, int, short*, short*, short*, short*);
extern "C" void DrawSpriteSetMetatileAt_ov002_02154bcc(int, int, void*, int, Type_020b1300, Type_020b1300);

#if !defined(jpn)
static inline short inline_ov002_0215ab60(TextWindow_0205d0e0* arg0) { SDK_NULL_ASSERT(arg0); return arg0->tileX_ac_; }
static inline short inline_ov002_0215ab60_2(TextWindow_0205d0e0* arg0) { SDK_NULL_ASSERT(arg0); return arg0->tileY_ae_; }
static inline short inline_ov002_0215ab60_3(Struct_ov002_0215ab60* arg0) { SDK_NULL_ASSERT(arg0); return arg0->headerIconX_245c_; }

#endif

static inline int inline_ov002_0215ab60_4(const short* arg0, short arg1) { SDK_NULL_ASSERT(arg0); return *arg0 + arg1; }
static inline short inline_ov002_0215ab60_5(short arg0, short arg1) { return arg1 + (arg0 + 3); }

// USA: DrawTacticsWindowSprites_ov002_0215ab60
// JPN: func_ov002_0215bf4c
extern "C" ARM void DrawTacticsWindowSprites_ov002_0215ab60(Struct_ov002_0215ab60* menu) {
#if !defined(jpn)
    TextWindow_0205d0e0* statsWindow = FindTextWindow_0205d81c(&menu->windowManager_ec8_, 0x1a);
    if (statsWindow && !(statsWindow->unknown_c5_ & 0x20)) {
        short statsWindowY = inline_ov002_0215ab60_2(statsWindow) * 8;
        short statsWindowX = inline_ov002_0215ab60(statsWindow) * 8;
        short iconY = statsWindowY + 3;
        short iconX = inline_ov002_0215ab60_5(inline_ov002_0215ab60_3(menu), statsWindowX);
        DrawSpriteSetMetatileAt_ov002_02154bcc(iconX, iconY, menu->pSpriteSet_1a68_, 0x2a, 0xc, 0xff);
    }
#endif
    if (!FindTextWindow_0205d81c(&menu->windowManager_ec8_, Enum_ov002_0215ab60_25)) {
        TextWindow_0205d0e0* tacticsWindow = FindTextWindow_0205d81c(&menu->windowManager_ec8_, Enum_ov002_0215ab60_24);
        if (tacticsWindow) {
            GameState* gameState = GameState::GetInstance();
            GetParty_02010828(gameState);
            Type_020b1300 memberCount = menu->memberCount_1c73_;
            short windowX = tacticsWindow->tileX_ac_ * 8;
            short windowY = tacticsWindow->tileY_ae_ * 8;
            for (Type_020b1300 i = 0; i < memberCount; ++i) {
                Type_ov002_0215ab60 memberIndex = menu->memberList_1c6e_[i];
                GameObject* member = gameState->GetPartyMemberByIndex(memberIndex);
                if (member) {
                    short entryX, entryY, entryWidth, entryHeight;
                    short entryIndex = i + memberCount + 1;
                    GetTextWindowEntryRect_0204c610(tacticsWindow, entryIndex, &entryX, &entryY, &entryWidth, &entryHeight);
                    int x = inline_ov002_0215ab60_4(&entryX, windowX);
                    int y = inline_ov002_0215ab60_4(&entryY, windowY);
                    Type_020b0a1c var20 = ((Struct_ov002_0215ab60_2*)member->baseStats_)->unknown_3f_6_;
                    var20 = var20 + Enum_ov002_0215ab60_18;
                    DrawSpriteSetMetatileAt_ov002_02154bcc(x, y, menu->pSpriteSet_1a68_, var20, (Type_020b1300)(i + 0x4c), 0xff);
                    GetTextWindowEntryRect_0204c610(tacticsWindow, (short)(entryIndex + memberCount + 1), &entryX, &entryY, &entryWidth, &entryHeight);
                    DrawSpriteSetMetatileAt_ov002_02154bcc(entryX + windowX, entryY + windowY, menu->pSpriteSet_1a68_, Enum_ov002_0215ab60_21, (Type_020b1300)(memberIndex + 0x50), (Type_020b1300)(memberIndex + 9));
                }
            }
        }
    }
}
