#include <globaldefs.h>

// USA: ClearCharacterModelPartItemId_ov023_021e6158
extern "C" ARM void ClearCharacterModelPartItemId_ov023_021e6158(char* characterModel, int part) {
    *(short*)(characterModel + part * 0xac + 0x2) = -1;
}
