/*
 * Tilemap Town client for 3DS
 *
 * Copyright (C) 2023-2026 NovaSquirrel
 *
 * This program is free software: you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 3 of the
 * License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
#include <stdlib.h>
#include <stdint.h>
#include <stdarg.h>
#include <stdint.h>
#include <string.h>
#include "util.h"
#include "vwf.h"

static C3D_Tex gfx_font_tex;
static bool vwf_dirty = true;

char vwf_buffer[VWF_BUFFER_ROW_COUNT][VWF_BUFFER_ROW_SIZE];

bool vwf_init() {
	if (!ctr_load_t3x(&gfx_font_tex, "romfs:/gfx_font.t3x", TEXTURE_TARGET_VRAM)) {
		return false;
	}

	vwf_clear();
	return true;
}

void vwf_exit() {
	C3D_TexDelete(&gfx_font_tex);
}

void vwf_clear() {
	memset(vwf_buffer, 0, sizeof(vwf_buffer));
}

void vwf_insert_row(const char *text) {
	memmove(vwf_buffer[0], vwf_buffer[1], sizeof(vwf_buffer) - sizeof(vwf_buffer[0]));
	strcpy(vwf_buffer[VWF_BUFFER_ROW_COUNT-1], text);
	vwf_dirty = true;
}

void vwf_draw() {
	for(int i=0; i<VWF_BUFFER_ROW_COUNT; i++) {
		vwf_draw_string(4, i*8, vwf_buffer[i]);
	}

	vwf_dirty = false;
}

bool vwf_needs_draw() {
	return vwf_dirty;
}

// based on https://en.cppreference.com/cpp/io/c/vfprintf
void vwf_log(const char* fmt, ...) {
	// Create the string
	va_list args1;
	va_start(args1, fmt);
	va_list args2;
	va_copy(args2, args1);
	size_t size = vsnprintf(NULL, 0, fmt, args1)+1;
	char *buffer = malloc(size);
	if(!buffer) {
		va_end(args1);
		va_end(args2);
		return;
	}
	va_end(args1);
	vsnprintf(buffer, size, fmt, args2);
	va_end(args2);

	// Turn the string into lines for the logs
	for(int read_index = 0; buffer[read_index]; read_index++) {
		char output[VWF_BUFFER_ROW_SIZE] = "";
		int line_width = 4, write_index = 0;
		bool output_is_empty = true;
		while(buffer[read_index]) {
			char c = buffer[read_index++];
			if((line_width > 320-16) || (c == '\n')) {
				if(!output_is_empty) {
					output[write_index] = 0;
					vwf_insert_row(output);

					// Next line is indented a bit
					output[0] = ' ';
					output[1] = ' ';
					write_index = 2;
					line_width = 4 + vwf_char_width(' ')*2;
					output_is_empty = true;
				}
			}
			int char_size = vwf_char_width(c);
			if(char_size <= 0)
				continue;
			output_is_empty = false;
			line_width += char_size;
			output[write_index++] = c;
		}
		/*
		if (!buffer[read_index+1] && !output_is_empty) {
			output[write_index] = 0;
			vwf_insert_row(output);
		}
		*/
	}

	free(buffer);
}

void vwf_draw_char(int draw_x, int draw_y, char c) {
	Tex3DS_SubTexture subtexture = calc_subtexture(gfx_font_tex.width, gfx_font_tex.height, 8, 8, c&15, 7-(c/16));
	C2D_Image new_image = {&gfx_font_tex, &subtexture};
	C2D_DrawImageAt(new_image, draw_x, draw_y, 0, NULL, 1.0f, 1.0f);
}

int vwf_draw_string(int draw_x, int draw_y, const char *text) {
	while(*text) {
		vwf_draw_char(draw_x, draw_y, *text);
		draw_x += vwf_char_width(*text);
		if(draw_x >= 320)
			break;
		text++;
	}
	return draw_x;
}

static uint8_t vwf_char_width_table[] = { // 128 entries
	3,2,4,6,5,5,6,2,4,4,6,5,2,5,2,5,5,5,5,5,5,5,5,5,5,5,2,2,5,5,5,5,8,6,6,6,6,6,6,6,6,2,3,6,6,7,6,6,6,6,6,6,6,6,6,7,6,6,6,4,5,4,6,5,3,5,5,5,5,5,4,5,5,2,3,5,3,6,5,5,5,5,4,5,4,5,5,6,5,5,5,5,2,5,5,6,8,8,8,8,6,6,6,6,8,8,8,8,8,8,6,6,8,8,6,6,6,6,8,8,8,6,8,0,0,0,0,0
};

int vwf_char_width(char c) {
	if(c >= 32 && c <= 127) {
		return vwf_char_width_table[c - 32];
	}
	return 0;
}
