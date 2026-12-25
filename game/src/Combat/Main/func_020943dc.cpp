#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "std_library_functions.h"
#include "Resource/StringList.h"

struct MessageString_02046574 { char text_0_[0x40]; };
struct Struct_02046574_2 {
    char unknown_0_[0x4ac];
    MessageString_02046574 messageStrings_4ac_[16];
};
struct Struct_020943dc {
    char name_0_[0x30];
    short noticeId_30_;
    char unknown_32_[0x340 - 0x32];
    int loadTaskId_340_;
    int pulseAngle_344_;
    char text_348_[0x80];
    unsigned char loadStep_3c8_0_ : 7;
    unsigned char unknown_3c8_7_ : 1;
    char unknown_3c9_;
    unsigned char displayTicks_3ca_;
    char unknown_3cb_[2];
    unsigned char flags_3cd_;
};
extern "C" Struct_02046574_2* GetMessageWindow_020421a0();
extern "C" void SetMessageString_02046574(Struct_02046574_2*, int, char*);
extern "C" void func_02046608(Struct_02046574_2*, int, char*, char*, int, int, unsigned char);
extern const char gMultiplayerNoticeStringPath_020f13aa[];
extern const char gMultiplayerNoticeStringFileName_020f13c5[];

// USA: LoadNoticeText_020943dc
extern "C" ARM int LoadNoticeText_020943dc(Struct_020943dc* noticeQueue) {
    if (!(noticeQueue->flags_3cd_ & 1)) return 0;
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    if (noticeQueue->loadStep_3c8_0_ == 0) {
        if (noticeQueue->loadTaskId_340_ >= 0) {
            backgroundLoader->RemoveTask(noticeQueue->loadTaskId_340_);
            noticeQueue->loadTaskId_340_ = -1;
        }
        noticeQueue->loadTaskId_340_ = backgroundLoader->QueueLoadFileInGP2(gMultiplayerNoticeStringPath_020f13aa, gMultiplayerNoticeStringFileName_020f13c5, 0);
        ++noticeQueue->loadStep_3c8_0_;
    } else if (noticeQueue->loadStep_3c8_0_ == 1) {
        if (backgroundLoader->GetTaskStatus(noticeQueue->loadTaskId_340_)) {
            void* stringFile;
            unsigned int stringFileSize;
            backgroundLoader->GetLoadedFileByID(noticeQueue->loadTaskId_340_, &stringFile, &stringFileSize);
            if (stringFile) {
                char noticeTemplate[0x40] = {};
                GetStringFromNAT((char*)(noticeTemplate), (void*)(stringFile), stringFileSize, noticeQueue->noticeId_30_);
                Struct_02046574_2* messageWindow = GetMessageWindow_020421a0();
                char* messageString = messageWindow->messageStrings_4ac_[0].text_0_;
                char savedMessageString[0x40] = {};
                if (messageString) memcpy(savedMessageString, messageString, strlen(messageString));
                SetMessageString_02046574(messageWindow, 0, noticeQueue->name_0_);
                memset(noticeQueue->text_348_, 0, sizeof(noticeQueue->text_348_));
                func_02046608(messageWindow, 10, noticeTemplate, noticeQueue->text_348_, 0x100, 0, 0);
                noticeQueue->text_348_[0x7f] = 0;
                noticeQueue->pulseAngle_344_ = 0;
                if (messageString) SetMessageString_02046574(messageWindow, 0, savedMessageString);
            }
            backgroundLoader->RemoveTask(noticeQueue->loadTaskId_340_);
            noticeQueue->loadTaskId_340_ = -1;
            noticeQueue->flags_3cd_ &= ~1;
            noticeQueue->loadStep_3c8_0_ = 0;
            noticeQueue->displayTicks_3ca_ = 0;
        }
    }
    return 1;
}
