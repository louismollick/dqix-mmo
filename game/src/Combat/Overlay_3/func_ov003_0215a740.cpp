#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov003_0215a740_2464 = 0x870 };
enum { Enum_ov003_0215a740_2478 = 0x7de };
enum { Enum_ov003_0215a740_2400 = 0x800 };
enum { Enum_ov003_0215a740_2384 = 0x8b8, Enum_ov003_0215a740_336 = 0x144, Enum_ov003_0215a740_396 = 0x180, Enum_ov003_0215a740_14080 = 0x34f0 };
#define data_ov003_0217f39c data_ov003_0217e09c
#else
enum { Enum_ov003_0215a740_2464 = 0x9a0 };
enum { Enum_ov003_0215a740_2478 = 0x9ae };
enum { Enum_ov003_0215a740_2400 = 0x960 };
enum { Enum_ov003_0215a740_2384 = 0x950, Enum_ov003_0215a740_336 = 0x150, Enum_ov003_0215a740_396 = 0x18c, Enum_ov003_0215a740_14080 = 0x3700 };
#endif

#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Resource/GameResources.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* GetMessageWindow_020421a0(void);
struct TextWindowManager_0205d81c;
extern "C" void SetTextWindowPalette_0205deb4(TextWindowManager_0205d81c*, int, int);
struct Struct_0201099c_3;
extern "C" void StartChurchMessage_ov003_02159250(void*, void*);
extern "C" void AppendChurchStrings_ov003_02159290(void*, unsigned short, int);
struct TextWindowManager_0205dee8;
extern "C" void SetCursorTextWindow_0205dee8(TextWindowManager_0205dee8*, int);
extern "C" void RefreshChurchMemberListText_ov003_0215be20(void*);
extern "C" int RunChurchMemberMenu_ov003_0215bd34(void*);
extern "C" void RebuildChurchWindowText_ov003_0215c01c(void*, int, int);
extern "C" void* memset(void*, int, unsigned int);
extern "C" unsigned char* func_02053c6c(unsigned char*);
extern "C" int _s32_div_f(int, int);
struct MessageWindow_020465c0;
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0*, int, int);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char*, int, unsigned char);
extern "C" void InitPartyMemberNoun_020e4bf4(void*, int);
struct Struct_02046574_2;
extern "C" void SetMessageString_02046574(Struct_02046574_2*, int, char*);
extern "C" int RunChurchYesNoWindow_ov003_0215bf18(void*, int);
extern "C" int TryAddPartyGold_ov003_0215b580(void*, int);
struct MusicManager_02109bf4_2;
extern "C" void QueueJingle_0209c830(MusicManager_02109bf4_2*, int);
extern "C" int IsJinglePlaying_0209ca2c(void*);
extern "C" void RevivePartyMember_02048150(void*, int, int);
extern "C" void ClearStatusFlags_02048418(unsigned char*, unsigned short);
extern "C" void* GetParty_02010828(GameState*);
extern "C" void AddEquipmentToBag_0207c378(void*, short, int, int);
extern "C" void SetEquippedItem_02052d7c(void*, signed char, int);
extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" void SendPartyMemberEquippedItems_ov017_021c3fb4(int, int);
extern "C" void SendPartyMemberBodyAppearance_ov017_021c4418(int, int);
extern "C" void QueuePartyMemberModelLoad_ov017_0218f5a4(void*, int, int, int, int);
struct Queue_0203d028_4;
extern "C" void UpdateTaskQueue_ov017_021a3498(Queue_0203d028_4*);
struct QueueNode_02015438;
extern "C" int GetQueueHeadType_02046b24(QueueNode_02015438**);
extern "C" void RequestPartyMemberPanelRedraw_ov017_0218b5f8(int);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int, int, int, int);

extern int gMusicManager_02109bf4;
extern const signed char data_ov003_0217f39c[12];

struct Struct_ov003_0215a740 {
    char unknown_0_[8];
    struct {
        unsigned int unknown_0_0_ : 4;
        unsigned int unknown_0_4_ : 14;
        unsigned int unknown_2_2_ : 1;
        unsigned int unknown_2_3_ : 13;
    } category_8_;
    char unknown_c_[0x18 - 0xc];
    short itemId_18_;
};

struct Struct_ov003_0215a740_2 {
    char unknown_0_[0xc];
};

