#include <globaldefs.h>

struct StringList_02072a68_2;

extern "C" void* FindStringInList_02072a68(struct StringList_02072a68_2* stringList, int stringId);

struct MenuLayout_02081214 {
    struct StringList_02072a68_2* pStringList_0_;
};

// USA: FindMenuLayoutString_02081214
extern "C" ARM void* FindMenuLayoutString_02081214(struct MenuLayout_02081214* menuLayout, int stringId) {
    return FindStringInList_02072a68(menuLayout->pStringList_0_, stringId);
}
