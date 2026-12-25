#include <globaldefs.h>
#include "NitroSDK/Interrupts.h"
#include "NitroSDK/IPC.h"

#if defined(jpn)
#define func_020ca390 func_020cbe5c
#endif


struct Struct_ov027_021dca40 {
	unsigned char unknown_0_[0x32];
	unsigned short unknown_32_;
	unsigned short unknown_34_;
	unsigned short unknown_36_;
	unsigned char unknown_38_[0x500 - 0x38];
	unsigned short unknown_500_;
	unsigned short unknown_502_;
	unsigned char unknown_504_[4];
	void (*unknown_508_)(void);
	unsigned char unknown_50c_[0x518 - 0x50c];
	unsigned short unknown_518_;
	unsigned short unknown_51a_;
	void (*unknown_51c_)(void);
	unsigned char unknown_520_[4];
	unsigned short unknown_524_;
};

struct Struct_ov027_021dca40_2 {
	unsigned char unknown_0_[0x1318];
	int unknown_1318_;
	unsigned char unknown_131c_[0x14e4 - 0x131c];
	void* unknown_14e4_;
	int unknown_14e8_[15];
	unsigned char unknown_1524_;
	unsigned char unknown_1525_;
	signed char unknown_1526_[15];
	unsigned char unknown_1535_[0x1538 - 0x1535];
	unsigned char unknown_1538_[0x1754 - 0x1538];
	unsigned char unknown_1754_[0x1e];
	unsigned char unknown_1772_[0x1788 - 0x1772];
	unsigned char unknown_1788_[0x5d40];
	int unknown_74c8_;
	unsigned char unknown_74cc_[0x7d00 - 0x74cc];
};

struct Struct_ov027_021e33e0_9 {
	unsigned int unknown_0_;
	unsigned char* pWirelessDriver_4_;
	Struct_ov027_021dca40* pWirelessWork_8_;
	Struct_ov027_021dca40_2* pMultibootParent_c_;
};

extern Struct_ov027_021e33e0_9 gMultibootWireless_ov027_021e33e0;

extern "C" void func_ov027_021d8a40(void* arg0);
extern "C" void func_ov027_021dd5a4(int arg0);
extern "C" void func_ov027_021dd5d4(void* arg0);
extern "C" void func_ov027_021dadf0(void);
extern "C" void func_020ca390(int arg0, void* arg1, unsigned int arg2);
extern "C" int func_ov027_021dc96c(void);
extern "C" void func_ov027_021d8c94(void);
extern "C" void func_ov027_021db524(void);
extern "C" void VectorizedMemset(void* arg0, int arg1, int arg2);

// USA: func_ov027_021dca40
extern "C" ARM int func_ov027_021dca40(int arg0) {
	int var0, var1;
	void* var2;
	int var3;

	var3 = DisableIRQInterrupts();
	gMultibootWireless_ov027_021e33e0.pWirelessWork_8_->unknown_32_ = (unsigned short)arg0;
	gMultibootWireless_ov027_021e33e0.pWirelessDriver_4_ =
		(unsigned char*)(((unsigned int)gMultibootWireless_ov027_021e33e0.pMultibootParent_c_ + sizeof(Struct_ov027_021dca40_2) + 31) & ~31);
	var2 = gMultibootWireless_ov027_021e33e0.pMultibootParent_c_->unknown_14e4_;

	func_020ca390(0, (void*)((unsigned int)gMultibootWireless_ov027_021e33e0.pMultibootParent_c_ + 0x1340), sizeof(Struct_ov027_021dca40_2) - 0x1340);
	func_ov027_021d8a40(var2);

	gMultibootWireless_ov027_021e33e0.pMultibootParent_c_->unknown_1318_ = gMultibootWireless_ov027_021e33e0.pWirelessWork_8_->unknown_500_ - 6;

	func_ov027_021dd5a4(gMultibootWireless_ov027_021e33e0.pWirelessWork_8_->unknown_502_);
	func_ov027_021dd5d4(gMultibootWireless_ov027_021e33e0.pMultibootParent_c_->unknown_1538_);

	for (var0 = 0; var0 < 15; var0++) {
		gMultibootWireless_ov027_021e33e0.pMultibootParent_c_->unknown_14e8_[var0] = 0;
		gMultibootWireless_ov027_021e33e0.pMultibootParent_c_->unknown_1526_[var0] = -1;
	}

	gMultibootWireless_ov027_021e33e0.pMultibootParent_c_->unknown_1524_ = 0;

	func_020ca390(0, gMultibootWireless_ov027_021e33e0.pMultibootParent_c_->unknown_1788_, sizeof(gMultibootWireless_ov027_021e33e0.pMultibootParent_c_->unknown_1788_));
	VectorizedMemset(gMultibootWireless_ov027_021e33e0.pMultibootParent_c_->unknown_1754_, 0, sizeof(gMultibootWireless_ov027_021e33e0.pMultibootParent_c_->unknown_1754_));

	gMultibootWireless_ov027_021e33e0.pWirelessWork_8_->unknown_524_ = 1;
	gMultibootWireless_ov027_021e33e0.pWirelessWork_8_->unknown_51c_ = func_ov027_021d8c94;
	gMultibootWireless_ov027_021e33e0.pWirelessWork_8_->unknown_508_ = func_ov027_021db524;

	gMultibootWireless_ov027_021e33e0.pWirelessWork_8_->unknown_34_ = gMultibootWireless_ov027_021e33e0.pWirelessWork_8_->unknown_500_;
	gMultibootWireless_ov027_021e33e0.pWirelessWork_8_->unknown_518_ =
		(unsigned short)((gMultibootWireless_ov027_021e33e0.pWirelessWork_8_->unknown_34_ + 0x23) & ~0x1f);

	gMultibootWireless_ov027_021e33e0.pWirelessWork_8_->unknown_36_ = gMultibootWireless_ov027_021e33e0.pWirelessWork_8_->unknown_502_;
	gMultibootWireless_ov027_021e33e0.pWirelessWork_8_->unknown_51a_ =
		(unsigned short)((((gMultibootWireless_ov027_021e33e0.pWirelessWork_8_->unknown_36_ + 0xe) * 15 + 0x29) & ~0x1f) << 1);

	func_ov027_021dadf0();
	var1 = func_ov027_021dc96c();

	SetIRQInterruptState(var3);
	gMultibootWireless_ov027_021e33e0.pMultibootParent_c_->unknown_74c8_ = IsIPCCommandHandlerRegistered(0xf, IPCSide_Arm7);

	return var1;
}
