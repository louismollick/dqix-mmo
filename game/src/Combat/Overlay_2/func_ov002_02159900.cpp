#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Resource/StringList.h"
#if defined(jpn)
#define REGION_LAYOUT(j,u) j
#define func_020dcf7c func_020de968
extern "C" void func_020de968(int arg0, void *arg1);
extern "C" void func_020474a8(void *arg0, int arg1, const char *arg2, char *arg3);
#else
#define REGION_LAYOUT(j,u) u
#endif

struct ItemTable_0201099c_10;
struct Struct_0201099c_3;
struct Struct_02046574_2;
struct MessageWindow_020465c0;
extern "C" void *GetWirelessLockTable_020e2ff8(void);
extern "C" void ReleaseWirelessLock_020e3428(void *lockTable, int lockId);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" char *FindItemData_020dedd0(struct ItemTable_0201099c_10 *itemTable, int itemId);
extern "C" void *memset(void *arg0, int arg1, unsigned int arg2);
extern "C" void ClearMessageParams_02046380(void *window);
extern "C" void *InitNoun_020e46c4(void *noun);
extern "C" void SetMessageString_02046574(struct Struct_02046574_2 *window, int index, char *text);
extern "C" void InitPartyMemberNoun_020e4bf4(void *noun, int partyMemberIndex);
extern "C" void __clear(void *arg0, int arg1);
#if !defined(jpn)
extern "C" void func_020dcf7c(int arg0, void *arg1);
#endif
extern "C" void SetMessageNumberWidth_020465f0(unsigned char *window, int index, unsigned char width);
extern "C" void SetMessageNumber_020465c0(struct MessageWindow_020465c0 *window, int index, int number);
extern "C" int AppendText_02042058(char *buffer, const char *text);
extern "C" void func_02046608(void *arg0, int arg1, int arg2, void *arg3, int arg4, int arg5, unsigned char arg6);
extern "C" void func_ov016_0218b5c0(int arg0, int arg1);

struct Struct_ov002_02159900 {
    char *pSingularText_0_;
    char *pPluralText_4_;
    int unknown_8_;
};

#define TXT(k) ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + REGION_LAYOUT(8, 0x20))))->GetString((k)))
#define BD0 (*(char **) (menu + REGION_LAYOUT(0x1a98, 0x1000 + 0xbd0)))

