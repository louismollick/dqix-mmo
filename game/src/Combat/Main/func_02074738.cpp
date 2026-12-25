#include <globaldefs.h>

extern float data_020e88f8[][2];

// USA: GetTensionMultiplier_02074738
extern "C" ARM float GetTensionMultiplier_02074738(int tensionStage, int isNotPartyMember) {
    float multiplier = data_020e88f8[tensionStage][isNotPartyMember];
    if (multiplier < 1.0f) {
        multiplier = 1.0f;
    }
    return multiplier;
}
