#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct Struct_ov001_021538d4;
extern "C" void func_ov017_021d4a24(Struct_ov001_021538d4* arg0);
extern "C" void InitScriptVM_ov017_021d4c04(void* scriptVM, int scriptData, void* valueStack, int valueStackCapacity, void* callStack, int callStackCapacity);
extern "C" void func_ov001_02164114(void* arg0);
extern int data_ov001_02165828;

// USA: InitEventScriptVM_ov001_021538d4
extern "C" ARM void InitEventScriptVM_ov001_021538d4(int scriptData, void* arg1, SafeAllocator* allocator) {
	if (scriptData == 0 || allocator == 0) {
		func_ov017_021d4a24((Struct_ov001_021538d4*)&data_ov001_02165828);
	} else {
		void* valueStack = allocator->Allocate(0x400);
		void* callStack = allocator->Allocate(0x1800);
		InitScriptVM_ov017_021d4c04(&data_ov001_02165828, scriptData, valueStack, 0x80, callStack, 0x200);
		func_ov001_02164114(&data_ov001_02165828);
	}
}
