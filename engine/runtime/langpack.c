/* Language files (langpack.h, docs/language-files.md): the game runs in
 * English and this draws its text in another language over the picture, on
 * this screen only.
 *
 *   DQIX_LANGPACK=path   the language file (UTF-8)
 *   DQIX_LANGFONT=path   its font (default: HD text's main.ttf)
 *   DQIX_LANGLOG=1       log each page and what it matched
 *
 * Which text is on screen:
 *   - Dialogue and battle messages: the game keeps the page it is typing, in
 *     full and with every name and number filled in, in a buffer whose
 *     address is at MSG_PAGE (USA and European ROM alike: data after the code
 *     doesn't move, engine/tools/region.py). The page is matched against the
 *     file's English templates, so it is known from its first letter. Its
 *     letters on screen are 3D quads (16x16 letter textures, HD text tags
 *     them): the box whose letters begin the page's is that page.
 *   - Menus (2D) and other 3D text: the letters on screen (HD text's list),
 *     looked up in the file's lines by the string each was drawn from
 *     (text_hd.c TxInst.src), else by their letters (and numbers).
 * Drawn by the GPU renderer only (Enhanced with HD text): 3D boxes as one
 * quad each in gl_frame, 2D lines as label cells of HD text's atlas. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "cpu.h"
#include "nds.h"
#include "text_hd.h"
#include "text_hd_glyphs.h"
#include "langpack.h"
#include "pics.h"
#include "journal.h"
#include "talk.h"
#define STB_TRUETYPE_IMPLEMENTATION
#define STBTT_STATIC
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#include "stb_truetype.h"
#pragma GCC diagnostic pop

#define MSG_PAGE 0x02107828u        /* -> the page being typed: its text, filled in (control codes: byte, 0xFF) */
#define POLY_LIST_MAX 4096          /* at least gpu3d.c's POLY_MAX */


/* ---------------------------------------------------------------- the file */
typedef struct { const char* en; const char* tr; char* anchor; } Page;   /* one page of an entry; anchor: its longest literal (normalized) */
typedef struct { char* key; const char* tr; int piece; } Line;            /* a line by its letters ('#': a number); piece: a line of an entry, not all of it */
typedef struct { char* en; const char* tr; } Name;                         /* a name (lower case) */
static Page* g_page; static int g_npage;
static Line* g_line; static int g_nline;
static Name* g_name; static int g_nname;
static int g_on = -1, g_log;
static stbtt_fontinfo g_font; static unsigned char* g_font_data;

/* DQIX_LANGMISS=path: each text shown that the file has no line for (a menu unit, a page), once, appended to
 * path: what's left to translate, from playing (docs/language-files.md) */
static void missed(const char* kind, const char* t, int n) {
    static FILE* f; static int tried; static uint32_t seen[4096]; static int nseen;
    if (!tried) { tried = 1; const char* p = getenv("DQIX_LANGMISS"); if (p) f = fopen(p, "a"); }
    if (!f) return;
    uint32_t h = 2166136261u; for (int i = 0; i < n; i++) h = (h ^ (uint8_t)t[i]) * 16777619u;
    for (int i = 0; i < nseen; i++) if (seen[i] == h) return;
    if (nseen == 4096) return;                              /* (enough for one session's log) */
    seen[nseen++] = h;
    fprintf(f, "%s\t", kind);
    for (int i = 0; i < n; i++) { if (t[i] == 10) fputs("\\n", f); else if (t[i] != '\t') fputc(t[i], f); }
    fputc('\n', f); fflush(f);
}
static int up(int c) { return c >= 'A' && c <= 'Z'; }
static int lowc(int c) { return up(c) ? c + 32 : c; }
static int alnum(int c) { return (c >= 'a' && c <= 'z') || up(c) || (c >= '0' && c <= '9'); }

/* What a tag in English text is: shown as it is (the font's own letters: <,> <1> <'e>), nothing
 * on screen (layout, sounds, <Cap>), or a value the game fills in (a name, a number). */
enum { TAG_LIT, TAG_EMPTY, TAG_VALUE };
static int tag_kind(const char* s, int n) {          /* s: the tag's inside, n bytes */
    if (n >= 4 && (!strncmp(s, "val_", 4) || !strncmp(s, "str_", 4))) return TAG_VALUE;
    int caps = 0; for (int i = 0; i < n; i++) caps += up(s[i]);
    if (!caps || (n <= 2 && strncmp(s, "NO", (size_t)n))) return TAG_LIT;
    static const char* const EMPTY[] = { "Cap", "END", "ADD", "N_TURN", "R_TURN", "END_R_TURN", "TURN", "TURN_P", "YESNO", "YES", "NO",
        "PAD_WAIT", "PAD_WAIT_NOCUR", "CLOSE", "UKE", "YAME", "UKEYAME", "CEN", "CEN_ON", "WIN_ON", "WIN_OFF", "EXC", "INN", "SHOP",
        "CHURCH", "SHAKE", NULL };
    static const char* const EMPTY_PRE[] = { "AUTO", "ME_", "SE_", "LINE", "XY", "XR", "/XR", "W=", "SIZE", "N=", "/N", "WAIT", "QUEST",
        "/QUEST", "PLTT", "JP_", "LB_", "SELECT_", "ALL_RECOVER", NULL };
    for (int i = 0; EMPTY[i]; i++) if ((int)strlen(EMPTY[i]) == n && !strncmp(s, EMPTY[i], (size_t)n)) return TAG_EMPTY;
    for (int i = 0; EMPTY_PRE[i]; i++) if (!strncmp(s, EMPTY_PRE[i], strlen(EMPTY_PRE[i]))) return TAG_EMPTY;
    return TAG_VALUE;
}

/* The letters of English text, lower case, '#' for a number the game fills in (lines' keys) */
static int letters_key(const char* s, int n, char* out, int cap) {
    int k = 0;
    for (int i = 0; i < n && k < cap - 1; i++) {
        if (s[i] == '<') {
            const char* e = memchr(s + i, '>', (size_t)(n - i)); if (!e) break;
            int tl = (int)(e - s - i - 1);
            if ((tl >= 4 && !strncmp(s + i + 1, "val_", 4)) || (tl >= 3 && !strncmp(s + i + 1, "NUM", 3))) out[k++] = '#';
            i = (int)(e - s); continue;
        }
        if (s[i] == '\\' && i + 1 < n && s[i + 1] == 'n') { i++; continue; }
        if (alnum((unsigned char)s[i])) out[k++] = (char)lowc((unsigned char)s[i]);
    }
    out[k] = 0;
    return k;
}
/* Has a value tag other than a number (a name: a line can't be looked up by its letters) */
static int has_names(const char* s, int n) {
    for (int i = 0; i < n; i++) if (s[i] == '<') {
        const char* e = memchr(s + i, '>', (size_t)(n - i)); if (!e) return 1;
        int tl = (int)(e - s - i - 1);
        if (tag_kind(s + i + 1, tl) == TAG_VALUE && strncmp(s + i + 1, "val_", 4) && strncmp(s + i + 1, "NUM", 3)) return 1;
        i = (int)(e - s);
    }
    return 0;
}

static int cmp_line(const void* a, const void* b) {
    int c = strcmp(((const Line*)a)->key, ((const Line*)b)->key);
    return c ? c : strcmp(((const Line*)a)->tr, ((const Line*)b)->tr);
}
static int cmp_name(const void* a, const void* b) { return strcmp(((const Name*)a)->en, ((const Name*)b)->en); }

static char* dup(const char* s, int n) { char* d = malloc((size_t)n + 1); memcpy(d, s, (size_t)n); d[n] = 0; return d; }
/* the n-th of the parts of s separated by sep (NULL: fewer) */
static const char* part(const char* s, const char* sep, int i, int* len) {
    size_t sl = strlen(sep);
    for (int k = 0; ; k++) {
        const char* e = strstr(s, sep);
        if (k == i) { *len = e ? (int)(e - s) : (int)strlen(s); return s; }
        if (!e) return NULL;
        s = e + sl;
    }
}
static int count(const char* s, const char* sep) { int n = 1; for (const char* p = s; (p = strstr(p, sep)); p += strlen(sep)) n++; return n; }

static void add_line(const char* en, int el, const char* tr, int trl, int piece) {
    char key[512];
    if (has_names(en, el) || letters_key(en, el, key, sizeof key) < 2) return;
    static int cap; if (g_nline == cap) { cap = cap ? cap * 2 : 4096; g_line = realloc(g_line, sizeof *g_line * (size_t)cap); }
    g_line[g_nline].key = dup(key, (int)strlen(key)); g_line[g_nline].tr = dup(tr, trl); g_line[g_nline].piece = piece; g_nline++;
}

/* Lines with names in them: '*' in the key for a name (any letters), '#' for a number; ws: 1 where the key
 * starts a word; tag: the English's names' tags, in order; lit: the key's longest run of letters (a row
 * without it can't match) */
typedef struct { char* key; char* ws; const char* tr; char* lit; char tag[4][24]; int ntag; } WLine;
static WLine* g_wline; static int g_nwline;
static void add_wline(const char* en, const char* tr) {
    char key[256], ws[256], tag[4][24]; int k = 0, lits = 0, nt = 0, n = (int)strlen(en), word = 1;
    for (int i = 0; i < n && k < 255; i++) {
        if (en[i] == ' ') { word = 1; continue; }
        ws[k] = (char)word;
        if (en[i] == '<') {
            const char* e = strchr(en + i, '>'); if (!e) return;
            int tl = (int)(e - en - i - 1); const char* t = en + i + 1;
            if (!strncmp(t, "IF_", 3)) return;                            /* (choices: pages only) */
            if ((tl >= 4 && !strncmp(t, "val_", 4)) || (tl >= 3 && !strncmp(t, "NUM", 3))) { key[k++] = '#'; word = 0; }
            else if (tag_kind(t, tl) == TAG_VALUE) {
                if (nt == 4 || (k && key[k - 1] == '*')) return;          /* (two names together: no telling where one ends) */
                key[k++] = '*'; snprintf(tag[nt++], sizeof tag[0], "%.*s", tl, t); word = 0;
            }
            i = (int)(e - en); continue;
        }
        if (alnum((unsigned char)en[i])) { key[k++] = (char)lowc((unsigned char)en[i]); lits++; word = 0; }
    }
    key[k] = 0;
    if (lits < 6 || !nt) return;
    int bs = 0, bl = 0;
    for (int i = 0; i < k; ) { int j = i; while (j < k && key[j] != '*' && key[j] != '#') j++; if (j - i > bl) { bl = j - i; bs = i; } i = j + 1; }
    static int cap; if (g_nwline == cap) { cap = cap ? cap * 2 : 1024; g_wline = realloc(g_wline, sizeof *g_wline * (size_t)cap); }
    WLine* w = &g_wline[g_nwline++];
    w->key = dup(key, k); w->ws = dup(ws, k); w->tr = dup(tr, (int)strlen(tr)); w->lit = dup(key + bs, bl); w->ntag = nt;
    memcpy(w->tag, tag, sizeof tag);
}

/* tags with a value inside (<ST=<val_10>,1>, <PLTT=<val_1>>): layout and colour, nothing shown; left out */
static void strip_nested(char* s) {
    char* o = s;
    for (char* p = s; *p; ) {
        if (*p == '<') { char* e = strchr(p + 1, '>'); char* in = strchr(p + 1, '<');
            if (e && in && in < e) { char* e2 = strchr(e + 1, '>'); if (e2) { p = e2 + 1; continue; } } }
        *o++ = *p++;
    }
    *o = 0;
}

/* s with <PAGE> where the game starts a page: at <PAGE>, and at a question's <YESNO> (<NOYES>: No first) and
 * its answers' <YES> and <NO>, since the game types the question alone, then the answer picked from its start */
static char* choice_pages(const char* s) {
    static const char* const ENDS[] = { "<YESNO>", "<NOYES>", "<YES>", "<NO>", NULL };
    size_t n = strlen(s), o = 0; char* d = malloc(n * 2 + 1);      /* (<NO> to <PAGE>: longer) */
    for (size_t i = 0; i < n; ) {
        int k = 0; while (ENDS[k] && strncmp(s + i, ENDS[k], strlen(ENDS[k]))) k++;
        if (ENDS[k]) { memcpy(d + o, "<PAGE>", 6); o += 6; i += strlen(ENDS[k]); }
        else d[o++] = s[i++];
    }
    d[o] = 0;
    return d;
}

