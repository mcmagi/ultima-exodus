/* strtable.c
 * Created by Michael C. Maggio on 12/9/2026.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../common/gendefs.h"
#include "../common/File.h"

#define FILENAME			"EXODUS.BIN"
#define DATA_START			0x0100
#define OFFSET_START		0x95a7
#define OFFSET_END			0xa36f


static void print_string_table(const char *filename, int offsetStart, int offsetEnd);
static int detect_string(const unsigned char *str);
static BOOL is_str_char(unsigned char c);
static BOOL is_str_ctrl_char(unsigned char c);
static void print_string_data(const unsigned char *data, int datasize, int offset);


int main(int argc, const char *argv[])
{
	print_string_table(FILENAME, OFFSET_START, OFFSET_END);
	return SUCCESS;
}

void print_string_table(const char *filename, const int offsetStart, const int offsetEnd)
{
	File *file;
	const int datasize = offsetEnd - offsetStart;
	unsigned char *data;
	int i;
	BOOL inDataLine = FALSE;
	int strsize;

	file = stat_file(filename);
	if (file->exists)
	{
		data = (unsigned char *) malloc(datasize);
		open_file(file, READONLY_MODE);
		seek_through_file(file, offsetStart, SEEK_SET);
		read_from_file(file, data, datasize);
		for (i = 0; i < datasize; i++)
		{
			const unsigned char c = data[i];

			strsize = detect_string(&data[i]);
			if (strsize > 0)
			{
				/* print and skip over string */
				print_string_data(&data[i], strsize, offsetStart + i);
				i += strsize;
				inDataLine = FALSE;
			}
			else
			{
				if (! inDataLine)
				{
					printf("\n%04x = ", offsetStart + i + DATA_START);
					inDataLine = TRUE;
				}
				else
					printf(",");
				printf("0x%02x", c);
			}
		}
		free(data);
	}
	else
	{
		printf("%s does not exist\n" , filename);
	}
	close_file(file);
}

int detect_string(const unsigned char *str)
{
	int i = 0;

	for (i = 0; str[i] != '\0'; i++)
	{
		if (!is_str_char(str[i]) && !is_str_ctrl_char(str[i]))
			return 0;
	}

	return i;
}

BOOL is_str_char(const unsigned char c)
{
	return (c >= 20 && c < 0x7f) || c == 0x0a || c == 0x0d || c == 0x09;
}

BOOL is_str_ctrl_char(const unsigned char c)
{
	return c == 0x0a || c == 0x0d || c == 0x09;
}

void print_string_data(const unsigned char *data, const int datasize, const int offset)
{
	int i;
	BOOL inString = FALSE;

	printf("\n%04x = ", offset + DATA_START);
	for (i = 0; i < datasize + 1; i++)
	{
		const unsigned char c = data[i];
		if (c >= 0x20 && c < 0x7f)
		{
			if (! inString)
			{
				/* string character found, begin a string */
				printf("\"");
				inString = TRUE;
			}
			printf("%c", c);
		}
		else
		{
			if (inString)
			{
				/* non-string character found, end the string */
				printf("\",");
				inString = FALSE;
			}

			if (c == 0)
			{
				/* end of string */
				printf("0");
			}
			else
			{
				/* control character */
				printf("0x%02x,", c);
			}
		}
	}
}
