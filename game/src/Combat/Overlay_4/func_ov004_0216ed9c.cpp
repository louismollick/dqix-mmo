#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
enum { Enum_ov004_0216ed9c_1788 = 0x4ec, Enum_ov004_0216ed9c_2888 = 0x928, Enum_ov004_0216ed9c_1172 = 0x1e4, Enum_ov004_0216ed9c_9088 = 0x120, Enum_ov004_0216ed9c_16384 = 0x6000 };
#else
enum { Enum_ov004_0216ed9c_1788 = 0x6fc, Enum_ov004_0216ed9c_2888 = 0xb48, Enum_ov004_0216ed9c_1172 = 0x494, Enum_ov004_0216ed9c_9088 = 0x2380, Enum_ov004_0216ed9c_16384 = 0x4000 };
#endif

extern "C" int rand(void);

struct Struct_ov004_0216ed9c_2 { int x_0_, y_4_, z_8_; };

class Struct_ov004_0216ed9c_3 {
public:
    virtual void inline_ov004_0216ed9c_2(); virtual void inline_ov004_0216ed9c_3(); virtual void inline_ov004_0216ed9c_4(); virtual void inline_ov004_0216ed9c_5();
    virtual void inline_ov004_0216ed9c_6(); virtual void inline_ov004_0216ed9c_7(); virtual void inline_ov004_0216ed9c_8();
    virtual void inline_ov004_0216ed9c_9(const Struct_ov004_0216ed9c_2* arg0);
};

struct Struct_ov004_021589e8 {
    unsigned int year_0_0_ : 12;
    unsigned int month_1_4_ : 4;
    unsigned int day_2_0_ : 5;
    unsigned int hour_2_5_ : 5;
    unsigned int minute_3_2_ : 6;
};

struct Struct_ov004_0216ed9c_4 {
    unsigned int unknown_0_;
    unsigned int unknown_4_;
    unsigned int unknown_8_;
    unsigned short unknown_c_;
    unsigned char unknown_e_[0x20];
    unsigned char uploadState_2e_[6];
    signed char unknown_34_;
    Struct_ov004_021589e8 openDateTime_38_;
    unsigned char columnHeights_3c_[12];
    int placedObjectCount_48_;
};

struct Struct_ov004_02171048_3 {
    unsigned char isUploadedMessageShown_0_;
    unsigned char isUploadingMessageShown_1_;
    char unknown_2_[2];
    Struct_ov004_0216ed9c_4* pScreen_4_;
};
extern Struct_ov004_02171048_3 data_ov004_02171048;

struct Struct_ov004_0217028c { unsigned int dayCounts_0_[12]; };
extern Struct_ov004_0217028c gMonthDayCounts_ov004_0217028c;

struct Struct_ov004_0216ed9c {
    unsigned char unknown_0_[0x44];
    Struct_ov004_021589e8 nextUploadDateTime_44_;
};

struct StringList_02072a68_2;
struct MessageWindow_020465c0;
struct Struct_ov004_021583a8_4;
struct Struct_ov004_021583a8_5;
struct Struct_ov004_0215883c_3;
struct Struct_ov004_021583a8;
struct Struct_ov004_021583a8_2;

extern "C" void* func_ov004_0216ea38(void* arg0, int arg1);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" int GetWirelessSignalStrength_020d4ac8(void);
extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" Struct_ov004_0216ed9c_3* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" int func_ov023_021f6f10(void*);
extern "C" void func_ov023_021fb27c(void* arg0, unsigned short arg1);
extern "C" void UpdateWirelessTask_ov017_021b1e24(void* wirelessTask, void* queue);
extern "C" int func_ov017_021b1fd4(void* arg0);
extern "C" void StartMenuObjectMove_ov023_021fa078(void* objectMover, void* menu, unsigned short objectId, Struct_ov004_0216ed9c_2* targetPosition, int maxSpeed, int acceleration);
extern "C" unsigned char func_ov017_021b2024(Struct_ov004_021583a8_4* arg0);
extern "C" unsigned char func_ov017_021b2038(Struct_ov004_021583a8_5* arg0);
extern "C" void* FindStringInList_02072a68(StringList_02072a68_2* stringList, int stringId);
#if defined(jpn)
extern "C" void StartMessage_0204500c(void* window, void* text, int arg2);
#define FUNC_0204500C(g, b) StartMessage_0204500c(g, b, 0)
enum { Enum_ov004_0216ed9c_2456 = 0x868, Enum_ov004_0216ed9c_2464 = 0x870, Enum_ov004_0216ed9c_92 = 0x28, Enum_ov004_0216ed9c_2400 = 0x800 };
#else
extern "C" void StartMessage_0204500c(void* window, void* text, int arg2, int arg3);
#define FUNC_0204500C(g, b) StartMessage_0204500c(g, b, 0, 0xe3)
enum { Enum_ov004_0216ed9c_2456 = 0x998, Enum_ov004_0216ed9c_2464 = 0x9a0, Enum_ov004_0216ed9c_92 = 0x5c, Enum_ov004_0216ed9c_2400 = 0x960 };
#endif
extern "C" unsigned char IsUserInfoErased_ov017_021b204c(Struct_ov004_0215883c_3* wirelessTask);
extern "C" unsigned char func_ov017_021b1fe8(Struct_ov004_021583a8* arg0);
extern "C" void* func_ov017_021b1fc0(void* arg0);
extern "C" void QueueMenuScriptEntry_ov011_021848a0(void* menu, int entryId);
extern "C" int WriteWifiSaveBlock_020ac7b4(int isSecondCopy);
extern "C" int func_ov017_021b1ffc(Struct_ov004_021583a8_2* arg0);
extern "C" void ClearMessageParams_02046380(void* window);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0* window, int index, int number);