static char* anchor_of(const char* en);
static void add_entry(const char* en, const char* tr) {
    /* its pages; a translation with other choices than the English's: split at <PAGE> only */
    char* pe = choice_pages(en); char* pt = choice_pages(tr);
    if (count(pe, "<PAGE>") != count(pt, "<PAGE>")) { free(pe); free(pt); pe = dup(en, (int)strlen(en)); pt = dup(tr, (int)strlen(tr)); }
    int np = count(pe, "<PAGE>");
    if (np == count(pt, "<PAGE>")) for (int i = 0; i < np; i++) {
        int el, tl; const char* e = part(pe, "<PAGE>", i, &el); const char* t = part(pt, "<PAGE>", i, &tl);
        if (!el) continue;
        static int cap; if (g_npage == cap) { cap = cap ? cap * 2 : 4096; g_page = realloc(g_page, sizeof *g_page * (size_t)cap); }
        g_page[g_npage].en = dup(e, el); g_page[g_npage].tr = dup(t, tl);
        g_page[g_npage].anchor = anchor_of(g_page[g_npage].en);
        g_npage++;
    }
    free(pe); free(pt);
    /* lines: each line of a menu's items (English and translation with as many), or the whole text */
    int nl = count(en, "\\n"), names = has_names(en, (int)strlen(en));
    if (strstr(en, "<PAGE>")) return;
    if (nl > 1 && !names && nl == count(tr, "\\n")) for (int i = 0; i < nl; i++) {   /* (a sentence with a name: its lines don't pair up) */
        int el, tl; const char* e = part(en, "\\n", i, &el); const char* t = part(tr, "\\n", i, &tl);
        add_line(e, el, t, tl, 1);
    }
    if (strstr(en, "<XY=")) {                       /* text put in places (<XY=x,y>): each place's text is a line on screen */
        int ne = count(en, "<XY="), nt = count(tr, "<XY=");
        for (int i = ne == nt ? 0 : 1; i < ne && i < nt; i++) {
            if (ne != nt && i > 1) break;                                /* (not as many places: the first only, "MP Required:") */
            int el, tl; const char* e = part(en, "<XY=", i, &el); const char* t = part(tr, "<XY=", i, &tl);
            const char* ee = i ? memchr(e, '>', (size_t)el) : e - 1; const char* te = i ? memchr(t, '>', (size_t)tl) : t - 1;   /* (before the first: no place) */
            if (ee && te) add_line(ee + 1, el - (int)(ee + 1 - e), te + 1, tl - (int)(te + 1 - t), 1);
        }
    }
    add_line(en, (int)strlen(en), tr, (int)strlen(tr), 0);       /* (the whole: text the game wraps itself) */
    if (names && !strchr(en, '\\') && strlen(en) < 120) add_wline(en, tr);   /* a short line with a name ("Adenine the Herbalist's battle records.") */
    /* names: short text with nothing filled in (monsters, items, spells): a value the game puts in a sentence */
    if (!strchr(en, '\\') && !has_names(en, (int)strlen(en)) && strlen(en) < 40 && !strstr(en, "val_")) {
        static int cap; if (g_nname == cap) { cap = cap ? cap * 2 : 4096; g_name = realloc(g_name, sizeof *g_name * (size_t)cap); }
        char k[64]; int kl = 0; for (const char* p = en; *p && kl < 63; p++) k[kl++] = (char)lowc((unsigned char)*p);
        g_name[g_nname].en = dup(k, kl); g_name[g_nname].tr = dup(tr, (int)strlen(tr)); g_nname++;
    }
}

/* The file's pictures (pics.h): after a line "#pictures", the rest of the file is their data in base64
 * (docs/language-files.md). The text ends there. */
static void load_pictures(char* buf) {
    char* p = buf;
    while ((p = strstr(p, "\n#pictures")) && p[10] != '\n' && !(p[10] == '\r' && p[11] == '\n')) p++;   /* (the whole line) */
    if (!p) return;
    *p = 0;
    char* s = p + 11;
    size_t cap = strlen(s) / 4 * 3 + 3, n = 0; uint32_t acc = 0; int bits = 0;
    uint8_t* out = malloc(cap);
    if (!out) return;
    for (const unsigned char* c = (const unsigned char*)s; *c && *c != '='; c++) {
        int v = *c >= 'A' && *c <= 'Z' ? *c - 'A' : *c >= 'a' && *c <= 'z' ? *c - 'a' + 26 : *c >= '0' && *c <= '9' ? *c - '0' + 52
              : *c == '+' ? 62 : *c == '/' ? 63 : -1;
        if (v < 0) continue;                                   /* (line ends) */
        acc = acc << 6 | (uint32_t)v; bits += 6;
        if (bits >= 8) { bits -= 8; if (n < cap) out[n++] = (uint8_t)(acc >> bits); }
    }
    if (!pics_load(out, n)) fprintf(stderr, "language file: its pictures aren't readable\n");
    else if (g_log) fprintf(stderr, "language file: pictures (%zu bytes)\n", n);
    free(out);
}

static void load(void) {
    const char* path = getenv("DQIX_LANGPACK");
    g_on = 0; g_log = getenv("DQIX_LANGLOG") ? atoi(getenv("DQIX_LANGLOG")) : 0;
    if (!path) return;
    FILE* f = fopen(path, "rb");
    if (!f) { fprintf(stderr, "language file: can't read %s\n", path); return; }
    fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
    if (n <= 0 || n > (64l << 20)) { fprintf(stderr, "language file: %s is empty or too big\n", path); fclose(f); return; }
    char* buf = malloc((size_t)n + 1);
    if (!buf) { fclose(f); return; }
    if (fread(buf, 1, (size_t)n, f) != (size_t)n) n = 0;
    fclose(f); buf[n] = 0;
    if (!strncmp(buf, "\xEF\xBB\xBF", 3)) memmove(buf, buf + 3, (size_t)n - 2);   /* (a byte order mark) */
    if (strncmp(buf, "#dqix-language 1", 16)) { fprintf(stderr, "language file: %s isn't one (no #dqix-language 1)\n", path); free(buf); return; }
    load_pictures(buf);
    for (char* line = buf; line && *line; ) {
        char* nl = strchr(line, '\n'); if (nl) *nl = 0;
        if (nl && nl > line && nl[-1] == '\r') nl[-1] = 0;
        if (*line != '#') {
            char* t1 = strchr(line, '\t');
            if (t1) { *t1 = 0; char* tr = t1 + 1; char* t2 = strchr(tr, '\t'); if (t2) *t2 = 0;
                strip_nested(line); strip_nested(tr);
                if (*line && *tr) add_entry(line, tr); }
        }
        line = nl ? nl + 1 : NULL;
    }
    free(buf);
    qsort(g_line, (size_t)g_nline, sizeof *g_line, cmp_line);
    {   /* a line in several entries with different translations: the most common one (each town's "Leave"), a whole
         * entry's before a line of one ("Angel Falls", not the hint's last line "...north-east of\nAngel Falls.") */
        int o = 0;                                               /* (sorted by key, then translation: equal ones are runs) */
        for (int a = 0; a < g_nline; ) {
            int b = a + 1; while (b < g_nline && !strcmp(g_line[b].key, g_line[a].key)) b++;
            int best = a, bn = 0, whole = 0; for (int i = a; i < b; i++) whole |= !g_line[i].piece;
            for (int i = a; i < b; ) { int j = i + 1, c = 0; while (j < b && !strcmp(g_line[j].tr, g_line[i].tr)) j++;
                for (int q = i; q < j; q++) c += !whole || !g_line[q].piece;
                if (c > bn) { bn = c; best = i; } i = j; }
            Line keep = g_line[best];
            for (int i = a; i < b; i++) if (i != best) { free(g_line[i].key); free((void*)g_line[i].tr); }
            g_line[o++] = keep;
            a = b;
        }
        g_nline = o;
    }
    qsort(g_name, (size_t)g_nname, sizeof *g_name, cmp_name);
    const char* fp = getenv("DQIX_LANGFONT");
    const char* tries[] = { fp, "/fonts/main.ttf", "fonts/main.ttf" };
    for (int i = 0; i < 3 && !g_font_data; i++) {
        if (!tries[i] || !(f = fopen(tries[i], "rb"))) continue;
        fseek(f, 0, SEEK_END); long sz = ftell(f); fseek(f, 0, SEEK_SET);
        g_font_data = sz >= 12 && sz < (32l << 20) ? malloc((size_t)sz) : NULL;
        int off = -1;
        if (g_font_data && fread(g_font_data, 1, (size_t)sz, f) == (size_t)sz) off = stbtt_GetFontOffsetForIndex(g_font_data, 0);
        if (off < 0 || !stbtt_InitFont(&g_font, g_font_data, off)) { free(g_font_data); g_font_data = NULL; }
        fclose(f);
    }
    if (!g_font_data) { fprintf(stderr, "language file: no font\n"); return; }
    g_on = g_npage > 0 || g_nline > 0;
    fprintf(stderr, "language file: %d pages, %d lines (%d with names), %d names\n", g_npage, g_nline, g_nwline, g_nname);
}
int lang_on(void) { if (g_on < 0) load(); return g_on; }

/* ---------------------------------------------------------------- matching a page with a template
 * An English page compiles to tokens: literal text, a value (any text, as
 * short as it can be), or a choice (<IF_x>a<ELSE_x>b<ENDIF_x>: the game
 * shows one branch). The page matches when the tokens cover it exactly. */
enum { T_END, T_LIT, T_ANY, T_GRP, T_JMP };
typedef struct { uint8_t k; int16_t next; uint16_t off, len; int16_t nalt; int16_t alt[6]; char name[28]; } Tok;
#define TOK_MAX 256
static Tok g_t[TOK_MAX]; static int g_nt; static char g_lit[4096]; static int g_nlit;

/* the condition's family: "IF_ACTOR_M" -> "IF_ACTOR_" (siblings <IF_ACTOR_F>...); "" when it has none */
static void family(const char* name, char* out) {
    const char* last = strrchr(name, '_'); const char* first = strchr(name, '_');
    if (!last || last == first) { out[0] = 0; return; }
    int n = (int)(last - name) + 1; if (n > 27) n = 27; memcpy(out, name, (size_t)n); out[n] = 0;
}
static int new_tok(int k) { if (g_nt >= TOK_MAX - 1) return -1; memset(&g_t[g_nt], 0, sizeof g_t[0]); g_t[g_nt].k = (uint8_t)k; g_t[g_nt].next = (int16_t)(g_nt + 1); return g_nt++; }
static int g_sp;                                    /* the matched text so far ends with a space (or is empty) */
static void lit(const char* s, int n) {          /* adds literal text (normalized), joined to the last literal */
    for (int i = 0; i < n; i++) {
        int c = (unsigned char)s[i];
        if (c == '\\' && i + 1 < n && s[i + 1] == 'n') { i++; c = ' '; }
        if (c == '\n' || c == '\t' || c == '\r') c = ' ';
        if (c == ' ' && g_sp) continue;
        Tok* t = g_nt ? &g_t[g_nt - 1] : NULL;
        if (!t || t->k != T_LIT) { int k = new_tok(T_LIT); if (k < 0) return; t = &g_t[k]; t->off = (uint16_t)g_nlit; }
        if (g_nlit < (int)sizeof g_lit - 1) { g_lit[g_nlit++] = (char)lowc(c); t->len++; }
        g_sp = c == ' ';
    }
}
/* English text -> g_t (a choice's branches each end with a T_JMP to after it). 0: too long */
static int compile(const char* s) {
    g_nt = 0; g_nlit = 0; g_sp = 1;
    int grp[8], jmp[8][8], njmp[8], depth = 0;       /* open choices, the jumps that end their branches */
    char fam[8][28];
    for (int i = 0; s[i]; ) {
        if (s[i] != '<') { int j = i; while (s[j] && s[j] != '<') j++; lit(s + i, j - i); i = j; continue; }
        const char* e = strchr(s + i, '>'); if (!e) { lit(s + i, (int)strlen(s + i)); break; }
        int tl = (int)(e - s - i - 1); const char* tag = s + i + 1;
        char name[28]; int nn = 0; while (nn < tl && nn < 27 && tag[nn] != ' ') { name[nn] = tag[nn]; nn++; } name[nn] = 0;
        int is_if = !strncmp(name, "IF_", 3), is_else = !strncmp(name, "ELSE_", 5), is_end = !strncmp(name, "ENDIF_", 6);
        char f[28]; family(name, f);
        i = (int)(e - s) + 1;
        if (is_if && (!depth || !f[0] || strcmp(f, fam[depth - 1]))) {             /* a new choice */
            int g = new_tok(T_GRP); if (g < 0 || depth == 8) return 0;
            snprintf(g_t[g].name, sizeof g_t[g].name, "%s", name + 3);
            grp[depth] = g; njmp[depth] = 0; snprintf(fam[depth], 28, "%s", f); depth++;
            g_t[g].alt[g_t[g].nalt++] = (int16_t)g_nt;
            continue;
        }
        if (depth && (is_if || is_else || is_end)) {                                  /* a branch ends */
            int d = depth - 1, g = grp[d];
            int j = new_tok(T_JMP); if (j < 0 || njmp[d] == 8) return 0;
            jmp[d][njmp[d]++] = j;
            if (!is_end) { if (g_t[g].nalt < 6) g_t[g].alt[g_t[g].nalt++] = (int16_t)g_nt; g_sp = 0; continue; }
            if (g_t[g].nalt == 1) {                                                     /* no ELSE: the other branch is nothing */
                int k = new_tok(T_JMP); if (k < 0 || njmp[d] == 8) return 0;
                jmp[d][njmp[d]++] = k; g_t[g].alt[g_t[g].nalt++] = (int16_t)k;
            }
            for (int q = 0; q < njmp[d]; q++) g_t[jmp[d][q]].next = (int16_t)g_nt;
            g_t[g].next = (int16_t)g_nt; depth--; g_sp = 0;
            continue;
        }
        int kind = tag_kind(tag, tl);
        if (kind == TAG_LIT) lit(s + i - tl - 2, tl + 2);
        else if (kind == TAG_VALUE) { int a2 = new_tok(T_ANY); if (a2 < 0) return 0; snprintf(g_t[a2].name, sizeof g_t[a2].name, "%s", name); g_sp = 0; }
    }
    while (depth) { int d = --depth; for (int q = 0; q < njmp[d]; q++) g_t[jmp[d][q]].next = (int16_t)g_nt; g_t[grp[d]].next = (int16_t)g_nt; }
    if (g_nt && g_t[g_nt - 1].k == T_LIT) while (g_t[g_nt - 1].len && g_lit[g_t[g_nt - 1].off + g_t[g_nt - 1].len - 1] == ' ') g_t[g_nt - 1].len--;
    return new_tok(T_END) >= 0;
}

/* A page's anchor: the longest literal every match of it has (outside choices), lower case; the page is
 * only tried when the anchor shows. NULL: none of 3 letters or more (always tried). */
