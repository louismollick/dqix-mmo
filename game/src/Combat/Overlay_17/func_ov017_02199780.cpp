#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "NitroSDK/Cache.h"
#include "std_library_functions.h"
#include "Resource/StringList.h"


struct StringTable_0201099c_14;

struct Struct_ov017_02199684 { unsigned char unknown_0_[0x14]; int unknown_14_; unsigned char unknown_18_[0x20 - 0x18]; };
extern "C" void func_ov017_02199684(Struct_ov017_02199684* arg0, int arg1, int arg2);
extern "C" void func_ov017_021996bc(Struct_ov017_02199684* arg0, int arg1);

struct TextWindowManager_0205d1e0;
extern "C" void ClearTextWindowManagerBGScreenData_0205d1e0(TextWindowManager_0205d1e0*);
struct TextWindowManager_0205d274;
extern "C" void FlushTextWindowManagerBGScreenData_0205d274(TextWindowManager_0205d274*);
struct TextWindowManager_0205d2bc;
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(struct TextWindowManager_0205d2bc*);
extern "C" void ResetTextWindowManager_0205d048(void* windowManager);

extern "C" void ResetGestureMenu_ov017_021996fc(unsigned char* gameResources);

extern "C" void LoadToMainBG1CharacterData(int arg0, int arg1, unsigned int arg2);

extern "C" void SetBG1Control_ov017_02199964(int screenSize, int colorMode, int screenBase, int characterBase, int extPaletteSlot);
extern "C" int SetBG1Priority_ov017_02199998(int to);
extern "C" int SetBG2Control_ov017_021999b4(int screenSize, int colorMode, int screenBase, int characterBase);
extern "C" int SetBG2Priority_ov017_021999e0(int to);

struct Struct_ov017_02199780 {
	unsigned short priority_0_0_ : 2;
	unsigned short characterBase_0_2_ : 4;
	unsigned short unknown_0_6_ : 1;
	unsigned short colorMode_0_7_ : 1;
	unsigned short screenBase_1_0_ : 5;
	unsigned short extPaletteSlot_1_5_ : 1;
	unsigned short screenSize_1_6_ : 2;
};

// USA: UnloadGestureMenu_ov017_02199780
extern "C" ARM void UnloadGestureMenu_ov017_02199780(unsigned char* gameResources) {
	if (*(int*)(gameResources + 0x4000 + 0x80) == 0) {
		return;
	}

	if (*(int*)(gameResources + 0x4000 + 0x78) != 0) {
		*(volatile unsigned int*)0x4000000 = (*(volatile unsigned int*)0x4000000 & ~0x1f00) | 0x100;

		int loadTaskId = *(int*)(gameResources + 0x4000 + 0x7c);
		if (loadTaskId >= 0) {
			int loader = (int)BackgroundLoader::GetInstance();
			((BackgroundLoader*)(loader))->RemoveTask((int)(*(int*)(gameResources + 0x4000 + 0x7c)));
		}

		*(volatile unsigned short*)0x4000050 = 0;
		*(volatile unsigned short*)0x4000008 = (*(volatile unsigned short*)0x4000008 & ~3) | 1;

		Struct_ov017_02199780* savedBG1Control = *(Struct_ov017_02199780**)(gameResources + 0x3000 + 0xca8);
		SetBG1Control_ov017_02199964(savedBG1Control->screenSize_1_6_, savedBG1Control->colorMode_0_7_, savedBG1Control->screenBase_1_0_, savedBG1Control->characterBase_0_2_, savedBG1Control->extPaletteSlot_1_5_);
		SetBG1Priority_ov017_02199998(savedBG1Control->priority_0_0_);

		Struct_ov017_02199780* savedBG2Control = *(Struct_ov017_02199780**)(gameResources + 0x3000 + 0xcac);
		SetBG2Control_ov017_021999b4(savedBG2Control->screenSize_1_6_, savedBG2Control->colorMode_0_7_, savedBG2Control->screenBase_1_0_, savedBG2Control->characterBase_0_2_);
		SetBG2Priority_ov017_021999e0(savedBG2Control->priority_0_0_);

		if (*(int*)(gameResources + 0x4000 + 0x84) != 0) {
			((StringList*)((StringTable_0201099c_14*)*(int*)(gameResources + 0x4000 + 0x84)))->Destroy();
			*(int*)(gameResources + 0x4000 + 0x84) = 0;
		}

		if (*(int*)(gameResources + 0x4000 + 0x74) != 0) {
			func_ov017_02199684((Struct_ov017_02199684*)(gameResources + 0xb4 + 0x3c00), 2, 0x800);
			ClearTextWindowManagerBGScreenData_0205d1e0(*(TextWindowManager_0205d1e0**)(gameResources + 0x3000 + 0xcb0));
			FlushTextWindowManagerBGScreenData_0205d274(*(TextWindowManager_0205d274**)(gameResources + 0x3000 + 0xcb0));
			CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(*(TextWindowManager_0205d2bc**)(gameResources + 0x3000 + 0xcb0));
			func_ov017_021996bc((Struct_ov017_02199684*)(gameResources + 0xb4 + 0x3c00), 2);
			ResetTextWindowManager_0205d048(*(void**)(gameResources + 0x3000 + 0xcb0));

			memset(*(void**)(gameResources + 0x4000 + 0x74), 0, 0x20);
			CleanInvalidateCacheRange((const void*)(*(void**)(gameResources + 0x4000 + 0x74)), 0x20);
			LoadToMainBG1CharacterData(*(int*)(gameResources + 0x4000 + 0x74), 0, 0x20);
		}

		*(volatile unsigned int*)0x4000000 = (*(volatile unsigned int*)0x4000000 & ~0x1f00) | 0x1300;
	}

	ResetGestureMenu_ov017_021996fc(gameResources);
}
