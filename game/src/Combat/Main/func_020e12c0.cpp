#include <globaldefs.h>

extern "C" void* GetMainBG0CharacterBase(void);
extern "C" void* GetMainBG1CharacterBase(void);
extern "C" void* GetMainBG2CharacterBase(void);
extern "C" void* GetMainBG3CharacterBase(void);
extern "C" void* GetSubBG0CharacterBase(void);
extern "C" void* GetSubBG1CharacterBase(void);
extern "C" void* GetSubBG2CharacterBase(void);
extern "C" void* GetSubBG3CharacterBase(void);

struct VRAMAreaRange_020e12c0 { char unknown_0_[8]; unsigned char vramArea_8_; };

// USA: GetVRAMAreaBase_020e12c0
extern "C" ARM void* GetVRAMAreaBase_020e12c0(VRAMAreaRange_020e12c0* areaRange) {
    void* base = 0;
    switch (areaRange->vramArea_8_) {
    case 1: base = GetMainBG0CharacterBase(); break;
    case 2: base = GetMainBG1CharacterBase(); break;
    case 3: base = GetMainBG2CharacterBase(); break;
    case 4: base = GetMainBG3CharacterBase(); break;
    case 5: base = (void*)0x6400000; break;
    case 6: base = GetSubBG0CharacterBase(); break;
    case 7: base = GetSubBG1CharacterBase(); break;
    case 8: base = GetSubBG2CharacterBase(); break;
    case 9: base = GetSubBG3CharacterBase(); break;
    case 10: base = (void*)0x6600000; break;
    }
    return base;
}
