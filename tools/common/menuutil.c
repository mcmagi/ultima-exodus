/*
 * File:   menuutil.c
 * Author: Michael C. Maggio
 *
 * Created on November 26, 2026, 11:34 PM
 */

#ifdef __DOS__
#include <i86.h>		// REGS, int86
#else
#include <stdio.h>		// printf
#endif

#ifdef _WIN32
#include <windows.h>

#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

void enable_ansi_console(void) {
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	if (hOut != INVALID_HANDLE_VALUE && hOut != NULL) {
		DWORD mode = 0;
		if (GetConsoleMode(hOut, &mode)) {
			SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
		}
	}
}
#endif

void clear_screen(void)
{
#ifdef __DOS__
	union REGS regs;

	// fcn 0x06 scroll window, sub 0x00 clear entire window
	regs.w.ax = 0x0600;
	regs.h.bh = 0x07;   // white-on-black
	regs.w.cx = 0x0000; // top-left corner 0,0
	regs.w.dx = 0x184F; // bottom-left corner 24,79
	int86(0x10, &regs, &regs);

	// fcn 0x02 reset cursor position
	regs.h.ah = 0x02;
	regs.h.bh = 0x00;
	regs.w.dx = 0x0000;
	int86(0x10, &regs, &regs);
#else
#ifdef _WIN32
	static BOOL initialized = FALSE;
	if (! initialized)
	{
		enable_ansi_console();
		initialized = TRUE;
	}
#endif
	// ascii escape sequence:
	//   0x1b (ascii 27) is the escape character
	//   [1;1H moves the cursor to row 1, column 1
	//   [2J clears the entire screen
	printf("\x1b[1;1H\x1b[2J");
#endif
}