static char* anchor_of(const char* en) {
    if (!compile(en)) return NULL;
    int best = -1, guard = 0;
    for (int t = 0; t >= 0 && t < g_nt && g_t[t].k != T_END && guard++ < TOK_MAX; t = g_t[t].next)
        if (g_t[t].k == T_LIT && g_t[t].len >= 3 && (best < 0 || g_t[t].len > g_t[best].len)) best = t;
    return best < 0 ? NULL : dup(g_lit + g_t[best].off, g_t[best].len > 40 ? 40 : g_t[best].len);
}

static const char* g_p; static int g_pl; static long g_steps;
static int16_t g_cs[TOK_MAX], g_cl[TOK_MAX], g_br[TOK_MAX];
static int m(int t, int pos) {
    if (++g_steps > 100000) return 0;
    const Tok* k = &g_t[t];
    switch (k->k) {
    case T_END: return pos == g_pl;
    case T_LIT: return pos + k->len <= g_pl && !memcmp(g_p + pos, g_lit + k->off, k->len) && m(k->next, pos + k->len);
    case T_JMP: return m(k->next, pos);
    case T_ANY:
        for (int e = pos; e <= g_pl; e++) {
            if (e >= pos + 2 && g_p[e - 1] == ' ' && strchr(".!?", g_p[e - 2])) break;   /* (a value never runs over a sentence's end) */
            const Tok* n = &g_t[k->next];
            if (n->k == T_LIT && (e + n->len > g_pl || memcmp(g_p + e, g_lit + n->off, n->len))) continue;   /* (quick: the next literal must start here) */
            g_cs[t] = (int16_t)pos; g_cl[t] = (int16_t)(e - pos);
            if (m(k->next, e)) return 1;
        }
        return 0;
    case T_GRP:
        for (int a = 0; a < k->nalt; a++) { g_br[t] = (int16_t)a; if (m(k->alt[a], pos)) return 1; }
        return 0;
    }
    return 0;
}
/* the literal letters on the matched path (how sure the match is) */
static int path_score(void) {
    int s = 0, t = 0, guard = 0;
    while (t >= 0 && t < g_nt && g_t[t].k != T_END && guard++ < 4 * TOK_MAX) {
        const Tok* k = &g_t[t];
        if (k->k == T_LIT) s += k->len;
        t = k->k == T_GRP ? k->alt[g_br[t]] : k->next;
    }
    return s;
}

/* ---------------------------------------------------------------- the current page and its translation */
typedef struct { char name[28]; char val[96]; } Cap;
typedef struct {
    uint32_t hash; int len;
    char raw[2048]; int rawl;          /* the page as the game has it (normalized, case kept), without the speaker */
    char key[1024]; int keyl;          /* its letters */
    char spk[64]; int spkl;            /* the speaker's letters ("//Erinn//") */
    const Page* pg;                    /* what it matched (NULL: none) */
    Cap cap[16]; int ncap;
    struct { char key[28]; int br; } choice[8]; int nchoice;
    uint32_t tr[1024]; int trl;        /* the translation: code points, 10 = new line */
    uint32_t tspk[32]; int tspkl;      /* the speaker's */
} Cur;
static Cur g_cur, g_prev;              /* (the previous page: still on screen while the game has the next one ready) */

static int utf8(const char** s) {
    const unsigned char* p = (const unsigned char*)*s; int c = *p++;
    if (c >= 0xF0 && p[0] && p[1] && p[2]) { c = ((c & 7) << 18) | ((p[0] & 63) << 12) | ((p[1] & 63) << 6) | (p[2] & 63); p += 3; }
    else if (c >= 0xE0 && p[0] && p[1]) { c = ((c & 15) << 12) | ((p[0] & 63) << 6) | (p[1] & 63); p += 2; }
    else if (c >= 0xC0 && p[0]) { c = ((c & 31) << 6) | (p[0] & 63); p += 1; }
    *s = (const char*)p; return c;
}
/* the font's own letters in English text, as Unicode */
static int glyph_tag(const char* t, int n) {
    static const struct { const char* s; int cp; } G[] = {
        { ",", ',' }, { "1", 0x2019 }, { "6", 0x2018 }, { "9", 0x2019 }, { "66", 0x201C }, { "99", 0x201D }, { "-", '-' },
        { "~n", 0xF1 }, { "~N", 0xD1 }, { "'e", 0xE9 }, { "`e", 0xE8 }, { "^e", 0xEA }, { "'a", 0xE1 }, { "`a", 0xE0 },
        { "'o", 0xF3 }, { "'i", 0xED }, { "'u", 0xFA }, { ":u", 0xFC }, { ":o", 0xF6 }, { ":a", 0xE4 }, { "c,", 0xE7 }, { NULL, 0 } };
    for (int i = 0; G[i].s; i++) if ((int)strlen(G[i].s) == n && !strncmp(G[i].s, t, (size_t)n)) return G[i].cp;
    return 0;
}
static void put_text(uint32_t* out, int* n, int cap, const char* s, int len) {   /* game text (ASCII, its glyph tags) as code points */
    for (int i = 0; i < len && *n < cap; i++) {
        if (s[i] == '<') { const char* e = memchr(s + i, '>', (size_t)(len - i));
            if (e) { int g = glyph_tag(s + i + 1, (int)(e - s - i - 1)); if (g) out[(*n)++] = (uint32_t)g; i = (int)(e - s); continue; } }
        out[(*n)++] = (unsigned char)s[i];
    }
}

/* a value's role: "INDEF_ART_SGL_M_NAME" -> "M_NAME" (the translation names it its own way) */
static const char* role(const char* n) {
    static const char* const PRE[] = { "Cap", "DEF_ART_", "INDEF_ART_", "SGL_", "PLR_", NULL };
    for (int again = 1; again; ) { again = 0; for (int i = 0; PRE[i]; i++) if (!strncmp(n, PRE[i], strlen(PRE[i]))) { n += strlen(PRE[i]); again = 1; } }
    return n;
}
/* a name in the file (as the game shows it, its article left out), or NULL */
static const char* name_tr(const char* v) {
    static const char* const ART[] = { "a ", "an ", "the ", "some ", NULL };
    char k[96]; int n = 0; for (const char* p = v; *p && n < 95; p++) k[n++] = (char)lowc((unsigned char)*p); k[n] = 0;
    const char* s = k; for (int i = 0; ART[i]; i++) if (!strncmp(s, ART[i], strlen(ART[i]))) { s += strlen(ART[i]); break; }
    int lo = 0, hi = g_nname - 1;
    while (lo <= hi) { int mid = (lo + hi) / 2, c = strcmp(g_name[mid].en, s); if (!c) return g_name[mid].tr; if (c < 0) lo = mid + 1; else hi = mid - 1; }
    return NULL;
}
/* the English value a translation's tag names: same role ("TARGET" for "DEF_ART_TARGET"), or one ending
 * with it; -1: none. tags: the English's, n of them. */
static int tag_index(const char* tag, const char (*tags)[28], int n) {
    const char* r = role(tag); size_t rl = strlen(r);
    for (int i = 0; i < n; i++) if (!strcmp(role(tags[i]), r)) return i;
    for (int i = 0; i < n; i++) { const char* c = role(tags[i]); size_t cl = strlen(c); if (cl > rl && !strcmp(c + cl - rl, r)) return i; }
    return -1;
}
/* A translation's value tags that name none of the English's (Japanese <str_1> where the English has
 * <DEF_ART_ACTOR>) take the English values the translation names nowhere, in order. spare[i]: the English
 * value the translation's i-th value tag takes (-1: its own, or none). */
static void spare_values(const char* tr, const char (*tags)[28], int n, int* spare, int nspare) {
    int named[16] = { 0 }, which[32], nv = 0;
    for (const char* s = tr; (s = strchr(s, '<')) && nv < 32; s++) {
        const char* e = strchr(s, '>'); if (!e) break;
        char name[28]; int nn = 0; for (const char* p = s + 1; p < e && *p != ' ' && nn < 27; p++) name[nn++] = *p; name[nn] = 0;
        if (tag_kind(s + 1, (int)(e - s - 1)) != TAG_VALUE || !strncmp(name, "val_", 4) || !strncmp(name, "NUM", 3) || !strncmp(name, "IF_", 3)
            || !strncmp(name, "ELSE_", 5) || !strncmp(name, "ENDIF_", 6)) continue;
        const char* r = role(name);
        int i = tag_index(name, tags, n); which[nv++] = i < 0 && (!strcmp(r, "HERO") || !strcmp(r, "LEADER")) ? -2 : i;   /* (the Hero's name: cap_val) */
        if (i >= 0 && i < 16) named[i] = 1;
    }
    for (int v = 0, next = 0; v < nspare; v++) {
        spare[v] = -1;
        if (v >= nv || which[v] != -1) continue;
        while (next < n && next < 16 && (named[next] || !strncmp(tags[next], "val_", 4) || !strncmp(tags[next], "NUM", 3))) next++;
        if (next < n && next < 16) spare[v] = next++;
    }
}
#include "ghost.h"
#include "upstream_globals.h"
static const char (*cur_tags(void))[28] {
    static char t[16][28]; for (int i = 0; i < g_cur.ncap; i++) memcpy(t[i], g_cur.cap[i].name, 28); return (const char (*)[28])t;
}
/* the Hero's name (its letters, any case: "Liquid" stays a name, not the slime) */
static int is_hero(const char* v, int n) {
    static GhostHero h;
    if (!ghost_read_hero(&h) || !h.name[0]) return 0;
    int k = 0;
    for (const char* a = h.name; *a; a++) { if (!alnum((unsigned char)*a)) continue; if (k >= n || lowc((unsigned char)*a) != lowc((unsigned char)v[k])) return 0; k++; }
    return k == n;
}
static const char* cap_val(const char* tag, int spare) {
    const char* r = role(tag);
    int i = tag_index(tag, cur_tags(), g_cur.ncap);
    if (i >= 0) return g_cur.cap[i].val;
    if (spare >= 0) return g_cur.cap[spare].val;                  /* (not the Hero's: spare_values) */
    int named = !strcmp(r, "HERO") || !strcmp(r, "LEADER") || !strncmp(r, "str_", 4);
    if (named) {     /* a name in the translation the English page doesn't have (Japanese names the leader more often): the Hero's */
        int any_str = 0; for (int k = 0; k < g_cur.ncap; k++) any_str |= !strncmp(g_cur.cap[k].name, "str_", 4);
        static GhostHero h;
        if ((strncmp(r, "str_", 4) || !any_str) && ghost_read_hero(&h) && h.name[0]) return h.name;
    }
    return NULL;
}
static int choice_of(const char* name) {           /* the branch the English took for this condition (0: unknown) */
    for (int i = 0; i < g_cur.nchoice; i++) if (!strcmp(g_cur.choice[i].key, name)) return g_cur.choice[i].br;
    for (int i = 0; i < g_cur.nchoice; i++) if (strstr(g_cur.choice[i].key, "MALE") && strstr(name, "MALE")) return g_cur.choice[i].br;
    return 0;
}
/* the translation with the values filled in: g_cur.tr, and its speaker g_cur.tspk */
static void fill(const char* s, uint32_t* out, int* n, int cap, uint32_t* spk, int* spkl) {
    *n = 0; *spkl = 0;
    int want[8], at[8], depth = 0, nv = 0, spare[32]; char fam[8][28];
    while (*s == '<') { const char* e = strchr(s, '>'); if (!e || tag_kind(s + 1, (int)(e - s - 1)) != TAG_EMPTY) break; s = e + 1; }   /* (<N_TURN>...) */
    if (s[0] == '/' && s[1] == '/') {               /* //speaker// */
        const char* e = strstr(s + 2, "//");
        if (e) { const char* p = s + 2; while (p < e && *spkl < 32) spk[(*spkl)++] = (uint32_t)utf8(&p); s = e + 2; while (*s == ' ') s++; }
    }
    spare_values(s, cur_tags(), g_cur.ncap, spare, 32);
    while (*s && *n < cap) {
        int shown = 1; for (int d = 0; d < depth; d++) if (want[d] != at[d]) shown = 0;
        if (s[0] == '\\' && s[1] == 'n') { if (shown) out[(*n)++] = 10; s += 2; continue; }
        if (*s == '<') {
            const char* e = strchr(s, '>'); if (!e) break;
            char name[28]; int nn = 0; for (const char* p = s + 1; p < e && *p != ' ' && nn < 27; p++) name[nn++] = *p; name[nn] = 0;
            char f[28]; family(name, f);
            int is_if = !strncmp(name, "IF_", 3), is_else = !strncmp(name, "ELSE_", 5), is_end = !strncmp(name, "ENDIF_", 6);
            if (is_if && (!depth || !f[0] || strcmp(f, fam[depth - 1]))) { if (depth < 8) { want[depth] = choice_of(name + 3); at[depth] = 0; snprintf(fam[depth], 28, "%s", f); depth++; } }
            else if (depth && (is_if || is_else)) at[depth - 1]++;
            else if (depth && is_end) depth--;
            else if (!is_if && !is_else && !is_end && tag_kind(s + 1, (int)(e - s - 1)) == TAG_VALUE) {
                int vi = !strncmp(name, "val_", 4) || !strncmp(name, "NUM", 3) ? -1 : nv++;     /* (counted as spare_values does) */
                const char* v = shown ? cap_val(name, vi >= 0 && vi < 32 ? spare[vi] : -1) : NULL;
                if (v) { const char* t = is_hero(v, (int)strlen(v)) ? NULL : name_tr(v); if (t) while (*t && *n < cap) out[(*n)++] = (uint32_t)utf8(&t); else put_text(out, n, cap, v, (int)strlen(v)); }
            }
            s = e + 1; continue;
        }
        int c = utf8(&s);
        if (shown) out[(*n)++] = (uint32_t)c;
    }
    while (*n && (out[0] == 10)) { memmove(out, out + 1, sizeof *out * (size_t)--(*n)); }
}

/* the template that matches low (len bytes, the text lower case), the one whose literal letters cover most
 * of it; -1: none */
