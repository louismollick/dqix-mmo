#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"

struct Struct_ov023_021fbf4c
{
    int unknown_0_;
    SafeAllocator allocator_4_;
};

struct Struct_02000c9c_74
{
    char unknown_0_[0x18];
};

class Struct_ov023_021fbf4c_2
{
public:
    unsigned short unknown_4_;
    unsigned short unknown_6_;
    unsigned short heapId_8_;
    unsigned short unknown_a_;
    unsigned char unknown_c_;
    char unknown_d_[3];
    const char* unknown_10_;
    void* unknown_14_;
    void* unknown_18_;
    int state_1c_;
    SafeAllocator allocator_20_;
    Struct_02000c9c_74 itemTable_34_;
    int flags_4c_;

    virtual void inline_ov023_021fbf4c(void* arg0);
};

struct Struct_ov023_021fbf4c_3;

extern "C" double _dadd(double arg0, double arg1);
extern "C" unsigned int func_0200af90(double arg0);
extern "C" Struct_ov023_021fbf4c_3* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" int GetMenuLoadTaskId_ov023_021f6bb8(Struct_ov023_021fbf4c_3* objectList);
extern "C" void SetMenuLoadTaskId_ov023_021f6bb0(Struct_ov023_021fbf4c_3* objectList, int taskId);
extern "C" Struct_ov023_021fbf4c* func_ov011_021845f8(void* arg0, int arg1);
extern "C" void func_020de888(Struct_02000c9c_74* arg0, SafeAllocator* arg1, void* arg2, unsigned int arg3);
extern "C" void LoadItemTableByCategories_020dea64(Struct_02000c9c_74* itemTable, SafeAllocator* allocator, void* fileData, unsigned int fileSize,
                              unsigned char* categories, int categoryCount);

// USA: UpdateMenuItemTableLoad_ov023_021fbf4c
extern "C" ARM int UpdateMenuItemTableLoad_ov023_021fbf4c(Struct_ov023_021fbf4c_2* menuItemTable, void* menu)
{
#if defined(jpn)
 enum {Enum_ov023_021fbf4c_106496=0x19000};
#else
 enum {Enum_ov023_021fbf4c_106496=0x1a000};
#endif
    Struct_ov023_021fbf4c* heap;
    Struct_ov023_021fbf4c_3* objectList = GetMenuObjectList_ov011_021849c8(menu);
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    int loadTaskId = GetMenuLoadTaskId_ov023_021f6bb8(objectList);
    if (loader->GetTaskStatus(loadTaskId))
    {
        if (loader->GetDetailedTaskStatus(loadTaskId) == 2)
        {
            void* fileData;
            unsigned int fileSize;
            loader->GetLoadedFileByID(loadTaskId, &fileData, &fileSize);
            heap = func_ov011_021845f8(menu, menuItemTable->heapId_8_);
            if (heap == NULL)
            {
                loader->RemoveTask(loadTaskId);
                SetMenuLoadTaskId_ov023_021f6bb0(objectList, -1);
                return 2;
            }
            if (menuItemTable->flags_4c_ == 0)
            {
                menuItemTable->allocator_20_.CreateTypeA(heap->allocator_4_.Allocate(Enum_ov023_021fbf4c_106496), Enum_ov023_021fbf4c_106496);
                menuItemTable->allocator_20_.Reset();
                func_020de888(&menuItemTable->itemTable_34_, &menuItemTable->allocator_20_, fileData, fileSize);
            }
            else
            {
                unsigned int allocatorSize = 0;
                short categoryCount = 0;
                unsigned char categories[12] = {0};
                if (menuItemTable->flags_4c_ & 1)
                {
#if defined(jpn)
                    allocatorSize += 0x12c00;
#else
                    allocatorSize = func_0200af90(_dadd(allocatorSize, 79872.0));
#endif

                    for (short i = 0; i <= 7; i++)
                        categories[categoryCount++] = i;
                }
                if (menuItemTable->flags_4c_ & 2)
                {
#if defined(jpn)
                    allocatorSize += 0x1c00;
#else
                    allocatorSize = func_0200af90(_dadd(allocatorSize, 7987.2));
#endif

                    categories[categoryCount++] = 8;
                }
                if (menuItemTable->flags_4c_ & 4)
                {
#if defined(jpn)
                    allocatorSize += 0x1400;
#else
                    allocatorSize = func_0200af90(_dadd(allocatorSize, 4915.2));
#endif

                    categories[categoryCount++] = 9;
                }
                if (menuItemTable->flags_4c_ & 8)
                {
#if defined(jpn)
                    allocatorSize += 0x4000;
#else
                    allocatorSize = func_0200af90(_dadd(allocatorSize, 15872.0));
#endif

                    categories[categoryCount++] = 11;
                }
                if (allocatorSize > Enum_ov023_021fbf4c_106496)
                    allocatorSize = Enum_ov023_021fbf4c_106496;
                menuItemTable->allocator_20_.CreateTypeA(heap->allocator_4_.Allocate(allocatorSize), allocatorSize);
                menuItemTable->allocator_20_.Reset();
                LoadItemTableByCategories_020dea64(&menuItemTable->itemTable_34_, &menuItemTable->allocator_20_, fileData, fileSize, categories, categoryCount);
            }
        }
        loader->RemoveTask(loadTaskId);
        SetMenuLoadTaskId_ov023_021f6bb0(objectList, -1);
        return 2;
    }
    return menuItemTable->state_1c_;
}
