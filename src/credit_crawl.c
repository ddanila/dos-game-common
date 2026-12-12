#include "dosgame/credit_crawl.h"

#include <string.h>

static int scaled_offset(int value, int scale)
{
    long scaled = (long)value * scale;
    if (scaled >= 0) return (int)(scaled / 256L);
    return -(int)((-scaled + 255L) / 256L);
}

long dgc_credit_crawl_line_depth(const DgcCreditCrawlConfig *config,
                                 unsigned long ticks, unsigned line_index)
{
    unsigned long scroll;
    if (config == 0 || config->scroll_denominator == 0) return 0;
    scroll = ticks * config->scroll_numerator / config->scroll_denominator;
    return config->near_depth + (long)scroll -
           (long)line_index * config->line_spacing * config->depth_per_pixel;
}

int dgc_credit_crawl_project_y(const DgcCreditCrawlConfig *config,
                               long depth)
{
    if (config == 0 || depth <= 0) return 0;
    return config->horizon_y + (int)(config->y_focal / depth);
}

static void draw_run(const DgcCreditCrawlRenderer *renderer, int center_x,
                     int start, int end, int scale, int y0, int y1,
                     unsigned char color)
{
    int x0 = center_x + scaled_offset(start, scale);
    int x1 = center_x + scaled_offset(end, scale);
    if (x1 <= x0) x1 = x0 + 1;
    renderer->fill_rect(renderer->context, x0, y0, x1 - x0, y1 - y0, color);
}

static void draw_text(const DgcCreditCrawlConfig *config,
                      const DgcCreditCrawlRenderer *renderer,
                      const char *text, long line_depth,
                      unsigned char color, unsigned pass, int center_x)
{
    int source_width = (int)strlen(text) * (int)config->glyph_advance -
                       ((int)config->glyph_advance -
                        (int)config->glyph_width);
    int source_left = -source_width / 2;
    unsigned row;

    for (row = 0; row < config->glyph_height; ++row) {
        long top_depth = line_depth - (long)row * config->depth_per_pixel;
        long bottom_depth = top_depth - config->depth_per_pixel;
        long middle_depth;
        int y0, y1, scale;
        unsigned character;
        int source_x = 0;
        int run_start = -1;

        if ((row & 1U) != pass) continue;
        if (bottom_depth <= 0) continue;
        y0 = dgc_credit_crawl_project_y(config, top_depth);
        y1 = dgc_credit_crawl_project_y(config, bottom_depth);
        if (y1 <= y0) continue;
        middle_depth = (top_depth + bottom_depth) / 2;
        scale = (int)(config->x_focal * 256L / middle_depth);

        /* Project horizontal font runs instead of individual pixels. This
         * keeps each row trapezoidal and is friendly to planar VGA writers. */
        for (character = 0; text[character] != '\0'; ++character) {
            unsigned column;
            for (column = 0; column < config->glyph_advance;
                 ++column, ++source_x) {
                int lit = column < config->glyph_width &&
                          renderer->glyph_pixel(renderer->context,
                                                text[character], row, column);
                if (lit && run_start < 0) run_start = source_x;
                if (!lit && run_start >= 0) {
                    draw_run(renderer, center_x, source_left + run_start,
                             source_left + source_x, scale, y0, y1, color);
                    run_start = -1;
                }
            }
        }
        if (run_start >= 0)
            draw_run(renderer, center_x, source_left + run_start,
                     source_left + source_x, scale, y0, y1, color);
    }
}

static int valid_config(const DgcCreditCrawlConfig *config)
{
    return config != 0 && config->depth_per_pixel > 0 &&
           config->glyph_height != 0 && config->glyph_width != 0 &&
           config->glyph_advance >= config->glyph_width &&
           config->scroll_denominator != 0;
}

void dgc_credit_crawl_render(const DgcCreditCrawlConfig *config,
                             const DgcCreditCrawlRenderer *renderer,
                             const DgcCreditCrawlLine *lines,
                             unsigned line_count, unsigned long ticks,
                             unsigned pass, int center_x)
{
    unsigned line;
    if (!valid_config(config) || renderer == 0 || renderer->glyph_pixel == 0 ||
        renderer->fill_rect == 0 || lines == 0) return;

    pass &= 1U;
    for (line = 0; line < line_count; ++line) {
        long depth = dgc_credit_crawl_line_depth(config, ticks, line);
        int y;
        if (depth <= 0 || lines[line].text == 0) continue;
        y = dgc_credit_crawl_project_y(config, depth);
        if (y < config->viewport_top - (int)config->view_margin_top ||
            y > config->viewport_bottom + (int)config->view_margin_bottom)
            continue;
        draw_text(config, renderer, lines[line].text, depth,
                  lines[line].color, pass, center_x);
    }
}

int dgc_credit_crawl_finished(const DgcCreditCrawlConfig *config,
                              unsigned line_count, unsigned long ticks)
{
    long depth;
    long glyph_depth;
    if (!valid_config(config) || line_count == 0)
        return 1;
    depth = dgc_credit_crawl_line_depth(config, ticks, line_count - 1);
    glyph_depth = (long)config->glyph_height * config->depth_per_pixel;
    return depth > glyph_depth &&
           dgc_credit_crawl_project_y(config, depth - glyph_depth) <
               config->viewport_top;
}
