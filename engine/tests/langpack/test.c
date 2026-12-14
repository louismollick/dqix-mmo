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
static int g_talking; int talking(void) { return g_talking; }
char* rt_getenv(const char* name) {
    if (!strcmp(name, "DQIX_LANGPACK")) return "/tmp/dqix-langpack-test.txt";
    if (!strcmp(name, "DQIX_LANGFONT")) return "fonts/jp.ttf";
    return NULL;
}
/* letters on screen (lang_2d): g_ti, a glyph's index its letter; the lines lang_2d adds: g_tcl */
static TxInst g_ti[256], g_tcl[64]; static int g_nti, g_ntcl;
int tx_font_glyph(int font, int index, char* name, int namelen, int* width, int* sheet_x) {
    (void)namelen; (void)width; (void)sheet_x;
    if (name) { name[0] = (char)index; name[1] = 0; }
    return font <= 1;
}
TxInst* tx_inst_at(uint32_t index) { return index < 256 ? &g_ti[index] : index - 256 < 64 ? &g_tcl[index - 256] : NULL; }
TxInst* tx_inst_clone(const TxInst* src) { g_tcl[g_ntcl] = *src; return &g_tcl[g_ntcl++]; }
uint32_t tx_inst_index(const TxInst* in) { return in >= g_tcl && in < g_tcl + 64 ? 256 + (uint32_t)(in - g_tcl) : (uint32_t)(in - g_ti); }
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

/* text on the top screen as the game draws it with no string known (src 0): a letter every 6 pixels from (x, y) */
static void letters_at(const char* t, int x, int y) {
    for (; *t; t++, x += 6) {
        if (*t == ' ') continue;
        TxInst* in = &g_ti[g_nti]; memset(in, 0, sizeof *in);
        in->index = (uint16_t)(unsigned char)*t; in->w = 5; in->h = 12; in->ox[0] = (int16_t)x; in->oy[0] = (int16_t)y;
        in->seen[0] = g_frame + 1; in->layer[0] = 1; in->ink[0] = 0xF8F8F8; in->serial = (uint32_t)g_nti;
        g_tx_list[0][g_tx_n[0]++] = (uint32_t)g_nti++;
    }
}
static void screen_clear(void) { g_nti = g_ntcl = 0; g_tx_n[0] = g_tx_n[1] = 0; memset(g_engine_out, 0, sizeof g_engine_out); g_frame += 2; }   /* (a frame on: the last one's hidden letters count one more) */
/* the message window's frame on the right and below */
static void window(void) {
    for (int y = 100; y < 190; y++) g_engine_out[0][y * 256 + 240] = 0xF8F8F8;
    for (int x = 4; x <= 240; x++) g_engine_out[0][185 * 256 + x] = 0xF8F8F8;
}
/* the letters lang_2d hid (they show the translation instead) */
static int hidden(int from, int n) { int h = 0; for (int i = from; i < from + n; i++) h += lang_hidden((uint32_t)i); return h; }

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
          "Yes\tはい\n"
          "No\tいいえ\n"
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

    /* a question's Yes and No: drawn from no string text_hd.c finds, so looked up by their letters */
    screen_clear();
    letters_at("Yes", 200, 20); letters_at("No", 200, 36);
    lang_2d();
    CHECK(hidden(0, 5) == 5 && g_ntcl == 2, "Yes and No show the file's (%d of 5 letters hidden, %d lines added)", hidden(0, 5), g_ntcl);

    /* a page typed into the message window (its frame on the right and below): the box over it reaches where the
     * game types next, the rest of its lines (gpu2d.c makes the picture without the English letters' shadows with
     * the last frame's boxes: else the next letters' shadows show for a frame, the end of the line being typed) */
    screen_clear(); g_talking = 1; window();
    letters_at("*: Do not tease me so! I wish", 16, 140);
    lang_2d();
    CHECK(hidden(0, 22) == 22, "the page's typed letters show the translation (%d of 22 hidden)", hidden(0, 22));
    CHECK(lang_box_layer(0, 200, 140 + 6) == 1 && lang_box_layer(0, 30, 156 + 6) == 1, "the box covers the window's lines yet to be typed");
    screen_clear(); window();
    letters_at("No", 30, 156);                                   /* (in the window: a line of the page, being typed) */
    lang_2d();
    CHECK(!hidden(0, 2), "a line in the message window isn't looked up by its letters");
    g_talking = 0;

    if (g_fail) { fprintf(stderr, "%d failed\n", g_fail); return 1; }
    printf("langpack: all passed\n");
    return 0;
}
