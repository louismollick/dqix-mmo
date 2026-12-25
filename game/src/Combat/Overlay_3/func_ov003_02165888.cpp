#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Resource/CharacterCreationUI.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct MenuLayout_02080cc0;
struct MenuLayout_02080f8c;
struct MenuLayout_02080fa8;
struct MenuLayout_02081198;
struct MenuLayout_02081164;

extern "C" int HideMenuLayoutWindowTexts_02080b54(void* menuLayout, int windowId);
extern "C" int HideMenuLayoutText_02080b2c(void* menuLayout, int textId);
extern "C" int ShowMenuLayoutText_02080b40(void* menuLayout, int textId);
extern "C" void SetMenuLayoutTextColor_02080cc0(struct MenuLayout_02080cc0* menuLayout, int textId, int color);
extern "C" int GetPartyMemberHPColor_020dcc98(int partyMemberIndex);
extern "C" int* func_02053c6c(unsigned char* arg0);
extern "C" void SetMenuLayoutTextString_02080f8c(MenuLayout_02080f8c*, int, int);
extern "C" void SetMenuLayoutTextStringById_02080fe0(void*, int, int);
extern "C" void SetMenuLayoutTextValue_02080fa8(struct MenuLayout_02080fa8*, int, int);
extern "C" void SetMenuLayoutTextStringId_0208103c(void*, int, int);
extern "C" void GetMenuLayoutTextOffset_02080828(void*, int, short*, short*);
extern "C" void GetMenuLayoutTextSize_020808c8(void*, short, short*, short*);
extern "C" void SetMenuLayoutTextOffset_02080854(void*, int, int, int);
extern "C" void SetMenuLayoutWindowTransparent_02081198(struct MenuLayout_02081198* menuLayout, int windowId, int isTransparent);
extern "C" void SetMenuLayoutWindowFrameless_02081164(struct MenuLayout_02081164* menuLayout, int windowId, int isFrameless);
extern "C" int OpenMenuLayoutWindow_020813ec(void* menuLayout, int windowId);
extern "C" void func_ov003_02160678(void* arg0);
extern "C" void SetNameTextSizes_ov003_02160794(void* pattyMenu);

#if defined(jpn)
struct Struct_ov003_02165888_2 {
    char unknown_0_[0x16c];
    unsigned short unknown_16c_;
    char unknown_16e_[0x186 - 0x16e];
    unsigned char unknown_186_0_ : 8;
    char unknown_187_[0x49c - 0x187];
    unsigned char gender_49c_0_ : 1;
    char unknown_49d_[0x8b8 - 0x49d];
    int vocation_8b8_;
};

struct Struct_ov003_02165888_3 {
    char unknown_0_[0x2a];
    short cursorTextId_2a_;
};

struct Struct_ov003_02165888 {
    char unknown_0_[0x1c4];
    Struct_0201099c_3 stringList_1c4_;
    char unknown_1cc_[0x20c - 0x1cc];
    struct MenuLayout_02080cc0* pMenuLayout_20c_;
    char unknown_210_[0x290 - 0x210];
    unsigned char unknown_290_[4];
    char unknown_294_[0x2d5 - 0x294];
    unsigned char listedMemberCount_2d5_;
    char unknown_2d6_[0x2e5 - 0x2d6];
    unsigned char firstNameTextId_2e5_;
};

