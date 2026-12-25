#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

extern "C" void FreeBattleRecordsTaskMemory_ov017_021c07d0(void* recordsMenu);

struct Struct_ov017_021c0580 {
	unsigned char unknown_0_[8];
	SafeAllocator allocator_8_;
	int battleRecords_1c_;
	int state_20_;
	unsigned char listId_24_;
	unsigned char unknown_25_[0xbc - 0x25];
	unsigned char isOpenedFromField_bc_;
};

// USA: ResetBattleRecordsTask_ov017_021c0820
extern "C" ARM void ResetBattleRecordsTask_ov017_021c0820(Struct_ov017_021c0580* recordsMenu) {
	FreeBattleRecordsTaskMemory_ov017_021c07d0(recordsMenu);
	recordsMenu->state_20_ = 0;
	recordsMenu->listId_24_ = 0;
	recordsMenu->battleRecords_1c_ = 0;
	recordsMenu->allocator_8_.ResetAllocatorPointer();
	recordsMenu->isOpenedFromField_bc_ = 0;
}
