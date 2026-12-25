#include "Input/Input.h"

#if defined(jpn)
#include <globaldefs.h>
#include <std_library_functions.h>
#include "Resource/CharacterCreationUI.h"

struct SoundEffectManager_02108760;
struct Struct_ov005_0215840c_2 { char unknown_0_[0x3c]; char name_3c_[1]; };
extern "C" void ConfigureStepCursor_ov009_02188c2c(CompanionCreationMenu_ov009_021842a0*);
extern "C" void SetStepCursorLayout_ov009_02188d9c(void*);
extern "C" void SetCursorRectToItem_ov009_02188e70(CompanionCreationMenu_ov009_021842a0*, int);
extern "C" int func_ov009_02185c58(void*);
extern "C" int func_ov009_02188ee8(CompanionCreationMenu_ov009_021842a0*);
extern "C" void func_ov009_0218ad0c(void*);
extern "C" void SetCompanionCreationStep_ov009_021855dc(unsigned char*, int);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern char data_ov009_0218bc59[];
extern const char gStringFormat_020ef078[];
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;

extern "C" ARM void UpdateCompanionCreationNameEntry_ov009_02186e00(CompanionCreationMenu_ov009_021842a0* menu)
{
    if (menu->subStep_c59_ == 0) {
        menu->nameKeyIndex_d8c_ = 0;
        ConfigureStepCursor_ov009_02188c2c(menu);
        SetStepCursorLayout_ov009_02188d9c(menu);
        SetCursorRectToItem_ov009_02188e70(menu, menu->nameKeyIndex_d8c_);
        menu->flags_d9c_ |= 1;
        menu->keyboardPage_d8d_ = menu->drawnKeyboardPage_d8e_ = 0;
        menu->flags_d9c_ &= ~0x800;
        if (menu->nameLengths_d8a_[menu->gender_da3_] != 0 && menu->names_d74_[menu->gender_da3_][8] == 0) {
            for (int i = 1; i < 5; i++) {
                if (menu->names_d74_[menu->gender_da3_][i * 2] == 0) {
                    for (int j = i; j < 5; j++)
                        memcpy(&menu->names_d74_[menu->gender_da3_][j * 2], data_ov009_0218bc59, 2);
                }
            }
            menu->flags_d9c_ |= 0x8000;
        }
        menu->subStep_c59_++;
    } else if (menu->subStep_c59_ == 1) {
        if (menu->flags_d9c_ & 0x80)
            return;
        if (!func_ov009_02185c58(menu->bannedWordChecker_dc_))
            return;
        int choice = func_ov009_02188ee8(menu);
        if (choice == -2) {
            func_ov009_0218ad0c(menu);
        } else if (choice == -3) {
            SetCompanionCreationStep_ov009_021855dc((unsigned char*)menu, 7);
        } else if (choice >= 101 && choice <= 108) {
            choice -= 100;
            if (choice <= menu->furthestSteps_da0_[menu->gender_da3_] && choice != menu->step_c58_)
                SetCompanionCreationStep_ov009_021855dc((unsigned char*)menu, (unsigned char)choice);
        }
        if (menu->flags_d9c_ & 0x400000) {
            menu->flags_d9c_ |= 0x2000;
            menu->subStep_c59_++;
        }
        if (menu->flags_d9c_ & 0x800) {
            if (choice == -2)
                menu->flags_d9c_ |= 0x1000000;
            Struct_ov005_0215840c_2* memberData = (Struct_ov005_0215840c_2*)menu->pMemberData_d88_;
            sprintf(memberData->name_3c_, gStringFormat_020ef078, menu->names_d74_[menu->gender_da3_]);
            SetCompanionCreationStep_ov009_021855dc((unsigned char*)menu, 9);
        }
    } else if (menu->subStep_c59_ == 2) {
        if (g_keyManager.TestKeysPressed(0x401) || g_touchInput.pressed_ != 0) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            menu->flags_d9c_ = (menu->flags_d9c_ & ~0x400000) | 0x2000;
            menu->subStep_c59_ = 1;
        } else if (g_keyManager.TestKeysPressed(2)) {
            menu->flags_d9c_ = (menu->flags_d9c_ & ~0x400000) | 0x2000;
            menu->subStep_c59_ = 1;
        }
    }
}

#else
#include <globaldefs.h>
#include <std_library_functions.h>
#include "GameState/GameState.h"

