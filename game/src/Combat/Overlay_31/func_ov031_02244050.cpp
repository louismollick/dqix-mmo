#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Timing.h"
#include "std_library_functions.h"

struct Struct_ov031_02244050_2 {
    unsigned char unknown_0_[0x88];
    char attributeTexts_88_[0x24];
    int fileSize_ac_;
};
union Struct_ov031_02244050_4 {
    Struct_ov031_02244050_2 entries_0_[12];
    unsigned char entryBytes_0_[0x840];
};
struct Struct_ov031_02244050_5 {
    unsigned int year_0_0_ : 12;
    unsigned int month_1_4_ : 4;
    unsigned int day_2_0_ : 5;
    unsigned int hour_2_5_ : 5;
    unsigned int minute_3_2_ : 6;
};
struct Struct_02245528 {
    unsigned char unknown_0_[0x34];
    unsigned char unknown_34_;
    unsigned char sessionStep_35_;
    unsigned char unknown_36_;
    unsigned char unknown_37_;
    int unknown_38_;
    int unknown_3c_;
    unsigned int unknown_40_;
    unsigned char unknown_44_;
    unsigned char unknown_45_[3];
    int unknown_48_;
    unsigned char unknown_4c_[4];
    Struct_ov031_02244050_2 unknown_50_[4];
    unsigned char unknown_310_[0x378 - 0x310];
    Struct_ov031_02244050_5 unknown_378_;
    unsigned char unknown_37c_[0xb4];
    unsigned long long pauseStartMilliseconds_430_;
};
struct Struct_ov031_02291e04_3 {
    unsigned char unknown_0_[0xc];
    int isRequestFinished_c_;
#if defined(jpn)
    int unknown_10_;
    Struct_ov031_02244050_4* pFileEntries_20_;
    int unknown_18_;
    int hasRequestFailed_24_;
    int unknown_20_;
    int isServiceClosed_1c_;
    int isFileDownloadFinished_14_;
    unsigned char unknown_2c_[0xc];
#else
    int unknown1_10_;
    int isFileDownloadFinished_14_;
    int unknown1_18_;
    int isServiceClosed_1c_;
    Struct_ov031_02244050_4* pFileEntries_20_;
    int hasRequestFailed_24_;
    unsigned char unknown_28_[0x10];
#endif
};
struct Struct_ov031_02244050 {
    unsigned char unknown_0_[0x104];
    Struct_ov031_02244050_5 nextDownloadDateTime_104_;
};
struct Struct_ov031_02244050_3 {
#if defined(jpn)
    unsigned char unknown_0_[0x5c0c];
#else
    unsigned char unknown1_0_[0x5e6c];
#endif
    Struct_ov031_02244050 unknown_5e6c_;
    Struct_ov031_02244050* inline_ov031_02244050() { return &unknown_5e6c_; }
};
struct Struct_02000c9c_8;
extern Struct_ov031_02291e04_3 data_ov031_02291e04;
extern char gGameCode_ov031_0224c938[];
extern char gGamePassword_ov031_0224c93d[];
#if defined(jpn)
struct Struct_ov031_0224a198 {
    char keywords_0_[4][8];
};
extern Struct_ov031_0224a198 data_ov031_0224a198;
#else
extern char gDownloadCategoryKeywords_ov031_022495b4[4][8];
extern char gDownloadLanguageCodes_ov031_02249582[][3];
#endif
extern "C" void func_ov031_022433d0();
extern "C" void func_ov031_02243404();
extern "C" int func_ov031_02212ab4(void*, const char*, const char*);
extern "C" int func_ov031_02212c18(int);
extern "C" void func_ov031_02212bcc(void*);
extern "C" int func_ov031_02212c3c(void*, void*, int);
extern "C" int func_0200fb08(Struct_02000c9c_8*);
extern "C" int func_ov031_022123d4();
extern "C" int func_ov031_02212c84(void*, int, int);
extern "C" void CloseNetworkConnection_ov031_022120f8();
extern "C" void SetWirelessSessionState_ov031_02245528(Struct_02245528*, int);
extern "C" void func_ov023_021f6158(void*);
extern "C" int func_ov031_02212184();
extern "C" void EndWirelessSessionWithError_ov031_02245478(Struct_02245528*);

