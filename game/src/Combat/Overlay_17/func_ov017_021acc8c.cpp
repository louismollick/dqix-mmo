#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201f040;

struct Struct_0201f040_2;
struct Struct_02013fb4;

struct Struct_0201f040_3;

struct Struct_ov017_021d83cc_2 {
	void* pAllocator_0_;
	int entry_4_;
};
extern struct Struct_ov017_021d83cc_2 data_ov017_021d83cc;
extern int data_ov017_021d7900;

// USA: RunBookshelfScript_ov017_021acc8c
extern "C" ARM void RunBookshelfScript_ov017_021acc8c(void* allocator, struct Struct_02013fb4* fileData, int fileSize, int entry) {
	char script[0x430];
	data_ov017_021d83cc.pAllocator_0_ = allocator;
	data_ov017_021d83cc.entry_4_ = entry;
	((Script*)((struct Struct_0201f040*)script))->Initialize();
	((Script*)((struct Struct_0201f040*)script))->SetOpcodeLookup((Script::OpcodeLookupEntry*)&data_ov017_021d7900);
	((Script*)((struct Struct_0201f040_2*)script))->Load(fileData, fileSize);
	((Script*)((struct Struct_0201f040_3*)script))->Execute();
}
