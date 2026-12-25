#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

struct GlobalFlags_02038598_4;

struct Struct_ov031_022439d8 {
	unsigned char unknown_0_[0x28];
	SafeAllocator* pParentAllocator_28_;
	unsigned char unknown_2c_[0x30 - 0x2c];
	int isFinished_30_;
	unsigned char unknown_34_[0x44 - 0x34];
	unsigned char resultFlags_44_;
	unsigned char unknown_45_[0x374 - 0x45];
	unsigned char modeFlags_374_;
	unsigned char unknown_375_[0x37c - 0x375];
	void* pBuffer_37c_;
	unsigned char unknown_380_[0x39c - 0x380];
	int accessPointInfoLoadTaskId_39c_;
	int bossTableLoadTaskId_3a0_;
};

extern SafeAllocator data_ov031_02291e3c;
extern "C" void func_ov023_021f5b9c(void* arg0, void* arg1, int arg2, void* arg3);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" GlobalFlags_02038598_4* func_020d6c00(void);
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4* globalFlags, unsigned int mask);

// USA: CloseWirelessSession_ov031_022439d8
extern "C" ARM int CloseWirelessSession_ov031_022439d8(Struct_ov031_022439d8* wirelessSession) {
	void* gameResources = GetGameResources();
	BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
	GameObject* currentLeader = GameState::GetInstance()->GetUnknownGameObject();
	if (currentLeader != 0) {
		EnablePlayerControl_020397c0(currentLeader);
	}
#if defined(jpn)
	*(int*)((char*)gameResources + 0x41e4) = 0;
#else
	*(int*)((char*)gameResources + 0x4494) = 0;
#endif
	if (wirelessSession->accessPointInfoLoadTaskId_39c_ >= 0) {
		backgroundLoader->RemoveTask(wirelessSession->accessPointInfoLoadTaskId_39c_);
		wirelessSession->accessPointInfoLoadTaskId_39c_ = -1;
	}
	if (wirelessSession->bossTableLoadTaskId_3a0_ >= 0) {
		backgroundLoader = BackgroundLoader::GetInstance();
		backgroundLoader->RemoveTask(wirelessSession->bossTableLoadTaskId_3a0_);
		wirelessSession->bossTableLoadTaskId_3a0_ = -1;
	}
	SignedAllocatorHeader* allocatorHeader = data_ov031_02291e3c.GetSignedAllocator();
	if (allocatorHeader != 0) {
		data_ov031_02291e3c.Destroy();
		((SafeAllocator*)wirelessSession)->Free(allocatorHeader);
	}
	allocatorHeader = ((SafeAllocator*)wirelessSession)->GetSignedAllocator();
	if (allocatorHeader != 0) {
		((SafeAllocator*)wirelessSession)->Destroy();
		wirelessSession->pParentAllocator_28_->Free(allocatorHeader);
	}
	if (wirelessSession->resultFlags_44_ & 1) {
		((SafeAllocator*)wirelessSession)->ResetAllocatorPointer();
		void* heapBlock = wirelessSession->pParentAllocator_28_->Allocate(0xf000);
		if (heapBlock != 0) {
			((SafeAllocator*)wirelessSession)->CreateTypeA(heapBlock, 0xf000);
			((SafeAllocator*)wirelessSession)->Reset();
			func_ov023_021f5b9c(wirelessSession->pBuffer_37c_, (char*)wirelessSession + 0x50, 4, wirelessSession);
		}
		allocatorHeader = ((SafeAllocator*)wirelessSession)->GetSignedAllocator();
		if (allocatorHeader != 0) {
			((SafeAllocator*)wirelessSession)->Destroy();
			wirelessSession->pParentAllocator_28_->Free(allocatorHeader);
		}
	}
	if ((wirelessSession->modeFlags_374_ & 0x20) == 0) {
		ClearGlobalFlags_020466f4(func_020d6c00(), 0x80);
	}
	wirelessSession->isFinished_30_ = 1;
	return 2;
}