struct Struct_ov003_0215f4e4_2 {
    short x_0_;
    short y_2_;
    const char* unknown_4_;
    const char* unknown_8_;
    unsigned char unknown_c_;
    unsigned char unknown_d_;
    unsigned char sizeType_e_;
    unsigned char unknown_f_;
    char unknown_10_[4];
};

struct Struct_ov003_0215f4e4 {
    Struct_ov003_0215f4e4_2* pSelectedKey_0_;
    void* unknown_4_;
    char* unknown_8_;
    int textWidthLimit_c_;
    int unknown_10_;
    int textLengthLimit_14_;
    int repeatTimer_18_;
    short repeatedKey_1c_;
    unsigned char unknown_1e_;
    unsigned char font_1f_;
    unsigned char unknown_20_;
    unsigned char isVerticalWrapEnabled_21_;
    unsigned char unknown_22_;
    unsigned char unknown_23_;
    unsigned char isKeyRepeatEnabled_24_;
    char unknown_25_[3];

    void inline_ov009_02186e00(char* arg0, int arg1)
    {
        unknown_8_ = arg0;
        unknown_10_ = arg1;
    }
};

struct Struct_ov009_02186e00 {
    const char* pCode_0_;
    signed char width_4_;
};

struct Struct_ov009_02186e00_2 {
    char unknown_0_[4];
    int pageCount_4_;
    char unknown_8_[0x38];
};

struct Struct_ov005_0215840c_2 {
    char unknown_0_[0x3c];
    char name_3c_[1];
};

struct SoundEffectManager_02108760;
struct KeyMenuCursor_0205bef8;
struct MenuCursor_0205ba68;
struct MenuCursor_0205bacc;

extern "C" void func_ov003_0215f41c(Struct_ov003_0215f4e4* arg0, const char* arg1);
extern "C" Struct_ov009_02186e00* FindFontGlyph_0204254c(int text, int font);
extern "C" int UpdateKeyboard_ov003_0215f000(Struct_ov003_0215f4e4* keyboard, int ticks);
extern "C" int func_ov009_02188ee8(void* arg0);
extern "C" void CheckCompanionCreationName_ov009_02189a4c(void* menu);
extern "C" void SetCompanionCreationStep_ov009_021855dc(unsigned char* menu, int step);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" void func_ov023_021d9e60(char* arg0);
extern "C" Struct_ov003_0215f4e4_2* func_ov003_0215f4a4(Struct_ov003_0215f4e4* arg0, int arg1);
extern "C" void func_ov009_0218a8b8(void* arg0);
extern "C" void InitKeyMenuCursor_0205bef8(KeyMenuCursor_0205bef8* cursor);
extern "C" void SetMenuCursorGrid_0205ba68(MenuCursor_0205ba68* cursor, int columnCount, int rowCount, int isRowMajor);
extern "C" void SetMenuCursorItemCount_0205bacc(MenuCursor_0205bacc* cursor, int itemCount);
extern "C" void SetMenuCursorIndex_0205bb04(Struct_ov009_02186e00_2* cursor, int index);
extern "C" void func_ov003_0215f4e4(Struct_ov003_0215f4e4* arg0, int arg1);
extern "C" void GetButtonSize_ov003_0215ec68(int sizeType, short* width, short* height);

extern char data_ov009_0218ad26[];
extern char data_ov009_0218ad2a[];
extern char gSoundEffectManager_02108760[];
extern const char gStringFormat_020ef078[];

struct Struct_ov009_021842a0_2 {
    char unknown_0_[0xbc];
    Struct_ov003_0215f4e4_2* unknown_bc_;
    Struct_ov003_0215f4e4* pKeyboard_c0_;
    char unknown_c4_[0xbec - 0xc4];
    Struct_ov009_02186e00_2 unknown_bec_;
    char unknown_c2c_[0xc4c - 0xc2c];
    short cursorX_c4c_;
    short cursorY_c4e_;
    short cursorWidth_c50_;
    short cursorHeight_c52_;
    short unknown_c54_;
    short unknown_c56_;
    signed char step_c58_;
    unsigned char unknown_c59_;
    char unknown_c5a_[0xd88 - 0xc5a];
    Struct_ov005_0215840c_2* pMemberData_d88_;
    char unknown_d8c_[0xd9c - 0xd8c];
    unsigned int flags_d9c_;
    signed char unknown_da0_[2];
    unsigned char unknown_da2_;
    unsigned char gender_da3_;
    char unknown_da4_[0xdb0 - 0xda4];
    char** unknown_db0_;
    unsigned char unknown_db4_;
    unsigned char keyboardEvent_db5_;
};

