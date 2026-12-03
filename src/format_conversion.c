#include <stddef.h>
#include <stdint.h>
#include "format_conversion.h"

#define CLIP(x) ((x) > 255 ? 255 : ((x) < 0 ? 0 : x))
#define AVERAGE(a, b) (((a) / 2) + ((b) / 2) + ((a) & (b) & 1))

#define RGB2Y(R, G, B) CLIP(( (  66 * (R) + 129 * (G) +  25 * (B) + 128) >> 8) +  16)
#define RGB2U(R, G, B) CLIP(( ( -38 * (R) -  74 * (G) + 112 * (B) + 128) >> 8) + 128)
#define RGB2V(R, G, B) CLIP(( ( 112 * (R) -  94 * (G) -  18 * (B) + 128) >> 8) + 128)

static void r8g8b8a8_to_yuy2_ref(const unsigned char *rgba, unsigned char *yuy2, int in_stride, int width, int height)
{
	int i, j;

	for (i = 0; i < height; i++) {
		for (j = 0; j < width; j+=2) {
			const unsigned char *rgbap = &rgba[4 * (j + i * in_stride)];
			unsigned char *yuy2p = &yuy2[2 * (j + i * width)];

			unsigned char p0_r = rgbap[0 + 0],
			              p0_g = rgbap[0 + 1],
			              p0_b = rgbap[0 + 2];

			unsigned char p1_r = rgbap[4 + 0],
			              p1_g = rgbap[4 + 1],
			              p1_b = rgbap[4 + 2];

			unsigned char sub_r = AVERAGE(p0_r, p1_r);
			unsigned char sub_g = AVERAGE(p0_g, p1_g);
			unsigned char sub_b = AVERAGE(p0_b, p1_b);
			unsigned char y0 = RGB2Y(p0_r, p0_g, p0_b);
			unsigned char y1 = RGB2Y(p1_r, p1_g, p1_b);
			unsigned char u = RGB2U(sub_r, sub_g, sub_b);
			unsigned char v = RGB2V(sub_r, sub_g, sub_b);

			yuy2p[0] = y0;
			yuy2p[1] = u;
			yuy2p[2] = y1;
			yuy2p[3] = v;
		}
	}
}

static void r5g6b5_to_yuy2_ref(const unsigned char *rgb, unsigned char *yuy2, int in_stride, int width, int height)
{
	int i, j;

	for (i = 0; i < height; i++) {
		for (j = 0; j < width; j+=2) {
			const unsigned short *rgbp = (unsigned short *)&rgb[2 * (j + i * in_stride)];
			unsigned char *yuy2p = &yuy2[2 * (j + i * width)];

			unsigned short p0 = rgbp[0];
			unsigned short p1 = rgbp[1];

			unsigned char p0_r = p0 & 0x1F,
			              p0_g = (p0 >> 5) & 0x3F,
			              p0_b = (p0 >> 11) & 0x1F;

			unsigned char p1_r = p1 & 0x1F,
			              p1_g = (p1 >> 5) & 0x3F,
			              p1_b = (p1 >> 11) & 0x1F;

			p0_r = (p0_r * 527 + 23) >> 6;
			p0_g = (p0_g * 259 + 33) >> 6;
			p0_b = (p0_b * 527 + 23) >> 6;

			p1_r = (p1_r * 527 + 23) >> 6;
			p1_g = (p1_g * 259 + 33) >> 6;
			p1_b = (p1_b * 527 + 23) >> 6;

			unsigned char sub_r = AVERAGE(p0_r, p1_r);
			unsigned char sub_g = AVERAGE(p0_g, p1_g);
			unsigned char sub_b = AVERAGE(p0_b, p1_b);
			unsigned char y0 = RGB2Y(p0_r, p0_g, p0_b);
			unsigned char y1 = RGB2Y(p1_r, p1_g, p1_b);
			unsigned char u = RGB2U(sub_r, sub_g, sub_b);
			unsigned char v = RGB2V(sub_r, sub_g, sub_b);

			yuy2p[0] = y0;
			yuy2p[1] = u;
			yuy2p[2] = y1;
			yuy2p[3] = v;
		}
	}
}

