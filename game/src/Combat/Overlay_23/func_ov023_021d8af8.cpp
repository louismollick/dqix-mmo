#include <globaldefs.h>

struct Struct_0205d67c;
extern "C" int GetOpenTextWindowCount_0205d67c(struct Struct_0205d67c*);

struct TextWindowManager_0205d6a0;
extern "C" void CloseTextWindows_0205d6a0(struct TextWindowManager_0205d6a0*, int);

struct BGControlSave_02074bf4;
extern "C" void RestoreSubBGControl_02074bf4(struct BGControlSave_02074bf4*);

struct TextWindowManager_0205cfd4;
extern "C" void InitTextWindowManager_0205cfd4(struct TextWindowManager_0205cfd4*);

// USA: CloseResultPanel_ov023_021d8af8
extern "C" ARM void CloseResultPanel_ov023_021d8af8(void* resultPanel) {
    void* windowManager = (char*)resultPanel + 0x20;
    if (GetOpenTextWindowCount_0205d67c((struct Struct_0205d67c*)windowManager)) {
        CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0*)windowManager, 1);
    }
    *(int*)resultPanel = 0;
    int* subDisplayControl = (int*)0x4001000;
    *subDisplayControl = (*subDisplayControl & ~0x1f00) | (*(int*)((char*)resultPanel + 0x1c) << 8);
    RestoreSubBGControl_02074bf4((struct BGControlSave_02074bf4*)((char*)resultPanel + 8));
    InitTextWindowManager_0205cfd4((struct TextWindowManager_0205cfd4*)windowManager);
    *(unsigned char*)((char*)resultPanel + 0x11a) = 0;
    *(unsigned char*)((char*)resultPanel + 0x11b) = 0;
    *(unsigned char*)((char*)resultPanel + 0x11c) = 0;
    *(int*)resultPanel = 0;
    *(int*)((char*)resultPanel + 4) = 0;
}
