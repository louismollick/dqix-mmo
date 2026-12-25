#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/OBJSpriteSet.h"

struct Struct_02000c9c_8;
extern "C" ARM unsigned char func_0200fb08(struct Struct_02000c9c_8* arg0);

struct SpriteAnimationList_0205a254;
struct SpriteAnimation_0205a254_2;
extern "C" ARM void SetSpriteAnimationPosition_020e27ec(struct SpriteAnimationList_0205a254* spriteList, int index, short x, short y);

struct SpriteAnimationList_0205a330;


struct TextWindowManager_0205d81c;
struct Struct_ov023_021da9b4 {
    char unknown_0_[0xac];
    short unknown_ac_;
    short unknown_ae_;
    char unknown_b0_[0xbc - 0xb0];
    short unknown_bc_;
    short unknown_be_;
};
extern "C" ARM struct Struct_ov023_021da9b4* FindTextWindow_0205d81c(struct TextWindowManager_0205d81c* windowManager, int windowId);
extern "C" ARM int IsTextWindowOpen_0204c7e0(unsigned char* textWindow);

// USA: func_ov023_021da9b4
extern "C" ARM void func_ov023_021da9b4(void* arg0) {
    GameState* var10 = GameState::GetInstance();

    if (*(void**)((char*)arg0 + 0x7d8) != 0) {
        signed char var11 = *(signed char*)((char*)arg0 + 0xc58);
        if (var11 >= 1 && var11 <= 8) {
            short var12 = 0x6c;
            short var13 = (short)(((var11 - 1) << 4) + 0x2b);
            GameState* var14 = GameState::GetInstance();
            int var15 = func_0200fb08((struct Struct_02000c9c_8*)var14);
            struct SpriteAnimationList_0205a254* var16 = *(struct SpriteAnimationList_0205a254**)((char*)arg0 + 0x7e0);
            if (var15 == 4) var12 = 0x64;
            ((OBJSpriteSet::List*)(var16))->SetSpriteOBJIndex(0, 0x78);
            ((OBJSpriteSet::List*)(var16))->PlaySpriteAnimation(0);
            struct SpriteAnimation_0205a254_2* var17 = ((SpriteAnimation_0205a254_2*)((OBJSpriteSet::List*)(var16))->GetSprite(0));
            if (var17 != NULL) {
                *(unsigned char*)((char*)var17 + 0x15) |= 8;
            }
            unsigned int var18 = var14->GetTickCount();
            ((OBJSpriteSet::List*)((struct SpriteAnimationList_0205a330*)var16))->UpdateAll(var18);
            SetSpriteAnimationPosition_020e27ec(var16, 0, var12, var13);
            ((OBJSpriteSet*)(*(void**)((char*)arg0 + 0x7d8)))->DrawAll();
        }
    }

    if (*(void**)((char*)arg0 + 0x7e4) == 0) {
        return;
    }
    struct Struct_ov023_021da9b4* var19 = FindTextWindow_0205d81c((struct TextWindowManager_0205d81c*)((char*)arg0 + 0x2b4), 1);
    if (var19 == 0) {
        return;
    }
    if (!IsTextWindowOpen_0204c7e0((unsigned char*)var19)) {
        return;
    }
    short var20 = (short)(var19->unknown_ac_ << 3);
    short var21 = (short)(var19->unknown_ae_ << 3);
    var20 = (short)(var20 + var19->unknown_bc_);
    var21 = (short)(var21 + var19->unknown_be_);

    struct SpriteAnimationList_0205a254* var22 = *(struct SpriteAnimationList_0205a254**)((char*)arg0 + 0x7ec);
    ((OBJSpriteSet::List*)(var22))->SetSpriteOBJIndex(0, 0x78);
    ((OBJSpriteSet::List*)(var22))->PlaySpriteAnimation(0);
    struct SpriteAnimation_0205a254_2* var23 = ((SpriteAnimation_0205a254_2*)((OBJSpriteSet::List*)(var22))->GetSprite(0));
    if (var23 != NULL) {
        *(unsigned char*)((char*)var23 + 0x15) |= 8;
    }
    unsigned int var24 = var10->GetTickCount();
    ((OBJSpriteSet::List*)((struct SpriteAnimationList_0205a330*)var22))->UpdateAll(var24);
    SetSpriteAnimationPosition_020e27ec(var22, 0, (short)(var20 - 8), (short)(var21 - 2));
    ((OBJSpriteSet*)(*(void**)((char*)arg0 + 0x7e4)))->DrawAll();
}
