#include <globaldefs.h>
#if defined(jpn)
enum { Enum_02019678_1052 = 0x43c };
#else
enum { Enum_02019678_1052 = 0x41c };
#endif

#include "Graphics/LightingManager.h"
#include "GameState/GameState.h"

struct Struct_020177d4;
struct Struct_02019568;
extern "C" struct Struct_02019568* GetBMDJEntryRecord_0201f2a4(struct Struct_020177d4* entryTable, int entryIndex);
struct BMDJEntry_02013380;
extern "C" void SetBMDJEntryVisible_02013380(struct BMDJEntry_02013380* entry, int bmdjId, int isVisible);

struct Struct_02019678 {
    unsigned short unknown_0_;
    unsigned short flags_2_;
};

// USA: RestoreBMDJEntryVisibility_02019678
extern "C" ARM void RestoreBMDJEntryVisibility_02019678(void* zone) {
    GameState::GetInstance();
    LightingManager::GetInstance();
    void* bmdj = *(void**)((char*)zone + Enum_02019678_1052);
    while (bmdj != 0) {
        for (int i = 0; i < *(int*)((char*)bmdj + 0x14); i++) {
            GetBMDJEntryRecord_0201f2a4((struct Struct_020177d4*)((char*)bmdj + 4), i);
            struct Struct_02019678* entry = (struct Struct_02019678*)((char*)(*(void**)((char*)bmdj + 0x44)) + i * 0x70);
            if (entry->flags_2_ & 0x40) continue;
            int id = *(int*)bmdj;
            int bmdjId = 0;
            if (id >= 0) bmdjId = id & 0xff;
            SetBMDJEntryVisible_02013380((struct BMDJEntry_02013380*)entry, bmdjId, entry->flags_2_ & 0x20);
        }
        bmdj = *(void**)((char*)bmdj + 0x54);
    }
}
