#include <globaldefs.h>

// USA: GetMenuCursorsPage_0205c710
extern "C" ARM unsigned int GetMenuCursorsPage_0205c710(unsigned char* cursors) {
    unsigned int page = 0;
    if (cursors[0x94] && cursors[0x50]) page = *(unsigned int*)(cursors + 0x18);
    if (cursors[0x95]) page = *(unsigned int*)(cursors + 0x68);
    return page;
}
