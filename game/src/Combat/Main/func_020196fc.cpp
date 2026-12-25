#include <globaldefs.h>

#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"

// USA: GetBMDJStructByIndex_020196fc
extern "C" ARM BMDJStruct_02013454* GetBMDJStructByIndex_020196fc(Zone3D* zone, int index) {
    BMDJStruct_02013454* bmdj = (BMDJStruct_02013454*)(zone->firstBMDJStruct_41c_);
    int i;
    for (i = 0; i < index; i++) {
        if (bmdj == 0) {
            return 0;
        }
        bmdj = bmdj->pNext_54_;
    }
    return bmdj;
}
