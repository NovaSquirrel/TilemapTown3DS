#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include <3ds.h>
#include <citro2d.h>
#include <citro3d.h>
#include <tex3ds.h>

#include "util.h"

/*
Copyright (c) 2018, 2023 Adrian "asie" Siekierka

Permission to use, copy, modify, and distribute this software for any
purpose with or without fee is hereby granted, provided that the above
copyright notice and this permission notice appear in all copies.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
WITH REGARD TO THIS SOFTWARE.
*/

bool ctr_load_t3x(C3D_Tex* tex, const char* name, ctr_texture_target_t loc) {
	FILE *file;
	file = fopen(name, "rb");
	if (file == NULL) return false;
	Tex3DS_TextureImportStdio(file, tex, NULL, loc == TEXTURE_TARGET_VRAM);
	fclose(file);
	return true;
}

/*
Copyright (c) 2021 Devine Lu Linvega
Copyright (c) 2021 Andrew Alderwick

Permission to use, copy, modify, and distribute this software for any
purpose with or without fee is hereby granted, provided that the above
copyright notice and this permission notice appear in all copies.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
WITH REGARD TO THIS SOFTWARE.
*/

int
clamp(int val, int min, int max)
{
	return (val >= min) ? (val <= max) ? val : max : min;
}

int
next_power_of_two(int val)
{
	val--;
	val |= val >> 1;
	val |= val >> 2;
	val |= val >> 4;
	val |= val >> 8;
	val |= val >> 16;
	return val + 1;
}

/*
Copyright 2026, NovaSquirrel

Copying and distribution of this file, with or without modification, are permitted in any medium without royalty, provided the copyright notice and this notice are preserved. This file is offered as-is, without any warranty.
*/

Tex3DS_SubTexture calc_subtexture(int width, int height, int tile_width, int tile_height, int tile_x, int tile_y) {
	// tile_y is 0 at the bottom row, and 1 the next row up, etc.
	Tex3DS_SubTexture out;
	out.width  = tile_width;
	out.height = tile_height;

	float one_tile_x = (width / tile_width);
	float one_tile_y = (height / tile_height);
	out.left   = (float)(tile_x+0)/one_tile_x;
	out.bottom = (float)(tile_y+0)/one_tile_y;
	out.right  = (float)(tile_x+1)/one_tile_x;
	out.top    = (float)(tile_y+1)/one_tile_y;
	return out;
}
