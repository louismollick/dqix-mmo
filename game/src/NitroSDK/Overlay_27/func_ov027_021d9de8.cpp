#include <globaldefs.h>

// USA: IsMultibootChildId_ov027_021d9de8
extern "C" ARM int IsMultibootChildId_ov027_021d9de8(unsigned int childId) {
    return (childId >= 1 && childId <= 0xf) ? 1 : 0;
}
