#include <globaldefs.h>

extern "C" void* func_ov031_0221188c(void);
extern "C" void func_ov031_02243c10(void*);
extern "C" void func_ov031_02243d20(void*);
extern "C" void func_ov031_02243e34(void*);
extern "C" void RunDQVCDownload_ov031_02244050(void*);
extern "C" void RunAdventureLogUpload_ov031_02244660(void*);
extern "C" void func_ov031_02244e44(void*);
extern "C" void RunAccessPointConnection_ov031_02244ad0(void*);
extern "C" int func_ov031_022119d0(int*, int*);
extern "C" void func_ov031_02245548(void*);

struct Struct_02243b34 {
	unsigned char unknown_0_[0x34];
	unsigned char sessionState_34_;
	unsigned char unknown_35_[0x394 - 0x35];
	int errorCode_394_;
	unsigned char unknown_398_[0x399 - 0x398];
	unsigned char isErrorCodeSet_399_;
	unsigned char unknown_39a_[0x3d0 - 0x39a];
	unsigned char isUploadActive_3d0_;
};

// USA: UpdateWirelessSession_ov031_02243b34
extern "C" ARM void UpdateWirelessSession_ov031_02243b34(Struct_02243b34* wirelessSession) {
	if (wirelessSession->isUploadActive_3d0_ != 0) {
		func_ov031_0221188c();
	}
	switch (wirelessSession->sessionState_34_) {
		case 1: func_ov031_02243c10(wirelessSession); break;
		case 2: func_ov031_02243d20(wirelessSession); break;
		case 3: func_ov031_02243e34(wirelessSession); break;
		case 4: RunDQVCDownload_ov031_02244050(wirelessSession); break;
		case 5: RunAdventureLogUpload_ov031_02244660(wirelessSession); break;
		case 6: func_ov031_02244e44(wirelessSession); break;
		case 7: RunAccessPointConnection_ov031_02244ad0(wirelessSession); break;
		case 8: break;
		default: break;
	}
	if (wirelessSession->isUploadActive_3d0_ == 0 && wirelessSession->isErrorCodeSet_399_ == 0) {
		int networkErrorCode, networkErrorCategory;
		func_ov031_022119d0(&networkErrorCode, &networkErrorCategory);
		wirelessSession->errorCode_394_ = -networkErrorCode;
	}
	func_ov031_02245548(wirelessSession);
}
