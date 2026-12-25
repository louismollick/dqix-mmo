#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int GetResources_0200fb8c(int* gameState);
extern "C" int SetItemInfoPanelBrightness_ov023_021ddbb8(void* panel, int brightness, int duration);
extern "C" void RemoveLoadTask_ov023_021db2e4(volatile int* loadTaskId);
extern "C" int ReleaseItemInfoPanel_ov023_021dc354(void* panel);
extern "C" void InitItemInfoPanel_ov023_021dc134(void* panel, int itemId, int isEmbedded);
extern "C" void AllocateItemInfoPanelBuffers_ov023_021dbfd0(void* panel, void* allocator);

#if defined(jpn)
#define FIELD_OFFSET(value) ((value) - 0x84)
#else
#define FIELD_OFFSET(value) (value)
#endif

// USA: ReopenItemInfoPanel_ov023_021dc9e8
extern "C" ARM void ReopenItemInfoPanel_ov023_021dc9e8(void* panel, void* allocator, int itemId, int itemTable, unsigned short addedFlags) {
    GetResources_0200fb8c((int*)GameState::GetInstance());
    SetItemInfoPanelBrightness_ov023_021ddbb8(panel, -16, 1);

    RemoveLoadTask_ov023_021db2e4((volatile int*)((char*)panel + FIELD_OFFSET(0x734)));
    for (int i = 0; i < 7; i++) {
        RemoveLoadTask_ov023_021db2e4((volatile int*)((char*)panel + FIELD_OFFSET(0x738) + i * 4));
    }

    ReleaseItemInfoPanel_ov023_021dc354(panel);
    signed char isEmbedded = *(signed char*)((char*)panel + FIELD_OFFSET(0x77b));
    InitItemInfoPanel_ov023_021dc134(panel, itemId, isEmbedded);

    unsigned short flags = *(unsigned short*)((char*)panel + FIELD_OFFSET(0x774));
    *(unsigned short*)((char*)panel + FIELD_OFFSET(0x774)) = flags | addedFlags;

    AllocateItemInfoPanelBuffers_ov023_021dbfd0(panel, allocator);
    *(int*)((char*)panel + 0x48) = itemTable;
}
