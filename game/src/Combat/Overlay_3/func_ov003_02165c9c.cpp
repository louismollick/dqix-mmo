#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Resource/CharacterCreationUI.h"
#include "Resource/StringList.h"

struct MenuLayout_02080cc0;
struct MenuLayout_02080f8c;
struct MenuLayout_02080fa8;
struct MenuLayout_02081198;
struct MenuLayout_02081164;
struct PattyMember_0201099c_16;
struct Struct_ov003_0215f56c_3;
struct Struct_ov003_02165c9c_5;

extern "C" int HideMenuLayoutWindowTexts_02080b54(void* menuLayout, int windowId);
extern "C" int func_ov003_021614e8(int);
extern "C" void func_ov003_02166164(Struct_ov003_02165c9c_5*, int, int);
extern "C" void func_02042764(void* arg0, void* arg1, int arg2);
extern "C" int GetPattyMemberVocation_020865b0(PattyMember_0201099c_16*);
extern "C" int func_ov003_0215f56c(Struct_ov003_0215f56c_3*);
extern "C" int ShowMenuLayoutText_02080b40(void* menuLayout, int textId);
extern "C" void SetMenuLayoutTextColor_02080cc0(struct MenuLayout_02080cc0* menuLayout, int textId, int color);
extern "C" void SetMenuLayoutTextString_02080f8c(MenuLayout_02080f8c*, int, int);
extern "C" void SetMenuLayoutTextStringById_02080fe0(void*, int, int);
extern "C" void SetMenuLayoutTextValue_02080fa8(struct MenuLayout_02080fa8*, int, int);
extern "C" void SetMenuLayoutTextStringId_0208103c(void*, int, int);
extern "C" void GetMenuLayoutTextOffset_02080828(void*, int, short*, short*);
extern "C" void GetMenuLayoutTextSize_020808c8(void*, int, short*, short*);
extern "C" void SetMenuLayoutTextOffset_02080854(void*, int, int, int);
extern "C" void ShowPartyPlanningPageNumber_ov003_0215f5e8(void* menuLayout, int pageIndex, int itemCount);
extern "C" void GetPattyMemberLimit_ov003_02160c58(void* pattyMenu, short* outPattyMemberLimit, short* outFreeSlotCount);
extern "C" void SetMenuLayoutWindowTransparent_02081198(struct MenuLayout_02081198* menuLayout, int windowId, int isTransparent);
extern "C" void SetMenuLayoutWindowFrameless_02081164(struct MenuLayout_02081164* menuLayout, int windowId, int isFrameless);
extern "C" int OpenMenuLayoutWindow_020813ec(void* menuLayout, int windowId);
extern "C" void func_ov003_02160678(void* arg0);
extern "C" void SetNameTextSizes_ov003_02160794(void* pattyMenu);

struct Struct_ov003_02165c9c {
    signed char id_0_0_ : 6;
    char unknown_1_[1];
    unsigned char levels_2_[0xd];
    unsigned char revocationCounts_f_[0x140 - 0xf];
    char name_140_[0x34];
    unsigned char gender_174_0_ : 1;
    char unknown_175_[0x23c - 0x175];
};

struct Struct_ov003_02165c9c_2 {
    char unknown_0_[0xf7c];
    unsigned char memberCount_f7c_;
    char unknown_f7d_[0xf80 - 0xf7d];
    Struct_ov003_02165c9c pattyMembers_f80_[(0x2c8c - 0xf80) / 0x23c];
    char unknown_2c8c_[0x2c8c - 0xf80 - ((0x2c8c - 0xf80) / 0x23c) * 0x23c];
    unsigned char pattyMemberCount_2c8c_;
};

extern "C" void* GetParty_02010828(GameState*);

static inline Struct_ov003_02165c9c_2* inline_ov003_02165c9c() {
    return (Struct_ov003_02165c9c_2*)GetParty_02010828(GameState::GetInstance());
}

struct Struct_ov003_02165c9c_3 {
    short windowIds_0_[2];
};

struct Struct_ov003_0217f3ec_2 {
#if defined(jpn)
    char unknown_0_[0x18];
#else
    char unknown1_0_[0x10];
#endif
    Struct_ov003_02165c9c_3 pattyMemberListWindowIds_10_;
};

extern Struct_ov003_0217f3ec_2 data_ov003_0217f3ec;