static int best_page(const char* low, int len) {
    char t[2048]; if (len > 2047) return -1;
    memcpy(t, low, (size_t)len); t[len] = 0;
    int best = -1, bscore = -1;
    long budget = 2000000;                                         /* (a page's matching, all of it: a file with many loose templates stays quick) */
    for (int i = 0; i < g_npage && budget > 0; i++) {
        const Page* pg = &g_page[i];
        if ((pg->anchor && !strstr(t, pg->anchor)) || !compile(pg->en)) continue;
        budget -= 100000;
        g_p = t; g_pl = len; g_steps = 0;
        int ok = m(0, 0);
        budget += 100000 - g_steps;                                  /* (what it really took) */
        if (g_log > 1) { fprintf(stderr, "  try '%s' -> %d (%ld steps):", pg->en, ok, g_steps); for (int q = 0; q < g_nt; q++) fprintf(stderr, " %d:%s'%.*s'", g_t[q].k, g_t[q].name, g_t[q].k == T_LIT ? g_t[q].len : 0, g_lit + g_t[q].off); fprintf(stderr, "\n"); }
        if (!ok) continue;
        int sc = path_score();
        if (sc < 3) continue;                                         /* (all values, no text of its own: it would match anything) */
        if (sc > bscore) { bscore = sc; best = i; }
    }
    return best;
}
/* page `best` matched with low/cased (len bytes): its values taken, its translation filled in and added to
 * g_cur.tr (on a new line after what's there) */
static void take_page(int best, const char* low, const char* cased, int len, int flat) {
    const Page* pg = &g_page[best];
    if (!g_cur.pg) g_cur.pg = pg;
    char t[2048]; memcpy(t, low, (size_t)len); t[len] = 0;
    compile(pg->en); g_p = t; g_pl = len; g_steps = 0; m(0, 0);
    g_cur.ncap = 0; g_cur.nchoice = 0;
    for (int t2 = 0, guard = 0; t2 >= 0 && t2 < g_nt && g_t[t2].k != T_END && guard++ < 4 * TOK_MAX; ) {
        const Tok* k = &g_t[t2];
        if (k->k == T_ANY && g_cur.ncap < 16) { Cap* c = &g_cur.cap[g_cur.ncap++]; snprintf(c->name, sizeof c->name, "%s", k->name);
            int n = g_cl[t2] < 95 ? g_cl[t2] : 95; memcpy(c->val, cased + g_cs[t2], (size_t)n); c->val[n] = 0; }
        if (k->k == T_GRP && g_cur.nchoice < 8) { snprintf(g_cur.choice[g_cur.nchoice].key, 28, "%s", k->name); g_cur.choice[g_cur.nchoice++].br = g_br[t2]; }
        t2 = k->k == T_GRP ? k->alt[g_br[t2]] : k->next;
    }
    uint32_t tr[1024], spk[32]; int n, sl;
    fill(pg->tr, tr, &n, 1024, spk, &sl);
    if (!g_cur.trl) { memcpy(g_cur.tspk, spk, sizeof *spk * (size_t)sl); g_cur.tspkl = sl; }
    else if (n && g_cur.trl < 1024) g_cur.tr[g_cur.trl++] = 10;
    for (int i = 0; i < n && g_cur.trl < 1024; i++) g_cur.tr[g_cur.trl++] = flat && tr[i] == 10 ? 0x3000 : tr[i];   /* (a sentence of several: one line) */
}
/* The page matched whole, else as sentences ("Adenine casts Midheal. Emmett's wounds are healed!": two
 * messages the game put in one box), each on its own line. 0: no match. g_tries: the matchings it may
 * still do (each tries the whole file) */
static int g_tries;
static int take_sentences(const char* low, const char* cased, int len, int depth) {
    if (g_tries-- <= 0) return 0;
    int b = best_page(low, len);
    if (b >= 0) { take_page(b, low, cased, len, depth > 0); return 1; }
    if (depth >= 3) return 0;
    for (int i = 1; i + 2 < len; i++) {
        if (!strchr(".!?", low[i]) || low[i + 1] != ' ') continue;
        if (g_tries-- <= 0) return 0;
        int left = best_page(low, i + 1);
        if (left < 0) continue;
        int trl = g_cur.trl; const Page* pg = g_cur.pg;
        take_page(left, low, cased, i + 1, 1);
        if (take_sentences(low + i + 2, cased + i + 2, len - i - 2, depth + 1)) return 1;
        g_cur.trl = trl; g_cur.pg = pg;
    }
    return 0;
}

/* Reads the page the game is typing; when it changed, matches it. 0: no page. */
static int page_now(void) {
    uint32_t a; memcpy(&a, &g_main_ram[MSG_PAGE & 0x3FFFFF], 4);
    if ((a >> 24) != 2 || (a & 0x3FFFFF) > 0x3FF000) return 0;
    const uint8_t* p = &g_main_ram[a & 0x3FFFFF];
    while (p[0] && p[1] == 0xFF && p[0] != 0x18 && (p[0] < 0x20 || p[0] >= 0x80)) p += 2;   /* (an answer's page begins with its branch's code) */
    int len = 0; uint32_t h = 2166136261u;
    while (len < 2000 && p[len] && !(p[len + 1] == 0xFF && p[len] != 0x18 && (p[len] < 0x20 || p[len] >= 0x80))) { h = (h ^ p[len]) * 16777619u; len++; }
    if (h == g_cur.hash && len == g_cur.len) return g_cur.rawl > 0;
    static char miss[2048]; static int missl = -1;        /* (the last page, if it had no line) */
    missl = !g_cur.pg && g_cur.keyl >= 2 ? g_cur.rawl : -1;
    if (missl > 0) memcpy(miss, g_cur.raw, (size_t)missl);
    if (g_cur.pg && g_cur.trl) g_prev = g_cur;
    g_cur.hash = h; g_cur.len = len; g_cur.pg = NULL; g_cur.trl = 0; g_cur.tspkl = 0; g_cur.spkl = 0;
    /* the text, as the matcher sees it (0x18 0xFF: a new line) */
    char t[2048]; int tl = 0;
    for (int i = 0; i < len && tl < 2047; i++) { if (p[i] == 0x18 && p[i + 1] == 0xFF) { t[tl++] = ' '; i++; continue; } t[tl++] = (char)p[i]; }
    t[tl] = 0;
    int i0 = 0;
    if (tl > 2 && t[0] == '/' && t[1] == '/') { const char* e = strstr(t + 2, "//"); if (e) {
        g_cur.spkl = letters_key(t + 2, (int)(e - t - 2), g_cur.spk, sizeof g_cur.spk); } }
    char cased[2048]; int cl = 0, sp = 1;                  /* normalized, case kept (for the values) */
    for (int i = i0; i < tl && cl < 2047; i++) { int c = (unsigned char)t[i]; if (c == ' ' || c == '\n') { if (!sp) cased[cl++] = ' '; sp = 1; continue; } cased[cl++] = (char)c; sp = 0; }
    while (cl && cased[cl - 1] == ' ') cl--;
    cased[cl] = 0;
    char low[2048]; for (int i = 0; i <= cl; i++) low[i] = (char)lowc((unsigned char)cased[i]);
    /* the last page had no line: missed, unless the game was still filling it (this one goes on from it) */
    if (missl > 0 && (missl > cl || memcmp(miss, cased, (size_t)missl))) missed("page", miss, missl);
    memcpy(g_cur.raw, cased, (size_t)cl + 1); g_cur.rawl = cl;
    /* the letters of the text, without the speaker (the box's letters begin with them) */
    const char* body = cased; if (g_cur.spkl) { const char* e = strstr(cased + 2, "//"); if (e) body = e + 2; }
    g_cur.keyl = letters_key(body, (int)strlen(body), g_cur.key, sizeof g_cur.key);
    /* the best match: the template whose literal letters cover most of the page; else sentences matched one by one */
    g_tries = 8;
    if (!take_sentences(low, cased, cl, 0)) { g_cur.pg = NULL; g_cur.trl = 0; g_cur.tspkl = 0; }
    if (g_log) fprintf(stderr, "[f%llu] language: page '%.80s' -> %s\n", (unsigned long long)g_frame, cased, g_cur.pg ? g_cur.pg->en : "(none)");
    return cl > 0;
}

/* ---------------------------------------------------------------- lines by their letters (menus, other 3D text) */
static int wmatch(const char* k, const char* t, char nums[4][12]) {     /* 2: the whole key, 1: a start of it, 0: no */
    int n = 0;
    for (int i = 0; i < 4; i++) nums[i][0] = 0;
    while (*t) {
        if (!*k) return 0;
        if (*k == '#') {
            if (*t < '0' || *t > '9') return 0;
            int l = 0; while (*t >= '0' && *t <= '9') { if (n < 4 && l < 11) nums[n][l++] = *t; t++; }
            if (n < 4) nums[n][l] = 0;
            n++; k++; continue;
        }
        if (*k != *t) return 0;
        k++; t++;
    }
    return *k ? 1 : 2;
}
/* The line for these letters, or NULL: every candidate must give the same translation. done: the text
 * stopped changing (only a whole key counts). */
static const Line* line_for(const char* txt, int tl, int done, char nums[4][12]) {
    if (tl < 2) return NULL;
    int lit = 0; while (lit < tl && !(txt[lit] >= '0' && txt[lit] <= '9')) lit++;
    const char* pre = txt;
    if (lit == 0) { pre = "#"; lit = 1; }                          /* a number first ("+7 Exp."): the keys starting with one */
    else if (lit < 2) return NULL;
    int lo = 0, hi = g_nline;
    while (lo < hi) { int mid = (lo + hi) / 2; if (strncmp(g_line[mid].key, pre, (size_t)lit) < 0) lo = mid + 1; else hi = mid; }
    const Line* found = NULL; char nn[4][12];
    for (int i = lo; i < g_nline && !strncmp(g_line[i].key, pre, (size_t)lit) && i < lo + 4000; i++) {
        int r = wmatch(g_line[i].key, txt, nn);
        if (!r || (done && r != 2)) continue;
        if (!found) { found = &g_line[i]; memcpy(nums, nn, sizeof nn); }
        else if (strcmp(found->tr, g_line[i].tr)) return NULL;
    }
    return found;
}
/* a line's translation, its numbers filled in (<val_N>: the Nth number of the English, in order) */
static int fill_line(const char* s, char nums[4][12], uint32_t* out, int cap) {
    int n = 0, k = 0;
    while (*s && n < cap) {
        if (s[0] == '\\' && s[1] == 'n') { out[n++] = 10; s += 2; continue; }
        if (*s == '<') { const char* e = strchr(s, '>'); if (!e) break;
            if (!strncmp(s + 1, "val_", 4) || !strncmp(s + 1, "NUM", 3)) { int vi = k < 3 ? k++ : 3; for (const char* d = nums[vi]; *d && n < cap; d++) out[n++] = (uint32_t)*d; }
            s = e + 1; continue; }
        out[n++] = (uint32_t)utf8(&s);
    }
    return n;
}

/* a line with names (WLine) matching letters t: the names' letters (g_wcs/g_wce: where each starts and ends
 * in t0), the numbers' digits */
static int g_wcs[4], g_wce[4], g_wsteps;
static const char *g_wk0, *g_wkws, *g_tws;                       /* the key, where its words start; the row's (ws) */
static int wild(const char* k, const char* t, const char* t0, int ci, int ni, char nums[4][12]) {
    for (;;) {
        if (!*k) return !*t;
        if (*k == '*') {
            if (g_wkws[k - g_wk0] && !g_tws[t - t0]) return 0;        /* (a name starts a word where the English's does) */
            for (const char* e = t + 1; *(e - 1); e++) {
                if (++g_wsteps > 4000) return 0;
                if (k[1] && g_wkws[k + 1 - g_wk0] && *e && !g_tws[e - t0]) continue;   /* (and so does what follows it: "Esther the", not "Es-the-r") */
                g_wcs[ci] = (int)(t - t0); g_wce[ci] = (int)(e - t0);
                if (wild(k + 1, e, t0, ci + 1, ni, nums)) return 1;
            }
            return 0;
        }
        if (*k == '#') {
            if (*t < '0' || *t > '9') return 0;
            int l = 0; while (*t >= '0' && *t <= '9') { if (ni < 4 && l < 11) nums[ni][l++] = *t; t++; }
            if (ni < 4) nums[ni][l] = 0;
            ni++; k++; continue;
        }
        if (*k != *t) return 0;
        k++; t++;
    }
}
/* a name in the file by its letters (lower case, nothing else: "legacyhunter"), or NULL */
static const char* name_by_letters(const char* l, int n) {
    for (int i = 0; i < g_nname; i++) {
        const char* a = g_name[i].en; int k = 0;
        for (; *a && k <= n; a++) { if (!alnum((unsigned char)*a)) continue; if (k == n || *a != l[k]) break; k++; }
        if (!*a && k == n) return g_name[i].tr;
    }
    return NULL;
}
/* a line with names' translation: its names from the row's letters (cased: the same letters, case kept;
 * translated when the file has them), its numbers in order */
