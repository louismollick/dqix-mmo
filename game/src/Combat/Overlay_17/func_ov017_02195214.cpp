#include <globaldefs.h>

#include "Combat/NameEntryQueue.h"

// USA: CopyJoinRequest_ov017_02195214
extern "C" ARM void CopyJoinRequest_ov017_02195214(Struct_ov017_021941fc* destination, Struct_ov017_021941fc* source) {
    destination->joiningPlayerIndex_0_ = source->joiningPlayerIndex_0_;
    destination->memberCount_1_ = source->memberCount_1_;
    destination->joiningPlayerName_2_ = source->joiningPlayerName_2_;
    destination->isJoinInProgress_e_ = source->isJoinInProgress_e_;
}
