#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Resource/CharacterCreationUI.h"
#include "Resource/StringList.h"

struct MenuLayout_0207fdcc_2;
struct MenuLayout_02080f8c;
struct Struct_ov006_02159fb0;
struct Struct_ov006_0215a00c;
struct Struct_ov006_0215a00c_2 { char unknown_0_[4]; short partyMemberIndex_4_; };
struct Struct_0207d538 { int unknown_0_[3]; };

struct MessageWindow_020465c0 {
    void* unknown_0_;
    char unknown_4_[0x14];
    void* pItemNoun_18_;
    char unknown_1c_[0x40];
    char* pTextBuffer_5c_;
};

struct Struct_01ff8b48_23 { char unknown_0_[0x7c]; };
struct Struct_ov006_0215a00c_3 { char unknown_0_[5]; signed char codeLength_5_0_:6; };

struct Struct_ov006_0215a00c_4 {
    char unknown_0_[0x4c];
    int tickCount_4c_;
    char unknown_50_[0x78 - 0x50];
    short ingredientIds_78_[3];
    short messageId_7e_;
    unsigned short shownLength_80_;
    short recipeChance_82_;
    char unknown_84_[3];
    unsigned char batchCount_87_;
    char unknown_88_[0x92 - 0x88];
    unsigned char messageStep_92_;
    char unknown_93_[1];
    unsigned short flags_94_;
    char unknown_96_[2];
};

struct Struct_ov006_0215a00c_5 {
    int typingProgress_0_;
    char unknown_4_[0x10];
    void* pMenuLayout_14_;
    char unknown_18_[0x1c];
    int pRecipe_34_;
    char unknown_38_[0x158 - 0x38];
    struct Struct_0201099c_3 stringList_158_;
    char unknown_160_[0x170 - 0x160];
    struct Struct_01ff8b48_23 itemNames_170_;
    short itemId_1ec_;
    char unknown_1ee_[0x300 - 0x1ee];
    struct Struct_ov006_0215a00c_4 unknown_300_;
    char unknown_398_[0x3b0 - 0x398];
    int messageTextSoundMode_3b0_;
};

extern "C" void ShowMenuLayoutWindow_02080c20(struct MenuLayout_0207fdcc_2*, int);
extern "C" void OpenMenuLayoutWindow_020813ec(void*, int);
extern "C" struct MessageWindow_020465c0* GetMessageWindow_020421a0();
extern "C" void ClearMessageParams_02046380(struct MessageWindow_020465c0*);
extern "C" void* FindNounInTable_020e5294(void*, int);
extern "C" void SetMessageNumber_020465c0(struct MessageWindow_020465c0*, int, int);
extern "C" void InitPartyMemberNoun_020e4bf4(void*, int);
extern "C" void func_02046608(struct MessageWindow_020465c0*, int, const char*, char*, int, int, unsigned char);
extern "C" char* FindFontGlyph_0204254c(int, int);
extern "C" void __clear(void*, int);
extern "C" void SetMenuLayoutTextString_02080f8c(MenuLayout_02080f8c*, int, int);
extern "C" void func_ov006_02159fb0(struct Struct_ov006_02159fb0*);
extern char data_ov006_0215ffd2[];
extern char data_ov006_0215ffea[];

