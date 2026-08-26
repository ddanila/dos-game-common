#include "dosgame/credit_crawl.h"

#include <conio.h>
#include <dos.h>
#include <i86.h>
#include <malloc.h>
#include <string.h>
#include <time.h>

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 200
#define CRAWL_TOP 24
#define CRAWL_BOTTOM 184
#define STAR_COUNT 80

static unsigned char __far *video_memory =
    (unsigned char __far *)MK_FP(0xa000, 0);
static unsigned char __far *frame_buffer;

static const unsigned char font[36][7] = {
    {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},
    {14,17,16,16,16,17,14},{30,17,17,17,17,17,30},
    {31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
    {14,17,16,23,17,17,15},{17,17,17,31,17,17,17},
    {14,4,4,4,4,4,14},{7,2,2,2,18,18,12},
    {17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
    {17,27,21,21,17,17,17},{17,25,21,19,17,17,17},
    {14,17,17,17,17,17,14},{30,17,17,30,16,16,16},
    {14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
    {15,16,16,14,1,1,30},{31,4,4,4,4,4,4},
    {17,17,17,17,17,17,14},{17,17,17,17,17,10,4},
    {17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
    {17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
    {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},
    {14,17,1,2,4,8,31},{30,1,1,14,1,1,30},
    {2,6,10,18,31,2,2},{31,16,30,1,1,17,14},
    {6,8,16,30,17,17,14},{31,1,2,4,8,8,8},
    {14,17,17,14,17,17,14},{14,17,17,15,1,2,12}
};

static const DgcCreditCrawlConfig crawl_config = {
    SCREEN_WIDTH, CRAWL_TOP, CRAWL_BOTTOM, 8,
    128L, 2L, 12L, 384L, 22528L,
    5, 7, 6, 8, 32, 3UL, 4UL
};

static const DgcCreditCrawlLine credit_lines[] = {
    {"DOS GAME COMMON", 14},
    {"", 7},
    {"PERSPECTIVE CREDIT CRAWL", 15},
    {"", 7},
    {"PROGRAMMING", 7},
    {"DANILA SUKHAREV", 15},
    {"", 7},
    {"ALLOCATION FREE C89", 7},
    {"REAL TIME VGA RENDERING", 7},
    {"", 7},
    {"BUILT WITH OPEN WATCOM", 11},
    {"RUNNING IN DOSBOX X", 11},
    {"", 7},
    {"THANK YOU FOR WATCHING", 14}
};

static void set_video_mode(unsigned mode)
{
    union REGS registers;
    registers.w.ax = mode;
    int86(0x10, &registers, &registers);
}

static void fill_rect(int x, int y, int width, int height,
                      unsigned char color)
{
    int row;
    int column;
    unsigned offset;

    if (x < 0) {
        width += x;
        x = 0;
    }
    if (y < 0) {
        height += y;
        y = 0;
    }
    if (x + width > SCREEN_WIDTH) width = SCREEN_WIDTH - x;
    if (y + height > SCREEN_HEIGHT) height = SCREEN_HEIGHT - y;
    if (width <= 0 || height <= 0) return;

    for (row = 0; row < height; ++row) {
        offset = (unsigned)(y + row) * SCREEN_WIDTH + (unsigned)x;
        for (column = 0; column < width; ++column)
            frame_buffer[offset + (unsigned)column] = color;
    }
}

static int glyph_index(char character)
{
    if (character >= 'A' && character <= 'Z') return character - 'A';
    if (character >= '0' && character <= '9')
        return 26 + character - '0';
    return -1;
}

static int glyph_pixel(void *context, char character,
                       unsigned row, unsigned column)
{
    int index;
    (void)context;
    if (character == '.') return row == 6 && column == 2;
    index = glyph_index(character);
    return index >= 0 && (font[index][row] & (16U >> column)) != 0;
}

static void crawl_fill_rect(void *context, int x, int y,
                            int width, int height, unsigned char color)
{
    (void)context;
    if (y < CRAWL_TOP) {
        height -= CRAWL_TOP - y;
        y = CRAWL_TOP;
    }
    if (y + height > CRAWL_BOTTOM) height = CRAWL_BOTTOM - y;
    if (height > 0) fill_rect(x, y, width, height, color);
}

static void draw_flat_text(int x, int y, const char *text,
                           unsigned char color)
{
    unsigned row;
    unsigned column;
    while (*text != '\0') {
        for (row = 0; row < 7; ++row)
            for (column = 0; column < 5; ++column)
                if (glyph_pixel(0, *text, row, column))
                    fill_rect(x + (int)column, y + (int)row, 1, 1, color);
        x += 6;
        ++text;
    }
}

static void draw_centered_text(int y, const char *text,
                               unsigned char color)
{
    int width = (int)strlen(text) * 6 - 1;
    draw_flat_text((SCREEN_WIDTH - width) / 2, y, text, color);
}

static void draw_starfield(void)
{
    unsigned star;
    for (star = 0; star < STAR_COUNT; ++star) {
        int x = (int)((star * 73U + 19U) % SCREEN_WIDTH);
        int y = (int)((star * star * 17U + star * 31U + 7U) % SCREEN_HEIGHT);
        unsigned char color = (unsigned char)(star % 7U == 0 ? 15 :
                                              star % 3U == 0 ? 8 : 7);
        fill_rect(x, y, 1, 1, color);
    }
}

static void wait_for_vertical_retrace(void)
{
    while ((inp(0x3da) & 8) != 0) { }
    while ((inp(0x3da) & 8) == 0) { }
}

int main(void)
{
    static const DgcCreditCrawlRenderer renderer = {
        0, glyph_pixel, crawl_fill_rect
    };
    const unsigned line_count =
        sizeof(credit_lines) / sizeof(credit_lines[0]);
    clock_t started;
    unsigned long ticks;

    frame_buffer = (unsigned char __far *)_fmalloc(64000U);
    if (frame_buffer == 0) return 1;
    set_video_mode(0x13);
    started = clock();

    while (!kbhit()) {
        ticks = (unsigned long)(clock() - started) * 30UL /
                (unsigned long)CLOCKS_PER_SEC;

        fill_rect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0);
        draw_starfield();
        draw_centered_text(7, "STAR WARS CREDIT CRAWL", 14);
        draw_centered_text(191, "ANY KEY EXITS", 8);
        dgc_credit_crawl_render(&crawl_config, &renderer,
                                credit_lines, line_count, ticks, 0, 160);
        dgc_credit_crawl_render(&crawl_config, &renderer,
                                credit_lines, line_count, ticks, 1, 160);

        if (dgc_credit_crawl_finished(&crawl_config, line_count, ticks))
            started = clock();
        wait_for_vertical_retrace();
        _fmemcpy(video_memory, frame_buffer, 64000U);
    }

    (void)getch();
    set_video_mode(0x03);
    _ffree(frame_buffer);
    return 0;
}
