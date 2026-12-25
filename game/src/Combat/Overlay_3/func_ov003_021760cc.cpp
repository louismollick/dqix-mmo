#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"
#include <globaldefs.h>
#include "Resource/StringList.h"

struct ItemTable_0201099c_10;
struct Struct_0201099c_3;

struct Struct_ov003_021760cc {
    char unknown_0_[0x1a];
    unsigned short sellPrice_1a_;
};
struct Struct_ov003_021760cc_3 {
    void *pSingularText_0_;
    void *pPluralText_4_;
    int unknown_8_;
};
struct Struct_ov003_021760cc_4 {
#if defined(jpn)
    char unknown_0_[0x2c];
    char *pAppendedText_2c_;
    char *pMessageText_30_;
    char unknown_34_[0x868 - 0x34];
    int isOpen_868_;
    int textSoundType_86c_;
    int messageState_870_;
#else
    char unknown1_0_[0x10];
    void *pTargetNoun_10_;
    char unknown_14_[4];
    void *pItemNoun_18_;
    char unknown_1c_[0x60 - 0x1c];
    char *pAppendedText_60_;
    char *pMessageText_64_;
    char unknown_68_[0x998 - 0x68];
    int isOpen_998_;
    int textSoundType_99c_;
    int messageState_9a0_;
#endif
};
struct Struct_ov003_021760cc_5 {
    char unknown_0_[0xc];
    char stringList_c_[0x74 - 0xc];
    char unknown_74_[0x800];
    char unknown_874_[0xfec - 0x874];
    int loadTaskId_fec_;
    int textSoundType_ff0_;
    char unknown_ff4_[0x1004 - 0xff4];
    short mainMenuCursorTextId_1004_;
    char unknown_1006_[0x1036 - 0x1006];
    short messageId_1036_;
    short nextMessageId_1038_;
    short itemId_103a_;
    unsigned char quantity_103c_;
    char unknown_103d_;
    unsigned char state_103e_;
    unsigned char step_103f_;
    unsigned char messageStep_1040_;
    char unknown_1041_[2];
    signed char memberIndex_1043_;
    char unknown_1044_[2];
    unsigned short flags_1046_;
    short equippedItemId_1048_;
};

extern "C" int AppendText_02042058(char *, const char *);
extern "C" Struct_ov003_021760cc_4 *GetMessageWindow_020421a0();
extern "C" void __clear(void *, int);
extern "C" void InitNoun_020e46c4(void *);
extern "C" void func_020e5334(Struct_ov003_021760cc_3 *, void *, unsigned int, int);
extern "C" void ClearMessageParams_02046380(Struct_ov003_021760cc_4 *);
extern "C" void InitPartyMemberNoun_020e4bf4(void *, int);
extern "C" Struct_ov003_021760cc *FindItemData_020dedd0(ItemTable_0201099c_10 *, int);
extern "C" int GetShopItemPrice_ov003_02175898(char *, void *);
struct MessageWindow_020465c0;
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0 *, int, int);
#if defined(jpn)
extern "C" void StartMessage_0204500c(Struct_ov003_021760cc_4 *, const char *, int);
#else
extern "C" void StartMessage_0204500c(Struct_ov003_021760cc_4 *, const char *, int, int);
#endif
extern "C" void CloseShopItemInfoPanel_ov003_021749c0(char *);
extern "C" void ResetMessageWindow_02043204(char *);
extern "C" void CloseMessageWindow_02043124(Struct_ov003_021760cc_4 *);

extern const char gItemNamePath_ov003_02180b9f[];
extern const char gItemNameFileName_ov003_02180bb5[];

