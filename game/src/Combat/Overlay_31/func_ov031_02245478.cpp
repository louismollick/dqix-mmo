#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" int func_ov031_022119d0(int* arg0, int* arg1);

struct Struct_02245528;
extern "C" void SetWirelessSessionState_ov031_02245528(Struct_02245528* wirelessSession, int sessionState);

struct Struct_02245478 {
	unsigned char unknown_0_[0x37c];
	void* pBuffer_37c_;
	int bufferSize_380_;
	unsigned char unknown_384_[0x394 - 0x384];
	int errorCode_394_;
	unsigned char errorKind_398_;
};

// USA: EndWirelessSessionWithError_ov031_02245478
extern "C" ARM void EndWirelessSessionWithError_ov031_02245478(struct Struct_02245478* wirelessSession) {
	int networkErrorCode;
	int networkErrorCategory;
	int networkErrorKind = func_ov031_022119d0(&networkErrorCode, &networkErrorCategory);
	memset(wirelessSession->pBuffer_37c_, 0, wirelessSession->bufferSize_380_);
	wirelessSession->errorCode_394_ = -networkErrorCode;
	switch (networkErrorCategory) {
	case 0:
		wirelessSession->errorCode_394_ = 0;
		break;
	case 1:
		wirelessSession->errorCode_394_ = 0;
		break;
	case 6:
		if ((unsigned int)(networkErrorKind - 14) <= 1) {
			wirelessSession->errorKind_398_ = 1;
		}
		break;
	case 7:
		wirelessSession->errorKind_398_ = 2;
		break;
	default:
		break;
	}
	SetWirelessSessionState_ov031_02245528((Struct_02245528*)wirelessSession, 0);
}
