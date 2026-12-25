extern unsigned char g_fileScratchSpace[0x30000];
#include <globaldefs.h>

#include "GameState/GameState.h"
#include "NitroSDK/Timing.h"
#include "NitroSDK/GamecardBusOwnership.h"
#include "NitroSDK/NetworkIdentity.h"
#include "Filesystem/FileIO.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

struct Struct_ov031_022114fc;
struct Struct_ov031_02211658;
struct Struct_ov031_02244660 {
    int unknown_0_;
    Struct_ov031_02291e68 accountRecord_4_;
    unsigned int unknown_44_;
    unsigned long long questCode_48_;
    unsigned int uploadFlags_50_;
};
struct Struct_02245528;
struct GlobalFlags_02038598_4;
extern Struct_ov031_02291e68 gWifiAccountRecord_ov031_02291e68;
extern unsigned char data_ov031_02291e04[];
#if defined(jpn)
static const int kSessionSaveOffset = 0x6120;
static const int kIdentityValueOffset = 0x34;
static const int kTransferDoneOffset = 0x20;
#else
static const int kSessionSaveOffset = 0x6380;
static const int kIdentityValueOffset = 0x10;
static const int kTransferDoneOffset = 0x30;
#endif
extern "C" int func_ov031_02211764(int*, int*);
extern "C" void func_ov031_02211820();
extern "C" int VerifyWifiAccountRecord_ov031_0221156c(void*);
extern "C" void func_ov031_022114fc(Struct_ov031_022114fc*, int);
extern "C" int func_ov031_02211608(void*);
extern "C" int func_ov031_022115d0(void*);
extern "C" void func_ov031_02211020(int, int);
extern "C" void func_ov031_022110f0(void (*)(int));
extern "C" int func_ov031_022111e0();
extern "C" int LoadSaveDataAndImage_020ab314(int*, int, int);
extern "C" void CloseNetworkConnection_ov031_022120f8();
extern "C" void* func_020d6c00();
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4*, unsigned int);
extern "C" int func_ov031_02211310(int, void*, unsigned int, void (*)(), int);
extern "C" void* func_ov031_022112e4();
extern "C" int func_ov031_0221126c();
extern "C" int func_ov031_02212184();
extern "C" int func_ov031_02211644(void*);
extern "C" void LockSaveMemoryAccess_020d0040(int);
extern "C" int func_020d06fc(void*);
extern "C" void UnlockSaveMemoryAccess_020d0050(int);
extern "C" void func_ov031_02211658(Struct_ov031_02211658*);
extern "C" void SetWirelessSessionState_ov031_02245528(Struct_02245528*, int);
extern "C" void func_ov031_0224342c(int);
extern "C" void func_ov031_02243418();

