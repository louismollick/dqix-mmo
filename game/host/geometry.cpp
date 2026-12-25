// The DS's 3D chip, as far as the game needs one: it writes down what the
// game draws, for the client to draw, and keeps the matrices, because the
// game reads those back. The build sends every write to the chip's ports here
// (tools/rewrite.ts).
#include "host.h"

#define STATUS (*(volatile unsigned int*)0x04000600)
#define CLIP_MATRIX ((int*)0x04000640)
#define DIRECTION_MATRIX ((int*)0x04000680)

DrawList gDrawLists[2];
extern "C" { DrawList* gDrawing = &gDrawLists[0]; DrawList* gDrawn = &gDrawLists[1]; unsigned int gDrawnCount; }

// Only the field Hero's commands, including attached equipment and the shadow.
// A frame may have no Hero at all. Keep the range with its own draw buffer.
struct HeroSpan { unsigned int begin, end; };
static HeroSpan heroSpans[2];

extern "C" void MarkHero(bool end)
{
    HeroSpan& span = heroSpans[gDrawing - gDrawLists];
    if (end) span.end = gDrawing->length;
    else span = {gDrawing->length, 0};
}

extern "C" const HeroSpan* DrawnHero() { return &heroSpans[gDrawn - gDrawLists]; }

/** How many words each command takes, by its number. */
static int wordsOf(int command)
{
    switch (command)
    {
    case 0x11: case 0x15: case 0x41: return 0;
    case 0x16: case 0x18: return 16;
    case 0x17: case 0x19: return 12;
    case 0x1a: return 9;
    case 0x1b: case 0x1c: case 0x70: return 3;
    case 0x23: case 0x71: return 2;
    case 0x34: return 32;
    default: return 1;
    }
}

// ---- matrices: rows of 4, 12 bits after the point

struct Matrix { int m[16]; };
static const Matrix IDENTITY = {{ 0x1000, 0, 0, 0, 0, 0x1000, 0, 0, 0, 0, 0x1000, 0, 0, 0, 0, 0x1000 }};

static struct
{
    int mode;
    Matrix projection, position, direction, texture;
    Matrix savedProjection, savedPosition[32], savedDirection[32];
    int projectionLevel, positionLevel;
} geometry;

/** to = by * to, as the chip multiplies: the new matrix acts first. */
static void multiply(Matrix& to, const Matrix& by)
{
    Matrix old = to;
    for (int row = 0; row < 4; row++)
        for (int column = 0; column < 4; column++)
        {
            long long sum = 0;
            for (int i = 0; i < 4; i++) sum += (long long)by.m[row * 4 + i] * old.m[i * 4 + column];
            to.m[row * 4 + column] = sum >> 12;
        }
}

/** The matrix a command's words are. */
static Matrix matrixOf(int command, const int* words)
{
    Matrix out = IDENTITY;
    int columns = command == 0x16 || command == 0x18 ? 4 : 3;
    int rows = command == 0x1a ? 3 : 4;
    for (int row = 0; row < rows; row++)
        for (int column = 0; column < columns; column++) out.m[row * 4 + column] = words[row * columns + column];
    return out;
}

static void load(const Matrix& matrix)
{
    if (geometry.mode == 0) geometry.projection = matrix;
    else if (geometry.mode == 3) geometry.texture = matrix;
    else
    {
        geometry.position = matrix;
        if (geometry.mode == 2) geometry.direction = matrix;
    }
}

static void apply(const Matrix& matrix, bool isScale = false)
{
    if (geometry.mode == 0) multiply(geometry.projection, matrix);
    else if (geometry.mode == 3) multiply(geometry.texture, matrix);
    else
    {
        multiply(geometry.position, matrix);
        if (geometry.mode == 2 && !isScale) multiply(geometry.direction, matrix);
    }
}

static Matrix clipMatrix()
{
    Matrix clip = geometry.projection;
    multiply(clip, geometry.position);
    return clip;
}

/** Whether any of a box is in view. The client's picture is wider than the DS's, so left and right count for more. */
static bool isBoxInView(const int* words)
{
    Matrix clip = clipMatrix();
    int box[6];
    for (int i = 0; i < 6; i++) box[i] = (short)(words[i / 2] >> (i % 2 * 16));
    int outside = 0x3f;
    for (int corner = 0; corner < 8; corner++)
    {
        long long at[4];
        for (int i = 0; i < 4; i++)
        {
            at[i] = clip.m[12 + i];
            for (int axis = 0; axis < 3; axis++)
                at[i] += (long long)(box[axis] + (corner >> axis & 1 ? box[3 + axis] : 0)) * clip.m[axis * 4 + i] >> 12;
        }
        long long side = at[3] * 2;
        outside &= (at[0] < -side) | (at[0] > side) << 1 | (at[1] < -at[3]) << 2 | (at[1] > at[3]) << 3 | (at[2] < -at[3]) << 4 | (at[2] > at[3]) << 5;
    }
    return outside == 0;
}

