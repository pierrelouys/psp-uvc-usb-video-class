#include <stddef.h>
#include <stdint.h>
#include "format_conversion.h"
#ifndef UVC_NOME
#define UVC_NOME 0
#endif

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

#if !UVC_NOME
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
#endif

#if UVC_NOME
/*
 * uvc_nome converter: VFPU, 8 pixels per iteration (the ME is not available in this build, so the
 * CPU/VFPU converts). The calling thread must have PSP_THREAD_ATTR_VFPU (see PSP_MAIN_THREAD_ATTR in main.c).
 *
 * One lv.q loads 4 words = 8 pixels. vus2i.s splits each word into its two pixels, written as the ROWS
 * of a matrix, so its columns are the 4 even pixels and the 4 odd pixels. The 16-bit pixel is turned into
 * x = p / 65536 and the colour fields are peeled off from the top (floor(x * 2^n), subtract, repeat),
 * all on 4-wide vectors. Y of both vectors, and U / V from their sum (the pair average), are then
 * lane-wise. They end up as the COLUMNS (Y0, U, Y1, V) of one matrix, so its ROWS are the output
 * words: vi2uc.q packs each row to 4 bytes (clamped, byte 0 = lane x) and one usv.q stores 8 pixels.
 *
 * ASSUMPTION to verify on hardware: vus2i leaves the 16-bit value shifted left by 15 (VUS2I_SHIFT).
 * If the picture is garbage and every other thing is right, this is the one constant to change.
 */
#ifndef VUS2I_SHIFT
#define VUS2I_SHIFT 15
#endif
#define VSTR2(x) #x
#define VSTR(x) VSTR2(x)

static inline uint32_t f2bits(float f)
{
	union { float f; uint32_t u; } c;

	c.f = f;
	return c.u;
}

/* Coefficients for the 12 constant slots (S710..S713, S720..S723, S730..S733).
 * a: alpha bits on top, bb/gb/rb: width of the colour fields, from the top down. */
static void vfpu_csc_consts(uint32_t k[12], int a, int bb, int gb, int rb)
{
	float rmax = (float)((1 << rb) - 1), gmax = (float)((1 << gb) - 1), bmax = (float)((1 << bb) - 1);
	/* components as they appear in the vectors: R = integer, G = G / 2^(a+bb+gb), B = B / 2^(a+bb) */
	float gs = (float)(1 << (a + bb + gb)) * 255.0f / gmax;
	float bs = (float)(1 << (a + bb)) * 255.0f / bmax;
	float rs = 255.0f / rmax;

	/* Y: 0.5 added to every offset so the final truncation rounds to nearest */
	k[0] = f2bits(66.0f / 256.0f * rs);
	k[1] = f2bits(129.0f / 256.0f * gs);
	k[2] = f2bits(25.0f / 256.0f * bs);
	k[3] = f2bits(16.5f);
	/* U, V: computed from the SUM of the two pixels of a pair, so every coefficient carries 1/2 */
	k[4] = f2bits(-38.0f / 512.0f * rs);
	k[5] = f2bits(-74.0f / 512.0f * gs);
	k[6] = f2bits(112.0f / 512.0f * bs);
	k[7] = f2bits(128.5f);
	k[8] = f2bits(112.0f / 512.0f * rs);
	k[9] = f2bits(-94.0f / 512.0f * gs);
	k[10] = f2bits(-18.0f / 512.0f * bs);
	k[11] = f2bits(128.5f);
}

#define VFPU_LOAD_CONSTS(k)								\
	__asm__ volatile(								\
		"mtv %0, S710\n mtv %1, S711\n mtv %2, S712\n mtv %3, S713\n"		\
		"mtv %4, S720\n mtv %5, S721\n mtv %6, S722\n mtv %7, S723\n"		\
		"mtv %8, S730\n mtv %9, S731\n mtv %10, S732\n mtv %11, S733\n"		\
		: : "r"((k)[0]), "r"((k)[1]), "r"((k)[2]), "r"((k)[3]), "r"((k)[4]), "r"((k)[5]),	\
		    "r"((k)[6]), "r"((k)[7]), "r"((k)[8]), "r"((k)[9]), "r"((k)[10]), "r"((k)[11]))

