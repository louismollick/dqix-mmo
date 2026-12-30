#include "battle-view.h"

namespace BattleView {
// A single step can consume several linked lists and overwrite the same text
// buffer. Copy the values at use, never retain a pointer into a live queue.
static struct {
    unsigned used;
    int data[16384];
} batch;
static bool observing;

bool Enabled() { return observing; }

extern "C" __attribute__((export_name("battle_events"))) void* Observe(bool active) {
    observing = active;
    if (active) batch.used = 0;
    return &batch;
}

static int* reserve(Kind kind, unsigned words) {
    if (!observing) return nullptr;
    if (batch.used + 2 + words > sizeof(batch.data) / sizeof(int)) {
        batch.used = 16385; // The reader rejects an incomplete step.
        return nullptr;
    }
    int* row = batch.data + batch.used;
    batch.used += words + 2;
    row[0] = kind;
    row[1] = words;
    return row + 2;
}

void Record(Kind kind, int a, int b, int c, int d) {
    int* row = reserve(kind, 4);
    if (!row) return;
    row[0] = a;
    row[1] = b;
    row[2] = c;
    row[3] = d;
}

void Start(const void* action) {
    if (!observing) return;
    auto* a = (const unsigned char*)action;
    Record(Action, *(const unsigned short*)a, *(const short*)(a + 6), a[8], a[9]);
    auto* actor = *(const unsigned char**)(a + 16);
    for (int i = 0; i < a[8] && actor; i++, actor = *(const unsigned char**)(actor + 48))
        Record(Actor, *(const unsigned short*)(actor + 32));
    auto* target = *(const unsigned char**)(a + 20);
    for (int i = 0; i < a[9] && target; i++, target = *(const unsigned char**)(target + 32))
        Record(Target, *(const unsigned short*)(target + 14));
}

void Result(Kind kind, const void* result, int source, int intended, int recipient, int index, int effect) {
    int* row = reserve(kind, 13);
    if (!row) return;
    row[0] = source;
    row[1] = intended;
    row[2] = recipient;
    row[3] = index;
    row[4] = effect;
    const auto* r = (const int*)result;
    row[5] = r[0];
    row[6] = r[1];
    // Skip the private message list pointer.
    for (int i = 3; i <= 7; i++) row[4 + i] = r[i];
    row[12] = (int)result; // private correlation only
}

void Text(const char* expanded) {
    if (!observing) return;
    unsigned length = 0;
    while (length < 4096 && expanded[length]) length++;
    if (length == 4096) {
        batch.used = 16385;
        return;
    }
    int* row = reserve(Message, 1 + (length + 3) / 4);
    if (!row) return;
    row[0] = length;
    for (unsigned i = 0; i < length; i++) ((char*)(row + 1))[i] = expanded[i];
}
}