static int fill_wline(const WLine* w, const char* txt, const char* cased, const char* ws, const int cs[4], const int ce[4], char nums[4][12], uint32_t* out, int cap) {
    char tags[4][28]; for (int i = 0; i < w->ntag; i++) snprintf(tags[i], 28, "%s", w->tag[i]);
    int spare[16]; spare_values(w->tr, (const char (*)[28])tags, w->ntag, spare, 16);
    int n = 0, k = 0, nv = 0;
    for (const char* s = w->tr; *s && n < cap; ) {
        if (s[0] == '\\' && s[1] == 'n') { out[n++] = ' '; s += 2; continue; }
        if (*s == '<') { const char* e = strchr(s, '>'); if (!e) break;
            char name[28]; int nn = 0; for (const char* p = s + 1; p < e && *p != ' ' && nn < 27; p++) name[nn++] = *p; name[nn] = 0;
            if (!strncmp(name, "val_", 4) || !strncmp(name, "NUM", 3)) { int vi = k < 3 ? k++ : 3; for (const char* d = nums[vi]; *d && n < cap; d++) out[n++] = (uint32_t)*d; }
            else if (tag_kind(s + 1, (int)(e - s - 1)) == TAG_VALUE && strncmp(name, "IF_", 3) && strncmp(name, "ELSE_", 5) && strncmp(name, "ENDIF_", 6)) {
                int v = nv++, i = tag_index(name, (const char (*)[28])tags, w->ntag);
                if (i < 0 && v < 16) i = spare[v];
                if (i >= 0) {
                    /* (a str_ value is a game word, a title...; TARGET, HERO... are someone's name, as typed: "Ruby" stays) */
                    const char* t = strncmp(w->tag[i], "str_", 4) || is_hero(txt + cs[i], ce[i] - cs[i]) ? NULL : name_by_letters(txt + cs[i], ce[i] - cs[i]);
                    if (t) while (*t && n < cap) out[n++] = (uint32_t)utf8(&t);
                    else for (int q = cs[i]; q < ce[i] && n < cap; q++) { if (q > cs[i] && ws[q] && n < cap - 1) out[n++] = ' '; out[n++] = (unsigned char)cased[q]; }
                }
            }
            s = e + 1; continue; }
        out[n++] = (uint32_t)utf8(&s);
    }
    return n;
}

/* A row's translation by the lines with names it matches (every one must give the same text: the file
 * has "<TARGET> the <str_1>'s..." and "<str_2> the <str_1>'s..."); 0: none */
static int wline_text(const char* txt, const char* cased, const char* ws, int tl, uint32_t* out, int cap) {
    static struct { uint32_t h; int n; uint32_t cps[128]; } memo[32]; static int next;   /* (rows stay the same frame after frame) */
    uint32_t h = 2166136261u;
    for (int i = 0; i < tl; i++) h = ((h ^ (unsigned char)cased[i]) * 16777619u ^ (unsigned char)ws[i]) * 16777619u;
    for (int i = 0; i < 32; i++) if (memo[i].h == h) { int n = memo[i].n < cap ? memo[i].n : cap; memcpy(out, memo[i].cps, sizeof *out * (size_t)n); return n; }
    int n = 0; uint32_t other[256];
    g_tws = ws;
    for (int i = 0; i < g_nwline; i++) {
        const WLine* w = &g_wline[i];
        if (!strstr(txt, w->lit)) continue;
        char nums[4][12] = { { 0 } };
        g_wk0 = w->key; g_wkws = w->ws; g_wsteps = 0;
        if (!wild(w->key, txt, txt, 0, 0, nums)) continue;
        int m = fill_wline(w, txt, cased, ws, g_wcs, g_wce, nums, n ? other : out, n ? 256 : cap);
        if (!n) n = m;
        else if (m != n || memcmp(other, out, sizeof *out * (size_t)n)) { n = 0; break; }
    }
    if (n > 128) n = 0;
    memo[next].h = h; memo[next].n = n; memcpy(memo[next].cps, out, sizeof *out * (size_t)n); next = (next + 1) % 32;
    return n;
}

/* ---------------------------------------------------------------- drawing text */
#define FONT_PX 12.5f                               /* DS pixels from the top of a line to the bottom */
#define BOLD 0.25f                                  /* DS pixels the strokes grow by on each side (draw_text) */
static float advance(uint32_t c, float scale) { int adv, lsb; stbtt_GetCodepointHMetrics(&g_font, (int)c, &adv, &lsb); return (float)adv * scale; }
/* Draws text into alpha (or RGBA with a shadow) pixels: W x H, at (x0, y0) atlas pixels, lines pitch
 * apart, letters sx as wide; at most `show` letters. Returns the width drawn (atlas pixels). */
static float draw_text(const uint32_t* cps, int n, int show, uint8_t* px, int W, int H, int rgba, float x0, float y0, float pitch, float sx, float s) {
    float scale = stbtt_ScaleForPixelHeight(&g_font, FONT_PX * s);
    int asc, desc, gap; stbtt_GetFontVMetrics(&g_font, &asc, &desc, &gap);
    float cx = x0, base = y0 + (float)asc * scale, right = 0;
    static uint8_t* bm; static int bms;
    for (int k = 0, shown = 0; k < n && shown < show; k++) {
        uint32_t c = cps[k];
        if (c == 10) { cx = x0; base += pitch; continue; }
        shown++;
        int g = stbtt_FindGlyphIndex(&g_font, (int)c);
        int x1, y1, x2, y2; stbtt_GetGlyphBitmapBox(&g_font, g, scale * sx, scale, &x1, &y1, &x2, &y2);
        int gw = x2 - x1, gh = y2 - y1;
        if (gw > 0 && gh > 0) {
            /* its strokes about BOLD DS pixels thicker on each side (whole pixels of this picture): the font's are
             * thinner than HD text's letters around them, mostly grey edges once scaled down to the screen's */
            int r = (int)(s * BOLD + 0.5f), bw = gw + 2 * r, bh = gh + 2 * r;
            if (bms < gw * gh + bw * bh) { free(bm); bms = gw * gh + bw * bh; bm = malloc((size_t)bms); }
            uint8_t* thin = bm + bw * bh;
            stbtt_MakeGlyphBitmap(&g_font, thin, gw, gh, gw, scale * sx, scale, g);
            for (int yy = 0; yy < bh; yy++) for (int xx = 0; xx < bw; xx++) {
                int m = 0;
                for (int dy = -r; dy <= r && m < 255; dy++) { int ty = yy - r + dy; if (ty < 0 || ty >= gh) continue;
                    for (int dx = -r; dx <= r; dx++) { int tx = xx - r + dx; if (tx < 0 || tx >= gw || dx * dx + dy * dy > r * r) continue;
                        if (thin[ty * gw + tx] > m) m = thin[ty * gw + tx]; } }
                bm[yy * bw + xx] = (uint8_t)m;
            }
            x1 -= r; y1 -= r; gw = bw; gh = bh;
            for (int pass = rgba ? 0 : 1; pass < 2; pass++) {       /* RGBA: the shadow (a DS pixel down-right), then the letter */
                int ox = (int)cx + x1 + (pass ? 0 : (int)s), oy = (int)base + y1 + (pass ? 0 : (int)s);
                for (int yy = 0; yy < gh; yy++) for (int xx = 0; xx < gw; xx++) {
                    int a = bm[yy * gw + xx]; if (!a) continue;
                    int X = ox + xx, Y = oy + yy; if (X < 0 || Y < 0 || X >= W || Y >= H) continue;
                    if (!rgba) { uint8_t* d = &px[Y * W + X]; if (a > *d) *d = (uint8_t)a; continue; }
                    uint8_t* d = &px[((size_t)Y * W + X) * 4]; uint8_t col = pass ? 0xF8 : 0x10;
                    int da = d[3], na = a + da * (255 - a) / 255;
                    if (na) for (int ch = 0; ch < 3; ch++) d[ch] = (uint8_t)((col * a + d[ch] * da * (255 - a) / 255) / na);
                    d[3] = (uint8_t)na;
                }
            }
        }
        cx += advance(c, scale) * sx;
        if (cx > right) right = cx;
    }
    return right - x0;
}
static float text_width(const uint32_t* cps, int n, float s) {
    float scale = stbtt_ScaleForPixelHeight(&g_font, FONT_PX * s), w = 0, best = 0;
    for (int k = 0; k < n; k++) { if (cps[k] == 10) { w = 0; continue; } w += advance(cps[k], scale); if (w > best) best = w; }
    return best;
}

/* a label's translation (its text in labels.bin is Latin-1: "Coup de Gr\xe2ce"), or NULL */
static const char* label_tr(const char* en) {
    char u8[96]; int n8 = 0;
    for (const unsigned char* p = (const unsigned char*)en; *p && n8 < 94; p++) {
        if (*p < 0x80) u8[n8++] = (char)*p; else { u8[n8++] = (char)(0xC0 | *p >> 6); u8[n8++] = (char)(0x80 | (*p & 0x3F)); }
    }
    u8[n8] = 0;
    return name_tr(u8);
}
int lang_label_full(int label) {
    static int8_t has[64]; static const TxLabel* db;
    if (g_on <= 0 || label < 0 || label >= 64 || label >= g_tx_nlabels) return 0;
    if (db != g_tx_labels) { memset(has, -1, sizeof has); db = g_tx_labels; }
    if (has[label] < 0) has[label] = label_tr(g_tx_labels[label].text) != NULL;
    return has[label];
}
int lang_label(const char* en, int x0, int x1, int top, int base, uint8_t* cell) {
    if (!lang_on() || base <= top) return 0;
    const char* tr = label_tr(en);
    if (!tr) return 0;
    uint32_t cps[64]; int n = 0;
    for (const char* p = tr; *p && n < 64; ) cps[n++] = (uint32_t)utf8(&p);
    const float S = TXG_S, k = (float)(base - top) * 1.45f / FONT_PX;   /* as tall as the English's capitals */
    float scale = stbtt_ScaleForPixelHeight(&g_font, FONT_PX * S * k);
    int asc, desc, gap; stbtt_GetFontVMetrics(&g_font, &asc, &desc, &gap);
    float w = text_width(cps, n, S * k), room = (float)(x1 - x0 + 2) * S;
    float sx = w > room ? room / w : 1.0f;                                 /* the English's width: narrower letters */
    draw_text(cps, n, 64, cell, TXG_LCW, TXG_LCH, 0, (float)(TXG_M + x0) * S, (float)(TXG_M + base) * S - (float)asc * scale + 0.3f * S, 16 * S, sx, S * k);
    return 1;
}

/* ---------------------------------------------------------------- 3D: dialogue boxes and battle messages */
/* the letter a 16x16 4-bit texture shows (its first tagged texel), or 0 */
static int tex_letter(uint32_t teximg) {
    uint32_t a = (teximg & 0xFFFF) << 3;
    int w = 8 << ((teximg >> 20) & 7), h = 8 << ((teximg >> 23) & 7), fmt = (teximg >> 26) & 7;
    if (fmt != 3 || w != 16 || h != 16 || !tx_tex_any(teximg)) return 0;
    for (int o = 0; o < 128; o++) {
        uint32_t b = a + (uint32_t)o;
        uint8_t* p = g_tex_slot[(b >> 17) & 3];
        if (!p) continue;
        for (int hi = 0; hi < 2; hi++) {
            const TxTag* t = tx_vram_tag(p + (b & 0x1FFFF), hi);
            TxInst* in = t ? tx_inst_of(t) : NULL;
            if (!in) continue;
            char nm[16]; if (!tx_font_glyph(in->font, in->index, nm, sizeof nm, NULL, NULL)) return 0;
            return (nm[0] && !nm[1]) ? (unsigned char)nm[0] : '?';
        }
    }
    return 0;
}
typedef struct { int i; float x, y; int ch; } L3;
static int by_y(const void* a, const void* b) { const L3* x = a; const L3* y = b; return x->y < y->y ? -1 : x->y > y->y ? 1 : (x->x < y->x ? -1 : x->x > y->x); }
static int by_x3(const void* a, const void* b) { const L3* x = a; const L3* y = b; return x->x < y->x ? -1 : x->x > y->x; }
/* a box to draw: where, its text, how much of it shows */
typedef struct { float x0, y0, pitch; int show; const uint32_t* cps; int n; int tmpl; uint32_t stamp; uint32_t own[256]; } Box;
static Box g_box3[LANG_BOXES]; static int g_nbox3;
static int g_most3d; static uint32_t g_most3d_hash;                 /* the most of the current page 3D letters spelled (lang_2d's "most") */
static struct { uint32_t h; int tl; uint64_t since; } g_typing[LANG_BOXES];