/* ALPHA: asm that removes `a` alpha bits from the top of x in C300 (even) and C600 (odd), or "" */
#define DEFINE_CSC16(NAME, REF, A, BB, GB, RB, N1, N2, ALPHA)					\
void NAME(const unsigned char *rgb, unsigned char *yuy2, int in_stride, int width, int height)	\
{												\
	uint32_t k[12];										\
	int i, j;										\
												\
	if ((((uintptr_t)rgb | (unsigned int)(in_stride * 2)) & 15) || (width & 7)) {			\
		REF(rgb, yuy2, in_stride, width, height);					\
		return;										\
	}											\
	vfpu_csc_consts(k, A, BB, GB, RB);							\
	VFPU_LOAD_CONSTS(k);									\
	for (i = 0; i < height; i++) {								\
		const unsigned char *sp = rgb + 2 * (size_t)i * (size_t)in_stride;				\
		unsigned char *dp = yuy2 + 2 * (size_t)i * (size_t)width;					\
												\
		for (j = 0; j < width; j += 8, sp += 16, dp += 16) {					\
			__asm__ volatile(								\
				"lv.q C700, %0\n"							\
				"vus2i.s R200, S700\n vus2i.s R201, S701\n vus2i.s R202, S702\n vus2i.s R203, S703\n"	\
				"vi2f.q C300, C200, " VSTR(VUS2I_SHIFT + 16) "\n"				\
				"vi2f.q C600, C210, " VSTR(VUS2I_SHIFT + 16) "\n"				\
				: : "m"(*(const unsigned char (*)[16])sp));				\
			__asm__ volatile(ALPHA);							\
			__asm__ volatile(								\
				/* B (top field), then G, then R; E = even pixels, O = odd, interleaved */	\
				"vf2id.q C310, C300, " #N1 "\n vf2id.q C610, C600, " #N1 "\n"			\
				"vi2f.q C320, C310, " #N1 "\n vi2f.q C620, C610, " #N1 "\n"			\
				"vsub.q C330, C300, C320\n vsub.q C630, C600, C620\n"				\
				"vf2id.q C400, C330, " #N2 "\n vf2id.q C110, C630, " #N2 "\n"			\
				"vi2f.q C410, C400, " #N2 "\n vi2f.q C120, C110, " #N2 "\n"			\
				"vsub.q C420, C330, C410\n vsub.q C130, C630, C120\n"				\
				"vf2id.q C430, C420, 16\n vf2id.q C510, C130, 16\n"				\
				"vi2f.q C500, C430, 0\n vi2f.q C520, C510, 0\n"					\
				/* Y0 -> C000, Y1 -> C020 */						\
				"vscl.q C000, C500, S710\n vscl.q C020, C520, S710\n"				\
				"vscl.q C220, C410, S711\n vscl.q C230, C120, S711\n"				\
				"vadd.q C000, C000, C220\n vadd.q C020, C020, C230\n"				\
				"vscl.q C220, C320, S712\n vscl.q C230, C620, S712\n"				\
				"vadd.q C000, C000, C220\n vadd.q C020, C020, C230\n"				\
				"vadd.q C000, C000, C710[w,w,w,w]\n vadd.q C020, C020, C710[w,w,w,w]\n"		\
				/* sums of the pair: R -> C530, G -> C100, B -> C220 */				\
				"vadd.q C530, C500, C520\n vadd.q C100, C410, C120\n vadd.q C220, C320, C620\n"	\
				/* U -> C010, V -> C030 */						\
				"vscl.q C010, C530, S720\n vscl.q C030, C530, S730\n"				\
				"vscl.q C230, C100, S721\n vscl.q C300, C100, S731\n"				\
				"vadd.q C010, C010, C230\n vadd.q C030, C030, C300\n"				\
				"vscl.q C230, C220, S722\n vscl.q C300, C220, S732\n"				\
				"vadd.q C010, C010, C230\n vadd.q C030, C030, C300\n"				\
				"vadd.q C010, C010, C720[w,w,w,w]\n vadd.q C030, C030, C730[w,w,w,w]\n"		\
				/* bytes: float * 2^23, vi2uc takes the top byte */				\
				"vf2in.q C000, C000, 23\n vf2in.q C010, C010, 23\n"				\
				"vf2in.q C020, C020, 23\n vf2in.q C030, C030, 23\n"				\
				"vi2uc.q S100, R000\n vi2uc.q S101, R001\n vi2uc.q S102, R002\n vi2uc.q S103, R003\n"	\
				"usv.q C100, %0\n"							\
				: "=m"(*(unsigned char (*)[16])dp) : : "memory");				\
		}									\
	}											\
}

