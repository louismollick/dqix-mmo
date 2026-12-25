#include <globaldefs.h>

struct QuestMessage_0208d994;
struct QuestMessageList_0208bf78_5;
struct Struct_02046574_2;

extern "C" int GetMessageWindow_020421a0(void);
extern "C" void ClearMessageParams_02046380(void* window);
extern "C" int GetSelectedQuestNumber_ov004_021666bc(void*, int*);
extern "C" QuestMessage_0208d994* FindQuestMessage_0208d994(QuestMessageList_0208bf78_5*, int);
extern "C" void SetMessageString_02046574(Struct_02046574_2*, int, char*);

#if defined(jpn)
extern void* gQuestList_ov004_0217101c[2];
#define CurrentBase0217101c gQuestList_ov004_0217101c[1]
#else
extern void* gQuestList_ov004_0217101c;
#define CurrentBase0217101c gQuestList_ov004_0217101c
#endif

// USA: func_ov004_02167310
extern "C" ARM int func_ov004_02167310(void* arg0) {
    void* var0 = CurrentBase0217101c;
    int var1 = GetMessageWindow_020421a0();
    ClearMessageParams_02046380((void*)var1);
    int var2;
    int var3 = GetSelectedQuestNumber_ov004_021666bc(arg0, &var2);
    QuestMessage_0208d994* var4 = FindQuestMessage_0208d994((QuestMessageList_0208bf78_5*)((char*)var0 + 0xc), var3);
    if (var4) {
        SetMessageString_02046574((Struct_02046574_2*)var1, 0, *(char**)((char*)var4 + 0x4));
    }
    return 0;
}
