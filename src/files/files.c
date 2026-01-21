#include "apilib.h"

// FILEINFO结构体定义
struct FILEINFO {
	unsigned char name[8], ext[3], type;
	char reserve[10];
	unsigned short time, date, clustno;
	unsigned int size;
};

void HariMain(void)
{
	int win, i;
	char buf[300 * 160];
	win = api_openwin(buf, 300, 160, -1, "Files Browser");

	// 清空窗口
	api_boxfilwin(win, 6, 26, 293, 153, 0);

	// 显示文件列表
	api_putstrwin(win, 20, 20, 7, 12, "Files in root directory:");

	// 尝试列出一些已知的系统文件
	char *filenames[] = {
		"HARIBOTE.IM1",
		"HARIBOTE.IM2", 
		"MAKEFILE",
		"FILES.EXE",
		"OSASK.DOC",
		"README.TXT"
	};

	int y = 40;
	for (i = 0; i < 6; i++) {
		// 尝试打开文件以检查是否存在
		int fhandle = api_fopen(filenames[i]);
		if (fhandle != 0) {
			// 文件存在，获取文件大小
			int size = api_fsize(fhandle, 0);
			api_fclose(fhandle);

			// 构建带扩展名的文件名
			char filename[13];
			int j;
			for (j = 0; j < 8; j++) {
				if (filenames[i][j] == ' ' || filenames[i][j] == '.') {
					break;
				}
				filename[j] = filenames[i][j];
			}
			filename[j] = '.';
		int k;
		for (k = 0; k < 3; k++) {
			filename[j + 1 + k] = filenames[i][j + 1 + k];
		}
		filename[j + 4] = 0;

			// 显示文件名
			api_putstrwin(win, 20, y, 7, 12, filename);

			// 显示文件大小
			char s[30];
			int idx = 0;
			if (size == 0) {
				s[idx++] = '0';
			} else {
				int d;
				for (d = 1000000; d > 0; d /= 10) {
					if (size >= d || d == 1) {
						s[idx++] = '0' + size / d;
						size %= d;
					}
				}
			}
			s[idx] = 0;
			api_putstrwin(win, 200, y, 7, 12, s);

			y += 16;
			if (y > 140) {
				break;
			}
		}
	}

	// 如果没有文件显示，显示提示信息
	if (y == 40) {
		api_putstrwin(win, 20, 40, 7, 14, "No files found!");
	}

	// 显示退出提示
	api_putstrwin(win, 20, 130, 7, 12, "Press Enter to exit");

	// 等待Enter键退出
	for (;;) {
		if (api_getkey(1) == 0x0a) {
			break;
		}
	}
	api_end();
}