static void runMatrixCommand(int command, const int* words)
{
    switch (command)
    {
    case 0x10: geometry.mode = words[0] & 3; break;
    case 0x11:
        if (geometry.mode == 0) { geometry.savedProjection = geometry.projection; geometry.projectionLevel = 1; }
        else if (geometry.mode != 3)
        {
            geometry.savedPosition[geometry.positionLevel & 31] = geometry.position;
            geometry.savedDirection[geometry.positionLevel & 31] = geometry.direction;
            geometry.positionLevel++;
        }
        break;
    case 0x12:
        if (geometry.mode == 0) { geometry.projection = geometry.savedProjection; geometry.projectionLevel = 0; }
        else if (geometry.mode != 3)
        {
            geometry.positionLevel = (geometry.positionLevel - (words[0] << 26 >> 26)) & 63;
            geometry.position = geometry.savedPosition[geometry.positionLevel & 31];
            geometry.direction = geometry.savedDirection[geometry.positionLevel & 31];
        }
        break;
    case 0x13:
        if (geometry.mode == 0) geometry.savedProjection = geometry.projection;
        else if (geometry.mode != 3)
        {
            geometry.savedPosition[words[0] & 31] = geometry.position;
            geometry.savedDirection[words[0] & 31] = geometry.direction;
        }
        break;
    case 0x14:
        if (geometry.mode == 0) geometry.projection = geometry.savedProjection;
        else if (geometry.mode != 3)
        {
            geometry.position = geometry.savedPosition[words[0] & 31];
            geometry.direction = geometry.savedDirection[words[0] & 31];
        }
        break;
    case 0x15: load(IDENTITY); break;
    case 0x16: case 0x17: load(matrixOf(command, words)); break;
    case 0x18: case 0x19: case 0x1a: apply(matrixOf(command, words)); break;
    case 0x1b: case 0x1c:
    {
        Matrix matrix = IDENTITY;
        for (int i = 0; i < 3; i++) matrix.m[command == 0x1b ? i * 5 : 12 + i] = words[i];
        apply(matrix, command == 0x1b);
        break;
    }
    }
}

extern "C" void UpdateClipMatrix()
{
    Matrix clip = clipMatrix();
    __builtin_memcpy(CLIP_MATRIX, clip.m, sizeof clip);
}
extern "C" void UpdateDirectionMatrix()
{
    for (int i = 0; i < 9; i++) DIRECTION_MATRIX[i] = geometry.direction.m[i / 3 * 4 + i % 3];
}

// ---- what the game writes

static void write(unsigned int word)
{
    if (gDrawing->length == sizeof gDrawing->words / 4) host_halt(5);
    gDrawing->words[gDrawing->length++] = word;
}

/** The chip ignores other numbers; the game never sends any, so it means that words got lost. */
static bool isCommand(int c)
{
    return c >= 0x10 && c <= 0x1c || c >= 0x20 && c <= 0x34 || c == 0x40 || c == 0x41 || c == 0x50 || c == 0x60 || c >= 0x70 && c <= 0x72;
}

/** The command whose words are coming in, and through the shared port up to three more after it. */
static struct { unsigned int start, waiting; int left; } input;

static void begin(int command)
{
    if (!isCommand(command)) host_halt(6);
    input.start = gDrawing->length;
    input.left = wordsOf(command);
    write(command | input.left << 8);
}

/** All words of a command are there. */
static void finish()
{
    const unsigned int* at = &gDrawing->words[input.start];
    int command = *at & 0xff;
    bool isInView = STATUS & 2;
    if (command < 0x20) runMatrixCommand(command, (const int*)at + 1);
    if (command == 0x70) isInView = isBoxInView((const int*)at + 1);
    STATUS = STATUS & ~0x0f003f03 | 0x06000000 | isInView << 1 | (geometry.positionLevel & 31) << 8 | geometry.projectionLevel << 13;
    if (command == 0x50)
    {
        // The picture is complete.
        DrawList* done = gDrawing;
        gDrawing = gDrawn;
        gDrawn = done;
        gDrawing->length = 0;
        heroSpans[gDrawing - gDrawLists] = {};
        gDrawnCount++;
    }
}

extern "C" void WriteGeometry(unsigned int base, unsigned int value, unsigned int offset)
{
    unsigned int port = base + offset;
    if (port >= 0x04000440)
    {
        if (input.left == 0) begin((port - 0x04000400) >> 2);
        if (input.left != 0) { write(value); input.left--; }
        if (input.left == 0) finish();
        return;
    }
    // The shared port: up to four commands in a word, then the words they take.
    if (input.left != 0)
    {
        write(value);
        if (--input.left != 0) return;
        finish();
    }
    else input.waiting = value;
    while (input.waiting != 0)
    {
        int command = input.waiting & 0xff;
        input.waiting >>= 8;
        if (command == 0) continue;
        begin(command);
        if (input.left != 0) return;
        finish();
    }
}

/** A list of commands that is drawn as it is: the client has it from the ROM. */
void DrawFromMemory(const void* list, unsigned int length)
{
    write(DRAW_FROM_MEMORY | 2 << 8);
    write((unsigned int)list);
    write(length);
}
