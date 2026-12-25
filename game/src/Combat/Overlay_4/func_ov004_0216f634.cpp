extern "C" void QueueMenuScriptEntry_ov011_021848a0(void* menu, int entryId);

// The server never submits an adventure log to a console service.
extern "C" int CheckAdventureLogUploadConditions_ov004_0216f634(void* menu) {
    QueueMenuScriptEntry_ov011_021848a0(menu, 0xd3);
    return 0;
}