/* PSP 16-bit formats keep red in the low bits: fields from the top are B, G, R (alpha above B). */
DEFINE_CSC16(r5g6b5_to_yuy2, r5g6b5_to_yuy2_ref, 0, 5, 6, 5, 5, 11, "")
DEFINE_CSC16(r5g5b5a1_to_yuy2, r5g5b5a1_to_yuy2_ref, 1, 5, 5, 5, 6, 11,
	"vf2id.q C310, C300, 1\n vf2id.q C610, C600, 1\n"
	"vi2f.q C310, C310, 1\n vi2f.q C610, C610, 1\n"
	"vsub.q C300, C300, C310\n vsub.q C600, C600, C610\n")
DEFINE_CSC16(r4g4b4a4_to_yuy2, r4g4b4a4_to_yuy2_ref, 4, 4, 4, 4, 8, 12,
	"vf2id.q C310, C300, 4\n vf2id.q C610, C600, 4\n"
	"vi2f.q C310, C310, 4\n vi2f.q C610, C610, 4\n"
	"vsub.q C300, C300, C310\n vsub.q C600, C600, C610\n")
#else
/* PSP 16-bit formats keep red in the low bits. */
DEFINE_CSC16(r5g6b5_to_yuy2, r5g6b5_to_yuy2_ref, tab565, 0, 0x1F, 5, 0x3F, 11, 0x1F)
DEFINE_CSC16(r5g5b5a1_to_yuy2, r5g5b5a1_to_yuy2_ref, tab5551, 0, 0x1F, 5, 0x1F, 10, 0x1F)
DEFINE_CSC16(r4g4b4a4_to_yuy2, r4g4b4a4_to_yuy2_ref, tab4444, 0, 0xF, 4, 0xF, 8, 0xF)
#endif

#if UVC_NOME
#define r8g8b8a8_to_yuy2 r8g8b8a8_to_yuy2_scalar
#endif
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

#if UVC_NOME
#undef r8g8b8a8_to_yuy2
/*
 * 8888 on the VFPU, 8 pixels per iteration, same layout idea as the 16-bit converters: vuc2ifs.s turns a pixel
 * word into a quad (R,G,B,A) that is written as a ROW of a matrix, so the matrix COLUMNS are R, G, B of four
 * pixels. Even pixels go to one matrix, odd pixels to another. vi2f ..., 31 makes them 0..1 floats (vuc2i
 * replicates the byte, so the value is byte/255; if it only shifts, the error is below one level).
 */
