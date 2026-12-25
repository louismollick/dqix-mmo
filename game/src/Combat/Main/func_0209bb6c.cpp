#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8;

struct Struct_0209bb6c_2 { char unknown_0_[0xc0]; int groupCount_c0_; };
struct Struct_0209bb6c {
    struct Struct_0209bb6c_2* pGroups_0_;
    int zoneId_4_;
    int storyChapter_8_;
    int storyStep_c_;
    int isSearching_10_;
    int isCollecting_14_;
};
extern struct Struct_0209bb6c* gFieldEncounterScriptContext_02109bb0;

// USA: RunStartFieldEncounterSectionCommand_0209bb6c
extern "C" ARM int RunStartFieldEncounterSectionCommand_0209bb6c(struct Struct_0201c1c8* params, int numParams) {
    int fromChapter, fromStep, toChapter, toStep;

    gFieldEncounterScriptContext_02109bb0->isCollecting_14_ = 0;
    if (gFieldEncounterScriptContext_02109bb0->isSearching_10_ == 0) return 1;
    {
        int sectionZoneId = ((Script::Parameter*)params)->ToInt();
        if (sectionZoneId != gFieldEncounterScriptContext_02109bb0->zoneId_4_) return 1;
    }

    fromChapter = 0;
    fromStep = 0;
    toChapter = 0;
    toStep = 0;
    if (numParams > 1) {
        fromChapter = ((Script::Parameter*)((struct Struct_0201c1c8*)((char*)params + 8)))->ToInt();
        fromStep = ((Script::Parameter*)((struct Struct_0201c1c8*)((char*)params + 0x10)))->ToInt();
        toChapter = ((Script::Parameter*)((struct Struct_0201c1c8*)((char*)params + 0x18)))->ToInt();
        toStep = ((Script::Parameter*)((struct Struct_0201c1c8*)((char*)params + 0x20)))->ToInt();
    }

    {
        int rangeStart = fromChapter * 100 + fromStep;
        int rangeEnd = toChapter * 100 + toStep;
        int chapterStep = gFieldEncounterScriptContext_02109bb0->storyChapter_8_ * 100 + gFieldEncounterScriptContext_02109bb0->storyStep_c_;

        if (fromChapter == 0 && fromStep == 0 && toChapter == 0 && toStep == 0) {
            gFieldEncounterScriptContext_02109bb0->isCollecting_14_ = 1;
            gFieldEncounterScriptContext_02109bb0->pGroups_0_->groupCount_c0_ = 0;
        } else if (rangeStart <= chapterStep && chapterStep <= rangeEnd) {
            gFieldEncounterScriptContext_02109bb0->isCollecting_14_ = 1;
            gFieldEncounterScriptContext_02109bb0->isSearching_10_ = 0;
            gFieldEncounterScriptContext_02109bb0->pGroups_0_->groupCount_c0_ = 0;
        }
    }
    return 1;
}
