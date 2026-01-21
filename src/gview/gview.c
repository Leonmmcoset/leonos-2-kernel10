#include "apilib.h"

struct DLL_STRPICENV {	/* 64KB */
	int work[64 * 1024 / 4];
};

struct RGB {
	unsigned char b, g, r, t;
};

/* bmp.nasm */
int info_BMP(struct DLL_STRPICENV *env, int *info, int size, char *fp);
int decode0_BMP(struct DLL_STRPICENV *env, int size, char *fp, int b_type, char *buf, int skip);

/* jpeg.c */
int info_JPEG(struct DLL_STRPICENV *env, int *info, int size, char *fp);
int decode0_JPEG(struct DLL_STRPICENV *env, int size, char *fp, int b_type, char *buf, int skip);

unsigned char rgb2pal(int r, int g, int b, int x, int y);
void error(char *s);

void HariMain(void)
{
	struct DLL_STRPICENV env;
	char filebuf[512 * 1024], winbuf[1040 * 805];
	char s[32], *p;
	int win, i, j, fsize, xsize, info[8];
	struct RGB picbuf[1024 * 768], *q;

	/* О©╫RО©╫}О©╫О©╫О©╫hО©╫О©╫О©╫CО©╫О©╫О©╫О©╫О©? */
	api_cmdline(s, 30);
	for (p = s; *p > ' '; p++) { }	/* О©╫XО©╫yО©╫[О©╫XО©╫О©╫О©╫О©╫О©╫О©╫э┌е⌠г┌щ■О©╫н┌О©╫ */
	for (; *p == ' '; p++) { }	/* О©╫XО©╫yО©╫[О©╫XО©╫О©╫г┌щ■О©╫н┌О©╫ */

	/* О©╫tО©╫@О©╫CО©╫О©╫О©╫г┌щ█О©╫О©╫О©╫ */
	i = api_fopen(p); if (i == 0) { error("нд╪Ч╡╩╢Фтз\n"); }
	fsize = api_fsize(i, 0);
	if (fsize > 512 * 1024) {
		error("нд╪Ч╧Щ╢С\n");
	}
	api_fread(filebuf, fsize, i);
	api_fclose(i);

	/* О©╫tО©╫@О©╫CО©╫О©╫О©╫^О©╫CО©╫vО©╫`О©╫FО©╫bО©╫N */
	if (info_BMP(&env, info, fsize, filebuf) == 0) {
		/* BMPО©╫е┌м┌х┌О©╫О©╫О©╫О©╫О©╫ */
		if (info_JPEG(&env, info, fsize, filebuf) == 0) {
			/* JPEGО©╫е┌О©╫О©╫х┌О©╫О©╫О©╫О©╫О©╫ */
			api_putstr0("нд╪ЧюЮпмн╢ж╙\n");
			api_end();
		}
	}
	/* О©╫г┌О©╫О©╫Г┌╘О©╫О©╫infoО©╫ж░О©╫О©╫О©╫О©╫О©╫О©╫О©╫О©╫О©╫О©╫О©╫ф│AО©╫х┴О©╫О©╫л▐О©╫О©╫infoО©╫и⌠О©╫О©╫О©╫О©╫д┌О©╫О©╫О©╫ */
	/*	info[0] : О©╫tО©╫@О©╫CО©╫О©╫О©╫^О©╫CО©╫v (1:BMP, 2:JPEG) */
	/*	info[1] : О©╫JО©╫О©╫О©╫[О©╫О©╫О©? */
	/*	info[2] : xsize */
	/*	info[3] : ysize */

	if (info[2] > 1024 || info[3] > 768) {
		error("м╪ф╛╧Щ╢С\n");
	}

	/* О©╫EО©╫BО©╫О©╫О©╫hО©╫EО©╫л▐О©╫О©╫О©╫ */
	xsize = info[2] + 16;
	if (xsize < 136) {
		xsize = 136;
	}
	win = api_openwin(winbuf, xsize, info[3] + 37, -1, "м╪ф╛╡И©╢фВ");

	/* О©╫tО©╫@О©╫CО©╫О©╫О©╫О©╫О©╫eО©╫О©╫О©╫Ф▒°О©╫fО©╫[О©╫^О©╫и∙о┼О©╫ */
	if (info[0] == 1) {
		i = decode0_BMP (&env, fsize, filebuf, 4, (char *) picbuf, 0);
	} else {
		i = decode0_JPEG(&env, fsize, filebuf, 4, (char *) picbuf, 0);
	}
	/* b_type = 4 О©╫м│A struct RGB О©╫`О©╫О©╫О©╫О©╫О©╫с√О©╫О©╫О©╫О©╫О©╫ */
	/* skipО©╫О©╫0О©╫и┌О©╫О©╫д┌О©╫О©╫О©╫О©╫н┌Ф┌╒ */
	if (i != 0) {
		error("╫БбК╢МнС\n");
	}

	/* О©╫\О©╫О©╫ */
	for (i = 0; i < info[3]; i++) {
		p = winbuf + (i + 29) * xsize + (xsize - info[2]) / 2;
		q = picbuf + i * info[2];
		for (j = 0; j < info[2]; j++) {
			p[j] = rgb2pal(q[j].r, q[j].g, q[j].b, j, i);
		}
	}
	api_refreshwin(win, (xsize - info[2]) / 2, 29, (xsize - info[2]) / 2 + info[2], 29 + info[3]);

	/* О©╫IО©╫О©╫О©╫р┌О©╫ */
	for (;;) {
		i = api_getkey(1);
		if (i == 'Q' || i == 'q') {
			api_end();
		}
	}
}

unsigned char rgb2pal(int r, int g, int b, int x, int y)
{
	static int table[4] = { 3, 1, 0, 2 };
	int i;
	x &= 1; /* О©╫О©╫О©╫О©╫О©╫О©╫О©╫О░■О©╫О©╫ */
	y &= 1;
	i = table[x + y * 2];	/* О©╫О©╫О©╫т░FО©╫О©╫О©╫О©╫И┌╫О©╫ъ┌л▓Х░? */
	r = (r * 21) / 256;	/* О©╫О©╫О©╫О©╫О©? 0О©╫`20 О©╫и┌х┌О©╫ */
	g = (g * 21) / 256;
	b = (b * 21) / 256;
	r = (r + i) / 4;	/* О©╫О©╫О©╫О©╫О©? 0О©╫`5 О©╫и┌х┌О©╫ */
	g = (g + i) / 4;
	b = (b + i) / 4;
	return 16 + r + g * 6 + b * 36;
}

void error(char *s)
{
	api_putstr0(s);
	api_end();
}
