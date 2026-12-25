#include <globaldefs.h>

struct Struct_02245528 { unsigned char unknown_0_[0x34]; unsigned char unknown_34_; unsigned char sessionStep_35_; unsigned char unknown_36_; unsigned char unknown_37_; };

// USA: SetWirelessSessionState_ov031_02245528
extern "C" ARM void SetWirelessSessionState_ov031_02245528(struct Struct_02245528* wirelessSession, int sessionState) {
	wirelessSession->unknown_34_ = sessionState;
	wirelessSession->sessionStep_35_ = 0;
	wirelessSession->unknown_37_ = 0;
	if (sessionState == 0) {
		wirelessSession->unknown_36_ = 1;
	}
}