struct Struct_ov003_02165c9c_4 {
#if defined(jpn)
    char unknown_0_[0x1c4];
    Struct_0201099c_3 stringList_2dc_;
    char unknown_1cc_[0x20c - 0x1cc];
    struct MenuLayout_02080cc0* pMenuLayout_324_;
    char unknown_210_[0x290 - 0x210];
    unsigned char genderIconIds_468_[4];
    char unknown_294_[0x2a8 - 0x294];
    short selectedMemberId_480_;
    char unknown_2aa_[0x2c7 - 0x2aa];
    signed char pageIndex_49f_;
    char unknown_2c8_[0x2e5 - 0x2c8];
    unsigned char firstNameTextId_4bd_;
#else
    char unknown1_0_[0x2dc];
    Struct_0201099c_3 stringList_2dc_;
    char unknown_2e4_[0x324 - 0x2e4];
    struct MenuLayout_02080cc0* pMenuLayout_324_;
    char unknown_328_[0x39c - 0x328];
    char nameTexts_39c_[4][0x30];
    char unknown_45c_[0x468 - 0x45c];
    unsigned char genderIconIds_468_[4];
    char unknown_46c_[0x480 - 0x46c];
    short selectedMemberId_480_;
    char unknown_482_[0x49f - 0x482];
    signed char pageIndex_49f_;
    char unknown_4a0_[0x4bd - 0x4a0];
    unsigned char firstNameTextId_4bd_;
#endif
};

struct Struct_ov003_02165c9c_6 {
#if defined(jpn)
    char unknown_0_[0x2a];
#else
    char unknown1_0_[0x36];
#endif
    short cursorTextId_36_;
};

