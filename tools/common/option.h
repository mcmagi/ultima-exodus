/* 
 * File:   option.h
 * Author: Michael C. Maggio
 *
 * Created on March 17, 2018, 8:05 PM
 */

#ifndef _OPTION_H
#define _OPTION_H


#include "gendefs.h"


/* function prototypes */

/**
 * Reads a menu option from stdin. If the value is numeric returns it as an integer value (0-9),
 * otherwise returns the ASCII value.
 * @return Entered option
 */
int get_option();

/**
 * Determines if option is numeric.
 * @param input Raw input string
 * @param size Length of input stirng
 * @return True if value is numeric
 */
BOOL is_numeric(const char *input, int size);

/**
 * Reads a menu option from stdin, returning when the entered character matches the specified array.
 * @param valid_chars Array of valid characters
 * @return Valid option
 */
int get_valid_option(const char *valid_chars);


#endif
