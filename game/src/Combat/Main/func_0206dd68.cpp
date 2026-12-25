#include <globaldefs.h>

#include "Combat/NodeLookup.h"

struct Struct_0206dd68 {
    char unknown_0_[0x64];
    struct Struct_0206dd68* pPrevious_64_;
    struct Struct_0206dd68* pNext_68_;
};

// USA: RemoveNPCPlacement_0206dd68
extern "C" ARM void RemoveNPCPlacement_0206dd68(void* placementList, int npcId) {
    struct Struct_0206dd68* placement = (Struct_0206dd68*)FindNPCPlacement_0206db20(placementList, npcId);
    if (placement == NULL) {
        return;
    }
    if (placement->pPrevious_64_ != NULL) {
        placement->pPrevious_64_->pNext_68_ = placement->pNext_68_;
    } else {
        *(struct Struct_0206dd68**)placementList = placement->pNext_68_;
    }
    if (placement->pNext_68_ != NULL) {
        placement->pNext_68_->pPrevious_64_ = placement->pPrevious_64_;
    }
}