extern "C" ARM void OpenDropOffMemberListWindow_ov003_02165888(Struct_ov003_02165888* pattyMenu) {
    struct MenuLayout_02080cc0* var0 = pattyMenu->pMenuLayout_20c_;
    int var1;
    int var2;
    int var3;
    int var4;
    int var5;
    GameState* var6;
    GameObject* var7;
    char* var8;
    unsigned char* var9;
    unsigned char var10;
    short var11, var12, var13, var14;
    unsigned char var15;

    HideMenuLayoutWindowTexts_02080b54(var0, 0x13);
    var6 = GameState::GetInstance();

    var9 = (unsigned char*)pattyMenu + 0xd1 + 0x200;
    var1 = 0x55;
    pattyMenu->firstNameTextId_2e5_ = (unsigned char)var1;
    var10 = pattyMenu->listedMemberCount_2d5_;
    var3 = 0xcf;
    memset((unsigned char*)pattyMenu + 0x290, 0, 4);

    for (var15 = 0; var15 < 4; var15++) {
        var2 = 0xf;
        HideMenuLayoutText_02080b2c(var0, var3);

        if (var15 < var10) {
            int var16;
            struct Struct_ov003_02165888_2* var17;
            var7 = var6->GetPartyMemberByIndex(var9[var15]);
            if (var7 == 0) continue;

            for (var2 = 0; var2 < 3; var2++) {
                ShowMenuLayoutText_02080b40(var0, (short)(var1 + var2 * 4));
            }

            var2 = GetPartyMemberHPColor_020dcc98((signed char)var9[var15]);
            if (var1 == ((struct Struct_ov003_02165888_3*)var0)->cursorTextId_2a_ && var2 == 0xf) {
                var2 = 0xa;
            }
            for (var16 = 0; var16 < 3; var16++) {
                SetMenuLayoutTextColor_02080cc0(var0, (short)(var1 + var16 * 4), var2);
            }

            var4 = -1;
            var17 = (struct Struct_ov003_02165888_2*)func_02053c6c((unsigned char*)var7);
            ((unsigned char*)pattyMenu + var15)[0x290] = (unsigned char)(var17->gender_49c_0_ + 1);
            var8 = (char*)var7->baseStats_;
            SetMenuLayoutTextString_02080f8c((struct MenuLayout_02080f8c*)var0, var1, (int)var8);
            if (var17->vocation_8b8_ != 0) {
                var4 = (short)(var17->vocation_8b8_ + 0x11);
            }
            SetMenuLayoutTextStringById_02080fe0(var0, (short)(var1 + 4), var4);
            SetMenuLayoutTextValue_02080fa8(
                (struct MenuLayout_02080fa8*)var0, (short)(var1 + 8),
                *(unsigned short*)((char*)var17 + var17->vocation_8b8_ * 2 + 0x16c));

            {
                struct Struct_ov003_02165888_2* var18 = *(struct Struct_ov003_02165888_2**)((char*)var7 + 0x144);
                unsigned char* var19 = (unsigned char*)var18 + var18->vocation_8b8_;
                unsigned char var20 = var19[0x186];
                SetMenuLayoutTextStringId_0208103c(var0, var3, (short)(var20 + 0x64));
                if (var20 != 0) {
                    var2 = 5;
                    if (var20 == 0xa) {
                        var2 = 0xd;
                    }
                    SetMenuLayoutTextColor_02080cc0(var0, var3, var2);
                    ShowMenuLayoutText_02080b40(var0, var3);
                    var5 = var15 + 0x59;
                    GetMenuLayoutTextOffset_02080828(var0, (short)var5, &var11, &var12);
                    GetMenuLayoutTextSize_020808c8(var0, var5, &var13, &var14);
                    SetMenuLayoutTextOffset_02080854(var0, var3, (short)(var11 + var13 + 1), (short)(var12 + 2));
                    SetMenuLayoutTextColor_02080cc0(var0, var3, var2);
                    ShowMenuLayoutText_02080b40(var0, var3);
                }
            }
        } else {
            if (var1 == ((struct Struct_ov003_02165888_3*)var0)->cursorTextId_2a_) {
                var2 = 0xa;
            }
            ShowMenuLayoutText_02080b40(var0, var1);
            var8 = (char*)((int)((StringList*)(&pattyMenu->stringList_1c4_))->GetString(0x7530));
            SetMenuLayoutTextString_02080f8c((struct MenuLayout_02080f8c*)var0, var1, (int)var8);
            SetMenuLayoutTextColor_02080cc0(var0, var1, var2);
        }

        var1 = (short)(var1 + 1);
        var3 = (short)(var3 + 1);
    }

    SetMenuLayoutWindowTransparent_02081198((struct MenuLayout_02081198*)var0, 0x13, 1);
    SetMenuLayoutWindowFrameless_02081164((struct MenuLayout_02081164*)var0, 0x13, 1);
    OpenMenuLayoutWindow_020813ec(var0, 0x13);
    func_ov003_02160678(pattyMenu);
    SetNameTextSizes_ov003_02160794(pattyMenu);
}
#else
struct Struct_ov003_02154af4_4 {
    char unknown_0_[0x16c];
    unsigned short unknown_16c_;
    char unknown_16e_[0x186 - 0x16e];
    unsigned char unknown_186_0_ : 8;
    char unknown_187_[0x49c - 0x187];
    unsigned char gender_49c_0_ : 1;
    char unknown_49d_[0x950 - 0x49d];
    int vocation_950_;
};

