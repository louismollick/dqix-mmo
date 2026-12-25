#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

struct Struct_0201f040;
struct Struct_0201f040_2;
struct Struct_02013fb4;
struct Struct_0201f040_3;

struct Struct_ov001_02165800_3 { int entryCount_0_; SafeAllocator* pAllocator_4_; void* pMessageTable_8_; };
extern Struct_ov001_02165800_3 data_ov001_02165800;
extern int gMessageCountOpcodes_ov001_02164b80;
extern int gMessageReadOpcodes_ov001_02164b90;

struct Struct_ov001_021537b0 { int pEntries_0_; int entryCount_4_; };

// USA: LoadEventMessageTable_ov001_021537b0
extern "C" ARM void LoadEventMessageTable_ov001_021537b0(Struct_ov001_021537b0* messageTable, SafeAllocator* allocator, struct Struct_02013fb4* fileData, int fileSize) {
    char script[0x430];
    messageTable->pEntries_0_ = 0;
    messageTable->entryCount_4_ = 0;
    data_ov001_02165800.entryCount_0_ = 0;
    data_ov001_02165800.pAllocator_4_ = allocator;
    data_ov001_02165800.pMessageTable_8_ = messageTable;

    ((Script*)((struct Struct_0201f040*)script))->Initialize();
    ((Script*)((struct Struct_0201f040*)script))->SetOpcodeLookup((Script::OpcodeLookupEntry*)&gMessageCountOpcodes_ov001_02164b80);
    ((Script*)((struct Struct_0201f040_2*)script))->Load(fileData, fileSize);
    ((Script*)((struct Struct_0201f040_3*)script))->Execute();

    messageTable->entryCount_4_ = data_ov001_02165800.entryCount_0_;
    data_ov001_02165800.entryCount_0_ = 0;
    void* entries = allocator->Allocate(messageTable->entryCount_4_ * 8);
    messageTable->pEntries_0_ = (int)entries;
    if (entries == NULL) {
        messageTable->entryCount_4_ = 0;
        return;
    }

    ((Script*)((struct Struct_0201f040*)script))->Initialize();
    ((Script*)((struct Struct_0201f040*)script))->SetOpcodeLookup((Script::OpcodeLookupEntry*)&gMessageReadOpcodes_ov001_02164b90);
    ((Script*)((struct Struct_0201f040_2*)script))->Load(fileData, fileSize);
    ((Script*)((struct Struct_0201f040_3*)script))->Execute();
}
