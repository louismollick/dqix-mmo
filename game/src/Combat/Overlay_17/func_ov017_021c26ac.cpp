#include <globaldefs.h>
#include "NitroSDK/OverlayId.h"

#if defined(jpn)
#define func_020c9be0 func_020cb6ac
#endif


struct AllocatorUnion;

#if defined(jpn)
#define func_ov008_021842a0 func_ov010_021842a0
#endif
extern "C" int UpdatePitfallTask_ov010_02184354(void* taskData);
extern "C" void func_ov017_021c2710(unsigned char* arg0);
extern "C" void LoadOverlay_020a1940(unsigned int overlayId);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void func_020c9be0(void);
extern "C" void func_ov008_021842a0(void* arg0);
extern char gMainHeap_02114e20;

// USA: UpdateFieldPitfallTask_ov017_021c26ac
extern "C" ARM void UpdateFieldPitfallTask_ov017_021c26ac(unsigned char* task) {
    if (*(void**)(task + 8) != NULL) {
        if (UpdatePitfallTask_ov010_02184354(*(void**)(task + 8)) == 0) {
            return;
        }
        func_ov017_021c2710(task);
        return;
    }
    LoadOverlay_020a1940(OVERLAY_ID(10));
    *(void**)(task + 8) = AllocateRoundedSize_02012d88((AllocatorUnion*)&gMainHeap_02114e20, 0x28);
    if (*(void**)(task + 8) == NULL) {
        func_020c9be0();
    }
    func_ov008_021842a0(*(void**)(task + 8));
}