static void boxes_3d(int n, const Poly* const* order, uint8_t* drop) {
    g_nbox3 = 0;
    static L3 ls[2048]; int m3 = 0;
    for (int i = 0; i < n && m3 < 2048; i++) {
        const Poly* p = order[i];
        if (p->bank || p->n < 3) continue;
        int ch = tex_letter(p->teximg);
        if (!ch) continue;
        float mx = 1e9f, my = 1e9f;
        for (int k = 0; k < p->n; k++) { if (p->v[k].x < mx) mx = p->v[k].x; if (p->v[k].y < my) my = p->v[k].y; }
        ls[m3].i = i; ls[m3].x = mx; ls[m3].y = my; ls[m3].ch = ch; m3++;
    }
    if (!m3) return;
    page_now();
    int have_page = g_cur.pg != NULL;
    qsort(ls, (size_t)m3, sizeof *ls, by_y);
    for (int a = 0; a < m3; ) { int b = a + 1; while (b < m3 && ls[b].y - ls[a].y <= 2.5f) b++; qsort(ls + a, (size_t)(b - a), sizeof *ls, by_x3); a = b; }
    /* blocks: lines more than 20 px apart are separate windows (a nameplate, its message), and so are lines
     * that don't start where the last one did (an equipment list's rows and the nameplate between two of them) */
    for (int a = 0, blk = 0; a < m3; blk++) {
        int b = a + 1; float lx = ls[a].x;
        for (; b < m3 && ls[b].y - ls[b - 1].y <= 20; b++)
            if (ls[b].y - ls[b - 1].y > 2.5f) { if (fabsf(ls[b].x - lx) > 24) break; lx = ls[b].x; }
        char txt[1024]; int tl = 0, marks = 0; uint32_t h = 2166136261u;
        for (int k = a; k < b; k++) {
            int dup2 = 0;                                  /* a shadow: the same letter a pixel away */
            for (int q = k + 1; q < b; q++) if (ls[q].ch == ls[k].ch && fabsf(ls[q].x - ls[k].x) <= 1.5f && fabsf(ls[q].y - ls[k].y) <= 1.5f) dup2 = 1;
            if (dup2) continue;
            if (alnum(ls[k].ch) && tl < 1023) { txt[tl++] = (char)lowc(ls[k].ch); h = (h ^ (uint32_t)ls[k].ch) * 16777619u; } else marks++;
        }
        txt[tl] = 0;
        const uint32_t* cps = NULL; int ncps = 0, show = 0; char nums[4][12];
        Box* bx = g_nbox3 < LANG_BOXES ? &g_box3[g_nbox3] : NULL;
        if (!bx) break;
        const Cur* pg = NULL;                                /* the page these letters begin (this one or the last) */
        if (have_page && ((tl && tl <= g_cur.keyl && !strncmp(g_cur.key, txt, (size_t)tl)) || (!tl && marks <= 3))) {
            pg = &g_cur;
            if (g_most3d_hash != g_cur.hash) { g_most3d_hash = g_cur.hash; g_most3d = 0; }
            if (tl > g_most3d) g_most3d = tl;
        }
        else if (g_prev.trl && tl && tl <= g_prev.keyl && !strncmp(g_prev.key, txt, (size_t)tl)) pg = &g_prev;
        const Cur* sp = have_page && g_cur.spkl && g_cur.tspkl && tl == g_cur.spkl && !strcmp(txt, g_cur.spk) ? &g_cur
            : g_prev.spkl && g_prev.tspkl && tl == g_prev.spkl && !strcmp(txt, g_prev.spk) ? &g_prev : NULL;
        if (pg) {
            cps = pg->tr; ncps = pg->trl;                                  /* the page being typed */
            int total = 0; for (int k = 0; k < ncps; k++) total += cps[k] != 10;
            show = pg->keyl ? (int)(((long)total * tl + pg->keyl - 1) / pg->keyl) : total;
        } else if (sp) {
            cps = sp->tspk; ncps = sp->tspkl; show = ncps;                 /* its speaker's nameplate */
        } else if (blk < LANG_BOXES) {                                     /* other text: by its letters, once it stopped changing */
            if (g_typing[blk].h != h || g_typing[blk].tl != tl) { g_typing[blk].h = h; g_typing[blk].tl = tl; g_typing[blk].since = g_frame; }
            const Line* ln = g_frame - g_typing[blk].since >= 6 ? line_for(txt, tl, 1, nums) : NULL;
            if (ln) { ncps = fill_line(ln->tr, nums, bx->own, 256); cps = bx->own; show = ncps; }
        }
        if (cps && ncps) {
            float x0 = 1e9f, y0 = 1e9f, y1 = 1e9f;
            for (int k = a; k < b; k++) { drop[ls[k].i] = 1; if (ls[k].x < x0) x0 = ls[k].x; if (ls[k].y < y0) y0 = ls[k].y; }
            for (int k = a; k < b; k++) if (ls[k].y > y0 + 3 && ls[k].y < y1) y1 = ls[k].y;
            bx->x0 = x0 + 1; bx->y0 = y0 + 1; bx->pitch = y1 < 1e8f ? y1 - y0 : 16; bx->tmpl = ls[a].i;
            if (cps != bx->own) { int c = ncps < 256 ? ncps : 256; memcpy(bx->own, cps, sizeof *cps * (size_t)c); ncps = c; }
            bx->cps = bx->own; bx->n = ncps; bx->show = show;
            uint32_t st = 2166136261u;
            for (int k = 0; k < ncps; k++) st = (st ^ bx->own[k]) * 16777619u;
            st = (st ^ (uint32_t)show) * 16777619u; st = (st ^ (uint32_t)(bx->pitch * 4)) * 16777619u;
            bx->stamp = st;
            g_nbox3++;
        }
        a = b;
    }
}

int lang_gl(const Poly** order, int n, int* nop, int cap) {
    static uint8_t drop[POLY_LIST_MAX]; static Poly quads[LANG_BOXES];
    if (!lang_on() || n > POLY_LIST_MAX) return n;
    memset(drop, 0, (size_t)n);
    boxes_3d(n, order, drop);
    if (!g_nbox3) return n;
    Poly tmpl[LANG_BOXES];
    for (int j = 0; j < g_nbox3; j++) tmpl[j] = *order[g_box3[j].tmpl];
    int o = 0, op = *nop;
    for (int i = 0; i < n; i++) { if (drop[i]) { if (i < *nop) op--; continue; } order[o++] = order[i]; }
    *nop = op; n = o;
    for (int j = 0; j < g_nbox3 && n < cap; j++) {
        const Poly* t = &tmpl[j]; Poly* q = &quads[j];
        *q = *t;                                            /* a letter's: its depth, attributes, clip */
        q->n = 4; q->bank = LANG_BANK; q->pltt = (uint32_t)j; q->translucent = 1;
        q->teximg = (6u << 26) | (5u << 20) | (3u << 23);   /* A5I3 (alpha levels), 256 x 64 */
        float x0 = g_box3[j].x0 - 2, y0 = g_box3[j].y0 - 2;
        float xs[4] = { x0, x0 + LANG_TW, x0 + LANG_TW, x0 }, ys[4] = { y0, y0, y0 + LANG_TH, y0 + LANG_TH };
        float ss[4] = { 0, LANG_TW, LANG_TW, 0 }, ts[4] = { 0, 0, LANG_TH, LANG_TH };
        for (int k = 0; k < 4; k++) { q->v[k] = t->v[0]; q->v[k].x = xs[k]; q->v[k].y = ys[k]; q->v[k].s = ss[k]; q->v[k].t = ts[k]; q->v[k].r = q->v[k].g = q->v[k].b = 31; }
        q->ymin = y0; q->ymax = y0 + LANG_TH;
        order[n++] = q;                                     /* last: over the box, like the letters */
    }
    return n;
}

uint32_t lang_box_stamp(int j) { return j >= 0 && j < g_nbox3 ? g_box3[j].stamp : 0; }
const uint8_t* lang_box_pixels(int j, int s, uint32_t* stamp) {
    static uint8_t* px; static int pxs; static uint32_t last; static int lastj = -1;
    if (j < 0 || j >= g_nbox3 || !g_font_data) return NULL;
    const Box* bx = &g_box3[j];
    *stamp = bx->stamp;
    int W = LANG_TW * s, H = LANG_TH * s;
    if (pxs != W * H) { free(px); px = calloc((size_t)W * H, 4); pxs = W * H; lastj = -1; }
    if (last == bx->stamp && lastj == j) return px;
    last = bx->stamp; lastj = j;
    memset(px, 0, (size_t)W * H * 4);
    float w = text_width(bx->cps, bx->n, (float)s), room = (float)(LANG_TW - 8) * s;
    float sx = w > room ? room / w : 1.0f;
    draw_text(bx->cps, bx->n, bx->show, px, W, H, 1, 2.0f * s, 1.5f * s, bx->pitch * s, sx, (float)s);
    return px;
}

/* ---------------------------------------------------------------- 2D: menus
 * Before tx_frame_done (gpu2d.c): a translated line's letters stay in HD
 * text's list but are drawn blank (lang_hidden), and one more instance, a
 * free label cell (cell_free) holding the translated line,
 * takes their place, in the line's colour and on its layer. */
typedef struct { uint32_t key; int w; uint64_t used; int dirty; uint8_t* px; int drawn_w; } Cell;
static Cell g_cell[128];
/* the atlas's label cells a line can have: font 2's after the labels (63: the blank cell), font 3's no label's outline uses */
static int cell_free(int i) { return i < 64 ? i >= g_tx_nlabels && i < LANG_EMPTY_CELL : i < 128 && (i - 64 >= g_tx_nlabels || g_tx_labels[i - 64].ocell == 0xFF); }
/* a line of text as a label cell at most w DS pixels wide (its letters narrower if it must); -1: none free */
static int g_cell_new;                                         /* cell_for drew a new cell (else it had it already) */
static int cell_for(const uint32_t* cps, int n, int w) {
    uint32_t key = 2166136261u; for (int k = 0; k < n; k++) key = (key ^ cps[k]) * 16777619u;
    int best = -1; g_cell_new = 0;
    for (int i = 0; i < 128; i++) if (cell_free(i) && g_cell[i].px && g_cell[i].key == key && g_cell[i].w == w) { g_cell[i].used = g_frame; return i; }
    for (int i = 0; i < 128; i++) if (cell_free(i) && g_cell[i].used + 1 < g_frame && (best < 0 || g_cell[i].used < g_cell[best].used)) best = i;
    if (best < 0) return -1;
    Cell* c = &g_cell[best];
    c->key = key; c->w = w; c->used = g_frame; c->dirty = 1; g_cell_new = 1;
    if (!c->px) c->px = malloc(TXG_LCW * TXG_LCH);
    memset(c->px, 0, TXG_LCW * TXG_LCH);
    const float S = TXG_S;
    float width = text_width(cps, n, S), room = (float)w * S;
    float sx = width > room ? room / width : 1.0f;              /* wider than the room: narrower letters, down to 60% */
    if (sx < 0.6f) sx = 0.6f;
    if (width * sx > (float)(TXG_LMAXW - 1) * S) sx = (float)(TXG_LMAXW - 1) * S / width;
    float drawn = draw_text(cps, n, 9999, c->px, TXG_LCW, TXG_LCH, 0, (float)TXG_M * S, (float)TXG_M * S - 0.5f * S, 16 * S, sx, S);
    c->drawn_w = (int)(drawn / S) + 1;
    return best;
}
static uint32_t g_hid[4096]; static int g_nhid; static uint64_t g_hid_frame;
int lang_cell_take(int* font, int* index, const uint8_t** px) {
    static uint64_t empty_at = (uint64_t)-1; static uint8_t* empty;
    if (g_on <= 0) return 0;
    if (empty_at != g_frame && g_nhid && g_hid_frame + 1 >= g_frame) {      /* the blank cell, while lines are translated (the atlas can be made again) */
        empty_at = g_frame; if (!empty) empty = calloc(TXG_LCW * TXG_LCH, 1); *font = 2; *index = LANG_EMPTY_CELL; *px = empty; return 1;
    }
    for (int i = 0; i < 128; i++) if (g_cell[i].dirty) { g_cell[i].dirty = 0; *font = i < 64 ? 2 : 3; *index = i; *px = g_cell[i].px; return 1; }
    return 0;
}
int lang_cells_waiting(void) { if (g_on <= 0) return 0; for (int i = 0; i < 128; i++) if (g_cell[i].dirty) return 1; return 0; }
void lang_forget_cells(void) { for (int i = 0; i < 128; i++) { g_cell[i].key = 0; g_cell[i].w = -1; } }
static void hide_inst(uint32_t i) { if (g_hid_frame != g_frame) { g_hid_frame = g_frame; g_nhid = 0; } if (g_nhid < 4096) g_hid[g_nhid++] = i; }
int lang_hidden(uint32_t i) { if (g_hid_frame + 1 < g_frame) return 0; for (int k = 0; k < g_nhid; k++) if (g_hid[k] == i) return 1; return 0; }

typedef struct { int16_t x0, x1, y0, y1; uint8_t layer; } LBox;
static LBox g_lbox[2][64]; static int g_nlbox[2];
int lang_box_layer(int eng, int x, int y) {
    for (int i = 0; i < g_nlbox[eng]; i++) { const LBox* b = &g_lbox[eng][i]; if (x >= b->x0 && x <= b->x1 && y >= b->y0 && y <= b->y1) return b->layer; }
    return -1;
}
int lang_row_span(int eng, int y, int* x0, int* x1) {
    int any = 0; *x0 = 255; *x1 = 0;
    for (int i = 0; i < g_nlbox[eng]; i++) { const LBox* b = &g_lbox[eng][i];
        if (y < b->y0 - 1 || y > b->y1 + 1) continue;
        any = 1; if (b->x0 - 2 < *x0) *x0 = b->x0 - 2 < 0 ? 0 : b->x0 - 2; if (b->x1 + 2 > *x1) *x1 = b->x1 + 2 > 255 ? 255 : b->x1 + 2; }
    return any;
}
static int bright(uint32_t c) { return ((c >> 16) & 255) > 0xB0 && ((c >> 8) & 255) > 0xB0 && (c & 255) > 0xB0; }
/* the window's frame right of x1 on the line at y (a column bright on most of the line's rows, in the picture
 * shown), or -1 */
static int frame_right(int eng, int x1, int y) {
    for (int x = x1 + 1; x < 256; x++) {
        int n = 0;
        for (int r = 2; r <= 10; r++) { int yy = y + r; if (yy >= 0 && yy < 192) n += bright(g_engine_out[eng][yy * 256 + x]); }
        if (n >= 7) return x;
    }
    return -1;
}
/* how wide a translated line may be: up to the window's frame on its right, at least the English width */
static int room_right(int eng, int x0, int x1, int y) {
    int fx = frame_right(eng, x1, y);
    return fx >= 0 && fx - 3 - x0 > x1 - x0 ? fx - 3 - x0 : x1 - x0;
}
/* the window's frame below the line at y, from x0 to x1 (a row bright on most of it), or -1 */
static int frame_below(int eng, int x0, int x1, int y) {
    for (int yy = y + 12; yy < 192; yy++) {
        int n = 0; for (int x = x0; x < x1; x++) n += bright(g_engine_out[eng][yy * 256 + x]);
        if (n * 5 >= (x1 - x0) * 4) return yy;
    }
    return -1;
}

/* The message window the game types a page in (2D): its inside, found from a page's first line (the frame on
 * its right and below it). While a translated page is up in it, all of it is a box (LBox): gpu2d.c makes the
 * picture without the letters' shadows with the last frame's boxes, so a box only where the letters are now
 * comes a frame late for the next ones, and their shadows showed (the end of the line being typed, the next
 * line, the next page's first letters) */