struct Struct_ov003_02158334_2 {
    char unknown_0_[0x36];
    short cursorTextId_36_;
};

struct Struct_ov003_02165888 {
    char unknown_0_[0x2dc];
    Struct_0201099c_3 stringList_2dc_;
    char unknown_2e4_[0x324 - 0x2e4];
    struct MenuLayout_02080cc0* pMenuLayout_324_;
    char unknown_328_[0x468 - 0x328];
    unsigned char unknown_468_[4];
    char unknown_46c_[0x4ad - 0x46c];
    unsigned char listedMemberCount_4ad_;
    char unknown_4ae_[0x4bd - 0x4ae];
    unsigned char firstNameTextId_4bd_;
};

// USA: OpenDropOffMemberListWindow_ov003_02165888
extern "C" ARM void OpenDropOffMemberListWindow_ov003_02165888(Struct_ov003_02165888* pattyMenu) {
    struct MenuLayout_02080cc0* menuLayout = pattyMenu->pMenuLayout_324_;
    int nameTextId;
    int color;
    int revocationTextId;
    int vocationStringId;
    int vocationTextId;
    GameState* gameState;
    GameObject* partyMember;
    char* name;
    unsigned char* memberIndices;
    unsigned char memberCount;
    short vocationTextX, vocationTextY, vocationTextWidth, vocationTextHeight;
    unsigned char i;
    int levelLabelTextId;

    HideMenuLayoutWindowTexts_02080b54(menuLayout, 0x13);
    gameState = GameState::GetInstance();

    memberIndices = (unsigned char*)pattyMenu + 0xa9 + 0x400;
    nameTextId = 0x55;
    pattyMenu->firstNameTextId_4bd_ = (unsigned char)nameTextId;
    memberCount = pattyMenu->listedMemberCount_4ad_;
    levelLabelTextId = 0x68;
    revocationTextId = 0xcf;
    memset((unsigned char*)pattyMenu + 0x68 + 0x400, 0, 4);

    for (i = 0; i < 4; i++) {
        color = 0xf;
        HideMenuLayoutText_02080b2c(menuLayout, revocationTextId);

        if (i < memberCount) {
            int j;
            struct Struct_ov003_02154af4_4* memberData;
            partyMember = gameState->GetPartyMemberByIndex(memberIndices[i]);
            if (partyMember == 0) continue;

            for (color = 0; color < 3; color++) {
                ShowMenuLayoutText_02080b40(menuLayout, (short)(nameTextId + color * 4));
            }
            ShowMenuLayoutText_02080b40(menuLayout, levelLabelTextId);

            color = GetPartyMemberHPColor_020dcc98((signed char)memberIndices[i]);
            if (nameTextId == ((struct Struct_ov003_02158334_2*)menuLayout)->cursorTextId_36_ && color == 0xf) {
                color = 0xa;
            }
            for (j = 0; j < 3; j++) {
                SetMenuLayoutTextColor_02080cc0(menuLayout, (short)(nameTextId + j * 4), color);
            }
            SetMenuLayoutTextColor_02080cc0(menuLayout, levelLabelTextId, color);

            vocationStringId = -1;
            memberData = (struct Struct_ov003_02154af4_4*)func_02053c6c((unsigned char*)partyMember);
            ((unsigned char*)pattyMenu + i)[0x468] = (unsigned char)(memberData->gender_49c_0_ + 1);
            name = (char*)partyMember->baseStats_;
            SetMenuLayoutTextString_02080f8c((struct MenuLayout_02080f8c*)menuLayout, nameTextId, (int)name);
            if (memberData->vocation_950_ != 0) {
                vocationStringId = (short)(memberData->vocation_950_ + 0x11);
            }
            SetMenuLayoutTextStringById_02080fe0(menuLayout, (short)(nameTextId + 4), vocationStringId);
            SetMenuLayoutTextValue_02080fa8(
                (struct MenuLayout_02080fa8*)menuLayout, (short)(nameTextId + 8),
                *(unsigned short*)((char*)memberData + memberData->vocation_950_ * 2 + 0x16c));

            {
                struct Struct_ov003_02154af4_4* partyMemberData = *(struct Struct_ov003_02154af4_4**)((char*)partyMember + 0x150);
                unsigned char* revocationCountBase = (unsigned char*)partyMemberData + partyMemberData->vocation_950_;
                unsigned char revocationCount = revocationCountBase[0x186];
                SetMenuLayoutTextStringId_0208103c(menuLayout, revocationTextId, (short)(revocationCount + 0x64));
                if (revocationCount != 0) {
                    color = 5;
                    if (revocationCount == 0xa) {
                        color = 0xd;
                    }
                    SetMenuLayoutTextColor_02080cc0(menuLayout, revocationTextId, color);
                    ShowMenuLayoutText_02080b40(menuLayout, revocationTextId);
                    vocationTextId = i + 0x59;
                    GetMenuLayoutTextOffset_02080828(menuLayout, (short)vocationTextId, &vocationTextX, &vocationTextY);
                    GetMenuLayoutTextSize_020808c8(menuLayout, vocationTextId, &vocationTextWidth, &vocationTextHeight);
                    SetMenuLayoutTextOffset_02080854(menuLayout, revocationTextId, (short)(vocationTextX + vocationTextWidth + 1), vocationTextY);
                    SetMenuLayoutTextColor_02080cc0(menuLayout, revocationTextId, color);
                    ShowMenuLayoutText_02080b40(menuLayout, revocationTextId);
                }
            }
        } else {
            if (nameTextId == ((struct Struct_ov003_02158334_2*)menuLayout)->cursorTextId_36_) {
                color = 0xa;
            }
            ShowMenuLayoutText_02080b40(menuLayout, nameTextId);
            name = (char*)((int)((StringList*)(&pattyMenu->stringList_2dc_))->GetString(0x7530));
            SetMenuLayoutTextString_02080f8c((struct MenuLayout_02080f8c*)menuLayout, nameTextId, (int)name);
            SetMenuLayoutTextColor_02080cc0(menuLayout, nameTextId, color);
        }

        nameTextId = (short)(nameTextId + 1);
        revocationTextId = (short)(revocationTextId + 1);
        levelLabelTextId = (short)(levelLabelTextId + 1);
    }

    SetMenuLayoutWindowTransparent_02081198((struct MenuLayout_02081198*)menuLayout, 0x13, 1);
    SetMenuLayoutWindowFrameless_02081164((struct MenuLayout_02081164*)menuLayout, 0x13, 1);
    OpenMenuLayoutWindow_020813ec(menuLayout, 0x13);
    func_ov003_02160678(pattyMenu);
    SetNameTextSizes_ov003_02160794(pattyMenu);
}
#endif