// USA: UpdateCompanionCreationNameEntry_ov009_02186e00
extern "C" ARM void UpdateCompanionCreationNameEntry_ov009_02186e00(Struct_ov009_021842a0_2* menu)
{
    if (menu->unknown_c59_ == 0)
    {
        menu->pKeyboard_c0_->inline_ov009_02186e00(menu->unknown_db0_[menu->gender_da3_], 0x48);
        menu->pKeyboard_c0_->textLengthLimit_14_ = 8;
        menu->pKeyboard_c0_->font_1f_ = 0;
        menu->pKeyboard_c0_->isVerticalWrapEnabled_21_ = 0;
        menu->pKeyboard_c0_->isKeyRepeatEnabled_24_ = 1;
        func_ov003_0215f41c(menu->pKeyboard_c0_, data_ov009_0218ad26);
        menu->unknown_bc_ = menu->pKeyboard_c0_->pSelectedKey_0_;
        if (menu->unknown_bc_ != NULL)
            menu->pKeyboard_c0_->pSelectedKey_0_ = menu->unknown_bc_;
        menu->unknown_bc_ = NULL;
        Struct_ov009_02186e00* wideGlyph = FindFontGlyph_0204254c((int)data_ov009_0218ad2a, 0);
        if (wideGlyph != NULL)
            menu->pKeyboard_c0_->textWidthLimit_c_ = wideGlyph->width_4_ * 8 + 7;
        menu->unknown_c59_++;
    }
    else if (menu->unknown_c59_ == 1)
    {
        menu->pKeyboard_c0_->repeatTimer_18_ = 0;
        menu->pKeyboard_c0_->repeatedKey_1c_ = 0;
        menu->flags_d9c_ |= 1;
        menu->flags_d9c_ &= ~0x800;
        menu->flags_d9c_ |= 0x8100;
        menu->unknown_c59_++;
    }
    else if (menu->unknown_c59_ == 2)
    {
        if (menu->flags_d9c_ & 0x80)
            return;
        menu->keyboardEvent_db5_ = UpdateKeyboard_ov003_0215f000(menu->pKeyboard_c0_, GameState::GetInstance()->GetTickCount());
        int choice = func_ov009_02188ee8(menu);
        if (menu->keyboardEvent_db5_ != 0)
            choice = -1;
        int isNameChecked = 0;
        if (choice == -2)
        {
            isNameChecked = 1;
            CheckCompanionCreationName_ov009_02189a4c(menu);
        }
        else if (choice == -3)
        {
            SetCompanionCreationStep_ov009_021855dc((unsigned char*)menu, 7);
            return;
        }
        else if (choice >= 101 && choice <= 108)
        {
            choice -= 100;
            if (choice <= menu->unknown_da0_[menu->gender_da3_] && choice != menu->step_c58_)
            {
                SetCompanionCreationStep_ov009_021855dc((unsigned char*)menu, (unsigned char)choice);
                return;
            }
        }

        menu->flags_d9c_ |= 0x2000;
        switch (menu->keyboardEvent_db5_)
        {
        case 1:
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 2, 0);
            break;
        case 9:
            if (!g_keyManager.TestKeysPressed(1) && g_touchInput.pressed_ == 0)
                SetCompanionCreationStep_ov009_021855dc((unsigned char*)menu, 7);
            else
                PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            menu->flags_d9c_ |= 0x8100;
            break;
        case 2:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 11:
            if (!g_keyManager.TestKeysPressed(2))
                PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            menu->flags_d9c_ |= 0x8100;
            break;
        case 3:
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            menu->flags_d9c_ |= 0x8100;
            func_ov023_021d9e60((char*)menu);
            if (g_keyManager.TestKeysPressed(1))
            {
                Struct_ov003_0215f4e4_2* okKey = func_ov003_0215f4a4(menu->pKeyboard_c0_, 6);
                if (okKey != NULL)
                    menu->pKeyboard_c0_->pSelectedKey_0_ = okKey;
            }
            break;
        case 10:
            if (*menu->unknown_db0_[menu->gender_da3_] == 0)
                PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            if (isNameChecked == 0)
            {
                isNameChecked = 1;
                PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
                CheckCompanionCreationName_ov009_02189a4c(menu);
            }
            break;
        case 13:
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            break;
        case 12:
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            func_ov009_0218a8b8(menu);
            menu->flags_d9c_ |= 0x8100;
            return;
        default:
            menu->flags_d9c_ &= ~0x2000;
            if (g_keyManager.TestKeysPressed(4) && choice != -2)
            {
                if (menu->pKeyboard_c0_->pSelectedKey_0_ != NULL)
                {
                    func_ov009_0218a8b8(menu);
                    menu->flags_d9c_ |= 0x8100;
                    return;
                }
            }
            else if (g_keyManager.TestKeysPressed(0xc0))
            {
                menu->flags_d9c_ |= 0x2000;
            }
            break;
        }

        if (menu->keyboardEvent_db5_ != 0 && menu->keyboardEvent_db5_ != 8)
        {
            Struct_ov009_02186e00_2* keyCursor = &menu->unknown_bec_;
            InitKeyMenuCursor_0205bef8((KeyMenuCursor_0205bef8*)keyCursor);
            SetMenuCursorGrid_0205ba68((MenuCursor_0205ba68*)keyCursor, 11, 6, 1);
            SetMenuCursorItemCount_0205bacc((MenuCursor_0205bacc*)keyCursor, 0x42);
            keyCursor->pageCount_4_ = 1;
            SetMenuCursorIndex_0205bb04(keyCursor, 0);
        }
        if (g_keyManager.TestKeysPressed(8) && !(menu->flags_d9c_ & 0x8100) &&
            menu->pKeyboard_c0_->pSelectedKey_0_ != NULL && isNameChecked == 0)
            CheckCompanionCreationName_ov009_02189a4c(menu);
        if (menu->flags_d9c_ & 0x400000)
        {
            menu->flags_d9c_ |= 0x2000 | 0x1000000;
            menu->unknown_c59_++;
        }
        if (menu->flags_d9c_ & 0x800)
        {
            Struct_ov009_02186e00_2* resetKeyCursor = &menu->unknown_bec_;
            InitKeyMenuCursor_0205bef8((KeyMenuCursor_0205bef8*)resetKeyCursor);
            SetMenuCursorGrid_0205ba68((MenuCursor_0205ba68*)resetKeyCursor, 11, 6, 1);
            SetMenuCursorItemCount_0205bacc((MenuCursor_0205bacc*)resetKeyCursor, 0x42);
            resetKeyCursor->pageCount_4_ = 1;
            SetMenuCursorIndex_0205bb04(resetKeyCursor, 0);
            func_ov003_0215f4e4(menu->pKeyboard_c0_, 6);
            menu->flags_d9c_ |= 0x1000000;
            sprintf(menu->pMemberData_d88_->name_3c_, gStringFormat_020ef078, menu->unknown_db0_[menu->gender_da3_]);
            SetCompanionCreationStep_ov009_021855dc((unsigned char*)menu, 9);
        }
    }
    else if (menu->unknown_c59_ == 3)
    {
        if (g_keyManager.TestKeysPressed(0x401) || g_touchInput.pressed_ != 0)
        {
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            menu->flags_d9c_ = (menu->flags_d9c_ & ~0x1400000) | 0x2000;
            menu->unknown_c59_ = 2;
        }
        else if (g_keyManager.TestKeysPressed(2))
        {
            menu->flags_d9c_ = (menu->flags_d9c_ & ~0x1400000) | 0x2000;
            menu->unknown_c59_ = 2;
        }
    }

    Struct_ov003_0215f4e4_2* selectedKey = menu->pKeyboard_c0_->pSelectedKey_0_;
    if (selectedKey != NULL)
    {
        short buttonWidth;
        short buttonHeight;
        GetButtonSize_ov003_0215ec68(selectedKey->sizeType_e_, &buttonWidth, &buttonHeight);
        menu->cursorX_c4c_ = selectedKey->x_0_;
        menu->cursorY_c4e_ = selectedKey->y_2_;
        menu->cursorWidth_c50_ = buttonWidth;
        menu->cursorHeight_c52_ = buttonHeight;
    }
}

#endif