// USA: BuildItemUseMessage_ov002_02159900
extern "C" ARM void BuildItemUseMessage_ov002_02159900(char *menu, char *request, int isEffectApplied) {
    ReleaseWirelessLock_020e3428(GetWirelessLockTable_020e2ff8(), 1);
    GameState *gameState      = GameState::GetInstance();
    char *messageWindow            = (char *) GetMessageWindow_020421a0();
    unsigned char *effectResults = (unsigned char *) (request + 8);
    char *item            = FindItemData_020dedd0((struct ItemTable_0201099c_10 *) (menu + REGION_LAYOUT(0x750, 0x3ec + 0x400)),
                                                                           *(short *) (menu + REGION_LAYOUT(0x1aea, 0x1c00 + 0x22)));
    if (item == NULL) return;
#if defined(jpn)
    memset(*(void **) (menu + 0x1a98), 0, 0x800);
    memset(*(void **) (menu + 0x1a9c), 0, 0x800);
    ClearMessageParams_02046380(messageWindow);
    char *textBuffer = *(char **) (menu + 0x1a98);
    char *caster   = (char *)GetPartyMemberBaseByIndex_0200ff1c(gameState, *(signed char *) (request + 2));
    if (caster != NULL) {
        SetMessageString_02046574((struct Struct_02046574_2 *) messageWindow, 0, *(char **) (caster + 0x134));
    }
    char itemName[0x40];
    __clear(itemName, 0x40);
    func_020dcf7c(*(short *) (item + 0x18), itemName);
    SetMessageString_02046574((struct Struct_02046574_2 *) messageWindow, 1, itemName);
    char *target = (char *)GetPartyMemberBaseByIndex_0200ff1c(gameState, *(signed char *) (request + 4));
    if (target != NULL) {
        SetMessageString_02046574((struct Struct_02046574_2 *) messageWindow, 2, *(char **) (target + 0x134));
        SetMessageNumberWidth_020465f0((unsigned char *) messageWindow, 9, 0);
        SetMessageNumber_020465c0((struct MessageWindow_020465c0 *) messageWindow, 9, *(short *) (target + 4));
    }
#else
    memset(*(void **) (menu + 0x1000 + 0xbd0), 0, 0x960);
    memset(*(void **) (menu + 0x1000 + 0xbd4), 0, 0x960);
    ClearMessageParams_02046380(messageWindow);
    InitNoun_020e46c4(menu + 8);
    InitNoun_020e46c4(menu + 0x14);
    char *textBuffer = *(char **) (menu + 0x1000 + 0xbd0);
    char *caster   = (char *)GetPartyMemberBaseByIndex_0200ff1c(gameState, *(signed char *) (request + 2));
    if (caster != NULL) {
        SetMessageString_02046574((struct Struct_02046574_2 *) messageWindow, 0, *(char **) (caster + 0x134));
        InitPartyMemberNoun_020e4bf4(menu + 8, *(signed char *) (request + 2));
        *(char **) messageWindow = menu + 8;
    }
    struct Struct_ov002_02159900 itemNoun;
    char singularText[0x80];
    char pluralText[0x80];
    InitNoun_020e46c4(&itemNoun);
    __clear(singularText, 0x80);
    __clear(pluralText, 0x80);
    itemNoun.pSingularText_0_ = singularText;
    itemNoun.pPluralText_4_ = pluralText;
    func_020dcf7c(*(short *) (item + 0x18), &itemNoun);
    *(struct Struct_ov002_02159900 **) (messageWindow + 0x18) = &itemNoun;
    SetMessageString_02046574((struct Struct_02046574_2 *) messageWindow, 1, itemNoun.pSingularText_0_);
    char *target = (char *)GetPartyMemberBaseByIndex_0200ff1c(gameState, *(signed char *) (request + 4));
    if (target != NULL) {
        SetMessageString_02046574((struct Struct_02046574_2 *) messageWindow, 2, *(char **) (target + 0x134));
        InitPartyMemberNoun_020e4bf4(menu + 0x14, *(signed char *) (request + 4));
        *(char **) (messageWindow + 0x10) = menu + 0x14;
        SetMessageNumberWidth_020465f0((unsigned char *) messageWindow, 9, 0);
        SetMessageNumber_020465c0((struct MessageWindow_020465c0 *) messageWindow, 9, *(short *) (target + 4));
    }
#endif
    int messageId              = 0x7918;
    int secondMessageId              = 0x7919;
    unsigned char isTextBuilt = 0;
    switch ((*(unsigned int *) (item + 8) << 1) >> 27) {
        case 2:
            messageId = 0x7922;
            secondMessageId = 0x7923;
            break;
        case 3:
            if (effectResults[0] == 3) {
                messageId = 0x792c;
                secondMessageId = 0x7941;
            } else {
                messageId = 0x7936;
            }
            break;
        case 4:
            if (effectResults[0] == 3) {
                messageId = 0x792c;
                secondMessageId = 0x794b;
            } else {
                messageId = 0x7936;
            }
            break;
        case 5:
            if (isEffectApplied) {
                isTextBuilt = 1;
                AppendText_02042058(BD0, (const char *) TXT(0x792c));
                if (effectResults[0] == 3) {
                    AppendText_02042058(BD0, (const char *) TXT(8));
                    AppendText_02042058(BD0, (const char *) TXT(0x7941));
                }
                if (*(unsigned char *) (request + 0x20) == 3) {
                    AppendText_02042058(BD0, (const char *) TXT(8));
                    AppendText_02042058(BD0, (const char *) TXT(0x794b));
                }
            } else {
                messageId = 0x7936;
            }
            break;
        case 6:
            if (effectResults[0] == 3) {
                *(signed char *) (menu + REGION_LAYOUT(0x1ae8, 0x1000 + 0xc20))   = *(signed char *) (request + 2);
                *(short *) (menu + REGION_LAYOUT(0x1af0, 0x1c00 + 0x28))          = 0x792c;
                *(short *) (menu + REGION_LAYOUT(0x1af2, 0x1c00 + 0x2a))          = isTextBuilt - 1;
                *(short *) (menu + REGION_LAYOUT(0x22b8, 0x2400 + 0x88))          = 0x7955;
                *(unsigned char *) (menu + REGION_LAYOUT(0x22ba, 0x2000 + 0x48a)) = 1;
                return;
            }
            messageId = 0x7936;
            break;
        case 7:
            if (isEffectApplied) {
                isTextBuilt = 1;
#if defined(jpn)
                func_020474a8(messageWindow, 0xc, (const char *) TXT(0x792c), textBuffer + 0x700);
                AppendText_02042058(BD0, textBuffer + 0x700);
#else
                func_02046608(messageWindow, 0xc, TXT(0x792c), textBuffer + 0x860, 0xe3, 0, 1);
                AppendText_02042058(BD0, textBuffer + 0x860);
#endif
                int i;
                for (i = 0; i < *(unsigned char *) (request + 3); i++) {
                    if (effectResults[i * 6] == 3) {
                        secondMessageId = 0x7941;
                    } else {
                        secondMessageId = 0x233a;
                    }
                    if (secondMessageId >= 0) {
                        int targetIndex = *(signed char *) (request + i + 4);
                        char *targetMember = (char *)GetPartyMemberBaseByIndex_0200ff1c(gameState, targetIndex);
                        if (targetMember != NULL) {
                            ClearMessageParams_02046380(messageWindow);
#if defined(jpn)
                            SetMessageString_02046574((struct Struct_02046574_2 *) messageWindow, 2, *(char **) (targetMember + 0x134));
                            SetMessageNumber_020465c0((struct MessageWindow_020465c0 *) messageWindow, 9, targetIndex);
                            func_020474a8(messageWindow, 0xc, (const char *) TXT(secondMessageId), textBuffer + 0x700);
                            AppendText_02042058(BD0, (const char *) TXT(8));
                            AppendText_02042058(BD0, textBuffer + 0x700);
#else
                            SetMessageString_02046574((struct Struct_02046574_2 *) messageWindow, 2, *(char **) (targetMember + 0x134));
                            InitPartyMemberNoun_020e4bf4(menu + 0x14, targetIndex);
                            *(char **) (messageWindow + 0x10) = menu + 0x14;
                            SetMessageNumber_020465c0((struct MessageWindow_020465c0 *) messageWindow, 9, targetIndex);
                            func_02046608(messageWindow, 0xc, TXT(secondMessageId), textBuffer + 0x860, 0xe3, 0, 1);
                            AppendText_02042058(BD0, (const char *) TXT(8));
                            AppendText_02042058(BD0, textBuffer + 0x860);
#endif
                        }
                    }
                }
            } else {
                func_ov016_0218b5c0(1, -1);
                messageId = 0x7936;
                secondMessageId = 0x7919;
            }
            break;
        case 8:
            if (effectResults[0] != 3) {
                messageId = 0x7936;
                break;
            }
            SetMessageNumberWidth_020465f0((unsigned char *) messageWindow, isTextBuilt, isTextBuilt);
            SetMessageNumber_020465c0((struct MessageWindow_020465c0 *) messageWindow, 0, *(short *) (effectResults + 2));
            messageId = 0x792c;
            secondMessageId = 0x795f;
            break;
        case 9:
            messageId = 0x7968;
            if (effectResults[0] == 3) secondMessageId = 0x7969;
            break;
        case 12:
            messageId = 0x7986;
            secondMessageId = 0x7987;
            break;
        case 13:
            if (effectResults[0] == 3) {
                SetMessageNumberWidth_020465f0((unsigned char *) messageWindow, isTextBuilt, isTextBuilt);
                SetMessageNumber_020465c0((struct MessageWindow_020465c0 *) messageWindow, 0, *(short *) (effectResults + 2));
                int statNameId = -1;
                switch (*(short *) (item + 0x18)) {
                    case 0x561d: statNameId = 0x7991; break;
                    case 0x561e: statNameId = 0x7992; break;
                    case 0x561f: statNameId = 0x7993; break;
                    case 0x5620: statNameId = 0x7994; break;
                    case 0x5621: statNameId = 0x7995; break;
                    case 0x5622: statNameId = 0x7996; break;
                    case 0x5623: statNameId = 0x7998; break;
                    case 0x5624: statNameId = 0x7999; break;
                    case 0x5619: statNameId = 0x7997; break;
                }
                SetMessageString_02046574((struct Struct_02046574_2 *) messageWindow, 5, (char *) TXT(statNameId));
                messageId = 0x792c;
                secondMessageId = 0x7990;
            } else {
                messageId = 0x7936;
            }
            break;
        case 14:
            if (effectResults[0] != 3) {
                messageId = 0x7936;
                break;
            }
            SetMessageNumberWidth_020465f0((unsigned char *) messageWindow, isTextBuilt, isTextBuilt);
            SetMessageNumber_020465c0((struct MessageWindow_020465c0 *) messageWindow, 0, *(short *) (effectResults + 2));
            messageId = 0x792c;
            secondMessageId = 0x799b;
            break;
        case 15:
            messageId = 0x79a4;
            secondMessageId = 0x79a5;
            break;
        case 16:
            messageId = 0x79ae;
            secondMessageId = 0x79af;
            break;
        case 17:
            messageId = 0x79b8;
            secondMessageId = 0x79b9;
            break;
        case 18:
            messageId = 0x79c2;
            secondMessageId = 0x79c3;
            break;
        case 19:
            messageId = 0x79cc;
            secondMessageId = 0x79cd;
            break;
        case 20:
            messageId = 0x79d6;
            secondMessageId = 0x79d7;
            break;
        case 21:
            messageId = 0x79e0;
            secondMessageId = 0x79e1;
            break;
    }
    if (!isTextBuilt) {
        AppendText_02042058(BD0, (const char *) TXT(messageId));
        AppendText_02042058(BD0, (const char *) TXT(8));
        AppendText_02042058(BD0, (const char *) TXT(secondMessageId));
    }
#if defined(jpn)
    func_020474a8(messageWindow, 0xc, *(const char **) (menu + 0x1a98), *(char **) (menu + 0x1a9c));
    *(unsigned char *) (menu + 0x1af9) = 1;
    *(short *) (menu + 0x22b8)          = -1;
    *(unsigned char *) (menu + 0x22ba) = 0;
#else
    func_02046608(messageWindow, 0xc, *(int *) (menu + 0x1000 + 0xbd0), *(void **) (menu + 0x1000 + 0xbd4), 0xe3, 0, 1);
    *(unsigned char *) (menu + 0x1000 + 0xc31) = 1;
    *(short *) (menu + 0x2400 + 0x88)          = -1;
    *(unsigned char *) (menu + 0x2000 + 0x48a) = 0;
#endif
}
