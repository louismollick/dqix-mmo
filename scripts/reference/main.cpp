// Standalone local test harness. Only the emulator links this translation unit.
#include "NDSSystem.h"
#include "firmware.h"
#include "GPU.h"
#include "rasterize.h"
#include "SPU.h"
#include "movie.h"
#include "MMU.h"
#include "saves.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <zlib.h>

volatile bool execute = false;
SoundInterface_struct *SNDCoreList[] = {&SNDDummy, &SNDDummy, nullptr};
GPU3DInterface *core3DList[] = {&gpu3DNull, nullptr};

static u32 word(u32 addr) { return T1ReadLong(MMU.MAIN_MEM, addr & 0x3fffff); }
static u16 half(u32 addr) { return T1ReadWord(MMU.MAIN_MEM, addr & 0x3fffff); }

static u32 pointer(u32 addr, u32 size) {
    if (addr < 0x02000000 || addr > 0x023ffffc) return 0;
    u32 p = word(addr);
    return p >= 0x02000000 && p <= 0x02400000 - size ? p : 0;
}

// Timer 0 counts up between overflow interrupts. Account for a pending carry
// exactly as the game's clock does, without advancing the machine.
static unsigned long long ticks() {
    u64 high = word(0x02111640) | (u64(word(0x02111644)) << 32);
    u16 low = MMU_read16(ARMCPU_ARM9, 0x04000100);
    if ((MMU_read32(ARMCPU_ARM9, 0x04000214) & 8) && low < 0x8000) ++high;
    return (high << 16) | low;
}

struct Scene {
    u32 map, event, battle, chapter, step, substep, progress;
    bool operator!=(const Scene &s) const {
        return map != s.map || event != s.event || battle != s.battle ||
            chapter != s.chapter || step != s.step || substep != s.substep || progress != s.progress;
    }
};

static void observe(FILE *out, int frame, int lastFrame) {
    const u32 state = 0x020f33d8;
    u32 res = pointer(state, 0x3738);
    u32 manager = pointer(res + 0x3718, 0x6b0);
    u32 task = pointer(res + 0x3734, 12);
    Scene now = {
        half(0x020fb3f0),
        task && MMU.MAIN_MEM[(task + 3) & 0x3fffff] ? u32(half(task + 8)) : 0u,
        !!pointer(manager + 0x6ac, 0x780c),
        word(state + 0x5cb0), word(state + 0x5cb4), word(state + 0x5cb8), word(state + 0x5cbc)
    };
    u32 hero = word(state + 0x3ac);
    u32 player = hero < 4 ? pointer(state + 8 + 4 * hero, 0x50) : 0;
    int hp = -1, mp = -1;
    for (int j = 0; j < 4; ++j) {
        u32 member = state + 0x474 + j * 0x964;
        if (half(member + 0x568) != hero) continue;
        u32 current = member + (now.battle && half(member + 0x98) ? 0x94 : 0x1c);
        hp = half(current);
        mp = half(current + 2);
        break;
    }
    if (fprintf(out, "%d\t%u\t%04x\t%u\t%u\t%u\t%u\t%u\t%d\t%d\t%d\t%d\t%d\t%u\t%llu\n",
            frame, now.map, now.event, now.battle, now.chapter, now.step, now.substep, now.progress,
            player ? int(word(player + 0x44)) : 0, player ? int(word(player + 0x48)) : 0,
            player ? int(word(player + 0x4c)) : 0, hp, mp, word(state + 0x2a04 + 0xf6c), ticks()) < 0)
        exit(11);

    // Keep an exact machine checkpoint for each long stretch, plus candidate
    // field saves after transitions. Only the server's import test can accept one.
    static Scene previous = {};
    static int due = 0, last = 0;
    if (now != previous) due = frame + 105;
    if (now.map != previous.map || frame % 10000 == 0)
        printf("Frame %d, map %u, story %u.%u.%u, progress %u\n",
            frame, now.map, now.chapter, now.step, now.substep, now.progress);
    previous = now;
    char path[80];
    if (frame >= 1000 && now.map &&
        (frame == due || frame - last >= 1250 || frame == lastFrame ||
         frame == 18548 || frame == 19200 || frame == 20730 || frame == 21200)) {
        last = frame;
        sprintf(path, "/out/%07d.ram.gz", frame);
        gzFile file = gzopen(path, "wb1");
        if (!file || gzwrite(file, MMU.MAIN_MEM, 4194304) != 4194304 || gzclose(file) != Z_OK) exit(12);
    }
    if (frame % 10000 == 0 || frame == 18548 || frame == lastFrame) {
        sprintf(path, "/out/%07d.dst", frame);
        if (!savestate_save(path) || fflush(out)) exit(13);
    }
}

