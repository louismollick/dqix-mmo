#include <globaldefs.h>
#include <GameState/GameState.h>
#include <Memory/SafeAllocator.h>
#include <std_library_functions.h>

struct Struct_ov031_02244ad0 {
    unsigned char unknown_0_0_ : 3;
    unsigned char hasCustomCapacity_0_3_ : 1;
    unsigned char hasCustomTimeout_0_4_ : 1;
    unsigned char unknown_0_5_ : 3;
    unsigned char customCapacity_1_;
    unsigned char timeoutSeconds_2_;
};
struct Struct_ov031_02244ad0_2 {
    unsigned char unknown_0_[0x7ff0];
    Struct_ov031_02244ad0 connectOptions_7ff0_;
};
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
unsigned char data_ov031_02291e04;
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

