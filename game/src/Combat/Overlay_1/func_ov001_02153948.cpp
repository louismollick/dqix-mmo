#include <globaldefs.h>

extern "C" int StartScriptEntry_ov017_021d4ce4(void* scriptVM, int entryId);
extern "C" void func_ov001_0215a9b4(void* arg0);
extern int data_ov001_02165828;
extern int data_ov001_0216580c;

// USA: StartEventScriptEntry_ov001_02153948
extern "C" ARM int StartEventScriptEntry_ov001_02153948(unsigned short entryId) {
	int startResult = StartScriptEntry_ov017_021d4ce4(&data_ov001_02165828, entryId);
	if (startResult == -1) {
		return 0;
	}
	if (startResult != 0) {
		data_ov001_0216580c = entryId;
		func_ov001_0215a9b4(&data_ov001_0216580c);
	}
	return startResult;
}
