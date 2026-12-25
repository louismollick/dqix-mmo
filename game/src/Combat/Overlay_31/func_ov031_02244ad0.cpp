#include <globaldefs.h>
#include <GameState/GameState.h>
#include <Memory/SafeAllocator.h>
#include <std_library_functions.h>
#if defined(jpn)
#include "Resource/Script.h"
#endif

struct Struct_ov031_02244ad0 {
#if defined(jpn)
    unsigned char unknown_0_0_ : 1;
    unsigned char unknown_0_1_ : 1;
    unsigned char unknown_0_2_ : 1;
#else
    unsigned char unknown_0_0_ : 3;
#endif
    unsigned char hasCustomCapacity_0_3_ : 1;
    unsigned char hasCustomTimeout_0_4_ : 1;
    unsigned char unknown_0_5_ : 3;
    unsigned char customCapacity_1_;
    unsigned char timeoutSeconds_2_;
};
#if defined(jpn)
struct Struct_ov031_02244ad0_4 {
    unsigned char unknown_0_[6];
    unsigned char recency_6_;
    unsigned char unknown_7_;
};
struct Struct_ov031_02244ad0_5 {
    unsigned char unknown_0_[4];
    unsigned char address_4_[6];
    unsigned char unknown_a_[0xc0 - 0xa];
};
struct Struct_ov031_02292a0c {
    unsigned short serverPort_0_;
    unsigned char unknown_2_[6];
    unsigned int pServerHostName_8_;
    unsigned int unknown_c_;
    Struct_ov031_02244ad0_5* pCurrentAccessPoint_10_;
    unsigned char unknown_14_[0x14];
    Struct_ov031_02244ad0_5* pAccessPoints_28_;
    unsigned char unknown_2c_[4];
};
struct Struct_ov031_02244ad0_2 {
    unsigned char unknown_0_[0x7cdc];
    Struct_ov031_02244ad0_4 recentAccessPoints_7cdc_[8];
    Struct_ov031_02244ad0 connectOptions_7d1c_;
};
#else
struct Struct_ov031_02244ad0_2 {
    unsigned char unknown_0_[0x7ff0];
    Struct_ov031_02244ad0 connectOptions_7ff0_;
};
#endif
struct Struct_ov031_02244ad0_3 {
    int unknown_0_;
    void* (*pAllocate_4_)(int, unsigned int);
    void (*pFree_8_)(int, void*);
    int isAddressAutomatic_c_;
    unsigned int unknown_10_[5];
    unsigned char unknown_24_[8];
    int unknown_2c_;
    int unknown_30_;
    unsigned char unknown_34_[0x58 - 0x34];
};
struct Struct_02245528 {
    unsigned char unknown_0_[0x34];
    unsigned char unknown_34_;
    unsigned char sessionStep_35_;
    unsigned char unknown_36_[0x391 - 0x36];
    unsigned char unknown_391_;
    unsigned char unknown_392_[0x3a8 - 0x392];
    unsigned long long unknown_3a8_;
    unsigned long long unknown_3b0_;
    unsigned char unknown_3b8_[0x3d4 - 0x3b8];
    Struct_ov031_02244ad0_3 unknown_3d4_;
};
struct Struct_ov031_022495d4 { unsigned int unknown_0_[31]; };
struct Struct_ov031_02245fb0 { unsigned char addressBytes_0_[6]; };
#if defined(jpn)
struct Struct_ov031_02244ad0_6 {
    unsigned char unknown_0_[0x388];
    const void* pAccessPointInfoFile_388_;
    unsigned int accessPointInfoFileSize_38c_;
};
#endif
#if defined(jpn)
static inline unsigned char& inline_ov031_02244ad0() {
    static unsigned char initialized;
    return initialized;
}
static unsigned char data_ov031_02292a0a;
static unsigned char data_ov031_02292a09;
static unsigned char data_ov031_02292a08;
static unsigned char data_ov031_02292a07;
static unsigned char data_ov031_02292a06;
static unsigned char data_ov031_02292a05;
static Struct_ov031_02292a0c data_ov031_02292a0c;
#endif
unsigned char data_ov031_02291e04;
#if defined(jpn)
#define data_ov031_022495d4 data_ov031_0224a1e8
#define data_ov031_02291ea8 data_ov031_02292aa8
#define data_ov031_0224957c data_ov031_0224a170
#endif
extern SafeAllocator data_ov031_02291e3c;
extern const Struct_ov031_022495d4 data_ov031_022495d4;
extern Struct_ov031_02245fb0 gDefaultAccessPointAddress_ov031_02245fb0;
extern Struct_ov031_022495d4 data_ov031_02291ea8;
extern const Struct_ov031_02245fb0 data_ov031_0224957c;
extern int data_ov031_0224e1c8;
extern "C" int GetAccessPointConnectionState_ov031_0220d540();
extern "C" void func_ov031_02245858(int, unsigned char);
extern "C" void func_ov031_0224586c(int);
extern "C" void func_ov031_0224587c(Struct_ov031_022495d4*);
unsigned long long GetCurrentTimestamp();
extern "C" int func_ov031_0220f368(unsigned char*, unsigned char*);
extern "C" void SetFoundAccessPointListLocked_ov031_0220eb88(int);
extern "C" unsigned int func_ov031_0224598c();
extern "C" void func_ov031_02245938();
extern "C" void VectorizedMemset(void*, int, unsigned int);
extern "C" void StartIPStack_ov031_0220764c(Struct_ov031_02244ad0_3*);
extern "C" void ShutdownIPStack_ov031_022077c0();
extern "C" int func_ov031_02207500();
extern "C" void SetWirelessSessionState_ov031_02245528(Struct_02245528*, int);
extern "C" void* func_ov031_02243450(int, unsigned int);
extern "C" void func_ov031_02243484(int, void*);
#if defined(jpn)
extern "C" unsigned char GetFoundAccessPointCount_ov031_0220eb30();
extern "C" void func_ov031_02246444(Struct_ov031_02244ad0_5*);
extern Script::OpcodeLookupEntry gAccessPointNameOpcodes_ov031_jpn_0224d4bc[];
extern Script::OpcodeLookupEntry gNetworkSessionOpcodes_ov031_0224c8dc[];
#endif

