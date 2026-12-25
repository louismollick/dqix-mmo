#include <globaldefs.h>

struct Struct_ov017_021b204c { unsigned char unknown_0_[0x438]; unsigned char isUserInfoErased_438_; };
struct Struct_ov004_0215883c_3 { unsigned char unknown_0_[0x24]; Struct_ov017_021b204c* pWirelessSession_24_; };

// USA: IsUserInfoErased_ov017_021b204c
extern "C" ARM unsigned char IsUserInfoErased_ov017_021b204c(Struct_ov004_0215883c_3* wirelessTask) {
	Struct_ov017_021b204c* wirelessSession = wirelessTask->pWirelessSession_24_;
	if (wirelessSession) return wirelessSession->isUserInfoErased_438_;
	return 0;
}