typedef struct { int16_t x0, x1, y0, y1, fx; uint8_t layer, on; } Win;
static Win g_win[2];
static void win_found(int eng, int x0, int x1, int y, int layer) {
    int fx = frame_right(eng, x1, y), fy = fx >= 0 ? frame_below(eng, x0, fx, y) : -1;
    if (fy >= 0) g_win[eng] = (Win){ (int16_t)(x0 - 1), (int16_t)(fx - 2), (int16_t)(y - 1), (int16_t)(fy - 1), (int16_t)fx, (uint8_t)layer, 1 };
}
/* someone is talking and the window is where it was (its frame on the right and below) */
static int win_there(int eng) {
    const Win* w = &g_win[eng];
    if (!w->on || !talking() || frame_right(eng, w->fx - 1, w->y0 + 1) != w->fx) return 0;
    int n = 0; for (int x = w->x0 + 1; x < w->fx; x++) n += bright(g_engine_out[eng][(w->y1 + 1) * 256 + x]);
    return n * 5 >= (w->fx - w->x0 - 1) * 4;
}
static int in_win(int eng, int x, int y) { const Win* w = &g_win[eng]; return x >= w->x0 && x <= w->x1 && y >= w->y0 && y <= w->y1; }

typedef struct { TxInst* in; int ch; int li; } Seen;
static int g_sort_eng;
static int by_scr(const void* a, const void* b) {
    const TxInst* x = ((const Seen*)a)->in; const TxInst* y = ((const Seen*)b)->in; int e = g_sort_eng;
    return x->oy[e] != y->oy[e] ? x->oy[e] - y->oy[e] : x->ox[e] - y->ox[e];
}
static int by_x2(const void* a, const void* b) { return ((const Seen*)a)->in->ox[g_sort_eng] - ((const Seen*)b)->in->ox[g_sort_eng]; }

/* a line of 2D letters on screen */
typedef struct { int a, b, x0, x1, y, tl, used; char txt[256]; } Row;
static int g_add; static TxInst* g_adds[64];
/* one more instance in place of English letters: a label cell at (x0, y), like `first` (colour, layer) */
static void put_cell(int eng, TxInst* first, int cell, int x0, int y, int w) {
    if (g_add >= 64) return;
    TxInst* c = tx_inst_clone(first);
    c->font = cell < 64 ? 2 : 3; c->index = (uint16_t)cell; c->glyph = 0xFFFFFFFFu; c->canvas = 0xF1B10000u + (uint32_t)g_add;
    c->ox[eng] = (int16_t)x0; c->oy[eng] = (int16_t)y; c->w = (uint8_t)((w < TXG_LMAXW ? w : TXG_LMAXW) + 2); c->h = 12;   /* (no wider than its cell) */
    c->layer[eng] = first->layer[eng]; c->ink[eng] = first->ink[eng]; c->ink2[eng] = 0xFF000000u;
    c->seen[eng] = g_frame + 1; c->serial = 0xFFFFFF00u + (uint32_t)g_add;
    g_adds[g_add++] = c;
    if (g_nlbox[eng] < 64) { LBox* bx = &g_lbox[eng][g_nlbox[eng]++];
        bx->x0 = (int16_t)(x0 - 1); bx->x1 = (int16_t)(x0 + w + 1); bx->y0 = (int16_t)(y - 1); bx->y1 = (int16_t)(y + 12); bx->layer = first->layer[eng]; }
}

/* Cells for each line of a translation (10: a new line), all or none: -1 a line has none (cells it drew new go
 * back; cells it found drawn already stay, another place may show them this frame). -2 for an empty line. */
static int cells_for(const uint32_t* cps, int m, int w, int* cells, int cap) {
    int n = 0, lines = 1, fresh[16], nf = 0;
    for (int k = 0; k < m; k++) lines += cps[k] == 10;
    if (lines > cap || lines > 16 || g_add + lines > 64) return -1;
    for (int k = 0; k <= m; ) {
        int e = k; while (e < m && cps[e] != 10) e++;
        int cell = e > k ? cell_for(cps + k, e - k, w) : -2;
        if (cell == -1) { for (int q = 0; q < nf; q++) { g_cell[fresh[q]].used = 0; g_cell[fresh[q]].dirty = 0; g_cell[fresh[q]].key = 0; } return -1; }
        if (cell >= 0 && g_cell_new) fresh[nf++] = cell;
        cells[n++] = cell; k = e + 1;
    }
    return n;
}


/* ---------------------------------------------------------------- 2D text by the string it was drawn from
 * Each letter knows the string the game drew it from and where in it (text_hd.c: TxInst.src). A string is
 * cut into units at its layout tags ("<N=2>Stornway</N>", "<XY=10,4>MP Required:", a <TITLE>): a unit is
 * one line of the file (its letters, as typed: the whole description over its 3 lines), or failing that,
 * each of its lines is. A unit's letters are replaced wherever it shows (the same string can show twice:
 * each party member's "Lv."), however much of it a window covers. */
static int inline_tag(const char* s, int n) {                  /* a tag that is part of the text: a letter (<1> <,> <:U> <'e>), a colour, <Cap> */
    if ((n >= 4 && !strncmp(s, "PLTT", 4)) || (n == 3 && !strncmp(s, "Cap", 3))) return 1;
    return n <= 3 && !memchr(s, '=', (size_t)n) && !memchr(s, '/', (size_t)n) && strncmp(s, "N", (size_t)n);
}
/* a new line at t[i] (before end): its length (a 0x0A byte, or "\\n" as the game writes it in some menus), else 0 */
static int nl_at(const char* t, int i, int end) { return t[i] == 10 ? 1 : (t[i] == '\\' && i + 1 < end && t[i + 1] == 'n') ? 2 : 0; }
/* the '>' that closes the tag at t[i] (a value inside it too: <XY=<val_1>,4>), or -1 */
static int tag_end(const char* t, int i, int end) {
    int depth = 0;
    for (int k = i; k < end; k++) { if (t[k] == '<') depth++; else if (t[k] == '>' && --depth == 0) return k; }
    return -1;
}
static int has_nl(const char* t, int a, int b) { for (int i = a; i < b; i++) if (nl_at(t, i, b)) return 1; return 0; }
/* A unit's translation (t[us..ue]: "Spells & Abilities", "Return instantly to\npreviously...", "Lv. 91", "Adenine the
 * Herbalist<1>s battle records."): the file's line with the same letters (numbers filled in), else a line with
 * names that matches it (its names filled in). Its code points (10: a new line); 0: none, and the unit, if it's
 * text to translate, goes to the miss log. *how: the line's translation (logs). */
static int unit_translation(const char* t, int us, int ue, uint32_t* cps, int cap, const char** how) {
    char key[512], cased[512], ws[512]; int kl = 0, word = 1, gap = 0;
    for (int i = us; i < ue && kl < 500; i++) {
        if (t[i] == '<') { int e = tag_end(t, i, ue); if (e < 0) break; i = e; continue; }
        int digit = t[i] >= '0' && t[i] <= '9';
        if (t[i] == ' ' || nl_at(t, i, ue)) { word = 1; gap = 1; i += nl_at(t, i, ue) == 2; continue; }
        if (!alnum((unsigned char)t[i])) { gap = 1; continue; }
        /* two numbers apart ("91/100"): a mark between them, no key has one (one <val_1> isn't both) */
        if (digit && gap && kl && key[kl - 1] >= '0' && key[kl - 1] <= '9') { ws[kl] = 1; cased[kl] = '|'; key[kl++] = '|'; }
        ws[kl] = (char)word; cased[kl] = t[i]; key[kl++] = (char)lowc((unsigned char)t[i]); word = 0; gap = 0;
    }
    key[kl] = cased[kl] = 0;
    *how = "(with names)";
    if (kl < 2) return 0;
    char nums[4][12]; int m = 0;
    const Line* ln = line_for(key, kl, 1, nums);
    if (ln) { m = fill_line(ln->tr, nums, cps, cap); *how = ln->tr; }
    else if (!has_nl(t, us, ue)) m = wline_text(key, cased, ws, kl, cps, cap);
    if (!m) {                                                   /* (a name or a number alone isn't text to translate) */
        int alpha = 0; for (int i = 0; i < kl; i++) alpha += key[i] >= 'a' && key[i] <= 'z';
        if (alpha >= 2 && !is_hero(key, kl) && !has_nl(t, us, ue)) missed("menu", t + us, ue - us);   /* (several lines: each, next) */
    }
    return m;
}
typedef struct { int k; int line; } UG;                         /* a unit's letter (index in s) and its line in the unit */
static int src_unit(int eng, Seen* s, int n, uint8_t* drop, uint8_t* taken, const char* t, uint32_t src, int us, int ue, int draw) {
    /* its letters on screen */
    static UG g[1024]; int ng = 0;
    for (int k = 0; k < n && ng < 1024; k++) {
        const TxInst* in = s[k].in;
        if (in->src != src || in->srcoff < us || in->srcoff >= ue || taken[k]) continue;
        int line = 0; for (int i = us; i < in->srcoff; i++) line += nl_at(t, i, ue) != 0;
        g[ng].k = k; g[ng].line = line; ng++;
    }
    if (!ng) return 0;
    uint32_t cps[512]; const char* how;
    int m = unit_translation(t, us, ue, cps, 512, &how);
    if (g_log > 1 && g_frame % 30 == 0) fprintf(stderr, "[f%llu] language: src '%.*s' -> %s\n", (unsigned long long)g_frame, ue - us, t + us, m ? how : "-");
    if (!m) return 0;
    /* where it shows: each letter of its first line not a shadow starts one place it shows (a letter shown
     * again at the same offset is another place); the others go to the nearest place before them. No first
     * line in sight (a window over it): not as a whole (each of its lines may be, src_pass) */
    static int at[16]; int na = 0; int first_off = 1 << 30;
    for (int i = 0; i < ng; i++) if (g[i].line == 0 && s[g[i].k].ch >= 0 && s[g[i].k].in->srcoff < first_off) first_off = s[g[i].k].in->srcoff;
    for (int i = 0; i < ng && na < 16; i++) if (s[g[i].k].in->srcoff == first_off && s[g[i].k].ch >= 0) at[na++] = i;
    if (!na) return 0;
    for (int i = 0; i < ng; i++) taken[g[i].k] = 1;
    if (!draw) return 1;
    int nl = 1; for (int k = 0; k < m; k++) nl += cps[k] == 10;
    static uint8_t mine[1024];
    for (int a = 0; a < na; a++) {
        TxInst* f = s[g[at[a]].k].in;
        int x0 = f->ox[eng], y0 = f->oy[eng], x1 = x0, pitch = 16, py = -1, el = 1;   /* el: the English's lines */
        for (int i = 0; i < ng; i++) {
            const TxInst* in = s[g[i].k].in;
            int best = -1, bd = 1 << 30;                          /* (the place this letter belongs to) */
            for (int b = 0; b < na; b++) { const TxInst* p = s[g[at[b]].k].in;
                int dy = in->oy[eng] - p->oy[eng], dx = in->ox[eng] - p->ox[eng];
                if (dy < -2 || (g[i].line == 0 && dx < -2)) continue;
                int d = abs(dy) * 8 + abs(dx); if (d < bd) { bd = d; best = b; } }
            mine[i] = best == a;
            if (best != a) continue;
            if (in->ox[eng] + in->w > x1) x1 = in->ox[eng] + in->w;
            if (g[i].line == 1 && (py < 0 || in->oy[eng] < py)) py = in->oy[eng];
            if (g[i].line + 1 > el) el = g[i].line + 1;
        }
        if (py > y0) pitch = py - y0;
        int w = room_right(eng, x0, x1, y0); if (w > TXG_LMAXW - 2) w = TXG_LMAXW - 2;
        /* the translation's lines as cells, all of them before any English goes (or the English stays) */
        int cells[16], ncell = cells_for(cps, m, w, cells, 16);
        if (ncell < 0) continue;
        for (int i = 0; i < ng; i++) if (mine[i]) drop[s[g[i].k].li] = 1;
        for (int line = 0; line < ncell; line++)
            if (cells[line] >= 0) put_cell(eng, f, cells[line], x0, y0 + line * pitch, g_cell[cells[line]].drawn_w > w ? g_cell[cells[line]].drawn_w : w);
        if (g_nlbox[eng] < 64) { LBox* bx = &g_lbox[eng][g_nlbox[eng]++];   /* (the English's own shadow, all of it) */
            bx->x0 = (int16_t)(x0 - 1); bx->x1 = (int16_t)(x1 + 1); bx->y0 = (int16_t)(y0 - 1); bx->y1 = (int16_t)(y0 + 12 + ((nl > el ? nl : el) - 1) * pitch); bx->layer = f->layer[eng]; }   /* (5 English lines, 3 Japanese: all 5 go) */
    }
    return 1;
}
/* the letters drawn from strings: their units' translations; taken[k]: s[k] is one of them */
static void src_pass(int eng, Seen* s, int n, uint8_t* drop, uint8_t* taken, int draw) {
    uint32_t done[128]; int nd = 0;
    for (int k = 0; k < n; k++) {
        uint32_t src = s[k].in->src; int tl;
        if (!src || taken[k]) continue;
        int seen = 0; for (int i = 0; i < nd; i++) seen |= done[i] == src;
        if (seen || nd == 128) continue;
        done[nd++] = src;
        const char* t = tx_src_text(src, &tl);
        if (!t) continue;
        /* units: between layout tags */
        int us = 0;
        for (int i = 0; i <= tl; i++) {
            int brk = i == tl, skip = 0;
            if (i < tl && t[i] == '<') {
                int e = tag_end(t, i, tl);
                if (e >= 0) { if (!inline_tag(t + i + 1, e - i - 1)) { brk = 1; skip = e - i; } else { i = e; continue; } }
            }
            if (!brk) continue;
            if (i > us && !src_unit(eng, s, n, drop, taken, t, src, us, i, draw) && has_nl(t, us, i)) {
                for (int a = us; a < i; ) {                       /* (no line for all of it: each of its lines) */
                    int b = a; while (b < i && !nl_at(t, b, i)) b++;
                    if (b > a) src_unit(eng, s, n, drop, taken, t, src, a, b, draw);
                    a = b + (b < i ? nl_at(t, b, i) : 1);
                }
            }
            i += skip; us = i + 1;
        }
    }
}

