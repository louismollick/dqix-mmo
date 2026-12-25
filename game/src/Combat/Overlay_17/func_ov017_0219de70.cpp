#include <globaldefs.h>

#if defined(jpn)
#define func_020a1df8 func_020a3b70
#endif

extern "C" void func_ov017_021a0790(char* arg0);
extern "C" void func_ov017_021a0964(char* arg0);
extern "C" void func_ov017_021a0ba8(char* arg0);
extern "C" void func_ov017_021a0f40(char* arg0);
extern "C" void func_ov017_021a1114(char* arg0);
extern "C" void func_ov017_021a0d6c(char* arg0);

extern "C" void func_ov017_021a0630(char* arg0);
extern "C" void CreateLayoutAllocators_ov017_021a07f4(char* gameResources);
extern "C" void func_ov017_021a09c8(char* arg0);
extern "C" void func_ov017_021a0c0c(char* arg0);
extern "C" void func_ov017_021a0dd0(char* arg0);
extern "C" void func_ov017_021a0fa4(char* arg0);

extern "C" void ClearOverlayStack_020a1de4();
extern "C" void ClearSubOverlayStack_020a1edc();
extern "C" void func_020a1df8(int arg0);
extern "C" void PushSubOverlay_020a1ef0(int subOverlayEntry);

struct Struct_ov017_0219de70 {
	char unknown_0_[0xc];
	unsigned char zoneType_c_0_:4;
	unsigned char unknown_c_4_:4;
};

// USA: SwitchAllocatorLayout_ov017_0219de70
extern "C" ARM void SwitchAllocatorLayout_ov017_0219de70(char* gameResources, void* previousZoneMap, Struct_ov017_0219de70* zoneMap) {
	int zoneType = zoneMap->zoneType_c_0_;
	int newLayout;
	if ((unsigned int)(zoneType - 2) <= 1) newLayout = 0;
	else if (zoneType == 5) newLayout = 2;
	else if (zoneType == 6) newLayout = 3;
	else if (zoneType == 7) newLayout = 4;
	else if (zoneType == 8) newLayout = 5;
	else newLayout = 1;

#if defined(jpn)
	if (*(int*)(gameResources + 0x2000 + 0x8f8) == newLayout) return;
#else
	if (*(int*)(gameResources + 0x2000 + 0xb08) == newLayout) return;
#endif

#if defined(jpn)
	switch (*(int*)(gameResources + 0x2000 + 0x8f8)) {
#else
	switch (*(int*)(gameResources + 0x2000 + 0xb08)) {
#endif
	case 0: func_ov017_021a0790(gameResources); break;
	case 1: func_ov017_021a0964(gameResources); break;
	case 3: func_ov017_021a0f40(gameResources); break;
	case 4: func_ov017_021a1114(gameResources); break;
	case 2: func_ov017_021a0ba8(gameResources); break;
	case 5: func_ov017_021a0d6c(gameResources); break;
	}

#if defined(jpn)
	*(int*)(gameResources + 0x2000 + 0x8f8) = newLayout;
#else
	*(int*)(gameResources + 0x2000 + 0xb08) = newLayout;
#endif

	switch (newLayout) {
	case 0: func_ov017_021a0630(gameResources); break;
	case 1: CreateLayoutAllocators_ov017_021a07f4(gameResources); break;
	case 3: func_ov017_021a0dd0(gameResources); break;
	case 4: func_ov017_021a0fa4(gameResources); break;
	case 2: func_ov017_021a09c8(gameResources); break;
	case 5: func_ov017_021a0c0c(gameResources); break;
	}

	ClearOverlayStack_020a1de4();
	ClearSubOverlayStack_020a1edc();

#if defined(jpn)
	int currentLayout = *(int*)(gameResources + 0x2000 + 0x8f8);
#else
	int currentLayout = *(int*)(gameResources + 0x2000 + 0xb08);
#endif
	if (currentLayout == 0 || currentLayout == 2 || currentLayout == 5) {
		func_020a1df8(3);
		PushSubOverlay_020a1ef0(1);
	} else if (currentLayout == 1) {
		func_020a1df8(0);
		PushSubOverlay_020a1ef0(1);
	}
}
