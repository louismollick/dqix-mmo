#include "GameState/GameState.h"
#include "Resource/StringList.h"

struct MessageWindow_020465c0;
struct Struct_02046574_2;
struct Struct_0201099c_3;
struct Struct_020444bc;

struct Struct_ov003_02160f4c {
    unsigned char gender_0_0_ : 1;
};

extern "C" void *GetMessageWindow_020421a0(void);
extern "C" void ClearMessageParams_02046380(void *window);
extern "C" void *GetParty_02010828(GameState *gameState);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0 *window, int index, int number);
extern "C" void *__clear(void *arg0, int arg1);
extern "C" void SetMessageString_02046574(Struct_02046574_2 *window, int index, char *text);
extern "C" void InitPartyMemberNoun_020e4bf4(void *noun, int partyMemberIndex);
extern "C" void *FindPattyMemberById_ov003_02160bf8(void *unused, int id);
extern "C" void func_02042764(void *arg0, void *arg1, int arg2);
extern "C" void SetNoun_020e4b34(void *, const char *, void *, unsigned int, unsigned char, unsigned char, unsigned char,
                              unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
#if !defined(jpn)
extern "C" void StartMessage_0204500c(void *window, void *text, int arg2, int arg3);
#endif
extern "C" void func_020444bc(Struct_020444bc *arg0);
extern "C" void ResetMessageWindow_02043204(char *window);
extern "C" void CloseMessageWindow_02043124(char *window);
extern "C" void SetPattyMenuWindowCursorMark_ov003_02166f80(void *pattyMenu, int windowId, int hasCursorMark);

// USA: UpdatePattyMenuMessage_ov003_02160f4c
#if defined(jpn)
extern "C" void StartMessage_0204500c(void *window, void *text, int arg2);
extern "C" ARM void UpdatePattyMenuMessage_ov003_02160f4c(unsigned char *pattyMenu) {
    unsigned char *messageWindow = (unsigned char *) GetMessageWindow_020421a0();

    if (pattyMenu[0x2cd] == 0) {
        ClearMessageParams_02046380(messageWindow);
        if (*(unsigned int *) (pattyMenu + 0x28c) & 4) {
            unsigned char *selectedEntry = pattyMenu + *(short *) (pattyMenu + 0x200 + 0xc0) * 0x1b;
            if ((signed char) selectedEntry[1] != 0) {
                SetMessageString_02046574((Struct_02046574_2 *) messageWindow, 0, (char *) (selectedEntry + 1));
            } else {
                SetMessageString_02046574(
                    (Struct_02046574_2 *) messageWindow, 0,
                    (char *) ((void*)((StringList*)((Struct_0201099c_3 *) (pattyMenu + 0x1c4)))->GetString(0x7530)));
            }
            *(unsigned int *) (pattyMenu + 0x28c) &= ~4u;
        }
        if (*(unsigned int *) (pattyMenu + 0x28c) & 0x10) {
            char *partyMember = (char *) GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), *(short *) (pattyMenu + 0x200 + 0xaa));
            if (partyMember != 0) {
                SetMessageString_02046574((Struct_02046574_2 *) messageWindow, 0, *(char **) (partyMember + 0x134));
            }
            *(unsigned int *) (pattyMenu + 0x28c) &= ~0x10u;
            if (*(short *) (pattyMenu + 0x200 + 0xac) == 0x54) {
                *(unsigned int *) (pattyMenu + 0x28c) |= 0x10;
            }
        } else if ((*(unsigned int *) (pattyMenu + 0x28c) & 0x28) || *(short *) (pattyMenu + 0x200 + 0xac) == 0xe) {
            unsigned char *pattyMember = (unsigned char *) FindPattyMemberById_ov003_02160bf8(pattyMenu, *(short *) (pattyMenu + 0x200 + 0xa8));
            if (pattyMember != 0) {
                SetMessageString_02046574((Struct_02046574_2 *) messageWindow, 0, (char *) (pattyMember + 0x140));
            }
            *(unsigned int *) (pattyMenu + 0x28c) &= ~0x28u;
        }
        short messageId            = *(short *) (pattyMenu + 0x200 + 0xac);
        unsigned char hasNextPageMarker = 1;
        if (messageId == 8 || messageId == 0x3d) hasNextPageMarker = 0;
        void *text = ((void*)((StringList*)((Struct_0201099c_3 *) (pattyMenu + 0x1c4)))->GetString(messageId));
        if (text == 0) {
            *(short *) (pattyMenu + 0x200 + 0xac) = *(short *) (pattyMenu + 0x200 + 0xae);
            *(short *) (pattyMenu + 0x200 + 0xae) = -1;
            text = ((void*)((StringList*)((Struct_0201099c_3 *) (pattyMenu + 0x1c4)))->GetString(*(short *) (pattyMenu + 0x200 + 0xac)));
        }
        StartMessage_0204500c(messageWindow, text, 0);
        *(int *) (messageWindow + 0x868) = 1;
        *(int *) (messageWindow + 0x86c) = 2;
        messageWindow[0x1000 + 0x7fb]    = hasNextPageMarker;
        pattyMenu[0x2cd]++;
        if (*(unsigned int *) (pattyMenu + 0x28c) & 0x4000) {
            pattyMenu[0x2ce] = 0;
        }
        if (*(unsigned int *) (pattyMenu + 0x28c) & 0x4000000) {
            messageWindow[0x1000 + 0x7fb] = 0;
            *(unsigned int *) (pattyMenu + 0x28c) &= ~0x4000000u;
        }
        if (*(unsigned int *) (pattyMenu + 0x28c) & 0x8000000) {
            messageWindow[0x1000 + 0x7ff] |= 0x20;
            *(unsigned int *) (pattyMenu + 0x28c) &= ~0x8000000u;
        }
    } else if (pattyMenu[0x2cd] == 1) {
        if (*(int *) (messageWindow + 0x870) == 2 && (*(unsigned int *) (pattyMenu + 0x28c) & 0x4000) && ++pattyMenu[0x2ce] > 0x3c) {
            func_020444bc((Struct_020444bc *) messageWindow);
        }
        if (*(int *) (messageWindow + 0x868) == 0) {
            *(short *) (pattyMenu + 0x200 + 0xac) = *(short *) (pattyMenu + 0x200 + 0xae);
            *(short *) (pattyMenu + 0x200 + 0xae) = -1;
            pattyMenu[0x2cb]                      = 0x10;
            pattyMenu[0x2cd]                      = 0;
        } else if (*(int *) (messageWindow + 0x870) == 3) {
            *(short *) (pattyMenu + 0x200 + 0xac) = *(short *) (pattyMenu + 0x200 + 0xae);
            *(short *) (pattyMenu + 0x200 + 0xae) = -1;
            if (*(short *) (pattyMenu + 0x200 + 0xac) < 0) {
                if (*(unsigned int *) (pattyMenu + 0x28c) & 2) {
                    ResetMessageWindow_02043204((char *) messageWindow);
                    CloseMessageWindow_02043124((char *) messageWindow);
                    *(unsigned int *) (pattyMenu + 0x28c) &= ~2u;
                }
                if (*(unsigned int *) (pattyMenu + 0x28c) & 0x2000) {
                    *(unsigned int *) (pattyMenu + 0x28c) &= ~0x2000u;
                    SetPattyMenuWindowCursorMark_ov003_02166f80(pattyMenu, *(short *) (pattyMenu + 0x200 + 0xb0), 0);
                }
            }
            pattyMenu[0x2cd] = 0;
        }
    }
}
#else
extern "C" ARM void UpdatePattyMenuMessage_ov003_02160f4c(unsigned char *pattyMenu) {
    unsigned char *messageWindow = (unsigned char *) GetMessageWindow_020421a0();
    char nameText[0x30];
    char noun[0xc];

    if (pattyMenu[0x4a5] == 0) {
        ClearMessageParams_02046380(messageWindow);
        GameState *gameState    = GameState::GetInstance();
        unsigned char *party = (unsigned char *) GetParty_02010828(gameState);
        SetMessageNumber_020465c0((MessageWindow_020465c0 *) messageWindow, 0, party[0xf7c] - 1);
        __clear(nameText, 0x30);
        if (*(unsigned int *) (pattyMenu + 0x464) & 4) {
            unsigned char *selectedEntry = pattyMenu + *(short *) (pattyMenu + 0x400 + 0x98) * 0x37;
            if ((signed char) selectedEntry[1] != 0) {
                SetMessageString_02046574((Struct_02046574_2 *) messageWindow, 0, (char *) (selectedEntry + 1));
            } else {
                SetMessageString_02046574(
                    (Struct_02046574_2 *) messageWindow, 0,
                    (char *) ((void*)((StringList*)((Struct_0201099c_3 *) (pattyMenu + 0x2dc)))->GetString(0x7530)));
            }
            *(unsigned int *) (pattyMenu + 0x464) &= ~4u;
        }
        if (*(unsigned int *) (pattyMenu + 0x464) & 0x10) {
            InitPartyMemberNoun_020e4bf4(noun, *(short *) (pattyMenu + 0x400 + 0x82));
            *(void **) (messageWindow + 0x10) = noun;
            *(unsigned int *) (pattyMenu + 0x464) &= ~0x10u;
            if (*(short *) (pattyMenu + 0x400 + 0x84) == 0x54 || *(short *) (pattyMenu + 0x400 + 0x84) == 0x55) {
                *(unsigned int *) (pattyMenu + 0x464) |= 0x10;
            }
        } else if ((*(unsigned int *) (pattyMenu + 0x464) & 0x28) || *(short *) (pattyMenu + 0x400 + 0x84) == 0xe) {
            unsigned char *pattyMember = (unsigned char *) FindPattyMemberById_ov003_02160bf8(pattyMenu, *(short *) (pattyMenu + 0x400 + 0x80));
            if (pattyMember != 0) {
                func_02042764(pattyMember + 0x140, nameText, 1);
                SetNoun_020e4b34(noun, nameText, 0, 0, 0, 0, 0, ((Struct_ov003_02160f4c *) (pattyMember + 0x174))->gender_0_0_, 0, 1, 0, 1);
                *(void **) (messageWindow + 0x10) = noun;
            }
            *(unsigned int *) (pattyMenu + 0x464) &= ~0x28u;
        }
        short messageId            = *(short *) (pattyMenu + 0x400 + 0x84);
        unsigned char hasNextPageMarker = 1;
        if (messageId == 8 || messageId == 0x3d) hasNextPageMarker = 0;
        void *text = ((void*)((StringList*)((Struct_0201099c_3 *) (pattyMenu + 0x2dc)))->GetString(messageId));
        if (text == 0) {
            *(short *) (pattyMenu + 0x400 + 0x84) = *(short *) (pattyMenu + 0x400 + 0x86);
            *(short *) (pattyMenu + 0x400 + 0x86) = -1;
            text = ((void*)((StringList*)((Struct_0201099c_3 *) (pattyMenu + 0x2dc)))->GetString(*(short *) (pattyMenu + 0x400 + 0x84)));
        }
        StartMessage_0204500c(messageWindow, text, 0, 0xe3);
        *(int *) (messageWindow + 0x998) = 1;
        *(int *) (messageWindow + 0x99c) = 2;
        messageWindow[0x1000 + 0x9ca]    = hasNextPageMarker;
        pattyMenu[0x4a5]++;
        if (*(unsigned int *) (pattyMenu + 0x464) & 0x4000) {
            pattyMenu[0x4a6] = 0;
        }
        if (*(unsigned int *) (pattyMenu + 0x464) & 0x4000000) {
            messageWindow[0x1000 + 0x9ca] = 0;
            *(unsigned int *) (pattyMenu + 0x464) &= ~0x4000000u;
        }
        if (*(unsigned int *) (pattyMenu + 0x464) & 0x8000000) {
            messageWindow[0x1000 + 0x9d3] = 1;
            *(unsigned int *) (pattyMenu + 0x464) &= ~0x8000000u;
        }
    } else if (pattyMenu[0x4a5] == 1) {
        if (*(int *) (messageWindow + 0x9a0) == 2 && (*(unsigned int *) (pattyMenu + 0x464) & 0x4000) && ++pattyMenu[0x4a6] > 0x3c) {
            func_020444bc((Struct_020444bc *) messageWindow);
        }
        if (*(int *) (messageWindow + 0x998) == 0) {
            *(short *) (pattyMenu + 0x400 + 0x84) = *(short *) (pattyMenu + 0x400 + 0x86);
            *(short *) (pattyMenu + 0x400 + 0x86) = -1;
            pattyMenu[0x4a3]                      = 0x10;
            pattyMenu[0x4a5]                      = 0;
        } else if (*(int *) (messageWindow + 0x9a0) == 3) {
            *(short *) (pattyMenu + 0x400 + 0x84) = *(short *) (pattyMenu + 0x400 + 0x86);
            *(short *) (pattyMenu + 0x400 + 0x86) = -1;
            if (*(short *) (pattyMenu + 0x400 + 0x84) < 0) {
                if (*(unsigned int *) (pattyMenu + 0x464) & 2) {
                    ResetMessageWindow_02043204((char *) messageWindow);
                    CloseMessageWindow_02043124((char *) messageWindow);
                    *(unsigned int *) (pattyMenu + 0x464) &= ~2u;
                }
                if (*(unsigned int *) (pattyMenu + 0x464) & 0x2000) {
                    *(unsigned int *) (pattyMenu + 0x464) &= ~0x2000u;
                    SetPattyMenuWindowCursorMark_ov003_02166f80(pattyMenu, *(short *) (pattyMenu + 0x400 + 0x88), 0);
                }
            }
            pattyMenu[0x4a5] = 0;
        }
    }
}
#endif
