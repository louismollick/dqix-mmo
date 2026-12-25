#include <globaldefs.h>

#if defined(jpn)
struct Struct_ov017_02195748 { char unknown_0_[0x16c]; unsigned char* pJoinRecord_41c_; };
#else
struct Struct_ov017_02195748 { char unknown_0_[0x41c]; unsigned char* pJoinRecord_41c_; };
#endif

// USA: ClearJoinRecord_ov017_02195748
extern "C" ARM void ClearJoinRecord_ov017_02195748(unsigned char* gameResources) {
	Struct_ov017_02195748* joinRecordHolder = (Struct_ov017_02195748*)(gameResources + 0x4000);
	unsigned char* joinRecord = joinRecordHolder->pJoinRecord_41c_;
	joinRecord[0] = 0;
	joinRecord[1] = 0;
}
