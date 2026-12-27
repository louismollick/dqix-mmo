#include "host.h"
#include <globaldefs.h>
#include "Input/Input.h"

// USA: IsYesNoWindowCancelPressed_020e2984
extern "C" ARM int IsYesNoWindowCancelPressed_020e2984(struct YesNoWindow_020e28dc* yesNoWindow) {
    if (gInput.yesNo == yesNoWindow) {
        gInput.acceptsCancel = 1;
        if (gInput.answerPage == gInput.messagePage && gInput.advanceDialogue == 3) {
            gInput.advanceDialogue = 0;
            return 1;
        }
    }
    return g_keyManager.TestKeysPressed(2) != 0;
}
