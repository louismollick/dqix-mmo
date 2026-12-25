extern unsigned char g_fileScratchSpace[0x30000];
#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov003_021592d8_2384 = 0x8b8 };
extern "C" void func_020474a8(void*, int, const char*, char*);
#else
enum { Enum_ov003_021592d8_2384 = 0x950 };
#endif
#include "std_library_functions.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_ov003_021592d8 {
    char unknown_0_[0x138];
    int experience_138_[0xd];
    unsigned short levels_16c_[0xd];
    char unknown_186_[Enum_ov003_021592d8_2384 - 0x186];
    int vocation_950_;
};

struct Struct_ov003_021592d8_2 {
    char unknown_0_[4];
    short objectIndex_4_;
#if defined(jpn)
    char unknown_6_[0x134 - 6];
    char* pBaseStats_134_;
#endif
};

struct Struct_ov003_021592d8_3 {
    char unknown_0_[0x10];
    void* pTargetNoun_10_;
};

struct Struct_ov003_021592d8_4 {
    int requiredExperience_0_;
    char unknown_4_[0x54 - 4];
};

struct Struct_ov003_021592d8_5 {
    char unknown_0_[0xc];
};

struct Struct_0201099c_3;
struct Struct_02046574_2;
struct MessageWindow_020465c0;

struct Struct_ov003_021592d8_6 {
    char unknown_0_[0x64];
    char stringList_64_[0x18];
};

extern "C" struct Struct_ov003_021592d8_3* GetMessageWindow_020421a0();
extern "C" struct Struct_ov003_021592d8* func_02053c6c(unsigned char* arg0);
extern "C" void ClearMessageParams_02046380(void* window);
extern "C" void InitPartyMemberNoun_020e4bf4(void* noun, int partyMemberIndex);
extern "C" void SetMessageString_02046574(struct Struct_02046574_2* window, int index, char* text);
extern "C" void* ClearLevelEntries_0208247c(void* levelEntries);
extern "C" int ReadLevelEntries_02082490(void* destination, void* scriptData, unsigned int scriptSize, int level, int experience);
extern "C" void SetMessageNumber_020465c0(struct MessageWindow_020465c0* window, int index, int number);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char* window, int index, unsigned char width);
extern "C" void func_02046608(void* arg0, int arg1, const char* arg2, char* arg3, int arg4, int arg5, unsigned char arg6);

extern char data_ov003_0217fe18[];

// USA: BuildChurchNextLevelText_ov003_021592d8
extern "C" ARM void BuildChurchNextLevelText_ov003_021592d8(struct Struct_ov003_021592d8_6* church, struct Struct_ov003_021592d8_2* partyMember,
                                        char* textBuffer) {
    if (textBuffer == NULL || partyMember == NULL) {
        return;
    }
    struct Struct_ov003_021592d8_3* messageWindow = GetMessageWindow_020421a0();
    struct Struct_ov003_021592d8* memberData = func_02053c6c((unsigned char*)partyMember);
    int vocation = memberData->vocation_950_;
    ClearMessageParams_02046380(messageWindow);
#if defined(jpn)
    SetMessageString_02046574((struct Struct_02046574_2*)messageWindow, 0, partyMember->pBaseStats_134_);
#else
    struct Struct_ov003_021592d8_5 memberNoun;
    InitPartyMemberNoun_020e4bf4(&memberNoun, partyMember->objectIndex_4_);
    messageWindow->pTargetNoun_10_ = &memberNoun;
#endif
    int stringIndex;
    if (memberData->levels_16c_[vocation] == 99) {
        SetMessageString_02046574((struct Struct_02046574_2*)messageWindow, 1,
                               (char*)((int)((StringList*)((struct Struct_0201099c_3*)church->stringList_64_))->GetString((short)(memberData->vocation_950_ + 0x1e))));
        stringIndex = 0x3fe;
    } else {
        char path[0x28];
        unsigned int scriptSize;
        sprintf(path, data_ov003_0217fe18, memberData->vocation_950_);
        BackgroundLoader::AddLockGlobal();
        void* scriptData = LoadFileIntoMemory(path, g_fileScratchSpace, &scriptSize);
        struct Struct_ov003_021592d8_4 levelEntries;
        ClearLevelEntries_0208247c(&levelEntries);
        if (scriptData != NULL) {
            ReadLevelEntries_02082490(&levelEntries, scriptData, scriptSize, memberData->levels_16c_[vocation] + 1, 0);
        }
        struct Struct_ov003_021592d8_4* nextLevelEntry = &levelEntries;
        int experienceNeeded = 0;
        if (nextLevelEntry != NULL) {
            experienceNeeded = nextLevelEntry->requiredExperience_0_ - memberData->experience_138_[vocation];
        }
        if (experienceNeeded > 0) {
            SetMessageNumber_020465c0((struct MessageWindow_020465c0*)messageWindow, 0, experienceNeeded);
            SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 0, 0);
            stringIndex = 0x3fd;
        } else {
            stringIndex = 0x3ff;
        }
        BackgroundLoader::RemoveLockGlobal();
    }
#if defined(jpn)
    func_020474a8(messageWindow, 0xc, (const char*)((int)((StringList*)((struct Struct_0201099c_3*)church->stringList_64_))->GetString(stringIndex)), textBuffer);
#else
    func_02046608(messageWindow, 0xc, (const char*)((int)((StringList*)((struct Struct_0201099c_3*)church->stringList_64_))->GetString(stringIndex)), textBuffer,
                  0xe3, 0, 1);
#endif
}
