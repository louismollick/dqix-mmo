#include "host.h"
#include "GameState/GameState.h"
#include "Grotto/Main/TreasureMapMetadata.h"

extern "C" {
    bool party_ready(int);
    unsigned short* GetZone3D_02012fe4();
    int IsQuestersRestZone_020981e4(int, int);
    void BuildGuestRecord(void*);
    int GetTreasureMaps_020ac760(void*);
    unsigned char GetTreasureMapCount_02011804(GameState*);
    void ReceiveGuestRecord_ov003_02171fe8(void*, int, void*, unsigned, unsigned);
    void func_ov003_0216fb6c(char*);
    int func_02098630(void*, void*, int, int);
    void AddCanvassedGuestCount_020a03f8(void*, unsigned);
}

extern "C" char* inn_book()
{
    if (gHost.overlays[0] != 3 || !party_ready(0)) return nullptr;
    auto* zone = GetZone3D_02012fe4();
    auto* book = (char*)zone + 0x840;
    return IsQuestersRestZone_020981e4((int)book, *zone) ? book : nullptr;
}

// Scratch on a disposable game only. A 224-byte outgoing card becomes
// a 232-byte guest after the receiver normalizes the map and profile.
alignas(4) static unsigned char tag[0x73c];

extern "C" unsigned char* inn_card(bool outgoing)
{
    auto* card = tag + 0x1c0;
    if (!outgoing) return card;
    BuildGuestRecord(tag);
    // A card can persist in someone else's download. Use ResetGuestRecord's
    // defaults for birth date, age and home region even if the UI hides them.
    auto* profile = (unsigned*)(card + 0x14);
    profile[0] = (profile[0] & 0x6fe00000u) | 2000 | (1 << 12) | (1 << 16);
    profile[1] = (profile[1] & 0xfff80000u) | 511 | (300 << 9);
    // The editor can leave a previous, longer greeting after the terminator.
    auto* greeting = card + 0x1c;
    int length = 0;
    while (length < 57 && greeting[length]) ++length;
    __builtin_memset(greeting + length, 0, 116 - length);
    struct {
        unsigned short count;
        TreasureMapMetadata list[99];
    } maps;
    static_assert(sizeof(maps) == 0xad6);
    GetTreasureMaps_020ac760(&maps);
    int count = GetTreasureMapCount_02011804(GameState::GetInstance());
    for (int i = 0; i < count && i < 99; ++i) {
        auto& map = maps.list[i];
        if (map.GetDiscoveryState() != DiscoveryState_Cleared || !map.DiscoveredBy[0] || !map.ClearedBy[0]) continue;
        card[0xd] = 1;
        *(TreasureMapMetadata*)(card + 0xc4) = map;
        break;
    }
    return card;
}

extern "C" bool inn_receive()
{
    auto* book = inn_book();
    if (!book || *(unsigned*)(book + 0x1b38) >= 30) return false;
    ReceiveGuestRecord_ov003_02171fe8(tag, 0, tag + 0x1c0, 0xe0, 0);
    if (tag[0x718] != 1) return false;
    // Keep the normal batch insertion order and defer expansion until entry.
    func_ov003_0216fb6c(book);
    int added = func_02098630(book, tag + 0x460, 1, 0);
    func_ov003_0216fb6c(book);
    return added == 1;
}

extern "C" void inn_credit()
{
    AddCanvassedGuestCount_020a03f8((char*)GameState::GetInstance() + 0x7540, 1);
}