// USA: RunAdventureLogUpload_ov031_02244660
// KEEP-NAME: RunAdventureLogUpload_ov031_02244660
extern "C" ARM void RunAdventureLogUpload_ov031_02244660(Struct_02245528* wirelessSession) {
    GameState* gameState = GameState::GetInstance();
    unsigned char* sessionBytes = (unsigned char*)wirelessSession;
    if ((*(unsigned char*)(sessionBytes + 0x35)) == 3 || (*(unsigned char*)(sessionBytes + 0x35)) == 4) {
        int transferErrorCode, transferErrorCategory;
        if (func_ov031_02211764(&transferErrorCode, &transferErrorCategory)) {
            (*(unsigned char*)(sessionBytes + 0x35)) = 7;
            (*(unsigned char*)(sessionBytes + 0x399)) = 1;
            (*(int*)(sessionBytes + 0x394)) = -transferErrorCode;
            if (transferErrorCategory == 6) {
                (*(unsigned char*)(sessionBytes + 0x35)) = 8;
            }
            func_ov031_02211820();
        }
    }
    switch ((*(unsigned char*)(sessionBytes + 0x35))) {
    case 0:
        memcpy(&gWifiAccountRecord_ov031_02291e68, &((Struct_ov031_02244660*)((unsigned char*)gameState + kSessionSaveOffset))->accountRecord_4_, sizeof(Struct_ov031_02291e68));
        if (!VerifyWifiAccountRecord_ov031_0221156c(&gWifiAccountRecord_ov031_02291e68)) {
            func_ov031_022114fc((Struct_ov031_022114fc*)&gWifiAccountRecord_ov031_02291e68, 0x5944514a);
        } else if (!func_ov031_02211608(&gWifiAccountRecord_ov031_02291e68)) {
            func_ov031_022114fc((Struct_ov031_022114fc*)&gWifiAccountRecord_ov031_02291e68, 0x5944514a);
        }
        int accountId = func_ov031_022115d0(&gWifiAccountRecord_ov031_02291e68);
        (*(int*)(data_ov031_02291e04 + kIdentityValueOffset)) = accountId;
        func_ov031_02211020(0x3f6, accountId);
        func_ov031_022110f0(func_ov031_0224342c);
        if (func_ov031_022111e0()) {
            (*(unsigned char*)(sessionBytes + 0x35)) = 3;
        } else {
            (*(unsigned char*)(sessionBytes + 0x35)) = 7;
        }
        break;
    case 3: {
        memset((*(unsigned char**)(sessionBytes + 0x37c)), 0, 0x6f60);
        int var5[2];
        if (!LoadSaveDataAndImage_020ab314(var5, 0, 0)) {
            CloseNetworkConnection_ov031_022120f8();
            ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)func_020d6c00(), 0x80);
            (*(unsigned char*)(sessionBytes + 0x35)) = 7;
            break;
        }
        (*(unsigned char**)(sessionBytes + 0x37c)) = (unsigned char*)&g_fileScratchSpace + 0x28000;
        (*(int*)(data_ov031_02291e04 + kTransferDoneOffset)) = 0;
        if (!func_ov031_02211310(1, (*(unsigned char**)(sessionBytes + 0x37c)), 0x8000, func_ov031_02243418, 0)) {
            (*(unsigned char*)(sessionBytes + 0x35)) = 7;
            break;
        }
        (*(unsigned long long*)(sessionBytes + 0x3a8)) = GetCurrentTimestamp() + 0xefb5f7;
        (*(unsigned char*)(sessionBytes + 0x35)) = 4;
        break;
    }
    case 4:
        if ((*(int*)(data_ov031_02291e04 + kTransferDoneOffset))) {
            (*(unsigned long long*)(sessionBytes + 0x3a8)) = GetCurrentTimestamp() + 0xefb5f7;
            (*(unsigned char*)(sessionBytes + 0x35)) = 5;
            ((Struct_ov031_02244660*)((unsigned char*)GameState::GetInstance() + kSessionSaveOffset))->uploadFlags_50_ |= 2;
        } else {
            void* transferProgress = func_ov031_022112e4();
            unsigned long long currentTimestamp = GetCurrentTimestamp();
            if ((*(void**)(sessionBytes + 0x3a4)) != transferProgress) {
                (*(void**)(sessionBytes + 0x3a4)) = transferProgress;
                (*(unsigned long long*)(sessionBytes + 0x3a8)) = currentTimestamp + 0xefb5f7;
            }
        }
        break;
    case 5:
        if (func_ov031_0221126c()) {
            (*(unsigned char*)(sessionBytes + 0x35)) = 6;
        } else {
            void* closingProgress = func_ov031_022112e4();
            unsigned long long closingTimestamp = GetCurrentTimestamp();
            if ((*(void**)(sessionBytes + 0x3a4)) != closingProgress) {
                (*(void**)(sessionBytes + 0x3a4)) = closingProgress;
                (*(unsigned long long*)(sessionBytes + 0x3a8)) = closingTimestamp + 0xefb5f7;
            }
        }
        break;
    case 6:
        if (func_ov031_02212184()) {
            Struct_ov031_02244660* wifiSaveBlock = ((Struct_ov031_02244660*)((unsigned char*)GameState::GetInstance() + kSessionSaveOffset));
            (*(unsigned char*)(sessionBytes + 0x44)) |= 2;
            if (func_ov031_02211644(&gWifiAccountRecord_ov031_02291e68)) {
                unsigned int lockOwnerId = GenerateLockOwnerID();
                int isSaveMemoryReady;
                if (lockOwnerId == (unsigned int)-3) {
                    isSaveMemoryReady = 0;
                } else {
                    (*(unsigned short*)(data_ov031_02291e04 + 0xa)) = lockOwnerId;
                    LockSaveMemoryAccess_020d0040((*(unsigned short*)(data_ov031_02291e04 + 0xa)));
                    isSaveMemoryReady = func_020d06fc((void*)0x1001);
                    UnlockSaveMemoryAccess_020d0050((*(unsigned short*)(data_ov031_02291e04 + 0xa)));
                }
                if (isSaveMemoryReady) {
                    func_ov031_02211658((Struct_ov031_02211658*)&gWifiAccountRecord_ov031_02291e68);
                    memcpy(&wifiSaveBlock->accountRecord_4_, &gWifiAccountRecord_ov031_02291e68, sizeof(Struct_ov031_02291e68));
                }
            }
            Struct_ov031_02291e68 accountRecord = gWifiAccountRecord_ov031_02291e68;
            wifiSaveBlock->questCode_48_ = func_ov031_022457e0((int)wirelessSession, accountRecord);
            (*(unsigned char*)(sessionBytes + 0x3d0)) = 0;
            SetWirelessSessionState_ov031_02245528(wirelessSession, 0);
        }
        break;
    case 8:
        if (func_ov031_0221126c()) {
            (*(unsigned char*)(sessionBytes + 0x35)) = 7;
        }
        break;
    case 7:
        if (func_ov031_02212184()) {
            if (!(*(unsigned char*)(sessionBytes + 0x399))) {
                int finalErrorCode, finalErrorCategory;
                func_ov031_02211764(&finalErrorCode, &finalErrorCategory);
                (*(int*)(sessionBytes + 0x394)) = -finalErrorCode;
            }
            if ((*(int*)(sessionBytes + 0x394)) == 0x2711 || (*(int*)(sessionBytes + 0x394)) == 0x2712 ||
                (*(int*)(sessionBytes + 0x394)) == 0x271a || (*(int*)(sessionBytes + 0x394)) == 0x2724 ||
                (*(int*)(sessionBytes + 0x394)) == 0x272e || (*(int*)(sessionBytes + 0x394)) == 0x2738 ||
                (*(int*)(sessionBytes + 0x394)) == 0x2742 || (*(int*)(sessionBytes + 0x394)) == 0x274c) {
                (*(int*)(sessionBytes + 0x394)) += 0x44c;
            }
            if ((*(int*)(sessionBytes + 0x394)) == 0) {
                (*(int*)(sessionBytes + 0x394)) = 0x2b5c;
            }
            (*(unsigned char*)(sessionBytes + 0x3d0)) = 0;
            (*(unsigned char*)(sessionBytes + 0x399)) = 1;
            SetWirelessSessionState_ov031_02245528(wirelessSession, 0);
        }
        break;
    }
}
