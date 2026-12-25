#include <globaldefs.h>
#include "std_library_functions.h"

// USA: ResetEventActorState_ov001_02159d9c
extern "C" ARM void ResetEventActorState_ov001_02159d9c(void* actorState) {
	char* actorStateBytes = (char*)actorState;
	*(int*)(actorStateBytes + 0x70) = -1;
	memset(actorStateBytes + 0x74, 0, 0xc);
	memset(actorStateBytes + 0x80, 0, 0xc);
	memset(actorStateBytes + 0xfc, 0, 0xc);
	*(float*)(actorStateBytes + 0x8c) = 31.0f;
	memset(actorStateBytes + 0xac, 0, 0xc);
	memset(actorStateBytes + 0xc4, 0, 0xc);
	*(int*)(actorStateBytes + 0xdc) = 0;
	memset(actorStateBytes + 0xb8, 0, 0xc);
	memset(actorStateBytes + 0xd0, 0, 0xc);
	*(int*)(actorStateBytes + 0xe0) = 0;
	*(int*)(actorStateBytes + 0x8) = 0;
	*(int*)(actorStateBytes + 0xc) = 0;
	*(int*)(actorStateBytes + 0x10) = 0;
	*(int*)(actorStateBytes + 0x14) = 0;
	*(int*)(actorStateBytes + 0x18) = 0;
	*(int*)(actorStateBytes + 0x1c) = 0;
	*(int*)(actorStateBytes + 0x20) = 0;
	*(int*)(actorStateBytes + 0x24) = 0;
	*(int*)(actorStateBytes + 0x28) = 0;
	*(int*)(actorStateBytes + 0x2c) = 0;
	*(int*)(actorStateBytes + 0x30) = 0;
	*(int*)(actorStateBytes + 0x34) = 0;
	*(int*)(actorStateBytes + 0x38) = 0;
	*(int*)(actorStateBytes + 0x3c) = 0;
	*(int*)(actorStateBytes + 0x40) = 0;
	*(int*)(actorStateBytes + 0x44) = 0;
	*(int*)(actorStateBytes + 0x48) = 0;
	*(int*)(actorStateBytes + 0x4c) = 0;
	*(int*)(actorStateBytes + 0x50) = 0;
	*(int*)(actorStateBytes + 0x54) = 0;
	*(int*)(actorStateBytes + 0x58) = 0;
	*(int*)(actorStateBytes + 0x5c) = 0;
	*(int*)(actorStateBytes + 0x60) = 0;
	*(int*)(actorStateBytes + 0x64) = 0;
	*(int*)(actorStateBytes + 0x68) = 0;
	*(int*)(actorStateBytes + 0x60) = 0;
	*(int*)(actorStateBytes + 0x90) = 0x1000;
}
