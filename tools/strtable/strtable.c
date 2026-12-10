/* strtable.c
 * Created by Michael C. Maggio on 12/9/2026.
 */

#include <stdio.h>
#include <stdlib.h>

#include "../common/gendefs.h"
#include "../common/File.h"

#define FILENAME			"EXODUS.BIN"
#define DATA_START			0x0100
#define OFFSET_START		0x95a7
#define OFFSET_END			0xa54e


static void print_string_table(const char *filename, int offsetStart, int offsetEnd);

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
	int i, nonStrCtr = 0;
	BOOL startLine = TRUE;
	BOOL inString = FALSE;
	BOOL foundString = FALSE;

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
			if (startLine)
			{
				printf("\n%04x = ", offsetStart + i + DATA_START);
				startLine = FALSE;
				foundString = FALSE;
				nonStrCtr = 0;
			}

			if (c >= 0x20 && c < 0x7e)
			{
				if (! inString)
				{
					if (nonStrCtr > 0)
					{
						printf("\n%04x = ", offsetStart + i + DATA_START);
						startLine = FALSE;
						nonStrCtr = 0;
					}

					/* string character found, begin a string */
					printf("\"");
					inString = TRUE;
					foundString = TRUE;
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
					if (foundString)
					{
						/* end of string, begin a new line */
						printf("0");
						startLine = TRUE;
					}
					else
						printf("0,");
				}
				else
				{
					printf("0x%02x,", c);

					/* certain control characters are found in strings */
					if (c == 0x0a || c == 0x0d || c == 0x09)
					{
						if (nonStrCtr > 0)
						{
							printf("\n%04x = ", offsetStart + i + DATA_START);
							startLine = FALSE;
							nonStrCtr = 0;
						}
						foundString = TRUE;
					}
					else
					{
						/* if we're getting weird characters it's not actually string */
						foundString = FALSE;
					}
				}

				if (! foundString)
					nonStrCtr++;
			}
		}
	}
	else
	{
		printf("%s does not exist\n" , filename);
	}
	close_file(file);
}