// USA: TypeKrakPotMessage_ov006_0215a00c
extern "C" ARM void TypeKrakPotMessage_ov006_0215a00c(struct Struct_ov006_0215a00c_5* menu) {
    char shownText[0x400];
    struct Struct_0207d538 leaderNoun;
    int var2;

    unsigned char messageStep = menu->unknown_300_.messageStep_92_;
    if (messageStep == 0) {
        if (menu->unknown_300_.flags_94_ & 0x20) {
            ShowMenuLayoutWindow_02080c20((struct MenuLayout_0207fdcc_2*)menu->pMenuLayout_14_, 0);
            OpenMenuLayoutWindow_020813ec(menu->pMenuLayout_14_, 0);
        }
        menu->unknown_300_.flags_94_ &= ~0x20;
        menu->unknown_300_.shownLength_80_ = 0;
        if (((int)((StringList*)(&menu->stringList_158_))->GetString(menu->unknown_300_.messageId_7e_)) == 0) {
            menu->unknown_300_.messageId_7e_ = -1;
        }
        menu->messageTextSoundMode_3b0_ = -1;
        menu->unknown_300_.messageStep_92_ = menu->unknown_300_.messageStep_92_ + 1;
        return;
    }
    if (messageStep == 1) {
        struct MessageWindow_020465c0* messageWindow = GetMessageWindow_020421a0();
        char* textBuffer = messageWindow->pTextBuffer_5c_;
        memset(textBuffer, 0, 0x960);
        ClearMessageParams_02046380(messageWindow);

        unsigned short roundedChance = 0;
        if (menu->pRecipe_34_ != 0) {
            void* itemNoun = FindNounInTable_020e5294(&menu->itemNames_170_, menu->itemId_1ec_);
            if (itemNoun != 0) {
                messageWindow->pItemNoun_18_ = itemNoun;
            }
            roundedChance = (unsigned short)((menu->unknown_300_.recipeChance_82_ / 10) * 10);
        }
        SetMessageNumber_020465c0(messageWindow, 0, menu->unknown_300_.batchCount_87_);
        SetMessageNumber_020465c0(messageWindow, 1, roundedChance);

        struct Struct_ov006_0215a00c_2* currentLeader = (struct Struct_ov006_0215a00c_2*)((GameState*)((struct Struct_ov006_0215a00c*)GameState::GetInstance()))->GetUnknownGameObject();
        if (currentLeader != 0) {
            InitPartyMemberNoun_020e4bf4(&leaderNoun, currentLeader->partyMemberIndex_4_);
            messageWindow->unknown_0_ = &leaderNoun;
        }

        short* ingredientMessageIds = (short*)data_ov006_0215ffd2;
        for (var2 = 0; ; var2++) {
            short ingredientMessageId = *ingredientMessageIds;
            if (ingredientMessageId < 0) break;
            if (ingredientMessageId == menu->unknown_300_.messageId_7e_) {
                void* ingredientNoun = FindNounInTable_020e5294(&menu->itemNames_170_, menu->unknown_300_.ingredientIds_78_[var2]);
                if (ingredientNoun != 0) {
                    messageWindow->pItemNoun_18_ = ingredientNoun;
                }
                break;
            }
            ingredientMessageIds++;
        }

        const char* text = (const char*)((int)((StringList*)(&menu->stringList_158_))->GetString(menu->unknown_300_.messageId_7e_));
        func_02046608(messageWindow, 0xc, text, textBuffer, 0xe3, 0, 1);

        char* textCursor = textBuffer + menu->unknown_300_.shownLength_80_;
        unsigned short shownLength = menu->unknown_300_.shownLength_80_;
        int previousProgress = menu->typingProgress_0_ >> 4;
        menu->typingProgress_0_ += (menu->unknown_300_.tickCount_4c_ << 4);
        var2 = menu->typingProgress_0_ >> 4;
        int charactersToAdd = var2 - previousProgress;
        if (menu->typingProgress_0_ >= 0xffffff) {
            menu->typingProgress_0_ = 0;
        }

        int i = 0;
        int var18 = 1;
        while (i < charactersToAdd) {
            signed char character = ((signed char*)textCursor)[0];
            if (character == 0) break;
            signed char codeLength = 1;
            if (character == 0x5c && ((signed char*)textCursor)[1] == 0x6e) {
                textCursor += 2;
                shownLength += 2;
            } else {
                Struct_ov006_0215a00c_3* glyph = (Struct_ov006_0215a00c_3*)FindFontGlyph_0204254c((int)textCursor, 1);
                if (glyph != 0) {
                    codeLength = glyph->codeLength_5_0_;
                }
                textCursor += codeLength;
                shownLength = (unsigned short)(shownLength + codeLength);
            }
            i++;
        }
        if (menu->unknown_300_.shownLength_80_ >= shownLength) {
            menu->unknown_300_.messageId_7e_ = -1;
        }
        menu->unknown_300_.shownLength_80_ = shownLength;
        __clear(shownText, 0x400);
        memcpy(shownText, textBuffer, shownLength);
        SetMenuLayoutTextString_02080f8c((struct MenuLayout_02080f8c*)menu->pMenuLayout_14_, 1, (int)shownText);
        OpenMenuLayoutWindow_020813ec(menu->pMenuLayout_14_, 1);
        ShowMenuLayoutWindow_02080c20((struct MenuLayout_0207fdcc_2*)menu->pMenuLayout_14_, 1);
        menu->messageTextSoundMode_3b0_ = 1;

        short* silentMessageIds = (short*)data_ov006_0215ffea;
        for (;;) {
            short silentMessageId = *silentMessageIds;
            if (silentMessageId < 0) break;
            if (silentMessageId == menu->unknown_300_.messageId_7e_) {
                menu->messageTextSoundMode_3b0_ = -1;
                break;
            }
            silentMessageIds++;
        }
        func_ov006_02159fb0((struct Struct_ov006_02159fb0*)menu);
    }
}