// Cold boot, without movie playback or save states. Stop pressing A as
// soon as the map loads so we don't interact with the field.
static int reload() {
    const u32 state = 0x020f33d8;
    for (int i = 0; i < 2400; ++i) {
        bool a = !half(0x020fb3f0) && i % 24 < 4;
        NDS_setPad(0, 0, 0, 0, 0, 0, 0, a, 0, 0, 0, 0, 0, 0);
        NDS_beginProcessingInput();
        NDS_endProcessingInput();
        NDS_SkipNextFrame();
        NDS_exec<false>();
        if (!execute) return 3;

        // Control can return before the last companion joins the field.
        u32 res = pointer(state, 0x3700);
        u32 queue = pointer(res + 0x36fc, 4);
        u32 id = MMU.MAIN_MEM[(state + 0x397c) & 0x3fffff];
        u32 leader = id < 4 ? pointer(state + 8 + 4 * id, 0x253) : 0;
        if (!half(0x020fb3f0) || !queue || word(queue) || !leader ||
            !MMU.MAIN_MEM[(leader + 0x252) & 0x3fffff]) continue;
        const u8 *game = MMU.MAIN_MEM + (state & 0x3fffff);
        if (!game[0x571c] || game[0x571c] != game[0x2a04 + 0xf7c]) continue;
        FILE *out = fopen("/tmp/field.ram", "wx");
        if (!out || fwrite(MMU.MAIN_MEM, 4194304, 1, out) != 1 || fclose(out)) return 14;
        return 0;
    }
    fprintf(stderr, "No playable field after 2400 frames\n");
    return 15;
}

int main(int argc, char **argv) {
    setbuf(stdout, nullptr);
    CommonSettings.num_cores = 1;
    CommonSettings.advanced_timing = true;
    CommonSettings.UseExtBIOS = CommonSettings.UseExtFirmware = false;
    if (NDS_Init() < 0) return 1;
    auto &fw = CommonSettings.fw_config;
    NDS_FillDefaultFirmwareConfigData(&fw);
    fw.language = 1;
    fw.fav_colour = 14;
    fw.birth_month = 4;
    fw.birth_day = 30;
    // The Win32 frontend overwrites just these characters. The full fixed-size
    // firmware buffers are serialized, including the remaining default bytes.
    // Zeroing the tails misses the last page after the first battle.
    fw.nickname_len = 4;
    fw.message_len = 6;
    std::copy_n("LORD", 4, fw.nickname);
    std::copy_n("Happy!", 6, fw.message);
    NDS_CreateDummyFirmware(&fw);
    NDS_3D_ChangeCore(0);
    if (NDS_LoadROM("/rom.nds") < 0) return 2;
    execute = true;

    // Format an empty battery in a separate process. Movie mode suppresses
    // writes, so starting with an unformatted chip changes the title sequence.
    if (argc == 1) {
        for (int i = 0; i < 950; ++i) {
            NDS_beginProcessingInput();
            NDS_endProcessingInput();
            NDS_exec<false>();
            if (!execute) return 3;
        }
        NDS_DeInit();
        return 0;
    }
    if (argc == 2 && !strcmp(argv[1], "--reload")) {
        int result = reload();
        NDS_DeInit();
        return result;
    }
    auto error = FCEUI_LoadMovie("/usa.dsm", true, false, 0);
    if (error) { puts(error); return 4; }
    int limit = atoi(argv[1]);
    if (currMovieData.getNumRecords() != 1313897 || limit < 1 || limit > 1313897) return 5;
    if (argc == 3 && !savestate_load(argv[2])) return 6;
    if (currFrameCounter >= limit) return 7;
    FILE *out = fopen("/out/state.tsv", "wx");
    if (!out) return 8;
    fputs("frame\tmap\tevent\tbattle\tchapter\tstep\tsubstep\tprogress\tx\ty\tz\thp\tmp\tgold\tticks\n", out);
    for (int i = currFrameCounter + 1; i <= limit; ++i) {
        NDS_beginProcessingInput();
        FCEUMOV_HandlePlayback();
        NDS_endProcessingInput();
        NDS_SkipNextFrame();
        NDS_exec<false>();
        if (!execute || currFrameCounter != i || movieMode != MOVIEMODE_PLAY) return 9;
        observe(out, i, limit);
    }
    NDS_DeInit();
    return fclose(out) ? 10 : 0;
}