void r8g8b8a8_to_yuy2(const unsigned char *rgba, unsigned char *yuy2, int in_stride, int width, int height)
{
	uint32_t k[12];
	int i, j;

	if ((((uintptr_t)rgba | (unsigned int)(in_stride * 4)) & 15) || (width & 7)) {
		r8g8b8a8_to_yuy2_scalar(rgba, yuy2, in_stride, width, height);
		return;
	}
	/* values are 0..1, so the coefficients carry the 255 */
	k[0] = f2bits(66.0f / 256.0f * 255.0f);
	k[1] = f2bits(129.0f / 256.0f * 255.0f);
	k[2] = f2bits(25.0f / 256.0f * 255.0f);
	k[3] = f2bits(16.5f);
	k[4] = f2bits(-38.0f / 512.0f * 255.0f);
	k[5] = f2bits(-74.0f / 512.0f * 255.0f);
	k[6] = f2bits(112.0f / 512.0f * 255.0f);
	k[7] = f2bits(128.5f);
	k[8] = f2bits(112.0f / 512.0f * 255.0f);
	k[9] = f2bits(-94.0f / 512.0f * 255.0f);
	k[10] = f2bits(-18.0f / 512.0f * 255.0f);
	k[11] = f2bits(128.5f);
	__asm__ volatile(
		"mtv %0, S510\n mtv %1, S511\n mtv %2, S512\n mtv %3, S513\n"
		"mtv %4, S520\n mtv %5, S521\n mtv %6, S522\n mtv %7, S523\n"
		"mtv %8, S530\n mtv %9, S531\n mtv %10, S532\n mtv %11, S533\n"
		: : "r"(k[0]), "r"(k[1]), "r"(k[2]), "r"(k[3]), "r"(k[4]), "r"(k[5]),
		    "r"(k[6]), "r"(k[7]), "r"(k[8]), "r"(k[9]), "r"(k[10]), "r"(k[11]));
	for (i = 0; i < height; i++) {
		const unsigned char *sp = rgba + 4 * (size_t)i * (size_t)in_stride;
		unsigned char *dp = yuy2 + 2 * (size_t)i * (size_t)width;

		for (j = 0; j < width; j += 8, sp += 32, dp += 16) {
			__asm__ volatile(
				"lv.q C700, %1\n"
				"ulv.q C710, 16 + %1\n"
				/* even pixels 0,2,4,6 -> rows of M200; odd 1,3,5,7 -> rows of M300 */
				"vuc2ifs.s R200, S700\n vuc2ifs.s R300, S701\n"
				"vuc2ifs.s R201, S702\n vuc2ifs.s R301, S703\n"
				"vuc2ifs.s R202, S710\n vuc2ifs.s R302, S711\n"
				"vuc2ifs.s R203, S712\n vuc2ifs.s R303, S713\n"
				"vi2f.q C200, C200, 31\n vi2f.q C300, C300, 31\n"
				"vi2f.q C210, C210, 31\n vi2f.q C310, C310, 31\n"
				"vi2f.q C220, C220, 31\n vi2f.q C320, C320, 31\n"
				/* Y0 -> C000, Y1 -> C020 */
				"vscl.q C000, C200, S510\n vscl.q C020, C300, S510\n"
				"vscl.q C230, C210, S511\n vscl.q C330, C310, S511\n"
				"vadd.q C000, C000, C230\n vadd.q C020, C020, C330\n"
				"vscl.q C230, C220, S512\n vscl.q C330, C320, S512\n"
				"vadd.q C000, C000, C230\n vadd.q C020, C020, C330\n"
				"vadd.q C000, C000, C510[w,w,w,w]\n vadd.q C020, C020, C510[w,w,w,w]\n"
				/* pair sums: R -> C100, G -> C110, B -> C120 */
				"vadd.q C100, C200, C300\n vadd.q C110, C210, C310\n vadd.q C120, C220, C320\n"
				/* U -> C010, V -> C030 */
				"vscl.q C010, C100, S520\n vscl.q C030, C100, S530\n"
				"vscl.q C230, C110, S521\n vscl.q C330, C110, S531\n"
				"vadd.q C010, C010, C230\n vadd.q C030, C030, C330\n"
				"vscl.q C230, C120, S522\n vscl.q C330, C120, S532\n"
				"vadd.q C010, C010, C230\n vadd.q C030, C030, C330\n"
				"vadd.q C010, C010, C520[w,w,w,w]\n vadd.q C030, C030, C530[w,w,w,w]\n"
				"vf2in.q C000, C000, 23\n vf2in.q C010, C010, 23\n"
				"vf2in.q C020, C020, 23\n vf2in.q C030, C030, 23\n"
				"vi2uc.q S400, R000\n vi2uc.q S401, R001\n vi2uc.q S402, R002\n vi2uc.q S403, R003\n"
				"usv.q C400, %0\n"
				: "=m"(*(unsigned char (*)[16])dp)
				: "m"(*(const unsigned char (*)[32])sp)
				: "memory");
		}
	}
}
#endif