#if defined(jpn)
// JPN: RunAccessPointConnection_ov031_02244ad0
extern "C" ARM void RunAccessPointConnection_ov031_02244ad0(Struct_02245528* wirelessSession) {
    GameState* gameState = GameState::GetInstance();
    Struct_ov031_02244ad0_2* connectOptionsOwner = (Struct_ov031_02244ad0_2*)gameState;
    switch (wirelessSession->sessionStep_35_) {
    case 0:
        switch (GetAccessPointConnectionState_ov031_0220d540()) {
        case 0:
            if (!inline_ov031_02244ad0()) {
                int descriptionCapacity = 22;
                if (connectOptionsOwner->connectOptions_7d1c_.hasCustomCapacity_0_3_) descriptionCapacity = connectOptionsOwner->connectOptions_7d1c_.customCapacity_1_;
                func_ov031_02245858((int)data_ov031_02291e3c.Allocate(descriptionCapacity * 208 + 0x230c), descriptionCapacity);
                Struct_ov031_022495d4 wirelessSettings = data_ov031_022495d4;
                memcpy(&data_ov031_02291ea8, &wirelessSettings, sizeof(wirelessSettings));
                func_ov031_0224586c(1);
                func_ov031_0224587c(&data_ov031_02291ea8);
                if (connectOptionsOwner->connectOptions_7d1c_.hasCustomTimeout_0_4_)
                    wirelessSession->unknown_3a8_ = GetCurrentTimestamp() + ((33514000ULL * (unsigned int)connectOptionsOwner->connectOptions_7d1c_.timeoutSeconds_2_) >> 6);
                else wirelessSession->unknown_3a8_ = GetCurrentTimestamp() + 2618281ULL;
                Struct_ov031_02245fb0 comparedAddress = data_ov031_0224957c;
                func_ov031_0220f368(gDefaultAccessPointAddress_ov031_02245fb0.addressBytes_0_, comparedAddress.addressBytes_0_);
                wirelessSession->unknown_3b0_ = GetCurrentTimestamp();
                inline_ov031_02244ad0() = 1;
            }
            break;
        case 6: {
            SetFoundAccessPointListLocked_ov031_0220eb88(1);
            unsigned char foundCount = GetFoundAccessPointCount_ov031_0220eb30();
            if (func_ov031_0224598c() <= 1) {
                SetFoundAccessPointListLocked_ov031_0220eb88(0);
                return;
            }
            if (foundCount == 0) {
                SetFoundAccessPointListLocked_ov031_0220eb88(0);
                break;
            }
            GetCurrentTimestamp();
            data_ov031_02292a08 = 0;
            data_ov031_02292a07 = 0;
            data_ov031_02291e04 = foundCount;
            data_ov031_02292a0c.pAccessPoints_28_ = (Struct_ov031_02244ad0_5*)((char*)wirelessSession + 0x43c);
            Script nameScript;
            nameScript.Initialize();
            nameScript.SetOpcodeLookup(gAccessPointNameOpcodes_ov031_jpn_0224d4bc);
            nameScript.Load(((Struct_ov031_02244ad0_6*)wirelessSession)->pAccessPointInfoFile_388_, ((Struct_ov031_02244ad0_6*)wirelessSession)->accessPointInfoFileSize_38c_);
            nameScript.Execute();
            if (data_ov031_02292a08) {
                Struct_ov031_02244ad0_5 foundAccessPoints[8];
                memcpy(foundAccessPoints, data_ov031_02292a0c.pAccessPoints_28_, data_ov031_02292a08 * 0xc0);
                int i = 0;
                int retryIndex = -1;
                data_ov031_02292a06 = 0;
                Struct_ov031_02244ad0_4* recentAccessPoint = connectOptionsOwner->recentAccessPoints_7cdc_;
                for (; i < 8; i++, recentAccessPoint++) {
                    if (recentAccessPoint->recency_6_ == 0xff) {
                        Struct_ov031_02244ad0_5* candidate = foundAccessPoints;
                        for (int j = 0; j < data_ov031_02292a08; j++, candidate++) {
                            if (memcmp(recentAccessPoint, candidate->address_4_, 6) == 0) {
                                data_ov031_02292a06 = 1;
                                retryIndex = j;
                                break;
                            }
                        }
                        break;
                    }
                }
                unsigned char takenFlags[8];
                memset(takenFlags, 0, 8);
                for (int j = 0; j < data_ov031_02292a08; j++) {
                    int shuffledIndex = rand() % data_ov031_02292a08;
                    if (j == 0 && retryIndex >= 0) shuffledIndex = retryIndex;
                    while (takenFlags[shuffledIndex] != 0) shuffledIndex = (shuffledIndex + 1) % data_ov031_02292a08;
                    takenFlags[shuffledIndex] = 1;
                    memcpy(&data_ov031_02292a0c.pAccessPoints_28_[j], &foundAccessPoints[shuffledIndex], 0xc0);
                }
                if (connectOptionsOwner->connectOptions_7d1c_.unknown_0_1_) {
                    for (int j = 0; j < data_ov031_02292a08; j++) {}
                }
                int k;
                Struct_ov031_02244ad0_5* bestAccessPoint = 0;
                unsigned char lowestRecency = 0;
                data_ov031_02292a0c.pCurrentAccessPoint_10_ = data_ov031_02292a0c.pAccessPoints_28_;
                for (k = 0; k < data_ov031_02292a08; k++) {
                    data_ov031_02292a0c.pServerHostName_8_ = 0;
                    data_ov031_02292a0c.serverPort_0_ = 0;
                    data_ov031_02292a09 = 0;
                    data_ov031_02292a0a = 0;
                    data_ov031_02292a05 = 0;
                    Script sessionScript;
                    sessionScript.Initialize();
                    sessionScript.SetOpcodeLookup(gNetworkSessionOpcodes_ov031_0224c8dc);
                    sessionScript.Load(((Struct_ov031_02244ad0_6*)wirelessSession)->pAccessPointInfoFile_388_, ((Struct_ov031_02244ad0_6*)wirelessSession)->accessPointInfoFileSize_38c_);
                    sessionScript.Execute();
                    if (data_ov031_02292a07) break;
                    if (data_ov031_02292a05 && (!bestAccessPoint || lowestRecency > data_ov031_02292a0a)) {
                        lowestRecency = data_ov031_02292a0a;
                        bestAccessPoint = data_ov031_02292a0c.pCurrentAccessPoint_10_;
                    }
                    data_ov031_02292a0c.pCurrentAccessPoint_10_++;
                }
                if (!data_ov031_02292a07 && bestAccessPoint) {
                    data_ov031_02292a0c.pCurrentAccessPoint_10_ = bestAccessPoint;
                    data_ov031_02292a0c.pServerHostName_8_ = 0;
                    data_ov031_02292a0c.serverPort_0_ = 0;
                    data_ov031_02292a09 = 1;
                    Script bestAccessPointScript;
                    bestAccessPointScript.Initialize();
                    bestAccessPointScript.SetOpcodeLookup(gNetworkSessionOpcodes_ov031_0224c8dc);
                    bestAccessPointScript.Load(((Struct_ov031_02244ad0_6*)wirelessSession)->pAccessPointInfoFile_388_, ((Struct_ov031_02244ad0_6*)wirelessSession)->accessPointInfoFileSize_38c_);
                    bestAccessPointScript.Execute();
                }
            }
            SetFoundAccessPointListLocked_ov031_0220eb88(0);
            for (int i = 0; i < 8; i++) {}
            if (data_ov031_02292a07) {
                GetCurrentTimestamp();
                func_ov031_02246444(data_ov031_02292a0c.pCurrentAccessPoint_10_);
                if (connectOptionsOwner->connectOptions_7d1c_.hasCustomTimeout_0_4_)
                    wirelessSession->unknown_3a8_ = GetCurrentTimestamp() + ((33514000ULL * (unsigned int)connectOptionsOwner->connectOptions_7d1c_.timeoutSeconds_2_) >> 6);
                else wirelessSession->unknown_3a8_ = GetCurrentTimestamp() + 2618281ULL;
            } else {
                wirelessSession->sessionStep_35_ = 5;
            }
            break;
        }
        case 9:
            GetCurrentTimestamp();
            wirelessSession->sessionStep_35_ = 3;
            break;
        }
        if (GetCurrentTimestamp() <= wirelessSession->unknown_3a8_) return;
        if (connectOptionsOwner->connectOptions_7d1c_.hasCustomTimeout_0_4_ && !connectOptionsOwner->connectOptions_7d1c_.timeoutSeconds_2_) return;
        func_ov031_02245938();
        wirelessSession->sessionStep_35_ = 5;
        return;
    case 3:
        VectorizedMemset(&wirelessSession->unknown_3d4_, 0, sizeof(wirelessSession->unknown_3d4_));
        wirelessSession->unknown_3d4_.isAddressAutomatic_c_ = 1;
        wirelessSession->unknown_3d4_.pAllocate_4_ = func_ov031_02243450;
        wirelessSession->unknown_3d4_.pFree_8_ = func_ov031_02243484;
        data_ov031_0224e1c8 = 0;
        StartIPStack_ov031_0220764c(&wirelessSession->unknown_3d4_);
        if (connectOptionsOwner->connectOptions_7d1c_.hasCustomTimeout_0_4_)
            wirelessSession->unknown_3a8_ = GetCurrentTimestamp() + ((33514000ULL * (unsigned int)connectOptionsOwner->connectOptions_7d1c_.timeoutSeconds_2_) >> 6);
        else wirelessSession->unknown_3a8_ = GetCurrentTimestamp() + 2618281ULL;
        wirelessSession->sessionStep_35_ = 4;
        GetCurrentTimestamp();
        return;
    case 4:
        if (GetCurrentTimestamp() > wirelessSession->unknown_3a8_) {
            if (connectOptionsOwner->connectOptions_7d1c_.hasCustomTimeout_0_4_ && !connectOptionsOwner->connectOptions_7d1c_.timeoutSeconds_2_) goto checkProgress;
            ShutdownIPStack_ov031_022077c0();
            wirelessSession->sessionStep_35_ = 5;
            return;
        }
checkProgress:
        if (func_ov031_02207500()) {
            GetCurrentTimestamp();
            SetWirelessSessionState_ov031_02245528(wirelessSession, 6);
        }
        return;
    case 5:
        func_ov031_02245938();
        wirelessSession->sessionStep_35_ = 6;
        return;
    case 6:
        if (!GetAccessPointConnectionState_ov031_0220d540()) {
            SetWirelessSessionState_ov031_02245528(wirelessSession, 0);
            wirelessSession->unknown_391_ = 1;
        }
        return;
    default:
        return;
    }
}
#else
// USA: RunAccessPointConnection_ov031_02244ad0
extern "C" ARM void RunAccessPointConnection_ov031_02244ad0(Struct_02245528* wirelessSession) {
    static unsigned char initialized = 0;
    GameState* gameState = GameState::GetInstance();
    Struct_ov031_02244ad0_2* connectOptionsOwner = (Struct_ov031_02244ad0_2*)gameState;
    switch (wirelessSession->sessionStep_35_) {
    case 0:
        switch (GetAccessPointConnectionState_ov031_0220d540()) {
        case 0:
            if (!initialized) {
                int descriptionCapacity = 22;
                if (connectOptionsOwner->connectOptions_7ff0_.hasCustomCapacity_0_3_) descriptionCapacity = connectOptionsOwner->connectOptions_7ff0_.customCapacity_1_;
                func_ov031_02245858((int)data_ov031_02291e3c.Allocate(descriptionCapacity * 208 + 0x230c), descriptionCapacity);
                Struct_ov031_022495d4 wirelessSettings = data_ov031_022495d4;
                memcpy(&data_ov031_02291ea8, &wirelessSettings, sizeof(wirelessSettings));
                func_ov031_0224586c(1);
                func_ov031_0224587c(&data_ov031_02291ea8);
                if (connectOptionsOwner->connectOptions_7ff0_.hasCustomTimeout_0_4_)
                    wirelessSession->unknown_3a8_ = GetCurrentTimestamp() + ((33514000ULL * (unsigned int)connectOptionsOwner->connectOptions_7ff0_.timeoutSeconds_2_) >> 6);
                else wirelessSession->unknown_3a8_ = GetCurrentTimestamp() + 2618281ULL;
                Struct_ov031_02245fb0 comparedAddress = data_ov031_0224957c;
                func_ov031_0220f368(gDefaultAccessPointAddress_ov031_02245fb0.addressBytes_0_, comparedAddress.addressBytes_0_);
                wirelessSession->unknown_3b0_ = GetCurrentTimestamp();
                initialized = 1;
            }
            break;
        case 6:
            SetFoundAccessPointListLocked_ov031_0220eb88(1);
            if (func_ov031_0224598c() <= 1) {
                SetFoundAccessPointListLocked_ov031_0220eb88(0);
                return;
            }
            SetFoundAccessPointListLocked_ov031_0220eb88(0);
            break;
        case 9:
            GetCurrentTimestamp();
            wirelessSession->sessionStep_35_ = 3;
            break;
        }
        if (GetCurrentTimestamp() <= wirelessSession->unknown_3a8_) return;
        if (connectOptionsOwner->connectOptions_7ff0_.hasCustomTimeout_0_4_ && !connectOptionsOwner->connectOptions_7ff0_.timeoutSeconds_2_) return;
        func_ov031_02245938();
        wirelessSession->sessionStep_35_ = 5;
        return;
    case 3:
        VectorizedMemset(&wirelessSession->unknown_3d4_, 0, sizeof(wirelessSession->unknown_3d4_));
        wirelessSession->unknown_3d4_.isAddressAutomatic_c_ = 1;
        wirelessSession->unknown_3d4_.pAllocate_4_ = func_ov031_02243450;
        wirelessSession->unknown_3d4_.pFree_8_ = func_ov031_02243484;
        data_ov031_0224e1c8 = 0;
        StartIPStack_ov031_0220764c(&wirelessSession->unknown_3d4_);
        if (connectOptionsOwner->connectOptions_7ff0_.hasCustomTimeout_0_4_)
            wirelessSession->unknown_3a8_ = GetCurrentTimestamp() + ((33514000ULL * (unsigned int)connectOptionsOwner->connectOptions_7ff0_.timeoutSeconds_2_) >> 6);
        else wirelessSession->unknown_3a8_ = GetCurrentTimestamp() + 2618281ULL;
        wirelessSession->sessionStep_35_ = 4;
        GetCurrentTimestamp();
        return;
    case 4:
        if (GetCurrentTimestamp() > wirelessSession->unknown_3a8_) {
            if (connectOptionsOwner->connectOptions_7ff0_.hasCustomTimeout_0_4_ && !connectOptionsOwner->connectOptions_7ff0_.timeoutSeconds_2_) goto checkProgress;
            ShutdownIPStack_ov031_022077c0();
            wirelessSession->sessionStep_35_ = 5;
            return;
        }
checkProgress:
        if (func_ov031_02207500()) {
            GetCurrentTimestamp();
            SetWirelessSessionState_ov031_02245528(wirelessSession, 6);
        }
        return;
    case 5:
        func_ov031_02245938();
        wirelessSession->sessionStep_35_ = 6;
        return;
    case 6:
        if (!GetAccessPointConnectionState_ov031_0220d540()) {
            SetWirelessSessionState_ov031_02245528(wirelessSession, 0);
            wirelessSession->unknown_391_ = 1;
        }
        return;
    default:
        return;
    }
}

void force_data_into_file_section(void)
{
    data_ov031_02291e04 = 0;
}
#endif
