#include <globaldefs.h>
#include "Grotto/Main/GrottoStruct.h"

// USA: func_020117cc
extern "C" ARM void func_020117cc(char* arg0, DetailedTreasureMapData* arg1) {
    ((GrottoStruct*)(arg0 + 0x63e4))->LoadActiveMetadataFromDetailed((DetailedTreasureMapData*)arg1);
    ((TreasureMapMetadata*)(arg0 + 0x6450))->SetInitialByteUnknownBit();
}
