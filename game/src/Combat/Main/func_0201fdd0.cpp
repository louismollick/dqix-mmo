#include <globaldefs.h>
#include <GameState/GameState.h>
#include "Combat/CombatantDisplay.h"
#include "NitroSDK/Matrix.h"
#include "Resource/GameResources.h"

extern "C" int GetPartyMemberHPLevel_02027bd0(int);
extern "C" void DrawMetatileAt_0202756c(void*, int, int, int, unsigned char, unsigned char, unsigned short, unsigned char, int, int);
#if defined(jpn)
#define data_020e7034 data_020e78d5
#endif
extern unsigned char data_020e7034[];

// USA: DrawPartyMemberPanelStat_0201fdd0
extern "C" ARM void DrawPartyMemberPanelStat_0201fdd0(Struct_020fdc60_2* panel, int panelIndex, int memberIndex, int value, int maxValue, int numberX, int numberY, int gaugeX, int gaugeY, int gaugeFillMetatileIndex, int gaugeBaseMetatileIndex, unsigned int statIndex) {
    int remainingValue;
    int digitIndex;
    void* subScreenDisplay;
    int statObjIndexOffset;
    int firstDigitObjIndex;
    int digitsX;
    int digitsY;
    unsigned short palette;
    GameState* gameState = GameState::GetInstance();
    subScreenDisplay = GetGameResources()->unknown_ptr_36d0;
    if (!gameState->GetPartyMemberByIndex(memberIndex)) return;
    digitsX = numberX;
    digitsY = numberY;
    digitIndex = 0;
    remainingValue = value;
    palette = data_020e7034[GetPartyMemberHPLevel_02027bd0(memberIndex)];
    do {
        statObjIndexOffset = statIndex * 12;
        firstDigitObjIndex = memberIndex * 3 + 20;
        int digit = remainingValue % 10;
        remainingValue /= 10;
        int digitPixelY = (int)(panel->y_10_ + (float)digitsY);
        int digitObjIndex = digitIndex + firstDigitObjIndex;
        digitObjIndex += statObjIndexOffset;
        DrawMetatileAt_0202756c(subScreenDisplay, (digitsX + ((panelIndex << 6) - (digitIndex << 3))) << 12, digitPixelY << 12, (digit + 13) & 0xff, digitObjIndex & 0xff, 0, palette, 255, 4096, 4096);
        ++digitIndex;
    } while (remainingValue > 0);
    if (value <= 0) return;
    fix32_t fillRatio = fix32_Divide(value << 12, maxValue << 12);
    fix32_t fullGaugeScale = fix32_Divide(0x31000, 0x20000);
    fix32_t scaleX = FIX32_MULTIPLY(fillRatio, fullGaugeScale);
    if (scaleX < 40) scaleX = 40;
    fix32_t positionX = (gaugeX + (panelIndex << 6)) << 12;
    fix32_t positionY = (int)(4096.0f * (panel->y_10_ + (float)gaugeY));
    DrawMetatileAt_0202756c(subScreenDisplay, positionX, positionY, gaugeFillMetatileIndex & 0xff, (memberIndex + 44 + statIndex * 8) & 0xff, 0, 6, (memberIndex + statIndex * 4) & 0xff, scaleX, 4096);
    DrawMetatileAt_0202756c(subScreenDisplay, positionX, positionY, gaugeBaseMetatileIndex & 0xff, (memberIndex + 48 + statIndex * 8) & 0xff, 0, 6, 255, 4096, 4096);
}