void lang_2d(void) {
    if (!lang_on()) return;
    if (g_log) page_now();                                          /* (logs each page, in any renderer) */
    if (!g_comp_gl && g_tx_active && g_log > 1 && g_frame % 30 == 0)   /* (headless: what the strings' units find, logged) */
        for (int eng = 0; eng < 2; eng++) {
            static Seen s[TX_LIST_MAX]; static uint8_t drop[TX_LIST_MAX], taken[TX_LIST_MAX]; int n = 0;
            for (int i = 0; i < g_tx_n[eng] && n < TX_LIST_MAX; i++) {
                TxInst* in = tx_inst_at(g_tx_list[eng][i]);
                if (!in || in->font > 1 || in->seen[eng] != g_frame + 1) continue;
                s[n].in = in; s[n].li = i; s[n].ch = tx_is_shadow(in, eng) ? -1 : 1; n++;
            }
            memset(taken, 0, (size_t)n); src_pass(eng, s, n, drop, taken, 0);
        }
    /* a frame with no picture (the page skipped it to catch up, journal.h): no letters were drawn, so
     * last frame's lines stay as they were (else the next frame's 2D shows the English under them) */
    if (quiet_frame()) return;
    if (!g_comp_gl || !g_tx_active) { g_nlbox[0] = g_nlbox[1] = 0; return; }
    page_now();
    static int seen_most[2]; static uint32_t seen_hash;          /* (the last frame's, both screens: the page's block may be on the other) */
    int frame_most[2] = { 0, 0 };
    if (seen_hash != g_cur.hash) { seen_hash = g_cur.hash; seen_most[0] = seen_most[1] = 0; }
    for (int eng = 0; eng < 2; eng++) {
        g_nlbox[eng] = 0; g_add = 0;
        static Seen s[TX_LIST_MAX]; int n = 0;
        static uint8_t drop[TX_LIST_MAX]; memset(drop, 0, sizeof drop);
        for (int i = 0; i < g_tx_n[eng] && n < TX_LIST_MAX; i++) {
            TxInst* in = tx_inst_at(g_tx_list[eng][i]);
            if (!in || in->font > 1 || in->seen[eng] != g_frame + 1) continue;
            char nm[16]; if (!tx_font_glyph(in->font, in->index, nm, sizeof nm, NULL, NULL)) continue;
            s[n].in = in; s[n].li = i; s[n].ch = tx_is_shadow(in, eng) ? -1 : (nm[0] && !nm[1]) ? nm[0] : 0; n++;
        }
        g_sort_eng = eng;
        qsort(s, (size_t)n, sizeof *s, by_scr);
        for (int a = 0; a < n; ) { int b = a + 1; while (b < n && s[b].in->oy[eng] - s[a].in->oy[eng] <= 2) b++; qsort(s + a, (size_t)(b - a), sizeof *s, by_x2); a = b; }
        {   /* the letters drawn from strings (menus...), by their strings; the rest (a page the game types) below */
            static uint8_t taken[TX_LIST_MAX]; memset(taken, 0, (size_t)n);
            src_pass(eng, s, n, drop, taken, 1);
            int o = 0; for (int k = 0; k < n; k++) if (!taken[k]) s[o++] = s[k];
            n = o;
        }
        /* rows: the same row, no wide gap */
        static Row rows[128]; int nr = 0;
        for (int a = 0; a < n && nr < 128; ) {
            int b = a + 1;
            while (b < n && abs(s[b].in->oy[eng] - s[a].in->oy[eng]) <= 2 && s[b].in->ox[eng] - (s[b - 1].in->ox[eng] + s[b - 1].in->w) <= 8) b++;
            Row* r = &rows[nr++]; r->a = a; r->b = b; r->tl = 0; r->used = 0; r->x0 = 9999; r->x1 = -9999;
            for (int k = a; k < b; k++) {
                int ch = s[k].ch;
                if (ch < 0) {      /* a "shadow" with no twin within a pixel is a letter after all (the e of "Delete") */
                    char nm[16]; tx_font_glyph(s[k].in->font, s[k].in->index, nm, sizeof nm, NULL, NULL); ch = (nm[0] && !nm[1]) ? nm[0] : 0;
                    for (int q = a; q < b; q++) if (q != k && s[q].in->glyph == s[k].in->glyph && abs(s[q].in->ox[eng] - s[k].in->ox[eng]) <= 1 && abs(s[q].in->oy[eng] - s[k].in->oy[eng]) <= 1) ch = 0;
                }
                if (ch > 0 && alnum(ch) && r->tl < 254) r->txt[r->tl++] = (char)lowc(ch);
                TxInst* in = s[k].in;
                if (s[k].ch >= 0 && in->ox[eng] < r->x0) r->x0 = in->ox[eng];
                if (in->ox[eng] + in->w > r->x1) r->x1 = in->ox[eng] + in->w;
            }
            r->txt[r->tl] = 0;
            int f0 = a; while (f0 < b - 1 && s[f0].ch < 0) f0++;
            r->y = s[f0].in->oy[eng];
            a = b;
        }
        /* a message the game types into a 2D box (battle results: the page), in several rows one under the other:
         * the block that spells most of it (pass 0 finds how much), not a name in a list it starts with */
        const Cur* pgs[2] = { g_cur.pg ? &g_cur : NULL, g_prev.trl ? &g_prev : NULL };
        int most[2] = { seen_most[0], seen_most[1] };
        if (g_most3d_hash == g_cur.hash && g_most3d > most[0]) most[0] = g_most3d;   /* (a page the 3D letters show: theirs) */
        for (int pass = 0; pass < 2; pass++)
        for (int i = 0; i < nr; i++) {
            if (rows[i].used) continue;
            for (int q = 0; q < 2 && !rows[i].used; q++) {
                const Cur* pg = pgs[q];
                if (!pg || !pg->keyl) continue;
                char cat[1024]; int cl = 0, line_y = rows[i].y, pitch = 16, nb = 0;
                int blk[32], at = i;                                      /* the block's rows, in reading order */
                while (at >= 0 && nb < 32 && cl + rows[at].tl < 1000) {
                    if (rows[at].used) break;
                    if ((cl + rows[at].tl > pg->keyl || strncmp(pg->key + cl, rows[at].txt, (size_t)rows[at].tl))) break;
                    if (rows[at].y - line_y >= 8) { if (line_y == rows[i].y) pitch = rows[at].y - line_y; line_y = rows[at].y; }
                    memcpy(cat + cl, rows[at].txt, (size_t)rows[at].tl); cl += rows[at].tl; cat[cl] = 0; blk[nb++] = at;
                    /* the next row: further right on this line (a small gap split it), else the next line in the same column
                     * (rows of other windows at the same height come in between) */
                    int nx = -1, ny = -1;
                    for (int j = i + 1; j < nr; j++) {
                        if (rows[j].used) continue;
                        int in_blk = 0; for (int q2 = 0; q2 < nb; q2++) in_blk |= blk[q2] == j;
                        if (in_blk) continue;
                        int dy = rows[j].y - rows[at].y;
                        if (abs(dy) <= 2 && rows[j].x0 >= rows[at].x1 - 2 && rows[j].x0 <= rows[at].x1 + 24) { nx = j; break; }
                        if (ny < 0 && rows[j].y - line_y >= 8 && rows[j].y - line_y <= 20 && abs(rows[j].x0 - rows[i].x0) <= 12) ny = j;
                    }
                    at = nx >= 0 ? nx : ny;
                }
                if (pass == 0) { if (cl > most[q]) most[q] = cl; if (cl > frame_most[q]) frame_most[q] = cl; continue; }
                if (cl < most[q]) continue;
                int last = nb ? blk[nb - 1] : -1;
                if (last < 0 || cl < 4) continue;
                if (g_log && g_frame % 20 == 0) { fprintf(stderr, "[f%llu] language: 2D page rows %d-%d letters %d of %d\n", (unsigned long long)g_frame, i, last, cl, pg->keyl); }
                const uint32_t* cps = pg->tr; int ncps = pg->trl, total = 0;
                for (int k = 0; k < ncps; k++) total += cps[k] != 10;
                int show = (int)(((long)total * cl + pg->keyl - 1) / pg->keyl);
                TxInst* first = s[rows[i].a].in;
                int bx1 = rows[i].x1; for (int q2 = 0; q2 < nb; q2++) if (rows[blk[q2]].x1 > bx1) bx1 = rows[blk[q2]].x1;
                int w = room_right(eng, rows[i].x0, bx1, rows[i].y); if (w > TXG_LMAXW - 2) w = TXG_LMAXW - 2;
                /* the translation's lines as cells, all of them before any English goes (or the English stays) */
                int cells[16], ncell = 0, ok = 1, fresh[16], nf = 0;
                for (int k = 0, shown = 0; k < ncps && shown < show && ok; ) {
                    uint32_t lcp[256]; int m2 = 0;
                    while (k < ncps && cps[k] != 10 && m2 < 256 && shown < show) { lcp[m2++] = cps[k++]; shown++; }
                    while (k < ncps && cps[k] != 10) k++;
                    k++;
                    if (ncell == 16 || g_add + ncell + 1 > 64) { ok = 0; break; }
                    int cell = m2 ? cell_for(lcp, m2, w) : -2;
                    if (cell >= 0 && g_cell_new) fresh[nf++] = cell;
                    if (cell == -1) ok = 0; else cells[ncell++] = cell;
                }
                if (!ok) {                                               /* (the cells it drew go back; ones it found stay) */
                    for (int q2 = 0; q2 < nf; q2++) { g_cell[fresh[q2]].used = 0; g_cell[fresh[q2]].dirty = 0; g_cell[fresh[q2]].key = 0; }
                    continue;
                }
                for (int q2 = 0; q2 < nb; q2++) {
                    int j = blk[q2];
                    rows[j].used = 1; for (int k = rows[j].a; k < rows[j].b; k++) drop[s[k].li] = 1;
                    if (g_nlbox[eng] < 64) { LBox* bx = &g_lbox[eng][g_nlbox[eng]++];   /* (the English row's own shadow, all of it) */
                        bx->x0 = (int16_t)(rows[j].x0 - 1); bx->x1 = (int16_t)(rows[j].x1 + 1); bx->y0 = (int16_t)(rows[j].y - 1); bx->y1 = (int16_t)(rows[j].y + 12); bx->layer = s[rows[j].a].in->layer[eng]; }
                }
                for (int line = 0; line < ncell; line++)
                    if (cells[line] >= 0) put_cell(eng, first, cells[line], rows[i].x0, rows[i].y + line * pitch, g_cell[cells[line]].drawn_w > w ? g_cell[cells[line]].drawn_w : w);
                if (q == 0) win_found(eng, rows[i].x0, bx1, rows[i].y, first->layer[eng]);
            }
        }
        int wt = win_there(eng);
        if (wt && g_cur.pg && g_nlbox[eng] < 64) {
            const Win* wn = &g_win[eng];
            g_lbox[eng][g_nlbox[eng]++] = (LBox){ wn->x0, wn->x1, wn->y0, wn->y1, wn->layer };
        }
        /* lines no string's line or page translated (a question's Yes and No: text_hd.c finds no string for them),
         * by their letters, as 3D text's (boxes_3d); none of the page being typed ("No" as "Now" starts): in the
         * message window, or before it's known, its start */
        for (int i = 0; i < nr; i++) {
            Row* r = &rows[i];
            if (r->used || r->tl < 2 || (wt && in_win(eng, r->x0, r->y))) continue;
            if (!wt && r->tl <= g_cur.keyl && !strncmp(g_cur.key, r->txt, (size_t)r->tl) && talking()) continue;
            char nums[4][12]; const Line* ln = line_for(r->txt, r->tl, 1, nums);
            if (!ln) continue;
            uint32_t cps[256]; int m = fill_line(ln->tr, nums, cps, 256), cells[16];
            int w = room_right(eng, r->x0, r->x1, r->y); if (w > TXG_LMAXW - 2) w = TXG_LMAXW - 2;
            int ncell = m ? cells_for(cps, m, w, cells, 16) : -1;
            if (ncell < 0) continue;
            r->used = 1; for (int k = r->a; k < r->b; k++) drop[s[k].li] = 1;
            TxInst* first = s[r->a].in;
            for (int line = 0; line < ncell; line++)
                if (cells[line] >= 0) put_cell(eng, first, cells[line], r->x0, r->y + line * 16, g_cell[cells[line]].drawn_w > w ? g_cell[cells[line]].drawn_w : w);
            if (g_nlbox[eng] < 64) g_lbox[eng][g_nlbox[eng]++] = (LBox){ (int16_t)(r->x0 - 1), (int16_t)(r->x1 + 1), (int16_t)(r->y - 1), (int16_t)(r->y + 12), first->layer[eng] };   /* (the English row's own shadow) */
        }
        if (!g_add) continue;
        for (int i = 0; i < g_tx_n[eng]; i++) if (drop[i]) hide_inst(g_tx_list[eng][i]);
        int o = g_tx_n[eng];
        for (int k = 0; k < g_add && o < TX_LIST_MAX; k++) g_tx_list[eng][o++] = tx_inst_index(g_adds[k]);
        g_tx_n[eng] = o;
    }
    seen_most[0] = frame_most[0]; seen_most[1] = frame_most[1];
}
