/* Standalone check of langpack.c's matching (no game, no ROM): a small language file, then menu strings as the
 * game draws them (text_hd.c gives each letter its string and its place in it), cut into units and looked up.
 *   sh tests/langpack/run.sh */
#include "langpack.c"

/* ---- what langpack.c uses from the rest of the runtime */
int g_comp_gl; uint32_t g_engine_out[2][256 * 192]; uint64_t g_frame;
uint8_t g_main_ram[MAIN_RAM_SIZE]; uint8_t* g_tex_slot[4];
int g_tx_active, g_tx_nlabels; TxLabel* g_tx_labels; uint32_t g_tx_list[2][TX_LIST_MAX]; int g_tx_n[2];
int ghost_read_hero(GhostHero* out) { (void)out; return 0; }
int pics_load(const uint8_t* data, size_t n) { (void)data; (void)n; return 0; }
static int g_quiet; int quiet_frame(void) { return g_quiet; }   /* (a frame the page skipped) */
char* rt_getenv(const char* name) {
    if (!strcmp(name, "DQIX_LANGPACK")) return "/tmp/dqix-langpack-test.txt";
    if (!strcmp(name, "DQIX_LANGFONT")) return "fonts/jp.ttf";
    return NULL;
}
int tx_font_glyph(int font, int index, char* name, int namelen, int* width, int* sheet_x) { (void)font; (void)index; (void)namelen; (void)width; (void)sheet_x; if (name) name[0] = 0; return 0; }
TxInst* tx_inst_at(uint32_t index) { (void)index; return NULL; }
TxInst* tx_inst_clone(const TxInst* src) { (void)src; return NULL; }
uint32_t tx_inst_index(const TxInst* in) { (void)in; return 0; }
TxInst* tx_inst_of(const TxTag* t) { (void)t; return NULL; }
int tx_is_shadow(const TxInst* in, int eng) { (void)in; (void)eng; return 0; }
int tx_tex_any(uint32_t t) { (void)t; return 0; }
TxTag* tx_vram_tags(const uint8_t* p) { (void)p; return NULL; }
/* the strings the letters were drawn from: src = index + 1 */
static const char* g_strs[16]; static int g_nstrs;
const char* tx_src_text(uint32_t src, int* len) {
    if (!src || (int)src > g_nstrs) return NULL;
    if (len) *len = (int)strlen(g_strs[src - 1]);
    return g_strs[src - 1];
}

/* ---- checks */
static int g_fail;
#define CHECK(c, ...) do { if (!(c)) { g_fail++; fprintf(stderr, "FAIL %s:%d: ", __FILE__, __LINE__); fprintf(stderr, __VA_ARGS__); fputc('\n', stderr); } } while (0)

/* a unit's translation, as UTF-8 */
static const char* tr_of(const char* t) {
    static char out[1024]; uint32_t cps[512]; const char* how; int o = 0;
    int m = unit_translation(t, 0, (int)strlen(t), cps, 512, &how);
    for (int i = 0; i < m && o < 1000; i++) {
        uint32_t c = cps[i];
        if (c < 0x80) out[o++] = (char)c;
        else if (c < 0x800) { out[o++] = (char)(0xC0 | c >> 6); out[o++] = (char)(0x80 | (c & 63)); }
        else { out[o++] = (char)(0xE0 | c >> 12); out[o++] = (char)(0x80 | ((c >> 6) & 63)); out[o++] = (char)(0x80 | (c & 63)); }
    }
    out[o] = 0;
    return out;
}

/* a string drawn as menus are: one letter per character that isn't a tag. Returns how many letters the pass
 * took (looked up), and which (taken_out[i]: the letter at offset i) */
