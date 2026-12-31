/* 
 * File:   stringutil.h
 * Author: Michael C. Maggio
 */

#ifndef _STRINGUTIL_H
#define _STRINGUTIL_H

#include "gendefs.h"

typedef struct {
	char size;
	char **entries;
} StrList;

/**
 * Returns a new substring string of the specified string. Must be free'd.
 * @param line String to parse
 * @param start Starting position (inclusive)
 * @param end Ending position (exclusive)
 * @return New substring (moved)
 */
char * substring(const char *line, int start, int end);

/**
 * Returns a new substring string of the specified string without leading or trailing whitespace. Must be free'd.
 * @param line String to parse
 * @param start Starting position (inclusive)
 * @param end Ending position (exclusive)
 * @return New substring (moved)
 */
char * substring_chomp(const char *line, int start, int end);

int strpos(const char *line, char c);
int strrpos(const char *line, char c);
StrList * split(const char *line, char delim, BOOL trim);
void free_strlist(StrList *strlist);

/**
 * Returns a clone of the specified string. Must be free'd.
 * @param str String to clone
 * @return New string (moved)
 */
char * strclone(const char *str);

/**
 * Converts the specified string to upper case.
 * @param str String to process
 * @return Same string reference, for chaining
 */
char * strtoupper(char *str);

/**
 * Concatenates two strings into a new string.
 * @param a String a
 * @param b String b
 * @return New string (moved)
 */
char * strconcat(const char *a, const char *b);

/**
 * Concatenates two strings into a new string.
 * @param list List of strings
 * @param delim Join delimiter
 * @return New string (moved)
 */
char * join(const StrList *list, const char *delim);

#endif /* _STRINGUTIL_H */
