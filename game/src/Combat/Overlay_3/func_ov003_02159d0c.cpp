extern unsigned char g_fileScratchSpace[0x30000];
#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Resource/StringList.h"
#include "Filesystem/FileIO.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif


#if defined(jpn)
enum { Enum_ov003_02159d0c_2464 = 0x870 };
enum { Enum_ov003_02159d0c_2478 = 0x7de };
enum { Enum_ov003_02159d0c_2400 = 0x800 };
enum { Enum_ov003_02159d0c_2456 = 0x868 };
enum { Enum_ov003_02159d0c_13504 = 0x3280 };
#else
enum { Enum_ov003_02159d0c_2464 = 0x9a0 };
enum { Enum_ov003_02159d0c_2478 = 0x9ae };
enum { Enum_ov003_02159d0c_2400 = 0x960 };
enum { Enum_ov003_02159d0c_2456 = 0x998 };
enum { Enum_ov003_02159d0c_13504 = 0x34c0 };
#endif

extern "C" void* GetMessageWindow_020421a0(void);
extern "C" void* func_020d6c00(void);
extern "C" void* func_0202ae18(void);
extern "C" void AppendChurchStrings_ov003_02159290(void*, unsigned short, int);
extern "C" void StartChurchMessage_ov003_02159250(void*, void*);
struct TextWindowManager_0205d81c;
extern "C" void SetTextWindowPalette_0205deb4(TextWindowManager_0205d81c*, int, int);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" int IsLocalWirelessGuest_0202c540(void*);
struct Struct_0201099c_3;
extern "C" int RunChurchYesNoWindow_ov003_0215bf18(void*, int);
extern "C" int GetMessageChoice_020457e0(void*);
extern "C" void* func_0205ec34(void);
extern "C" int RunTrigger_020649b0(void*, int, void*);
extern "C" void RunDeferredTriggerActions_0206f81c(void*);
extern "C" void SetGlobalFlags_020466e4(unsigned int*, unsigned int);
extern "C" void SendBattleRecords_ov017_021d1118(int, int, int, int);
extern "C" void SendBattleRecordsRequest_ov017_021d1014(int, int, int);
struct MusicManager_02109bf4_2;
extern "C" void QueueJingle_0209c830(MusicManager_02109bf4_2*, int);
extern "C" int CountPlayingSequences_020bc0a4(int);
struct SaveProgress_020a9ea4;
extern "C" void ResetSaveProgress_020a9ea4(SaveProgress_020a9ea4*);
extern "C" int UpdateSaveProgress_020aad1c(void*, void*, int, int);
extern "C" void StopJingle_0209c7fc(void*);
extern "C" void ClearMessageParams_02046380(void*);
struct Struct_02046574_2;
extern "C" void SetMessageString_02046574(Struct_02046574_2*, int, char*);
extern "C" void AppendText_02042058(char*, char const*);
struct GlobalFlags_02038598_4;
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4*, unsigned int);
struct TextWindowManager_0205d6a0;
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0*, int);
extern "C" void* memset(void*, int, unsigned int);

extern int gMusicManager_02109bf4;