static int drawn(const char* str, uint8_t* taken_out) {
    static TxInst in[1024]; static Seen s[1024]; static uint8_t drop[1024], taken[1024];
    g_strs[g_nstrs++] = str; uint32_t src = (uint32_t)g_nstrs;
    int n = 0, len = (int)strlen(str);
    for (int i = 0; i < len && n < 1024; i++) {
        if (str[i] == '<') { const char* e = strchr(str + i, '>'); if (e) { i = (int)(e - str); continue; } }
        if (str[i] == ' ' || str[i] == 10) continue;
        memset(&in[n], 0, sizeof in[n]); in[n].src = src; in[n].srcoff = (uint16_t)i;
        s[n].in = &in[n]; s[n].ch = (unsigned char)str[i]; s[n].li = n; n++;
    }
    memset(taken, 0, sizeof taken); memset(drop, 0, sizeof drop);
    src_pass(0, s, n, drop, taken, 0);
    int t = 0;
    if (taken_out) memset(taken_out, 0, (size_t)len);
    for (int k = 0; k < n; k++) if (taken[k]) { t++; if (taken_out) taken_out[in[k].srcoff] = 1; }
    return t;
}

int main(void) {
    FILE* f = fopen("/tmp/dqix-langpack-test.txt", "w");
    fputs("#dqix-language 1\n#name test\n"
          "Items\tどうぐ\n"
          "Spells & Abilities\tじゅもん\n"
          "Return instantly to\\npreviously visited towns\\nand castles.\tいちど行った\\n町や城に\\nとんでいく\n"
          "Attack\tこうげき\n"
          "Apprentice<1>s gloves\tわざしのてぶくろ\n"
          "Lv. <val_1>\tLv<val_1>\n"
          "MP Required:\t消費ＭＰ\n"
          "<Cap><TARGET> the <str_1><1>s battle records.\t<TARGET>の　<str_1>の　戦いのきろく\n"
          "Herbalist\tやくしゃ\n"
          "Angel Falls\tウォルロ村\n"
          "Help is needed on the plateau north-east of\\nAngel Falls.\tウォルロの　北東の高台で\\nだれかが　困っているようだ。\n"
          /* a question: the game types it alone, then the answer picked */
          "*: <Cap><HERO><,> is it true that mortals cannot see us Celestrians?<YESNO><YES>*: Truly? So they do not see us<,> even if"
          " we stand right before their eyes?\\nWhat feeble beings!<END><NO>*: Do not tease me so! I wish to learn\\nthe truth from one"
          " who has seen it\\nfor <IF_HERO_MALE>himself<ELSE_HERO_NOT_MALE>herself<ENDIF_HERO_MALE>.<PAGE>*: If you make fun of me<,> I"
          " will have\\nno choice but to tell Aquila of your\\nbad behaviour!<END>\t「ねえ　<HERO>。\\n　人間には　私たち　天使の姿が\\n"
          "　見えないって　本当なの？<YESNO><YES>「ふえぇぇ！\\n　すぐ近くにいても　気づかないんだ？\\n　人間って　にぶいんだねー。<END><NO>"
          "「いいかげんなこと言わないで\\n　ちゃんと　教えてよー！<PAGE>「あんまり　テキトー言ってると\\n　イザヤールさまに\\n"
          "　言いつけちゃうからね！<END>\n", f);
    fclose(f);
    CHECK(lang_on(), "the file loads (and its font: run from engine/)");

    /* lines by their letters */
    CHECK(!strcmp(tr_of("Items"), "どうぐ"), "Items: %s", tr_of("Items"));
    CHECK(!strcmp(tr_of("Apprentice<1>s gloves"), "わざしのてぶくろ"), "a letter tag inside");
    CHECK(!strcmp(tr_of("Lv. 91"), "Lv91"), "a number: %s", tr_of("Lv. 91"));
    CHECK(!*tr_of("Lv. 91/100"), "two numbers aren't one: %s", tr_of("Lv. 91/100"));
    CHECK(!strcmp(tr_of("Return instantly to\npreviously visited towns\nand castles."), "いちど行った\n町や城に\nとんでいく"), "a description over 3 lines");
    CHECK(!strcmp(tr_of("Adenine the Herbalist<1>s battle records."), "Adenineの　やくしゃの　戦いのきろく"),
          "a line with names: %s", tr_of("Adenine the Herbalist<1>s battle records."));
    CHECK(!*tr_of("Adenine"), "a name alone isn't looked up");
    CHECK(!*tr_of("Itemz"), "no line: nothing");
    CHECK(!strcmp(tr_of("Angel Falls"), "ウォルロ村"), "a whole entry before a line of another: %s", tr_of("Angel Falls"));
    CHECK(!strcmp(tr_of("Help is needed on the plateau north-east of"), "ウォルロの　北東の高台で"), "a line of an entry");

    /* menu strings, cut at their layout tags */
    uint8_t tk[256];
    const char* menu = "<CURSOR=0><N=0>Items</N><X=74><N=3>Spells & Abilities</N>\\n<N=1>Equip</N>";
    int t = drawn(menu, tk);
    CHECK(t == 5 + 16, "a menu's rows, each its own unit: %d letters taken", t);
    CHECK(!tk[strstr(menu, "Equip") - menu], "a row the file lacks stays English");
    t = drawn("<LINE=16><XY=10,4>MP Required:<XY=31,18>/<XR=28>0</XR>", NULL);
    CHECK(t == 11, "text placed in parts: %d", t);
    t = drawn("<XY=<val_1>,4>MP Required:", NULL);
    CHECK(t == 11, "a tag with a value inside: %d", t);
    const char* stat = "552\\nAttack";                          /* (the game writes some new lines as \ and n) */
    t = drawn(stat, tk);
    CHECK(t == 6 && tk[5] && !tk[0], "a unit with no line of its own: each of its lines (%d)", t);
    t = drawn("<PLTT=15>Return instantly to\npreviously visited towns\nand castles.", NULL);
    CHECK(t == 50, "a description as one unit (a colour tag before it): %d", t);

    /* pages as the game types them (lower case, spaces normalized): a question and each answer, a page of its own */
    static const struct { const char* page; const char* tr; } PAGES[] = {
        { "*: louiss<,> is it true that mortals cannot see us celestrians?", "「ねえ" },
        { "*: truly? so they do not see us<,> even if we stand right before their eyes? what feeble beings!", "「ふえぇぇ" },
        { "*: do not tease me so! i wish to learn the truth from one who has seen it for herself.", "「いいかげん" },
        { "*: if you make fun of me<,> i will have no choice but to tell aquila of your bad behaviour!", "「あんまり" },
    };
    for (int i = 0; i < 4; i++) {
        int b = best_page(PAGES[i].page, (int)strlen(PAGES[i].page));
        CHECK(b >= 0 && !strncmp(g_page[b].tr, PAGES[i].tr, strlen(PAGES[i].tr)), "a page of a question's entry: %s -> %s", PAGES[i].page, b >= 0 ? g_page[b].tr : "(none)");
    }

    /* the page the game types after No, as it has it: its branch's code first (byte, 0xFF), 0x18 0xFF a new line */
    static const char ANSWER[] = "\x15\xff" "*: Do not tease me so! I wish to learn\x18\xff" "the truth from one who has seen it\x18\xff"
                                 "for herself.\x0d\xff";
    uint32_t at = 0x02200000u; memcpy(&g_main_ram[MSG_PAGE & 0x3FFFFF], &at, 4);
    memcpy(&g_main_ram[at & 0x3FFFFF], ANSWER, sizeof ANSWER);
    page_now();
    CHECK(g_cur.pg && !strncmp(g_cur.pg->tr, "「いいかげん", strlen("「いいかげん")), "an answer's page, after its code: %s", g_cur.pg ? g_cur.pg->tr : "(none)");

    /* a frame the page skips draws no letters: the 2D's translated lines stay as they were for the next frame */
    g_comp_gl = 1; g_tx_active = 1;
    g_nlbox[0] = 1; g_lbox[0][0] = (LBox){ .x0 = 16, .x1 = 200, .y0 = 140, .y1 = 152, .layer = 0 };
    g_quiet = 1; lang_2d(); g_quiet = 0;
    int x0, x1;
    CHECK(lang_row_span(0, 145, &x0, &x1), "a skipped frame keeps the translated lines (else the English shows under them next frame)");

    if (g_fail) { fprintf(stderr, "%d failed\n", g_fail); return 1; }
    printf("langpack: all passed\n");
    return 0;
}
