#include "dosgame/credit_crawl.h"

#include <assert.h>
#include <stdio.h>

static int rectangles;

static int glyph_pixel(void *context, char character,
                       unsigned row, unsigned column)
{
    (void)context;
    return character == 'X' && row == 0 && column < 2;
}

static void fill_rect(void *context, int x, int y, int width, int height,
                      unsigned char color)
{
    (void)context;
    assert(x >= -320 && x <= 640);
    assert(y >= 0);
    assert(width > 0);
    assert(height > 0);
    assert(color == 7);
    ++rectangles;
}

int main(void)
{
    DgcCreditCrawlConfig config = {
        320, 44, 196, 4,
        128L, 2L, 12L, 384L, 24576L,
        5, 7, 6, 8, 32, 3UL, 4UL
    };
    DgcCreditCrawlLine lines[] = {{"X", 7}};
    DgcCreditCrawlRenderer renderer = {0, glyph_pixel, fill_rect};

    assert(dgc_credit_crawl_project_y(&config, 128L) == 196);
    assert(dgc_credit_crawl_line_depth(&config, 200UL, 0) == 278L);
    assert(dgc_credit_crawl_line_depth(&config, 200UL, 2) == 230L);
    assert(!dgc_credit_crawl_finished(&config, 1, 0UL));

    dgc_credit_crawl_render(&config, &renderer, lines, 1, 200UL, 0, 160);
    assert(rectangles == 1);
    dgc_credit_crawl_render(&config, &renderer, lines, 1, 200UL, 1, 160);
    assert(rectangles == 1);

    puts("credit crawl tests: PASS");
    return 0;
}