/*
 * RGB32 output (MEDIASUBTYPE_RGB32: bytes B,G,R,X in memory) for the NOME build. No colour-space
 * maths: the PSP's 8888 is bytes R,G,B,A, so a word is wsbw (0xAABBGGRR -> 0xRRGGBBAA) then rotr 8
 * (-> 0xAARRGGBB, i.e. bytes B,G,R,A); alpha is forced to 0xFF so the host never sees transparency.
 * dst is tightly packed (width * 4 bytes per row): the 512-pixel source stride is dropped here.
 */
static inline uint32_t bgrx_from_rgba(uint32_t x)
{
	uint32_t t;

	__asm__("wsbw %0, %1\n\trotr %0, %0, 8" : "=&r"(t) : "r"(x));
	return t | 0xFF000000u;
}

void r8g8b8a8_to_bgrx(const unsigned char *rgba, unsigned char *bgrx, int in_stride, int width, int height)
{
	int i, j;

	for (i = 0; i < height; i++) {
		const uint32_t *s = (const uint32_t *)(rgba + 4 * (size_t)i * (size_t)in_stride);
		uint32_t *d = (uint32_t *)(bgrx + 4 * (size_t)i * (size_t)width);

		for (j = 0; j < width; j += 4) {
			uint32_t a = s[j], b = s[j + 1], c = s[j + 2], e = s[j + 3];

			d[j] = bgrx_from_rgba(a);
			d[j + 1] = bgrx_from_rgba(b);
			d[j + 2] = bgrx_from_rgba(c);
			d[j + 3] = bgrx_from_rgba(e);
		}
	}
}

#define BGRX_16BIT(NAME, RBITS, GBITS, BBITS, GSHIFT, BSHIFT)\
void NAME(const unsigned char *src, unsigned char *bgrx, int in_stride, int width, int height)\
{\
	int i, j;\
	for (i = 0; i < height; i++) {\
		const uint16_t *s = (const uint16_t *)(src + 2 * (size_t)i * (size_t)in_stride);\
		uint32_t *d = (uint32_t *)(bgrx + 4 * (size_t)i * (size_t)width);\
		for (j = 0; j < width; j++) {\
			uint32_t p = s[j];\
			uint32_t r = p & ((1u << (RBITS)) - 1);\
			uint32_t g = (p >> (GSHIFT)) & ((1u << (GBITS)) - 1);\
			uint32_t b = (p >> (BSHIFT)) & ((1u << (BBITS)) - 1);\
			r = (r << (8 - (RBITS))) | (r >> (2 * (RBITS) - 8));\
			g = (g << (8 - (GBITS))) | (g >> (2 * (GBITS) - 8));\
			b = (b << (8 - (BBITS))) | (b >> (2 * (BBITS) - 8));\
			d[j] = b | (g << 8) | (r << 16) | 0xFF000000u;\
		}\
	}\
}

BGRX_16BIT(r5g6b5_to_bgrx, 5, 6, 5, 5, 11)
BGRX_16BIT(r5g5b5a1_to_bgrx, 5, 5, 5, 5, 10)
BGRX_16BIT(r4g4b4a4_to_bgrx, 4, 4, 4, 4, 8)
