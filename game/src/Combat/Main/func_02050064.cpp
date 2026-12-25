#include <globaldefs.h>

extern "C" void* GetMainBG0CharacterBase(void);
extern "C" void* GetMainBG1CharacterBase(void);
extern "C" void* GetMainBG2CharacterBase(void);
extern "C" void* GetMainBG3CharacterBase(void);
extern "C" void* GetSubBG0CharacterBase(void);
extern "C" void* GetSubBG1CharacterBase(void);
extern "C" void* GetSubBG2CharacterBase(void);
extern "C" void* GetSubBG3CharacterBase(void);

struct BGLayer_02050064 { char unknown_0_[0x1c]; unsigned char isSubScreen_1c_0_ : 4; unsigned char bgIndex_1c_4_ : 4; };
struct TextWindow_02050064_2 { char unknown_0_[4]; BGLayer_02050064* pBGLayer_4_; };

// USA: GetTextWindowCharacterBase_02050064
extern "C" ARM void* GetTextWindowCharacterBase_02050064(TextWindow_02050064_2* textWindow) {
    void* characterBase = 0;
    BGLayer_02050064* bgLayer = textWindow->pBGLayer_4_;
    if (!bgLayer->isSubScreen_1c_0_) {
        switch (bgLayer->bgIndex_1c_4_) {
        case 0: characterBase = GetMainBG0CharacterBase(); break;
        case 1: characterBase = GetMainBG1CharacterBase(); break;
        case 2: characterBase = GetMainBG2CharacterBase(); break;
        case 3: characterBase = GetMainBG3CharacterBase(); break;
        }
    } else {
        switch (bgLayer->bgIndex_1c_4_) {
        case 0: characterBase = GetSubBG0CharacterBase(); break;
        case 1: characterBase = GetSubBG1CharacterBase(); break;
        case 2: characterBase = GetSubBG2CharacterBase(); break;
        case 3: characterBase = GetSubBG3CharacterBase(); break;
        }
    }
    return characterBase;
}
