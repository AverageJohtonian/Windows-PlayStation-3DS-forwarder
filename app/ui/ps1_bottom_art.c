#include "app_paths.h"
#include "ps1_bottom_art.h"
#include <3ds.h>
#include <citro2d.h>
#include <png.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "app_log.h"
#include "covers_png.h"

#define PS1_BOTTOM_ART_DIR "romfs:/ps1/bottom-art"
#define ART_WIDTH 320
#define ART_HEIGHT 240
/* PICA textures require power-of-two dimensions. Keep the actual 320x240
 * picture at native resolution inside a 512x256 RGB565 texture. */
#define ART_TEX_W 512
#define ART_TEX_H 256
#define ART_PACK_BYTES (ART_TEX_W * ART_TEX_H * 2)

static C3D_Tex art_texture;
static Tex3DS_SubTexture art_sub;
static bool art_texture_ok;
static int art_width, art_height;

static const uint8_t art_bayer[4][4] = {
	{ 0, 8, 2, 10 }, { 12, 4, 14, 6 }, { 3, 11, 1, 9 }, { 15, 7, 13, 5 },
};

static inline unsigned art_quant(unsigned v, unsigned top, unsigned dither)
{
	unsigned q = v * top * 16 / 255;
	q = (q + dither) >> 4;
	return q > top ? top : q;
}

/* PICA200 8x8 Morton-tiled RGB565 layout. The picture is copied without
 * resizing; unused texture texels repeat the last row/column. */
static void art_pack(const uint32_t *rgba, int w, int h, uint16_t *out)
{
	for (int y = 0; y < ART_TEX_H; y++) {
		int sy = y < h ? y : h - 1;
		for (int x = 0; x < ART_TEX_W; x++) {
			int sx = x < w ? x : w - 1;
			uint32_t c = rgba[sy * w + sx];
			unsigned d = art_bayer[y & 3][x & 3];
			unsigned r = art_quant(c >> 24, 31, d);
			unsigned g = art_quant((c >> 16) & 255, 63, d);
			unsigned b = art_quant((c >> 8) & 255, 31, d);
			unsigned tx = x & 7, ty = y & 7;
			unsigned z = (tx & 1) | (ty & 1) << 1 |
				(tx & 2) << 1 | (ty & 2) << 2 |
				(tx & 4) << 2 | (ty & 4) << 3;
			unsigned tile = ((y >> 3) * (ART_TEX_W / 8) + (x >> 3)) * 64;
			out[tile + z] = (uint16_t)(r << 11 | g << 5 | b);
		}
	}
}

static bool png_is_320x240(const char *path)
{
	png_image image = { .version = PNG_IMAGE_VERSION };
	if (!png_image_begin_read_from_file(&image, path)) {
		png_image_free(&image);
		return false;
	}
	bool ok = image.width == ART_WIDTH && image.height == ART_HEIGHT;
	png_image_free(&image);
	return ok;
}

static bool art_try_load(const char *path)
{
	if (!png_is_320x240(path))
		return false;

	int w = 0, h = 0;
	uint32_t *rgba = covers_png_decode(NULL, 0, path, ART_TEX_W, &w, &h);
	if (!rgba || w != ART_WIDTH || h != ART_HEIGHT) {
		free(rgba);
		return false;
	}
	if (!C3D_TexInit(&art_texture, ART_TEX_W, ART_TEX_H, GPU_RGB565)) {
		free(rgba);
		return false;
	}
	art_texture_ok = true;
	C3D_TexSetFilter(&art_texture, GPU_LINEAR, GPU_LINEAR);
	C3D_TexSetWrap(&art_texture, GPU_CLAMP_TO_EDGE, GPU_CLAMP_TO_EDGE);
	art_pack(rgba, w, h, (uint16_t *)art_texture.data);
	GSPGPU_FlushDataCache(art_texture.data, ART_PACK_BYTES);
	free(rgba);

	art_width = w;
	art_height = h;
	art_sub = (Tex3DS_SubTexture){
		w, h, 0.0f, 1.0f, (float)w / ART_TEX_W, 1.0f - (float)h / ART_TEX_H
	};
	return true;
}

static void art_rom_stem(const char *path, char *out, size_t cap)
{
	const char *base = strrchr(path ? path : "", '/');
	base = base ? base + 1 : path ? path : "";
	const char *dot = strrchr(base, '.');
	size_t n = dot && dot != base ? (size_t)(dot - base) : strlen(base);
	if (n >= cap) n = cap - 1;
	for (size_t i = 0; i < n; i++) {
		unsigned char c = (unsigned char)base[i];
		out[i] = (c < 32 || c == '/' || c == '\\' || c == ':') ? '_' : (char)c;
	}
	out[n] = 0;
}

bool ps1_bottom_art_load(const char *rom_path)
{
	ps1_bottom_art_release();

	char stem[96], path[PATH_LEN];
	art_rom_stem(rom_path, stem, sizeof(stem));
	if (stem[0]) {
		snprintf(path, sizeof(path), "%s/%s.png", PS1_BOTTOM_ART_DIR, stem);
		if (art_try_load(path)) {
			log_printf("bottom art: loaded %s\n", path);
			return true;
		}
	}
	snprintf(path, sizeof(path), "%s/default.png", PS1_BOTTOM_ART_DIR);
	if (art_try_load(path)) {
		log_printf("bottom art: loaded default %s\n", path);
		return true;
	}
	log_printf("bottom art: no 320x240 PNG for %s (black fallback)\n", rom_path ? rom_path : "(unknown ROM)");
	return false;
}

void ps1_bottom_art_draw(void)
{
	C2D_DrawRectSolid(0, 0, 0.05f, ART_WIDTH, ART_HEIGHT, 0xff000000);
	if (!art_texture_ok)
		return;
	C2D_Image image = { &art_texture, &art_sub };
	C2D_DrawImageAt(image, 0, 0, 0.04f, NULL,
		(float)ART_WIDTH / art_width, (float)ART_HEIGHT / art_height);
}

void ps1_bottom_art_release(void)
{
	if (art_texture_ok) {
		C3D_TexDelete(&art_texture);
		art_texture_ok = false;
	}
	art_width = art_height = 0;
	memset(&art_sub, 0, sizeof(art_sub));
}
