#include <globaldefs.h>

extern "C" int LoadItemTableByCategories_020dea64(void* itemTable, void* allocator, void* fileData, int fileSize, void* categories, int categoryCount);

// USA: LoadItemTableByCategory_020dea40
extern "C" ARM int LoadItemTableByCategory_020dea40(void* itemTable, void* allocator, void* fileData, int fileSize, int category) {
    return LoadItemTableByCategories_020dea64(itemTable, allocator, fileData, fileSize, &category, 1);
}