static inline char* inline_ov004_0216ed9c(char* arg0) {
    return *(char**)(arg0 + 0x3000 + Enum_ov004_0216ed9c_2888);
}

// USA: UpdateAdventureLogUpload_ov004_0216ed9c
extern "C" ARM int UpdateAdventureLogUpload_ov004_0216ed9c(void* menu) {
    Struct_ov004_0216ed9c_3* signalIcon;
    GameState* gameState = GameState::GetInstance();
    char* gameResources = (char*)GetGameResources();
    void* taskQueue = *(void**)(gameResources + 0x3000 + Enum_ov004_0216ed9c_1788);
    char* wirelessTask = inline_ov004_0216ed9c(gameResources);
    StringList_02072a68_2* stringList = (StringList_02072a68_2*)func_ov004_0216ea38(menu, 4);
    int messageWindow = GetMessageWindow_020421a0();
    unsigned char connectionStep = data_ov004_02171048.pScreen_4_->uploadState_2e_[0];

    if (connectionStep == 2) {
        int signalStrength = GetWirelessSignalStrength_020d4ac8();
        signalIcon = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x97);
        if (signalIcon == 0 || func_ov023_021f6f10(signalIcon) != 1) {
            signalIcon = 0;
        }
        func_ov023_021fb27c(signalIcon, signalStrength + 8);
        UpdateWirelessTask_ov017_021b1e24(wirelessTask, taskQueue);
        {
            int column;
            Struct_ov004_0216ed9c_4* screen;
            Struct_ov004_0216ed9c_4* updatedScreen;
            int columnHeight;
            int i;
            Struct_ov004_0216ed9c_3* droppedObject;
            int objectId;
            int connectionProgress = func_ov017_021b1fd4(wirelessTask) >> 12;
            int newObjectCount = connectionProgress - data_ov004_02171048.pScreen_4_->placedObjectCount_48_;
            if (newObjectCount == 0) goto spawned;

            for (i = 0; i < newObjectCount; i++) {
                column = rand() % 12;
                screen = data_ov004_02171048.pScreen_4_;
                while (screen->columnHeights_3c_[column] >= 10) {
                    column = (column + 1) % 12;
                }
                screen->columnHeights_3c_[column]++;

                updatedScreen = data_ov004_02171048.pScreen_4_;
                columnHeight = updatedScreen->columnHeights_3c_[column];
                objectId = updatedScreen->placedObjectCount_48_ + 0x578 + i;

                droppedObject = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), objectId);
                if (droppedObject == 0 || func_ov023_021f6f10(droppedObject) != 0) {
                    droppedObject = 0;
                }
                if (!droppedObject) goto spawned;

                Struct_ov004_0216ed9c_2 targetPosition;
                Struct_ov004_0216ed9c_2 startPosition;
                startPosition.x_0_ = (column * 21) << 12;
                startPosition.y_4_ = (columnHeight * -19) << 12;
                startPosition.z_8_ = 0;
                droppedObject->inline_ov004_0216ed9c_9(&startPosition);

                targetPosition.x_0_ = (column * 21) << 12;
                targetPosition.y_4_ = (0xc0 - columnHeight * 19) << 12;
                targetPosition.z_8_ = 0;

                void* objectMover = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0xffff);
                if (!objectMover) goto spawned;
                StartMenuObjectMove_ov023_021fa078(objectMover, menu, objectId, &targetPosition, 0xd000, 0xd000);
            }
            data_ov004_02171048.pScreen_4_->placedObjectCount_48_ = connectionProgress;
        }