#if defined(jpn)
struct Struct_ov003_021760cc_2 {
    char unknown_0_[0xc];
    char stringList_c_[0x7ec - 0xc];
    unsigned char unknown_7ec_;
    char unknown_7ed_[3];
    char itemTable_7f0_[0xf68 - 0x7f0];
    int loadTaskId_f68_;
    int textSoundType_f6c_;
    char unknown_f70_[0xf80 - 0xf70];
    short mainMenuCursorTextId_f80_;
    char unknown_f82_[0xfb2 - 0xf82];
    short messageId_fb2_;
    short nextMessageId_fb4_;
    short itemId_fb6_;
    unsigned char quantity_fb8_;
    char unknown_fb9_;
    unsigned char state_fba_;
    unsigned char step_fbb_;
    unsigned char messageStep_fbc_;
    char unknown_fbd_[2];
    signed char memberIndex_fbf_;
    char unknown_fc0_[2];
    unsigned short flags_fc2_;
    short equippedItemId_fc4_;
};
struct Struct_02046574_2;
extern "C" void SetMessageString_02046574(Struct_02046574_2 *, int, char *);
extern const char data_ov003_0217eddd[];
extern const unsigned char data_ov003_0217e326[];
extern const unsigned char data_ov003_0217e320[];

// USA: UpdateShopMessage_ov003_021760cc
extern "C" ARM void UpdateShopMessage_ov003_021760cc(Struct_ov003_021760cc_2 *shop) {
    BackgroundLoader *var0 = BackgroundLoader::GetInstance();
    Struct_ov003_021760cc_4 *var1   = GetMessageWindow_020421a0();
    if (shop->messageStep_fbc_ == 0) {
        if (shop->loadTaskId_f68_ > 0) {
            var0->RemoveTask(shop->loadTaskId_f68_);
            shop->loadTaskId_f68_ = -1;
        }
        shop->loadTaskId_f68_ = var0->QueueLoadFile(data_ov003_0217eddd, 0);
        shop->messageStep_fbc_++;
    } else if (shop->messageStep_fbc_ == 1) {
        if (var0->GetTaskStatus(shop->loadTaskId_f68_)) {
            char var2[0x40];
            __clear(var2, 0x40);
            void *var3;
            unsigned int var4;
            var0->GetLoadedFileByID(shop->loadTaskId_f68_, &var3, &var4);
            if (var3) {
                if (shop->messageId_fb2_ == 0x1e && shop->equippedItemId_fc4_ != -1) {
                    GetStringFromNAT((char*)(var2), (void*)(var3), var4, shop->equippedItemId_fc4_);
                } else {
                    GetStringFromNAT((char*)(var2), (void*)(var3), var4, shop->itemId_fb6_);
                }
            }
            var0->RemoveTask(shop->loadTaskId_f68_);
            short var5 = shop->messageId_fb2_;
            ClearMessageParams_02046380(var1);
            GameObject *var6 = GameState::GetInstance()->GetPartyMemberByIndex(shop->memberIndex_fbf_);
            if (var6) {
                SetMessageString_02046574((Struct_02046574_2 *) var1, 0, (char *) var6->baseStats_);
            }
            Struct_ov003_021760cc *var7 = FindItemData_020dedd0((ItemTable_0201099c_10 *) shop->itemTable_7f0_, shop->itemId_fb6_);
            if (var7) {
                int var8;
                if (shop->mainMenuCursorTextId_f80_ == 4) {
                    var8 = GetShopItemPrice_ov003_02175898((char *) shop, var7);
                } else {
                    var8 = var7->sellPrice_1a_;
                }
                var8 *= shop->quantity_fb8_;
                SetMessageString_02046574((Struct_02046574_2 *) var1, 1, var2);
                SetMessageNumber_020465c0((MessageWindow_020465c0 *) var1, 0, var8);
                SetMessageNumber_020465c0((MessageWindow_020465c0 *) var1, 1, shop->quantity_fb8_);
            }
            unsigned char var9 = shop->unknown_7ec_;
            char *var10  = (char *) ((StringList*)((Struct_0201099c_3 *) shop->stringList_c_))->GetString((short) (data_ov003_0217e326[var9] + 0x25));
            char *var11 = (char *) ((StringList*)((Struct_0201099c_3 *) shop->stringList_c_))->GetString((short) (data_ov003_0217e320[var9] + 0x25));
            SetMessageString_02046574((Struct_02046574_2 *) var1, 2, var10);
            SetMessageString_02046574((Struct_02046574_2 *) var1, 3, var11);
            if (shop->flags_fc2_ & 0x200) {
                char *var12 = var1->pAppendedText_2c_;
                AppendText_02042058(var12, ((StringList*)((Struct_0201099c_3 *) shop->stringList_c_))->GetString(var5));
                char *var13 = var1->pMessageText_30_;
                memset(var13, 0, 0x800);
                memcpy(var13, var12, 0x800);
                StartMessage_0204500c(var1, var13, 0);
                shop->flags_fc2_ &= ~0x200;
            } else {
                StartMessage_0204500c(var1, ((StringList*)((Struct_0201099c_3 *) shop->stringList_c_))->GetString(var5), 0);
            }
            var1->textSoundType_86c_ = shop->textSoundType_f6c_;
            var1->isOpen_868_     = 1;
            shop->messageStep_fbc_++;
        }
    } else if (shop->messageStep_fbc_ == 2) {
        if (!(shop->flags_fc2_ & 0x40)) {
            if (var1->isOpen_868_ == 0) {
                shop->messageId_fb2_       = shop->nextMessageId_fb4_;
                shop->nextMessageId_fb4_      = -1;
                shop->state_fba_ = 9;
                shop->step_fbb_ = 0;
                if (shop->flags_fc2_ & 0x2000) {
                    CloseShopItemInfoPanel_ov003_021749c0((char *) shop);
                    shop->flags_fc2_ &= ~0x2000;
                }
            } else if (var1->messageState_870_ == 3) {
                *(unsigned char *) ((char *) GetMessageWindow_020421a0() + 0x17de) = 0;
                shop->messageId_fb2_  = shop->nextMessageId_fb4_;
                shop->nextMessageId_fb4_ = -1;
                if (shop->messageId_fb2_ < 0) {
                    if (shop->flags_fc2_ & 0x20) {
                        ResetMessageWindow_02043204((char *) var1);
                        CloseMessageWindow_02043124(var1);
                        shop->flags_fc2_ &= ~0x20;
                    }
                    if (shop->flags_fc2_ & 0x2000) {
                        CloseShopItemInfoPanel_ov003_021749c0((char *) shop);
                        shop->flags_fc2_ &= ~0x2000;
                    }
                }
                shop->messageStep_fbc_ = 0;
            }
        }
    }
}
#else
// USA: UpdateShopMessage_ov003_021760cc
extern "C" ARM void UpdateShopMessage_ov003_021760cc(Struct_ov003_021760cc_5 *shop) {
    BackgroundLoader *backgroundLoader = BackgroundLoader::GetInstance();
    Struct_ov003_021760cc_4 *messageWindow   = GetMessageWindow_020421a0();
    if (shop->messageStep_1040_ == 0) {
        if (shop->loadTaskId_fec_ >= 0) {
            backgroundLoader->RemoveTask(shop->loadTaskId_fec_);
            shop->loadTaskId_fec_ = -1;
        }
        shop->loadTaskId_fec_ = backgroundLoader->QueueLoadFileInGP2(gItemNamePath_ov003_02180b9f, gItemNameFileName_ov003_02180bb5, 0);
        shop->messageStep_1040_++;
    } else if (shop->messageStep_1040_ == 1) {
        if (backgroundLoader->GetTaskStatus(shop->loadTaskId_fec_)) {
            char singularText[0x48];
            char pluralText[0x48];
            Struct_ov003_021760cc_3 itemNoun;
            __clear(singularText, 0x48);
            __clear(pluralText, 0x48);
            InitNoun_020e46c4(&itemNoun);
            itemNoun.pSingularText_0_ = singularText;
            itemNoun.pPluralText_4_ = pluralText;
            char memberNoun[12];
            void *itemNameFile;
            unsigned int itemNameFileSize;
            backgroundLoader->GetLoadedFileByID(shop->loadTaskId_fec_, &itemNameFile, &itemNameFileSize);
            if (itemNameFile) {
                if (shop->messageId_1036_ == 0x1e && shop->equippedItemId_1048_ != -1) {
                    func_020e5334(&itemNoun, itemNameFile, itemNameFileSize, shop->equippedItemId_1048_);
                } else {
                    func_020e5334(&itemNoun, itemNameFile, itemNameFileSize, shop->itemId_103a_);
                }
            }
            backgroundLoader->RemoveTask(shop->loadTaskId_fec_);
            shop->loadTaskId_fec_ = -1;
            short messageId  = shop->messageId_1036_;
            ClearMessageParams_02046380(messageWindow);
            InitPartyMemberNoun_020e4bf4(memberNoun, shop->memberIndex_1043_);
            messageWindow->pTargetNoun_10_             = memberNoun;
            Struct_ov003_021760cc *item = FindItemData_020dedd0(
                (ItemTable_0201099c_10 *) (shop->unknown_74_ + 0x800), shop->itemId_103a_);
            if (item) {
                int totalPrice = (shop->mainMenuCursorTextId_1004_ == 4 ? GetShopItemPrice_ov003_02175898((char *) shop, item) : item->sellPrice_1a_);
                totalPrice *= shop->quantity_103c_;
                SetMessageNumber_020465c0((MessageWindow_020465c0 *) messageWindow, 0, totalPrice);
                SetMessageNumber_020465c0((MessageWindow_020465c0 *) messageWindow, 1, shop->quantity_103c_);
            }
            messageWindow->pItemNoun_18_ = &itemNoun;
            if (shop->flags_1046_ & 0x200) {
                char *appendedText = messageWindow->pAppendedText_60_;
                AppendText_02042058(
                    appendedText, ((StringList*)((Struct_0201099c_3 *) (shop->stringList_c_)))->GetString(messageId));
                char *messageText = messageWindow->pMessageText_64_;
                memset(messageText, 0, 0x960);
                memcpy(messageText, appendedText, 0x960);
                StartMessage_0204500c(messageWindow, messageText, 0, 0xe3);
                shop->flags_1046_ &= ~0x200;
            } else {
                StartMessage_0204500c(messageWindow,
                              ((StringList*)((Struct_0201099c_3 *) (shop->stringList_c_)))->GetString(messageId), 0,
                              0xe3);
            }
            messageWindow->textSoundType_99c_ = shop->textSoundType_ff0_;
            messageWindow->isOpen_998_     = 1;
            shop->messageStep_1040_++;
        }
    } else if (shop->messageStep_1040_ == 2) {
        if (!(shop->flags_1046_ & 0x40)) {
            if (messageWindow->isOpen_998_ == 0) {
                shop->messageId_1036_       = shop->nextMessageId_1038_;
                shop->nextMessageId_1038_      = -1;
                shop->state_103e_ = 9;
                shop->step_103f_ = 0;
                if (shop->flags_1046_ & 0x2000) {
                    CloseShopItemInfoPanel_ov003_021749c0((char *) shop);
                    shop->flags_1046_ &= ~0x2000;
                }
            } else if (messageWindow->messageState_9a0_ == 3) {
                *(unsigned char *) ((char *) GetMessageWindow_020421a0() + 0x19ae) = 0;
                shop->messageId_1036_                                                                = shop->nextMessageId_1038_;
                shop->nextMessageId_1038_                                                               = -1;
                if (shop->messageId_1036_ < 0) {
                    if (shop->flags_1046_ & 0x20) {
                        ResetMessageWindow_02043204((char *) messageWindow);
                        CloseMessageWindow_02043124(messageWindow);
                        shop->flags_1046_ &= ~0x20;
                    }
                    if (shop->flags_1046_ & 0x2000) {
                        CloseShopItemInfoPanel_ov003_021749c0((char *) shop);
                        shop->flags_1046_ &= ~0x2000;
                    }
                }
                shop->messageStep_1040_ = 0;
            }
        }
    }
}
#endif
