//
// Created by voyager on 12/25/2026.
//

#include <stdint.h>				/* uint8_t, uint32_t */
#include <stdlib.h>

#include "../common/File.h"

#define CRC32_BUFFER_SIZE 4096

static uint32_t crc32_table[256];
static int crc32_table_ready = 0;

static void init_crc32_table(void) {
	uint32_t i, j, c;
	for (i = 0; i < 256; i++) {
		c = i;
		for (j = 0; j < 8; j++) {
			if (c & 1) {
				c = 0xEDB88320UL ^ (c >> 1);
			} else {
				c >>= 1;
			}
		}
		crc32_table[i] = c;
	}
	crc32_table_ready = 1;
}

/* Returns the IEEE 802.3 CRC-32 */
uint32_t crc32_file(File *file) {
	uint8_t *buf;
	size_t n, i;
	uint32_t crc = 0xFFFFFFFFUL;

	buf = (uint8_t *) malloc(CRC32_BUFFER_SIZE);

	if (!crc32_table_ready) {
		init_crc32_table();
	}

	while ((n = read_from_file(file, buf, CRC32_BUFFER_SIZE)) > 0) {
		for (i = 0; i < n; i++) {
			crc = crc32_table[(crc ^ buf[i]) & 0xFF] ^ (crc >> 8);
		}
	}

	free(buf);

	/* rewind cursor */
	seek_through_file(file, 0, SEEK_SET);

	return crc ^ 0xFFFFFFFFUL;
}
