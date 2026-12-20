#ifndef TEXTSTAT_H
#define TEXTSTAT_H

// Converts an uppercase ASCII character to lowercase.
// Parameters: c - input character and Return: lowercase character
char toLowerChar(char c);

// Converts a null-terminated string to lowercase in place.
// Parameters: str - string to convert and Return: void
void toLowerStr(char str[]);

// Checks if a character is an ASCII letter.
// Parameters: c - input character and Return: 1 if letter, 0 otherwise
int isAlphaChar(char c);

// Counts lines, words, and characters in a file (-c option).
// Parameters: filename - input file path and Return: 0 on success, 1 on error
int countStats(const char* filename);

// Finds and prints lines containing a given word case-insensitively (-f option).
// Parameters: filename - input file path, target - word to search and Return: 0 on success, 1 on error
int findWord(const char* filename, const char* target);

// Prints the top N most frequent words in the file (-t option).
//Parameters: filename - input file path, topN - number of words (1-50) and Return: 0 on success, 1 on error
int topWords(const char* filename, int topN);

// Replaces all occurrences of oldWord with newWord and prints to stdout (-r option).
//Parameters: filename - input file path, oldWord - target, newWord - replacement and return: 0 on success, 1 on error
int replaceWord(const char* filename, const char* oldWord, const char* newWord);

// Prints a horizontal letter frequency histogram (-h option).
//Parameters: filename - input file path and return: 0 on success, 1 on error
int letterHistogram(const char* filename);

#endif
