#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"

extern "C" void SetMenuCallbacks_ov011_02184a24(void* menu, void* callbacks, int callbackCount);

#if defined(jpn)
enum { Enum_ov004_021677b4_19 = 18 };
#define data_ov004_0216ffac data_ov004_02170708
#else
enum { Enum_ov004_021677b4_19 = 19 };
#endif

struct QuestListMenuCallbacks_ov004_0216ffac { unsigned int unknown_0_[Enum_ov004_021677b4_19]; };
extern struct QuestListMenuCallbacks_ov004_0216ffac data_ov004_0216ffac;

// USA: SetupQuestListMenu_ov004_021677b4
extern "C" ARM void SetupQuestListMenu_ov004_021677b4(SafeAllocator* allocator, void* menu) {
	struct QuestListMenuCallbacks_ov004_0216ffac callbackTemplate = data_ov004_0216ffac;
	void* callbacks = allocator->Allocate(sizeof(QuestListMenuCallbacks_ov004_0216ffac));
	memcpy(callbacks, &callbackTemplate, sizeof(QuestListMenuCallbacks_ov004_0216ffac));
	SetMenuCallbacks_ov011_02184a24(menu, callbacks, Enum_ov004_021677b4_19);
}
