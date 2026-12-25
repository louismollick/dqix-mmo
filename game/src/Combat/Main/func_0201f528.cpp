#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8 {
    int unknown_0_;
    union { int unknown_0_; float unknown1_0_; } unknown_4_;
};
struct Struct_0201c3a4;
extern "C" void SetMinimapName_02023b0c(char* subScreenDisplay, char* minimapName);
extern "C" void AddMinimapImage_020277f4(void* subScreenDisplay, int id, void* name, void* allocator);

struct Struct_020fdc4c_3 {
    int unknown_0_;

#if !defined(jpn)
    int unknown_4_;
#endif
    void* pAllocator_8_;
    int unknown_c_;
    void* pSubScreenDisplay_10_;
};
extern struct Struct_020fdc4c_3 data_020fdc4c;

// USA: RunAddMinimapImageCommand_0201f528
extern "C" ARM int RunAddMinimapImageCommand_0201f528(struct Struct_0201c1c8* params) {
    int id = ((Script::Parameter*)params)->ToInt();
    void* name = (void*)((Script::Parameter*)((struct Struct_0201c3a4*)((char*)params + 0x8)))->ToString();
    if (name == 0) return 0;
    SetMinimapName_02023b0c((char*)data_020fdc4c.pSubScreenDisplay_10_, (char*)name);
    AddMinimapImage_020277f4(data_020fdc4c.pSubScreenDisplay_10_, id, name, data_020fdc4c.pAllocator_8_);
    return 1;
}
