/*
/*
 * CairoDSL
 * Copyright (C) 2026 Damien Warin
 *
 * SPDX-License-Identifier: GPL-3.0-only
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License
 * version 3 only, as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef CANVACTX_H_
#define CANVACTX_H_

#ifndef NOSDL
#include <SDL2/SDL.h>
#endif
#include <cairo.h>
#include <inttypes.h>
#include <String.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum canva_ctx_auto_draw_mode
{
	None = 0,
	Fill,
	Stroke,
	FillStroke,
	StrokeFill
} CanvaCtxAutoDrawMode;

typedef enum canva_ctx_output_mode
{
#ifndef NOSDL
	SDL,
#endif
	PNG,
	SVG
}CanvaCtxOutputMode;

typedef struct canva_ctx_text_extent
{
    double x_bearing;
    double y_bearing;
    double width;
    double height;
    double x_advance;
    double y_advance;
}CanvaCtxTextExtent;

typedef struct canva_ctx_font_extent
{
    double ascent;
    double descent;
    double height;
    double max_x_advance;
    double max_y_advance;
} CanvaCtxFontExtent;

typedef struct {
    int width;
    int height;
    int pitch;
    uint32_t *pixels;
#ifndef NOSDL
    SDL_Texture *texture;
#endif

    CanvaCtxOutputMode output_mode;
    String output_buffer;

    cairo_surface_t *surface;
    cairo_pattern_t **patterns;
    size_t nb_patterns;
    cairo_t *cr;
    double default_stroke_color[4];
    double default_fill_color[4];
    double text_color[4];
    bool text_color_is_set;
    CanvaCtxAutoDrawMode default_auto_draw_mode;
    bool pending_path;
    bool color_set_up;

} CanvaCtx;

#include <CanvaCtx.proto.h>

#ifndef NOSDL

void CanvaCtx_set_texture(CanvaCtx *, SDL_Texture *);
void CanvaCtx_update_display(CanvaCtx *);

#endif

#ifdef __cplusplus
}
#endif


#endif /* CANVACTX_H_ */
