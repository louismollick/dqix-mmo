#include <globaldefs.h>

struct Struct_0201099c_6;
extern "C" void ClearPresetTable_02089db4(struct Struct_0201099c_6* table);

// USA: ResetPresetTable_02089ddc
extern "C" ARM void ResetPresetTable_02089ddc(struct Struct_0201099c_6* table) {
    ClearPresetTable_02089db4(table);
}