// USA: OpenPattyMemberListWindowWithOthers_ov003_02165c9c
extern "C" ARM void OpenPattyMemberListWindowWithOthers_ov003_02165c9c(Struct_ov003_02165c9c_4* pattyMenu) {
    struct MenuLayout_02080cc0* menuLayout = pattyMenu->pMenuLayout_324_;
    Struct_ov003_02165c9c_2* party;
    int pattyMemberCount;
    Struct_ov003_02165c9c* pattyMember;
    short levelLabelTextId;
    short pattyMemberIndex;
    int vocationStringId;
    int emptyRowText;
    int othersText;
    int itemCount;
    int rowTextId;
    int hasOthersRow;
    int nameTextId;
    int revocationTextId;
    int color;
    short i;
    int nameTextOffset;
    short j;
    int vocationTextId;
    unsigned char revocationCount;
    int rowText;
    short vocationTextX, vocationTextY, vocationTextWidth, vocationTextHeight;
    short pattyMemberLimit, recruitableCount;
    Struct_ov003_02165c9c_3 windowIds;

    HideMenuLayoutWindowTexts_02080b54(menuLayout, 6);
    party = inline_ov003_02165c9c();
    pattyMemberCount = party->pattyMemberCount_2c8c_;
    nameTextId = 0x15;
    levelLabelTextId = 100;
    pattyMemberIndex = pattyMenu->pageIndex_49f_ * 4;
    vocationStringId = -1;
    revocationTextId = 0xcb;
    emptyRowText = ((int)((StringList*)(&pattyMenu->stringList_2dc_))->GetString(0x7530));
    othersText = ((int)((StringList*)(&pattyMenu->stringList_2dc_))->GetString(0x7531));
    pattyMenu->firstNameTextId_4bd_ = (unsigned char)nameTextId;
    memset(pattyMenu->genderIconIds_468_, 0, 4);
    if (func_ov003_021614e8((int)pattyMenu) == 0) {
        hasOthersRow = 1;
    } else {
        hasOthersRow = 0;
    }
    itemCount = pattyMemberCount + hasOthersRow;
    func_ov003_02166164((Struct_ov003_02165c9c_5*)pattyMenu, itemCount > 4, 1);
#if !defined(jpn)
    memset(pattyMenu->nameTexts_39c_, 0, sizeof(pattyMenu->nameTexts_39c_));
#endif

    for (i = 0; i < 4; i++) {
        pattyMember = &party->pattyMembers_f80_[pattyMemberIndex];
#if defined(jpn)
        SetMenuLayoutTextString_02080f8c((struct MenuLayout_02080f8c*)menuLayout, nameTextId, (int)pattyMember->name_140_);
#else
        nameTextOffset = i * 0x30;
        func_02042764(pattyMember->name_140_, (char*)pattyMenu->nameTexts_39c_ + nameTextOffset, 1);
        SetMenuLayoutTextString_02080f8c((struct MenuLayout_02080f8c*)menuLayout, nameTextId, (int)&pattyMenu->nameTexts_39c_[0][nameTextOffset]);
#endif
        if (GetPattyMemberVocation_020865b0((PattyMember_0201099c_16*)pattyMember) != 0) {
            vocationStringId = (short)(GetPattyMemberVocation_020865b0((PattyMember_0201099c_16*)pattyMember) + 0x11);
        }
        SetMenuLayoutTextStringById_02080fe0(menuLayout, (short)(nameTextId + 4), vocationStringId);
        SetMenuLayoutTextValue_02080fa8((struct MenuLayout_02080fa8*)menuLayout, (short)(nameTextId + 8),
                                   pattyMember->levels_2_[GetPattyMemberVocation_020865b0((PattyMember_0201099c_16*)pattyMember)]);
        color = func_ov003_0215f56c((Struct_ov003_0215f56c_3*)pattyMember);
        if (nameTextId == ((struct Struct_ov003_02165c9c_6*)menuLayout)->cursorTextId_36_ && color == 0xf) {
            color = 0xa;
        }
        if (pattyMemberIndex < pattyMemberCount) {
            if (pattyMember->id_0_0_ == pattyMenu->selectedMemberId_480_) {
                color = 5;
            }
            for (j = 0; j < 3; j++) {
                rowTextId = nameTextId + j * 4;
                SetMenuLayoutTextColor_02080cc0(menuLayout, (short)rowTextId, color);
                ShowMenuLayoutText_02080b40(menuLayout, (short)(unsigned int)rowTextId);
            }
#if !defined(jpn)
            SetMenuLayoutTextColor_02080cc0(menuLayout, levelLabelTextId, color);
            ShowMenuLayoutText_02080b40(menuLayout, levelLabelTextId);
#endif
            revocationCount = pattyMember->revocationCounts_f_[GetPattyMemberVocation_020865b0((PattyMember_0201099c_16*)pattyMember)];
            SetMenuLayoutTextStringId_0208103c(menuLayout, revocationTextId, (short)(revocationCount + 100));
            if (revocationCount != 0) {
                color = 5;
                if (revocationCount == 0xa) {
                    color = 0xd;
                }
                SetMenuLayoutTextColor_02080cc0(menuLayout, revocationTextId, color);
                vocationTextId = i + 0x19;
                GetMenuLayoutTextOffset_02080828(menuLayout, (short)vocationTextId, &vocationTextX, &vocationTextY);
                GetMenuLayoutTextSize_020808c8(menuLayout, (short)(unsigned int)vocationTextId, &vocationTextWidth, &vocationTextHeight);
#if defined(jpn)
                SetMenuLayoutTextOffset_02080854(menuLayout, revocationTextId, (short)(vocationTextX + vocationTextWidth + 1), (short)(vocationTextY + 2));
#else
                SetMenuLayoutTextOffset_02080854(menuLayout, revocationTextId, (short)(vocationTextX + vocationTextWidth + 1), vocationTextY);
#endif
                SetMenuLayoutTextColor_02080cc0(menuLayout, revocationTextId, color);
                ShowMenuLayoutText_02080b40(menuLayout, revocationTextId);
            }
            pattyMenu->genderIconIds_468_[i] = pattyMember->gender_174_0_ + 1;
        } else {
            rowText = emptyRowText;
            if (hasOthersRow != 0 && func_ov003_021614e8((int)pattyMenu) == 0) {
                hasOthersRow = 0;
                rowText = othersText;
            }
            SetMenuLayoutTextColor_02080cc0(menuLayout, nameTextId, color);
            ShowMenuLayoutText_02080b40(menuLayout, nameTextId);
            SetMenuLayoutTextString_02080f8c((struct MenuLayout_02080f8c*)menuLayout, nameTextId, rowText);
        }
        pattyMemberIndex++;
        nameTextId = (short)(nameTextId + 1);
        revocationTextId = (short)(revocationTextId + 1);
#if !defined(jpn)
        levelLabelTextId++;
#endif
    }

    ShowPartyPlanningPageNumber_ov003_0215f5e8(menuLayout, pattyMenu->pageIndex_49f_, itemCount);
    GetPattyMemberLimit_ov003_02160c58(pattyMenu, &pattyMemberLimit, &recruitableCount);
    party = inline_ov003_02165c9c();
    recruitableCount = recruitableCount - (party->memberCount_f7c_ - 1);
    SetMenuLayoutTextValue_02080fa8((struct MenuLayout_02080fa8*)menuLayout, 0x23, recruitableCount);
    SetMenuLayoutTextValue_02080fa8((struct MenuLayout_02080fa8*)menuLayout, 0x24, pattyMemberLimit);

    windowIds = data_ov003_0217f3ec.pattyMemberListWindowIds_10_;
    for (int k = 0; k < 2; k++) {
        short windowId = windowIds.windowIds_0_[k];
        SetMenuLayoutWindowTransparent_02081198((struct MenuLayout_02081198*)menuLayout, windowId, 1);
        SetMenuLayoutWindowFrameless_02081164((struct MenuLayout_02081164*)menuLayout, windowId, 1);
        OpenMenuLayoutWindow_020813ec(menuLayout, windowId);
    }
    func_ov003_02160678(pattyMenu);
    SetNameTextSizes_ov003_02160794(pattyMenu);
}
