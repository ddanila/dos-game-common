#ifndef DOSGAME_CREDIT_CRAWL_H
#define DOSGAME_CREDIT_CRAWL_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct DgcCreditCrawlConfig {
    int viewport_width;
    int viewport_top;
    int viewport_bottom;
    int horizon_y;
    long near_depth;
    long depth_per_pixel;
    long line_spacing;
    long x_focal;
    long y_focal;
    unsigned glyph_width;
    unsigned glyph_height;
    unsigned glyph_advance;
    unsigned view_margin_top;
    unsigned view_margin_bottom;
    unsigned long scroll_numerator;
    unsigned long scroll_denominator;
} DgcCreditCrawlConfig;

typedef struct DgcCreditCrawlLine {
    const char *text;
    unsigned char color;
} DgcCreditCrawlLine;

typedef int (*DgcCreditGlyphPixel)(void *context, char character,
                                   unsigned row, unsigned column);
typedef void (*DgcCreditFillRect)(void *context, int x, int y,
                                  int width, int height,
                                  unsigned char color);

typedef struct DgcCreditCrawlRenderer {
    void *context;
    DgcCreditGlyphPixel glyph_pixel;
    DgcCreditFillRect fill_rect;
} DgcCreditCrawlRenderer;

long dgc_credit_crawl_line_depth(const DgcCreditCrawlConfig *config,
                                 unsigned long ticks, unsigned line_index);
int dgc_credit_crawl_project_y(const DgcCreditCrawlConfig *config,
                               long depth);
void dgc_credit_crawl_render(const DgcCreditCrawlConfig *config,
                             const DgcCreditCrawlRenderer *renderer,
                             const DgcCreditCrawlLine *lines,
                             unsigned line_count, unsigned long ticks,
                             unsigned pass, int center_x);
int dgc_credit_crawl_finished(const DgcCreditCrawlConfig *config,
                              unsigned line_count, unsigned long ticks);

#ifdef __cplusplus
}
#endif

#endif