// USA: RunDQVCDownload_ov031_02244050
extern "C" ARM void RunDQVCDownload_ov031_02244050(Struct_02245528* wirelessSession) {
    switch (wirelessSession->sessionStep_35_) {
    case 0:
        switch (wirelessSession->unknown_37_) {
        case 0:
            data_ov031_02291e04.hasRequestFailed_24_ = 0;
            data_ov031_02291e04.isRequestFinished_c_ = 0;
            if (!func_ov031_02212ab4((void*)func_ov031_022433d0, gGameCode_ov031_0224c938, gGamePassword_ov031_0224c93d)) wirelessSession->sessionStep_35_ = 8;
            else wirelessSession->unknown_37_++;
            break;
        case 1:
            if (data_ov031_02291e04.isRequestFinished_c_) wirelessSession->unknown_37_++;
            break;
        case 2:
            if (data_ov031_02291e04.hasRequestFailed_24_) wirelessSession->sessionStep_35_ = 8;
            else wirelessSession->unknown_37_++;
            break;
        case 3:
            data_ov031_02291e04.hasRequestFailed_24_ = 0;
            data_ov031_02291e04.isRequestFinished_c_ = 0;
            if (!func_ov031_02212c18((int)&wirelessSession->unknown_38_)) wirelessSession->sessionStep_35_ = 8;
            else wirelessSession->unknown_37_++;
            break;
        case 4:
            if (data_ov031_02291e04.isRequestFinished_c_) wirelessSession->unknown_37_++;
            break;
        case 5:
            if (data_ov031_02291e04.hasRequestFailed_24_ == 1) { wirelessSession->sessionStep_35_ = 8; break; }
            if (wirelessSession->unknown_38_ == 0) {
                wirelessSession->sessionStep_35_ = 5;
                data_ov031_02291e04.isServiceClosed_1c_ = 0;
                func_ov031_02212bcc((void*)func_ov031_02243404);
                break;
            }
            data_ov031_02291e04.pFileEntries_20_ = (Struct_ov031_02244050_4*)((SafeAllocator*)wirelessSession)->Allocate(0x840);
            if (!data_ov031_02291e04.pFileEntries_20_) { wirelessSession->sessionStep_35_ = 7; break; }
            data_ov031_02291e04.hasRequestFailed_24_ = 0;
            data_ov031_02291e04.isRequestFinished_c_ = 0;
            if (!func_ov031_02212c3c(data_ov031_02291e04.pFileEntries_20_, 0, wirelessSession->unknown_38_)) wirelessSession->sessionStep_35_ = 8;
            else wirelessSession->unknown_37_++;
            break;
        case 6:
            if (data_ov031_02291e04.isRequestFinished_c_) wirelessSession->unknown_37_++;
            break;
        case 7: {
            if (data_ov031_02291e04.hasRequestFailed_24_) { wirelessSession->sessionStep_35_ = 8; break; }
#if defined(jpn)
            Struct_ov031_0224a198 categoryKeywords = data_ov031_0224a198;
            for (int i = 0; i < wirelessSession->unknown_38_; i++) {
                int j;
                int entryOffset = i * sizeof(Struct_ov031_02244050_2);
                for (j = 0; j < 4; j++) {
                    if (!strstr((char*)&data_ov031_02291e04.pFileEntries_20_->entryBytes_0_[entryOffset] + 0x88, categoryKeywords.keywords_0_[j])) continue;
                    if (wirelessSession->unknown_40_ & (1 << j)) continue;
                    wirelessSession->unknown_40_ |= 1 << j;
                    memcpy(&wirelessSession->unknown_50_[j], &data_ov031_02291e04.pFileEntries_20_->entryBytes_0_[entryOffset], 0xb0);
                }
            }
#else
            int language = func_0200fb08((Struct_02000c9c_8*)GameState::GetInstance());
            for (int i = 0; i < wirelessSession->unknown_38_; i++) {
                int entryOffset = i * sizeof(Struct_ov031_02244050_2);
                for (int j = 0; j < 4; j++) {
                    Struct_ov031_02244050_2* fileEntry = (Struct_ov031_02244050_2*)&data_ov031_02291e04.pFileEntries_20_->entryBytes_0_[entryOffset];
                    if (!strstr(fileEntry->attributeTexts_88_, gDownloadCategoryKeywords_ov031_022495b4[j])) continue;
                    if (j == 0 && !strstr(fileEntry->attributeTexts_88_ + 11, gDownloadLanguageCodes_ov031_02249582[language])) continue;
                    if (wirelessSession->unknown_40_ & (1 << j)) continue;
                    wirelessSession->unknown_40_ |= 1 << j;
                    memcpy(&wirelessSession->unknown_50_[j], &data_ov031_02291e04.pFileEntries_20_->entries_0_[i], 0xb0);
                }
            }
#endif
            wirelessSession->sessionStep_35_ = 3;
            wirelessSession->unknown_37_++;
            break;
        }
        }
        if (func_ov031_022123d4()) wirelessSession->sessionStep_35_ = 8;
        return;
    case 3:
        if (wirelessSession->unknown_3c_ >= 3 && wirelessSession->unknown_3c_ % 3 == 0) {
            unsigned long long currentMilliseconds = (GetCurrentTimestamp() << 6) / 0x82ea;
            if (wirelessSession->pauseStartMilliseconds_430_ + 1000 > currentMilliseconds) return;
        }
        while (!(wirelessSession->unknown_40_ & (1 << wirelessSession->unknown_3c_)) && wirelessSession->unknown_3c_ < 4) wirelessSession->unknown_3c_++;
        if (wirelessSession->unknown_3c_ < 4) {
            data_ov031_02291e04.hasRequestFailed_24_ = 0;
            data_ov031_02291e04.isRequestFinished_c_ = 0;
            if (!func_ov031_02212c84(&wirelessSession->unknown_50_[wirelessSession->unknown_3c_], wirelessSession->unknown_48_, wirelessSession->unknown_50_[wirelessSession->unknown_3c_].fileSize_ac_)) {
                wirelessSession->sessionStep_35_ = 8;
                return;
            }
            data_ov031_02291e04.isFileDownloadFinished_14_ = 0;
        } else {
            data_ov031_02291e04.isFileDownloadFinished_14_ = 1;
            data_ov031_02291e04.isRequestFinished_c_ = 1;
        }
        wirelessSession->sessionStep_35_ = 4;
        return;
    case 4:
        if (data_ov031_02291e04.isFileDownloadFinished_14_ && data_ov031_02291e04.isRequestFinished_c_) {
            if (wirelessSession->unknown_3c_ < 3) {
                wirelessSession->unknown_48_ += wirelessSession->unknown_50_[wirelessSession->unknown_3c_].fileSize_ac_;
                wirelessSession->unknown_3c_++;
                wirelessSession->sessionStep_35_ = 3;
                if (wirelessSession->unknown_3c_ % 3 == 0) wirelessSession->pauseStartMilliseconds_430_ = (GetCurrentTimestamp() << 6) / 0x82ea;
            } else {
                wirelessSession->sessionStep_35_ = 5;
                data_ov031_02291e04.isServiceClosed_1c_ = 0;
                func_ov031_02212bcc((void*)func_ov031_02243404);
            }
        } else if (data_ov031_02291e04.hasRequestFailed_24_ == 1) wirelessSession->sessionStep_35_ = 8;
        return;
    case 5:
        if (data_ov031_02291e04.isServiceClosed_1c_ != 1) return;
        wirelessSession->unknown_37_ = 0;
        CloseNetworkConnection_ov031_022120f8();
        wirelessSession->sessionStep_35_ = 6;
        return;
    case 6: {
        SetWirelessSessionState_ov031_02245528(wirelessSession, 0);
        Struct_ov031_02244050* dqvcBlock = ((Struct_ov031_02244050_3*)GameState::GetInstance())->inline_ov031_02244050();
        dqvcBlock->nextDownloadDateTime_104_.year_0_0_ = wirelessSession->unknown_378_.year_0_0_;
        dqvcBlock->nextDownloadDateTime_104_.month_1_4_ = wirelessSession->unknown_378_.month_1_4_;
        dqvcBlock->nextDownloadDateTime_104_.day_2_0_ = wirelessSession->unknown_378_.day_2_0_;
        dqvcBlock->nextDownloadDateTime_104_.hour_2_5_ = wirelessSession->unknown_378_.hour_2_5_;
        dqvcBlock->nextDownloadDateTime_104_.minute_3_2_ = wirelessSession->unknown_378_.minute_3_2_;
        func_ov023_021f6158(&dqvcBlock->nextDownloadDateTime_104_);
        wirelessSession->unknown_44_ |= 1;
        return;
    }
    case 7:
        if (!data_ov031_02291e04.isRequestFinished_c_) return;
        data_ov031_02291e04.hasRequestFailed_24_ = 0;
        data_ov031_02291e04.isServiceClosed_1c_ = 0;
        func_ov031_02212bcc((void*)func_ov031_02243404);
        wirelessSession->sessionStep_35_ = 9;
        if (data_ov031_02291e04.hasRequestFailed_24_ == 1) wirelessSession->sessionStep_35_ = 8;
        return;
    case 9:
        if (data_ov031_02291e04.isServiceClosed_1c_ && func_ov031_02212184()) EndWirelessSessionWithError_ov031_02245478(wirelessSession);
        return;
    case 8:
        wirelessSession->sessionStep_35_ = 7;
        return;
    }
}