spawned:

        unsigned char sessionState = func_ov017_021b2024((Struct_ov004_021583a8_4*)wirelessTask);
        unsigned char sessionStep = func_ov017_021b2038((Struct_ov004_021583a8_5*)wirelessTask);
        if (data_ov004_02171048.isUploadingMessageShown_1_ == 0 && sessionState == 5 && sessionStep == 0) {
            FUNC_0204500C((void*)messageWindow, FindStringInList_02072a68(stringList, 0xcc));
            *(int*)(messageWindow + Enum_ov004_0216ed9c_2456) = 1;
            data_ov004_02171048.isUploadingMessageShown_1_ = 1;
        }
        if (data_ov004_02171048.isUploadedMessageShown_0_ == 0 && sessionState == 5 && sessionStep == 5) {
            FUNC_0204500C((void*)messageWindow, FindStringInList_02072a68(stringList, 0xcd));
            *(int*)(messageWindow + Enum_ov004_0216ed9c_2456) = 1;
            data_ov004_02171048.isUploadedMessageShown_0_ = 1;
        }
        if (*(int*)(gameResources + 0x4000 + Enum_ov004_0216ed9c_1172) == 0) {
            data_ov004_02171048.pScreen_4_->uploadState_2e_[0]++;
            GameState::GetInstance();
        }
    } else if (connectionStep == 3) {
        if (*(int*)(messageWindow + Enum_ov004_0216ed9c_2464) != 3) return 1;

        Struct_ov004_0216ed9c_3* hiddenSignalIcon = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), 0x97);
        if (hiddenSignalIcon) {
            *((unsigned char*)hiddenSignalIcon + 0xc) |= 8;
        }
        char* messageText = *(char**)(messageWindow + Enum_ov004_0216ed9c_92);
        memset(messageText, 0, Enum_ov004_0216ed9c_2400);

        if (IsUserInfoErased_ov017_021b204c((Struct_ov004_0215883c_3*)wirelessTask)) {
            const char* userInfoErasedText = (const char*)FindStringInList_02072a68(stringList, 0x71);
            memcpy(messageText, userInfoErasedText, strlen(userInfoErasedText));
        } else if (func_ov017_021b1fe8((Struct_ov004_021583a8*)wirelessTask) & 2) {
            func_ov017_021b1fc0(wirelessTask);
            data_ov004_02171048.pScreen_4_->uploadState_2e_[1] = 1;
            const char* successText = (const char*)FindStringInList_02072a68(stringList, 0xca);
            int successLength = strlen(successText);
            memcpy(messageText, successText, successLength);
            if (data_ov004_02171048.pScreen_4_->uploadState_2e_[3]) {
                const char* userInfoSavedText = (const char*)FindStringInList_02072a68(stringList, 0xd6);
                memcpy(messageText + successLength, userInfoSavedText, strlen(userInfoSavedText));
            }
            QueueMenuScriptEntry_ov011_021848a0(menu, 0xca);

            Struct_ov004_0216ed9c_4* successScreen = data_ov004_02171048.pScreen_4_;
            Struct_ov004_021589e8* nextUploadDateTime = &successScreen->openDateTime_38_;
            nextUploadDateTime->day_2_0_++;
            if (nextUploadDateTime->day_2_0_ == 0) nextUploadDateTime->day_2_0_ = 1;
            Struct_ov004_0217028c monthDayCounts = gMonthDayCounts_ov004_0217028c;
            if ((&monthDayCounts.dayCounts_0_[-1])[nextUploadDateTime->month_1_4_] < nextUploadDateTime->day_2_0_ || nextUploadDateTime->day_2_0_ == 0) {
                nextUploadDateTime->day_2_0_ = 1;
                nextUploadDateTime->month_1_4_++;
                if (nextUploadDateTime->month_1_4_ > 12) {
                    nextUploadDateTime->month_1_4_ = 1;
                    nextUploadDateTime->year_0_0_++;
                }
            }
            memcpy(&((Struct_ov004_0216ed9c*)((char*)gameState + Enum_ov004_0216ed9c_9088 + Enum_ov004_0216ed9c_16384))->nextUploadDateTime_44_, &data_ov004_02171048.pScreen_4_->openDateTime_38_, 4);
            if (!WriteWifiSaveBlock_020ac7b4(0)) return 0;
            if (!WriteWifiSaveBlock_020ac7b4(1)) return 0;
        } else {
            const char* failureText = (const char*)FindStringInList_02072a68(stringList, 0xcb);
            memcpy(messageText, failureText, strlen(failureText));
            int errorCode = func_ov017_021b1ffc((Struct_ov004_021583a8_2*)wirelessTask);
            ClearMessageParams_02046380((void*)messageWindow);
            SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 0, errorCode);
            QueueMenuScriptEntry_ov011_021848a0(menu, 0xcb);
            data_ov004_02171048.pScreen_4_->uploadState_2e_[1] = 0;
        }

        FUNC_0204500C((void*)messageWindow, *(char**)(messageWindow + Enum_ov004_0216ed9c_92));
        *(int*)(messageWindow + Enum_ov004_0216ed9c_2456) = 1;
        wirelessTask[1] = 1;
        data_ov004_02171048.pScreen_4_->uploadState_2e_[0] = 0;
        Struct_ov004_0216ed9c_4* resetScreen = data_ov004_02171048.pScreen_4_;
        memset(resetScreen->columnHeights_3c_, 0, 0xc);
        resetScreen->placedObjectCount_48_ = 0;
        return 0;
    }
    return 1;
}