static void r5g5b5a1_to_yuy2_ref(const unsigned char *rgba, unsigned char *yuy2, int in_stride, int width, int height)
{
	int i, j;

	for (i = 0; i < height; i++) {
		for (j = 0; j < width; j+=2) {
			const unsigned short *rgbap = (unsigned short *)&rgba[2 * (j + i * in_stride)];
			unsigned char *yuy2p = &yuy2[2 * (j + i * width)];

			unsigned short p0 = rgbap[0];
			unsigned short p1 = rgbap[1];

			unsigned char p0_r = p0 & 0x1F,
			              p0_g = (p0 >> 5) & 0x1F,
			              p0_b = (p0 >> 10) & 0x1F;

			unsigned char p1_r = p1 & 0x1F,
			              p1_g = (p1 >> 5) & 0x1F,
			              p1_b = (p1 >> 10) & 0x1F;

			p0_r = (p0_r * 527 + 23) >> 6;
			p0_g = (p0_g * 527 + 23) >> 6;
			p0_b = (p0_b * 527 + 23) >> 6;

			p1_r = (p1_r * 527 + 23) >> 6;
			p1_g = (p1_g * 527 + 23) >> 6;
			p1_b = (p1_b * 527 + 23) >> 6;

			unsigned char sub_r = AVERAGE(p0_r, p1_r);
			unsigned char sub_g = AVERAGE(p0_g, p1_g);
			unsigned char sub_b = AVERAGE(p0_b, p1_b);
			unsigned char y0 = RGB2Y(p0_r, p0_g, p0_b);
			unsigned char y1 = RGB2Y(p1_r, p1_g, p1_b);
			unsigned char u = RGB2U(sub_r, sub_g, sub_b);
			unsigned char v = RGB2V(sub_r, sub_g, sub_b);

			yuy2p[0] = y0;
			yuy2p[1] = u;
			yuy2p[2] = y1;
			yuy2p[3] = v;
		}
	}
}

static void r4g4b4a4_to_yuy2_ref(const unsigned char *rgba, unsigned char *yuy2, int in_stride, int width, int height)
{
	int i, j;

	for (i = 0; i < height; i++) {
		for (j = 0; j < width; j+=2) {
			const unsigned short *rgbap = (unsigned short *)&rgba[2 * (j + i * in_stride)];
			unsigned char *yuy2p = &yuy2[2 * (j + i * width)];

			unsigned short p0 = rgbap[0];
			unsigned short p1 = rgbap[1];

			unsigned char p0_r = (p0 & 0xF) << 4,
			              p0_g = ((p0 >> 4) & 0xF) << 4,
			              p0_b = ((p0 >> 8) & 0xF) << 4;

			unsigned char p1_r = (p1 & 0xF) << 4,
			              p1_g = ((p1 >> 4) & 0xF) << 4,
			              p1_b = ((p1 >> 8) & 0xF) << 4;

			unsigned char sub_r = AVERAGE(p0_r, p1_r);
			unsigned char sub_g = AVERAGE(p0_g, p1_g);
			unsigned char sub_b = AVERAGE(p0_b, p1_b);
			unsigned char y0 = RGB2Y(p0_r, p0_g, p0_b);
			unsigned char y1 = RGB2Y(p1_r, p1_g, p1_b);
			unsigned char u = RGB2U(sub_r, sub_g, sub_b);
			unsigned char v = RGB2V(sub_r, sub_g, sub_b);

			yuy2p[0] = y0;
			yuy2p[1] = u;
			yuy2p[2] = y1;
			yuy2p[3] = v;
		}
	}
}

/*
 * Fast converters. These do the same BT.601 conversion as the reference code
 * above, with 32-bit loads (two pixels per load), no clipping (the results are
 * provably inside 16..235 / 16..240) and, for the 16-bit formats, small lookup
 * tables that already include the expansion of each component to 8 bits. The
 * chroma of a pixel pair is computed from the sum of the two pixels instead of
 * from their rounded average; the difference is at most one level.
 *
 * Alignment is checked first; anything unusual takes the reference path.
 */

struct csc_tab {
	int y_r[32], u_r[32], v_r[32];
	int y_g[64], u_g[64], v_g[64];
	int y_b[32], u_b[32], v_b[32];
};

static struct csc_tab tab565, tab5551, tab4444;
static int tabs_ready;

static void tab_set_r(struct csc_tab *t, int i, int v)
{
	t->y_r[i] = 66 * v;
	t->u_r[i] = -38 * v;
	t->v_r[i] = 112 * v;
}

static void tab_set_g(struct csc_tab *t, int i, int v)
{
	t->y_g[i] = 129 * v;
	t->u_g[i] = -74 * v;
	t->v_g[i] = -94 * v;
}

static void tab_set_b(struct csc_tab *t, int i, int v)
{
	t->y_b[i] = 25 * v;
	t->u_b[i] = 112 * v;
	t->v_b[i] = -18 * v;
}

static void tabs_init(void)
{
	int i;

	for (i = 0; i < 32; i++) {
		int v = (i * 527 + 23) >> 6;

		tab_set_r(&tab565, i, v);
		tab_set_b(&tab565, i, v);
		tab_set_r(&tab5551, i, v);
		tab_set_g(&tab5551, i, v);
		tab_set_b(&tab5551, i, v);
	}
	for (i = 0; i < 64; i++)
		tab_set_g(&tab565, i, (i * 259 + 33) >> 6);
	for (i = 0; i < 16; i++) {
		int v = i << 4;

		tab_set_r(&tab4444, i, v);
		tab_set_g(&tab4444, i, v);
		tab_set_b(&tab4444, i, v);
	}
	tabs_ready = 1;
}

