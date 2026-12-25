#include <globaldefs.h>

extern "C" int GetSelectedQuestNumber_ov004_021666bc(void* menu, int* isExtraQuest);
extern "C" void* FindMenuQuestDisplay_ov004_02165e70(void* menu, int id);
struct QuestDisplay_02065990_2;
extern "C" void ReloadQuestDisplay_0208bf28(struct QuestDisplay_02065990_2* display, int questNumber, unsigned char isExtraQuest);

// USA: func_ov004_02166fa0
extern "C" ARM int func_ov004_02166fa0(void* arg0) {
    int var0;
    int var1 = GetSelectedQuestNumber_ov004_021666bc(arg0, &var0);
    unsigned char var2 = *(unsigned char*)&var0;

    void* var3 = FindMenuQuestDisplay_ov004_02165e70(arg0, 7);
    if (var3) {
        ReloadQuestDisplay_0208bf28((struct QuestDisplay_02065990_2*)((char*)var3 + 0x34), var1, var2);
    }
    return 0;
}
