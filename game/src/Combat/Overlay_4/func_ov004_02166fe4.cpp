#include <globaldefs.h>

extern "C" int GetSelectedQuestNumber_ov004_021666bc(void* menu, int* isExtraQuest);
#if defined(jpn)
struct Struct_ov004_0217101c { unsigned int unknown_0_; char* pQuestList_4_; };
extern Struct_ov004_0217101c gQuestList_ov004_0217101c;
#define CONTEXT_VALUE gQuestList_ov004_0217101c.pQuestList_4_
#else
extern char* gQuestList_ov004_0217101c;
#define CONTEXT_VALUE gQuestList_ov004_0217101c
#endif
extern "C" void RefreshQuestListModeLabels_ov004_02166608(void* menu);
extern "C" void ClearShownQuestList_ov004_021660f4(void);
extern "C" void func_ov004_02165f2c(void);
extern "C" void MoveQuestListCursorToQuest_ov004_02166730(void* menu, int questNumber);
extern "C" void RefreshQuestList_ov004_02166bd8(void* menu);
struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;

struct Struct_ov004_02166fe4 {
    char unknown_0_[0x50];
    unsigned char unknown_50_0_ : 7;
    unsigned char unknown_50_7_ : 1;
};

// USA: func_ov004_02166fe4
extern "C" ARM int func_ov004_02166fe4(void* arg0) {
    int var0;
    int var1 = GetSelectedQuestNumber_ov004_021666bc(arg0, &var0);

    struct Struct_ov004_02166fe4* var2 = (struct Struct_ov004_02166fe4*)CONTEXT_VALUE;
    var2->unknown_50_7_ = var2->unknown_50_7_ + 1;

    RefreshQuestListModeLabels_ov004_02166608(arg0);
    ClearShownQuestList_ov004_021660f4();
    func_ov004_02165f2c();
    MoveQuestListCursorToQuest_ov004_02166730(arg0, var1);
    RefreshQuestList_ov004_02166bd8(arg0);
    PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
    return 0;
}
