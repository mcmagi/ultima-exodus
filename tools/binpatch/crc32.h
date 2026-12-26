#ifndef _CRC32_H
#define _CRC32_H

#include <stdint.h>				/* uint8_t, uint32_t */

#include "../common/File.h"

/* Function Prototypes */
uint32_t crc32_file(File *file);

#endif