#define DEFINE_CSC16(NAME, REF, TAB, RS, RM, GS, GM, BS, BM)					\
void NAME(const unsigned char *rgb, unsigned char *yuy2, int in_stride, int width, int height)	\
{												\
	const struct csc_tab *t = &(TAB);							\
	int i, j;										\
												\
	if ((((uintptr_t)rgb | (unsigned int)(in_stride * 2)) & 3) || ((uintptr_t)yuy2 & 1) ||	\
	    (width & 1)) {									\
		REF(rgb, yuy2, in_stride, width, height);					\
		return;										\
	}											\
	if (!tabs_ready)									\
		tabs_init();									\
	for (i = 0; i < height; i++) {								\
		const uint32_t *s = (const uint32_t *)(rgb + 2 * (size_t)i * (size_t)in_stride);	\
		uint16_t *d = (uint16_t *)(yuy2 + 2 * (size_t)i * (size_t)width);		\
												\
		for (j = 0; j < width; j += 2) {						\
			uint32_t w = *s++;							\
			uint32_t p0 = w & 0xFFFF, p1 = w >> 16;					\
			unsigned int r0 = (p0 >> (RS)) & (RM), g0 = (p0 >> (GS)) & (GM),	\
				     b0 = (p0 >> (BS)) & (BM);					\
			unsigned int r1 = (p1 >> (RS)) & (RM), g1 = (p1 >> (GS)) & (GM),	\
				     b1 = (p1 >> (BS)) & (BM);					\
			int y0 = ((t->y_r[r0] + t->y_g[g0] + t->y_b[b0] + 128) >> 8) + 16;	\
			int y1 = ((t->y_r[r1] + t->y_g[g1] + t->y_b[b1] + 128) >> 8) + 16;	\
			int u = ((t->u_r[r0] + t->u_r[r1] + t->u_g[g0] + t->u_g[g1] +		\
				  t->u_b[b0] + t->u_b[b1] + 256) >> 9) + 128;			\
			int v = ((t->v_r[r0] + t->v_r[r1] + t->v_g[g0] + t->v_g[g1] +		\
				  t->v_b[b0] + t->v_b[b1] + 256) >> 9) + 128;			\
												\
			d[0] = (uint16_t)(y0 | (u << 8));					\
			d[1] = (uint16_t)(y1 | (v << 8));					\
			d += 2;									\
		}										\
	}											\
}

/* PSP 16-bit formats keep red in the low bits. */
DEFINE_CSC16(r5g6b5_to_yuy2, r5g6b5_to_yuy2_ref, tab565, 0, 0x1F, 5, 0x3F, 11, 0x1F)
DEFINE_CSC16(r5g5b5a1_to_yuy2, r5g5b5a1_to_yuy2_ref, tab5551, 0, 0x1F, 5, 0x1F, 10, 0x1F)
DEFINE_CSC16(r4g4b4a4_to_yuy2, r4g4b4a4_to_yuy2_ref, tab4444, 0, 0xF, 4, 0xF, 8, 0xF)

void r8g8b8a8_to_yuy2(const unsigned char *rgba, unsigned char *yuy2, int in_stride, int width, int height)
{
	int i, j;

	if (((uintptr_t)rgba & 3) || ((uintptr_t)yuy2 & 1) || (width & 1)) {
		r8g8b8a8_to_yuy2_ref(rgba, yuy2, in_stride, width, height);
		return;
	}
	for (i = 0; i < height; i++) {
		const uint32_t *s = (const uint32_t *)(rgba + 4 * (size_t)i * (size_t)in_stride);
		uint16_t *d = (uint16_t *)(yuy2 + 2 * (size_t)i * (size_t)width);

		for (j = 0; j < width; j += 2) {
			uint32_t w0 = s[0], w1 = s[1];
			int r0 = (int)(w0 & 0xFF), g0 = (int)((w0 >> 8) & 0xFF), b0 = (int)((w0 >> 16) & 0xFF);
			int r1 = (int)(w1 & 0xFF), g1 = (int)((w1 >> 8) & 0xFF), b1 = (int)((w1 >> 16) & 0xFF);
			int y0 = ((66 * r0 + 129 * g0 + 25 * b0 + 128) >> 8) + 16;
			int y1 = ((66 * r1 + 129 * g1 + 25 * b1 + 128) >> 8) + 16;
			int rs = r0 + r1, gs = g0 + g1, bs = b0 + b1;
			int u = ((-38 * rs - 74 * gs + 112 * bs + 256) >> 9) + 128;
			int v = ((112 * rs - 94 * gs - 18 * bs + 256) >> 9) + 128;

			s += 2;
			d[0] = (uint16_t)(y0 | (u << 8));
			d[1] = (uint16_t)(y1 | (v << 8));
			d += 2;
		}
	}
}