// USA: UpdateChurchConfession_ov003_02159d0c
extern "C" ARM void UpdateChurchConfession_ov003_02159d0c(void* church) {
    unsigned char* churchBytes = (unsigned char*)church;
    unsigned char* messageWindow = (unsigned char*)GetMessageWindow_020421a0();
    void* globalFlags = func_020d6c00();
    void* wireless = func_0202ae18();
    char triggerResult[0x34];

    if (*(int*)(messageWindow + Enum_ov003_02159d0c_2464) == 3) {
        *(unsigned char*)(messageWindow + 0x1000 + Enum_ov003_02159d0c_2478) = 0;
    }

    unsigned char step = *(unsigned char*)(churchBytes + 0x580);

    if (step == 0) {
        if (*(unsigned char*)(churchBytes + 0x5b4) != 0) {
            if (*(unsigned char*)(churchBytes + 0x59d) != 0) return;
            memset(*(void**)(churchBytes + 0x7c), 0, Enum_ov003_02159d0c_2400);
            AppendChurchStrings_ov003_02159290(church, 0x3e8, 0x64);
            StartChurchMessage_ov003_02159250(church, *(void**)(churchBytes + 0x7c));
            *(unsigned char*)(churchBytes + 0x5b3) = 5;
            *(unsigned char*)(churchBytes + 0x580) = 2;
            return;
        }
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 0, 1);
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 1, 1);
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 2, 1);
        int promptIndex = 0x3f2;
        if (IsLocalWirelessOn_0202b7d8((int*)wireless) && IsLocalWirelessGuest_0202c540(wireless)) {
            promptIndex += 8;
        }
        StartChurchMessage_ov003_02159250(church, ((void*)((StringList*)((Struct_0201099c_3*)(churchBytes + 0x64)))->GetString(promptIndex)));
        *(unsigned char*)(churchBytes + 0x580) = *(unsigned char*)(churchBytes + 0x580) + 1;
    }

    if (step == 1) {
        if (*(int*)(messageWindow + Enum_ov003_02159d0c_2464) != 3) return;
        int choice = RunChurchYesNoWindow_ov003_0215bf18(church, 0);
        if (choice == -1) return;
        if (choice == -2 || choice == 1) {
            memset(*(void**)(churchBytes + 0x7c), 0, Enum_ov003_02159d0c_2400);
            AppendChurchStrings_ov003_02159290(church, 0x3f4, 0x3f5);
            StartChurchMessage_ov003_02159250(church, *(void**)(churchBytes + 0x7c));
            *(unsigned char*)(churchBytes + 0x580) = 4;
        } else if (choice == 0) {
            *(unsigned char*)(churchBytes + 0x580) = *(unsigned char*)(churchBytes + 0x580) + 1;
        }
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 0, 1);
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 1, 1);
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 2, 1);
    }

    if (step == 2) {
        if (*(unsigned char*)(churchBytes + 0x5b4) != 0) {
            if (*(int*)(messageWindow + Enum_ov003_02159d0c_2456) == 0) {
                *(unsigned char*)(churchBytes + 0x588) = 0xb;
                *(unsigned char*)(churchBytes + 0x580) = 0;
                return;
            }
            unsigned char previousMessageState = *(unsigned char*)(churchBytes + 0x5b3);
            int messageState = *(int*)(messageWindow + Enum_ov003_02159d0c_2464);
            unsigned char messageStateByte = messageState;
            int isWaiting = 1;
            if (previousMessageState == 6 && messageStateByte == 5) {
                if (GetMessageChoice_020457e0(messageWindow) == 0) isWaiting = 0;
            }
            *(unsigned char*)(churchBytes + 0x5b3) = (unsigned char)*(int*)(messageWindow + Enum_ov003_02159d0c_2464);
            if (isWaiting) return;
        }
        *(unsigned char*)(churchBytes + 0x59f) = *(unsigned char*)(churchBytes + 0x59f) | 0x10;
        if (RunTrigger_020649b0(func_0205ec34(), 0xc, triggerResult)) {
            RunDeferredTriggerActions_0206f81c(triggerResult);
        }
        if (*(unsigned char*)(churchBytes + 0x5b4) == 0) {
            StartChurchMessage_ov003_02159250(church, ((void*)((StringList*)((Struct_0201099c_3*)(churchBytes + 0x64)))->GetString(0x64)));
        }
        SetGlobalFlags_020466e4((unsigned int*)globalFlags, 0x80);
        *(int*)(churchBytes + 0x598) = 0xf;
        if (IsLocalWirelessOn_0202b7d8((int*)wireless)) {
            SendBattleRecords_ov017_021d1118(-1, 1, 1, 2);
            SendBattleRecordsRequest_ov017_021d1014(-1, 1, 0);
        }
        *(unsigned char*)(churchBytes + 0x580) = 0x64;
    }

    if (step == 0x64) {
        if (IsLocalWirelessOn_0202b7d8((int*)wireless)) {
            signed char* receiveSlot = (signed char*)GameState::GetInstance() + 0x4000 + Enum_ov003_02159d0c_13504;
            for (int i = 0; i < 3; i++, receiveSlot += 10) {
                if (receiveSlot[6] >= 4) {
                    if (((unsigned char*)receiveSlot)[7] != 0 || ((unsigned char*)receiveSlot)[8] != 0) return;
                    if (receiveSlot[9] >= 0) return;
                }
            }
        }
        QueueJingle_0209c830((MusicManager_02109bf4_2*)&gMusicManager_02109bf4, 0x3c);
        *(unsigned char*)(churchBytes + 0x59f) = *(unsigned char*)(churchBytes + 0x59f) | 2;
        *(unsigned char*)(churchBytes + 0x580) = *(unsigned char*)(churchBytes + 0x580) + 1;
    }

    if (step == 0x65) {
        if (*(int*)(messageWindow + Enum_ov003_02159d0c_2464) != 3) return;
        if (CountPlayingSequences_020bc0a4(0x3c) == 0) return;
        if (*(int*)(messageWindow + Enum_ov003_02159d0c_2464) == 3) {
            *(unsigned char*)(messageWindow + 0x1000 + Enum_ov003_02159d0c_2478) = 0;
        }
        if (*(unsigned char*)(churchBytes + 0x59c) == 0) {
            *(unsigned char*)(churchBytes + 0x59c) = 1;
        }
        ResetSaveProgress_020a9ea4((SaveProgress_020a9ea4*)(churchBytes + 0x1b8 + 0x400));
        *(unsigned char*)(churchBytes + 0x580) = 0x66;
    }

    if (step == 0x66) {
        int saveOptions = 1;
        if (IsLocalWirelessGuest_0202c540(wireless)) saveOptions |= 0x14;
        BackgroundLoader::AddLockGlobal();
        BackgroundLoader::FreeAllocationsGlobal();
        if (UpdateSaveProgress_020aad1c(churchBytes + 0x1b8 + 0x400, &g_fileScratchSpace, saveOptions, 0) == 1) {
            *(unsigned char*)(churchBytes + 0x580) = 3;
        }
        BackgroundLoader::RemoveLockGlobal();
    }

    if (step == 3) {
        if (*(int*)(messageWindow + Enum_ov003_02159d0c_2464) == 3) {
            *(unsigned char*)(messageWindow + 0x1000 + Enum_ov003_02159d0c_2478) = 0;
        }
        StopJingle_0209c7fc(&gMusicManager_02109bf4);
        if (BackgroundLoader::GetInstance()->GetNumQueuedTasks() > 0) return;
        *(unsigned char*)(churchBytes + 0x59f) = *(unsigned char*)(churchBytes + 0x59f) & ~2;
        memset(*(void**)(churchBytes + 0x7c), 0, Enum_ov003_02159d0c_2400);
        if (*(unsigned char*)(churchBytes + 0x5b4) != 0) {
            unsigned char* currentLeader = (unsigned char*)GameState::GetInstance()->GetUnknownGameObject();
            ClearMessageParams_02046380(messageWindow);
            SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, (char*)(*(void**)(currentLeader + 0x134)));
            AppendText_02042058((char*)(*(void**)(churchBytes + 0x7c)), (char const*)((void*)((StringList*)((Struct_0201099c_3*)(churchBytes + 0x64)))->GetString(0x3f3)));
        } else {
            AppendChurchStrings_ov003_02159290(church, 0x3f3, 0x3f5);
        }
        StartChurchMessage_ov003_02159250(church, *(void**)(churchBytes + 0x7c));
        ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)globalFlags, 0x80);
        *(unsigned char*)(churchBytes + 0x59f) = *(unsigned char*)(churchBytes + 0x59f) & ~0x10;
        if (*(unsigned char*)(churchBytes + 0x5b4) != 0) {
            *(unsigned char*)(churchBytes + 0x580) = 7;
            return;
        }
        *(unsigned char*)(churchBytes + 0x580) = *(unsigned char*)(churchBytes + 0x580) + 1;
    }

    if (step == 4) {
        if (*(int*)(messageWindow + Enum_ov003_02159d0c_2464) != 3) return;
        int choice = RunChurchYesNoWindow_ov003_0215bf18(church, 0);
        if (choice == -1) return;
        if (choice == -2 || choice == 1) {
            if (*(unsigned char*)(churchBytes + 0x59c) == 0) {
                SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 0, 1);
                SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 1, 1);
                SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 2, 1);
                StartChurchMessage_ov003_02159250(church, ((void*)((StringList*)((Struct_0201099c_3*)(churchBytes + 0x64)))->GetString(0x3f7)));
                *(unsigned char*)(churchBytes + 0x580) = *(unsigned char*)(churchBytes + 0x580) + 1;
                return;
            }
            if (IsLocalWirelessOn_0202b7d8((int*)wireless)) {
                SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 0, 1);
                SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 1, 1);
                SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 2, 1);
                StartChurchMessage_ov003_02159250(church, ((void*)((StringList*)((Struct_0201099c_3*)(churchBytes + 0x64)))->GetString(0x3f9)));
                *(unsigned char*)(churchBytes + 0x580) = 6;
                return;
            }
            CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)(churchBytes + 0xf4), 1);
            StartChurchMessage_ov003_02159250(church, ((void*)((StringList*)((Struct_0201099c_3*)(churchBytes + 0x64)))->GetString(0x3f6)));
            *(unsigned char*)(churchBytes + 0x59f) = *(unsigned char*)(churchBytes + 0x59f) | 0x10;
            *(unsigned char*)(churchBytes + 0x588) = 9;
            *(unsigned char*)(churchBytes + 0x580) = 0;
            return;
        } else if (choice == 0) {
            CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)(churchBytes + 0xf4), 1);
            StartChurchMessage_ov003_02159250(church, ((void*)((StringList*)((Struct_0201099c_3*)(churchBytes + 0x64)))->GetString(0x442)));
            *(unsigned char*)(churchBytes + 0x580) = 7;
        }
    }

    if (step == 5) {
        if (*(int*)(messageWindow + Enum_ov003_02159d0c_2464) != 3) return;
        int choice = RunChurchYesNoWindow_ov003_0215bf18(church, 1);
        if (choice == -1) return;
        if (choice == -2 || choice == 1) {
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 0, 1);
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 1, 1);
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 2, 1);
            StartChurchMessage_ov003_02159250(church, ((void*)((StringList*)((Struct_0201099c_3*)(churchBytes + 0x64)))->GetString(0x3f8)));
            *(unsigned char*)(churchBytes + 0x580) = 1;
            return;
        } else if (choice == 0) {
            if (IsLocalWirelessOn_0202b7d8((int*)wireless)) {
                SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 0, 1);
                SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 1, 1);
                SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(churchBytes + 0xf4), 2, 1);
                StartChurchMessage_ov003_02159250(church, ((void*)((StringList*)((Struct_0201099c_3*)(churchBytes + 0x64)))->GetString(0x3f9)));
                *(unsigned char*)(churchBytes + 0x580) = 6;
                return;
            }
            CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)(churchBytes + 0xf4), 1);
            StartChurchMessage_ov003_02159250(church, ((void*)((StringList*)((Struct_0201099c_3*)(churchBytes + 0x64)))->GetString(0x3f6)));
            *(unsigned char*)(churchBytes + 0x59f) = *(unsigned char*)(churchBytes + 0x59f) | 0x10;
            *(unsigned char*)(churchBytes + 0x588) = 9;
            *(unsigned char*)(churchBytes + 0x580) = 0;
            return;
        }
    }

    if (step == 6) {
        if (*(int*)(messageWindow + Enum_ov003_02159d0c_2464) != 3) return;
        int choice = RunChurchYesNoWindow_ov003_0215bf18(church, 1);
        if (choice == -1) return;
        if (choice == -2 || choice == 1) {
            CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)(churchBytes + 0xf4), 1);
            StartChurchMessage_ov003_02159250(church, ((void*)((StringList*)((Struct_0201099c_3*)(churchBytes + 0x64)))->GetString(0x442)));
            *(unsigned char*)(churchBytes + 0x580) = 7;
            return;
        } else if (choice == 0) {
            CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)(churchBytes + 0xf4), 1);
            StartChurchMessage_ov003_02159250(church, ((void*)((StringList*)((Struct_0201099c_3*)(churchBytes + 0x64)))->GetString(0x3f6)));
            *(unsigned char*)(churchBytes + 0x59f) = *(unsigned char*)(churchBytes + 0x59f) | 0x10;
            *(unsigned char*)(churchBytes + 0x588) = 9;
            *(unsigned char*)(churchBytes + 0x580) = 0;
            return;
        }
    }

    if (step == 7) {
        if (*(int*)(messageWindow + Enum_ov003_02159d0c_2456) == 0) {
            *(unsigned char*)(churchBytes + 0x588) = 0xb;
            *(unsigned char*)(churchBytes + 0x580) = 0;
        }
    }
}
