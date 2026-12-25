#include <globaldefs.h>

struct SavedMenuCursors_ov002_0215a920 {
    unsigned char isSaved_0_;
    unsigned int mainCursorIndex_4_;
    int miscCursorIndex_8_;
};

// USA: ClearSavedMenuCursors_ov002_0215a920
extern "C" ARM SavedMenuCursors_ov002_0215a920* ClearSavedMenuCursors_ov002_0215a920(SavedMenuCursors_ov002_0215a920* savedCursors) {
    savedCursors->isSaved_0_ = 0;
    savedCursors->mainCursorIndex_4_ = 0;
    savedCursors->miscCursorIndex_8_ = -1;
    return savedCursors;
}