// USA: UpdateChurchMemberService_ov003_0215a740
extern "C" ARM void UpdateChurchMemberService_ov003_0215a740(void* church, int unused, int firstStringIndex) {
    unsigned char* churchBytes = (unsigned char*)church;
    GameState* gameState = GameState::GetInstance();
    unsigned char* messageWindow = (unsigned char*)GetMessageWindow_020421a0();

    if (*(int*)(messageWindow + Enum_ov003_0215a740_2464) == 3) {
        *(unsigned char*)(messageWindow + 0x1000 + Enum_ov003_0215a740_2478) = 0;
    }

    unsigned char step = *(unsigned char*)(churchBytes + 0x580);

    if (step == 0) {
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 0, 0);
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 1, 1);
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 2, 0);
        StartChurchMessage_ov003_02159250(church,
            ((void*)((StringList*)((Struct_0201099c_3*)(churchBytes + 0x64)))->GetString((short)firstStringIndex)));
        *(unsigned char*)(churchBytes + 0x580) = *(unsigned char*)(churchBytes + 0x580) + 1;
    }

    if (step == 1) {
        if (*(int*)(messageWindow + Enum_ov003_0215a740_2464) != 3) return;
        SetCursorTextWindow_0205dee8((TextWindowManager_0205dee8*)(churchBytes + 0xf4), 2);
        *(unsigned char*)(churchBytes + 0x585) = 0;
        RefreshChurchMemberListText_ov003_0215be20(church);
        *(unsigned char*)(churchBytes + 0x59f) = *(unsigned char*)(churchBytes + 0x59f) | 4;
        *(unsigned char*)(churchBytes + 0x580) = *(unsigned char*)(churchBytes + 0x580) + 1;
    }

    if (step == 2) {
        int cursorIndex = RunChurchMemberMenu_ov003_0215bd34(church);
        if (cursorIndex == -1) return;
        if (cursorIndex == -2) {
            RebuildChurchWindowText_ov003_0215c01c(church, 1, 0);
            memset(*(void**)(churchBytes + 0x7c), 0, Enum_ov003_0215a740_2400);
            AppendChurchStrings_ov003_02159290(church, 0x424, 0x42e);
            StartChurchMessage_ov003_02159250(church, *(void**)(churchBytes + 0x7c));
            *(unsigned char*)(churchBytes + 0x580) = 6;
        } else if (cursorIndex >= 0) {
            RebuildChurchWindowText_ov003_0215c01c(church, 1, 1);
            RebuildChurchWindowText_ov003_0215c01c(church, 2, 1);
            *(unsigned char*)(churchBytes + 0x5a1) = (unsigned char)cursorIndex;
            unsigned char* gameObject =
                (unsigned char*)(void*)GetPartyMemberBaseByIndex_0200ff1c(gameState, *(unsigned char*)(churchBytes + *(signed char*)(churchBytes + 0x5a1) + 0x591));
            unsigned char* memberData = func_02053c6c(gameObject);
            int vocation = *(int*)(memberData + Enum_ov003_0215a740_2384);
            *(int*)(churchBytes + 0x5a4) = *(int*)(gameObject + 0x134);
            *(int*)(churchBytes + 0x5a8) = *(int*)(*(int**)(gameObject + 0x130));
            int isServiceNeeded = 0;
            switch (firstStringIndex) {
            case 0x406:
                if (*(int*)(*(int**)(gameObject + 0x130)) & 1) {
                    unsigned short level = *(unsigned short*)(memberData + vocation * 2 + 0x100 + 0x6c);
                    *(int*)(churchBytes + 0x5ac) = ((level * level + 0x14) / 0x14) * 0xa;
                    isServiceNeeded = 1;
                }
                break;
            case 0x410:
                if (*(int*)(churchBytes + 0x5a8) & 2) {
                    *(int*)(churchBytes + 0x5ac) = 5;
                    isServiceNeeded = 1;
                }
                break;
            case 0x406 + 20:
                if (*(int*)(churchBytes + 0x5a8) & 4) {
                    unsigned short level = *(unsigned short*)(memberData + vocation * 2 + 0x100 + 0x6c);
                    *(int*)(churchBytes + 0x5ac) = level * 0x1e;
                    isServiceNeeded = 1;
                }
            }
            if (isServiceNeeded != 0) {
                SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 0, *(int*)(churchBytes + 0x5ac));
                SetMessageNumberWidth_020465f0(messageWindow, 0, 0);
                memset(*(void**)(churchBytes + 0x7c), 0, Enum_ov003_0215a740_2400);
                AppendChurchStrings_ov003_02159290(church, 0x425, 0x42e);
                StartChurchMessage_ov003_02159250(church, *(void**)(churchBytes + 0x7c));
                *(unsigned char*)(churchBytes + 0x580) = *(unsigned char*)(churchBytes + 0x580) + 1;
            } else {
#if !defined(jpn)
                Struct_ov003_0215a740_2 noun;
                InitPartyMemberNoun_020e4bf4(&noun,
                    *(unsigned char*)(churchBytes + *(signed char*)(churchBytes + 0x5a1) + 0x591));
                *(void**)(messageWindow + 0x10) = &noun;
#endif
                SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, *(char**)(churchBytes + 0x5a4));
                memset(*(void**)(churchBytes + 0x7c), 0, Enum_ov003_0215a740_2400);
                AppendChurchStrings_ov003_02159290(church, (firstStringIndex + 2), 0x42e);
                StartChurchMessage_ov003_02159250(church, *(void**)(churchBytes + 0x7c));
                *(unsigned char*)(churchBytes + 0x580) = 6;
            }
        }
    }

    if (step == 3) {
        if (*(int*)(messageWindow + Enum_ov003_0215a740_2464) != 3) return;
        int choice = RunChurchYesNoWindow_ov003_0215bf18(church, 0);
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 0, 0);
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 1, 1);
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 2, 1);
        if (choice == -1) return;
        if (choice == -2 || choice == 1) {
            memset(*(void**)(churchBytes + 0x7c), 0, Enum_ov003_0215a740_2400);
            AppendChurchStrings_ov003_02159290(church, 0x426, 0x42e);
            StartChurchMessage_ov003_02159250(church, *(void**)(churchBytes + 0x7c));
            *(unsigned char*)(churchBytes + 0x580) = 6;
        } else if (choice == 0) {
            if (TryAddPartyGold_ov003_0215b580(church, -*(int*)(churchBytes + 0x5ac)) == 0) {
                memset(*(void**)(churchBytes + 0x7c), 0, Enum_ov003_0215a740_2400);
                AppendChurchStrings_ov003_02159290(church, 0x427, 0x42e);
                StartChurchMessage_ov003_02159250(church, *(void**)(churchBytes + 0x7c));
                *(unsigned char*)(churchBytes + 0x580) = 6;
            } else {
                *(unsigned char*)(churchBytes + 0x59f) = *(unsigned char*)(churchBytes + 0x59f) | 0x10;
#if defined(jpn)
                SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, *(char**)(churchBytes + 0x5a4));
#else
                Struct_ov003_0215a740_2 noun;
                InitPartyMemberNoun_020e4bf4(&noun,
                    *(unsigned char*)(churchBytes + *(signed char*)(churchBytes + 0x5a1) + 0x591));
                *(void**)(messageWindow + 0x10) = &noun;
#endif
                StartChurchMessage_ov003_02159250(church,
                    ((void*)((StringList*)((Struct_0201099c_3*)(churchBytes + 0x64)))->GetString((short)(firstStringIndex + 1))));
                *(unsigned char*)(churchBytes + 0x580) = *(unsigned char*)(churchBytes + 0x580) + 1;
            }
        }
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 0, 0);
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 1, 1);
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 2, 0);
    }

    if (step == 4) {
        if (*(int*)(messageWindow + Enum_ov003_0215a740_2464) != 3) return;
        QueueJingle_0209c830((MusicManager_02109bf4_2*)&gMusicManager_02109bf4, 0x3b);
        *(unsigned char*)(churchBytes + 0x580) = *(unsigned char*)(churchBytes + 0x580) + 1;
    }

    if (step == 5) {
        if (*(int*)(messageWindow + Enum_ov003_0215a740_2464) == 3) {
            *(unsigned char*)(messageWindow + 0x1000 + Enum_ov003_0215a740_2478) = 0;
        }
        if (IsJinglePlaying_0209ca2c(&gMusicManager_02109bf4) != 0) return;
        int memberIndex = *(unsigned char*)(churchBytes + *(signed char*)(churchBytes + 0x5a1) + 0x591);
        unsigned char* gameObject = (unsigned char*)(void*)GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
        switch (firstStringIndex) {
        case 0x406: {
            RevivePartyMember_02048150(gameObject, 0, 1);
            int flags = *(int*)(gameObject + Enum_ov003_0215a740_396);
            if (flags & 1) {
                *(int*)(gameObject + Enum_ov003_0215a740_396) = flags & ~1;
            }
            break;
        }
        case 0x410:
            ClearStatusFlags_02048418((unsigned char*)gameObject, 2);
            break;
        case 0x406 + 20: {
            ClearStatusFlags_02048418((unsigned char*)gameObject, 4);
            unsigned char* party = (unsigned char*)GetParty_02010828(gameState);
            int hasReturnedItem = 0;
            for (int i = 0; i < 0xb; i++) {
                if (i == 2 || i == 3 || i == 4) continue;
                unsigned char recordIndex = (unsigned char)i;
                unsigned char* equippedItem = *(unsigned char**)(gameObject + Enum_ov003_0215a740_336) + 0x194 + recordIndex * 0x20;
                if (equippedItem == 0) continue;
                struct Struct_ov003_0215a740* equippedItemData = (struct Struct_ov003_0215a740*)equippedItem;
                if (equippedItemData->category_8_.unknown_2_2_ == 0) continue;
                short itemId = equippedItemData->itemId_18_;
                int category = equippedItemData->category_8_.unknown_0_0_;
                AddEquipmentToBag_0207c378(party + 0x1d4, itemId, 1, category);
                SetEquippedItem_02052d7c(gameObject, data_ov003_0217f39c[i], -1);
                hasReturnedItem = 1;
            }
            if (hasReturnedItem != 0) {
                if (IsLocalWirelessOn_0202b7d8((int*)func_0202ae18()) != 0) {
                    SendPartyMemberEquippedItems_ov017_021c3fb4(memberIndex, 1);
                    SendPartyMemberBodyAppearance_ov017_021c4418(memberIndex, -1);
                }
                void* gameResources = (void*)GetGameResources();
                void* modelLoadQueue = *(void**)((char*)gameResources + Enum_ov003_0215a740_14080);
                void* queue = *(void**)((char*)gameResources + Enum_ov003_0215a740_14080 + 4);
                void* backgroundLoader = BackgroundLoader::GetInstance();
                QueuePartyMemberModelLoad_ov017_0218f5a4(gameResources, memberIndex, 1, 0, 0);
                while (GetQueueHeadType_02046b24((QueueNode_02015438**)modelLoadQueue) == 0x13) {
                    ((BackgroundLoader*)backgroundLoader)->RemoveAllLocks();
                    UpdateTaskQueue_ov017_021a3498((Queue_0203d028_4*)modelLoadQueue);
                    if (GetQueueHeadType_02046b24((QueueNode_02015438**)queue) == 0x14) {
                        UpdateTaskQueue_ov017_021a3498((Queue_0203d028_4*)queue);
                    }
                }
            }
        }
        }
        *(unsigned char*)(churchBytes + 0x59f) = *(unsigned char*)(churchBytes + 0x59f) & ~0x10;
        *(unsigned char*)(churchBytes + 0x583) = 1;
        RequestPartyMemberPanelRedraw_ov017_0218b5f8(-1);
        QueuePartyMemberStatusPacket_ov017_021c9e00(memberIndex, 1, 0, 1);
        StartChurchMessage_ov003_02159250(church,
            ((void*)((StringList*)((Struct_0201099c_3*)(churchBytes + 0x64)))->GetString(0x42e)));
        *(signed char*)(churchBytes + 0x585) = -1;
        RebuildChurchWindowText_ov003_0215c01c(church, 1, 0);
        RebuildChurchWindowText_ov003_0215c01c(church, 2, 0);
        *(unsigned char*)(churchBytes + 0x580) = *(unsigned char*)(churchBytes + 0x580) + 1;
    }

    if (step == 6 && *(int*)(messageWindow + Enum_ov003_0215a740_2464) == 3) {
        *(unsigned char*)(churchBytes + 0x59f) = *(unsigned char*)(churchBytes + 0x59f) & ~4;
        *(signed char*)(churchBytes + 0x585) = -1;
        RebuildChurchWindowText_ov003_0215c01c(church, 1, 0);
        RebuildChurchWindowText_ov003_0215c01c(church, 2, 0);
        *(signed char*)(churchBytes + 0x5a1) = -1;
        *(int*)(churchBytes + 0x5a4) = 0;
        *(int*)(churchBytes + 0x5a8) = 0;
        *(int*)(churchBytes + 0x5ac) = 0;
        *(unsigned char*)(churchBytes + 0x588) = 2;
        *(unsigned char*)(churchBytes + 0x580) = 0;
    }
}
