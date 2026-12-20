#include "textstat.h"
#include <cstdio>
#include <cstring>

#define MAX_LINE 1024
#define MAX_WORDS 1000
#define MAX_WORD_LEN 32

// Converts an uppercase ASCII character to lowercase.
// Parameters: c - input character and return: lowercase character
char toLowerChar(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + ('a' - 'A');
    }
    return c;
}

// Converts a null-terminated string to lowercase in place.
// Parameters: str - string to convert and return: void
void toLowerStr(char str[]) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = toLowerChar(str[i]);
    }
}

// Checks if a character is an ASCII letter.
// Parameters: c - input character and return: 1 if letter, 0 otherwise
int isAlphaChar(char c) {
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
        return 1;
    }
    return 0;
}

// Checks if a character is a whitespace delimiter.
// Parameters: c - input character and return: 1 if whitespace, 0 otherwise
int isSpaceChar(char c) {
    return (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f');
}

// Counts lines, words, and characters in a file (-c option).
// Parameters: filename - input file path and return: 0 on success, 1 on error
int countStats(const char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Cannot open file %s\n", filename);
        return 1;
    }

    char line[MAX_LINE];
    long lines = 0;
    long words = 0;
    long chars = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        lines++;
        int inWord = 0;
        for (int i = 0; line[i] != '\0'; i++) {
            chars++;
            if (isSpaceChar(line[i])) {
                inWord = 0;
            } else if (!inWord) {
                inWord = 1;
                words++;
            }
        }
    }

    fclose(fp);
    printf("Lines: %ld Words: %ld Characters: %ld\n", lines, words, chars);
    return 0;
}

// Finds and prints lines containing a given word case-insensitively (-f option).
// Parameters: filename - input file path, target - word to search and return: 0 on success, 1 on error
int findWord(const char* filename, const char* target) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Cannot open file %s\n", filename);
        return 1;
    }

    char lowerTarget[MAX_LINE];
    strncpy(lowerTarget, target, MAX_LINE - 1);
    lowerTarget[MAX_LINE - 1] = '\0';
    toLowerStr(lowerTarget);

    char line[MAX_LINE];
    char lowerLine[MAX_LINE];
    int lineNum = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        lineNum++;
        strncpy(lowerLine, line, MAX_LINE - 1);
        lowerLine[MAX_LINE - 1] = '\0';
        toLowerStr(lowerLine);

        char* pos = strstr(lowerLine, lowerTarget);
        if (pos != NULL) {
            long col = pos - lowerLine;
            printf("Line %d (pos %ld): %s", lineNum, col, line);
            if (line[strlen(line) - 1] != '\n') {
                printf("\n");
            }
        }
    }

    fclose(fp);
    return 0;
}

// Sorts words and counts in descending order using insertion sort.
// Parameters: words - 2D word array, counts - frequency array, n - unique count and return: void
void sortWords(char words[][MAX_WORD_LEN], int counts[], int n) {
    for (int i = 1; i < n; i++) {
        int keyCount = counts[i];
        char keyWord[MAX_WORD_LEN];
        strcpy(keyWord, words[i]);

        int j = i - 1;
        while (j >= 0 && counts[j] < keyCount) {
            counts[j + 1] = counts[j];
            strcpy(words[j + 1], words[j]);
            j--;
        }
        counts[j + 1] = keyCount;
        strcpy(words[j + 1], keyWord);
    }
}

// Prints the top N most frequent words in the file (-t option).
// Parameters: filename - input file path, topN - number of words (1-50) and return: 0 on success, 1 on error
int topWords(const char* filename, int topN) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Cannot open file %s\n", filename);
        return 1;
    }

    char words[MAX_WORDS][MAX_WORD_LEN];
    int counts[MAX_WORDS];
    int uniqueCount = 0;
    int warnedFull = 0;

    char line[MAX_LINE];
    while (fgets(line, sizeof(line), fp) != NULL) {
        int i = 0;
        while (line[i] != '\0') {
            while (line[i] != '\0' && !isAlphaChar(line[i])) {
                i++;
            }
            if (line[i] == '\0') {
                break;
            }

            char currentWord[MAX_WORD_LEN];
            int wLen = 0;
            while (line[i] != '\0' && isAlphaChar(line[i])) {
                if (wLen < MAX_WORD_LEN - 1) {
                    currentWord[wLen++] = toLowerChar(line[i]);
                }
                i++;
            }
            currentWord[wLen] = '\0';

            int foundIdx = -1;
            for (int k = 0; k < uniqueCount; k++) {
                if (strcmp(words[k], currentWord) == 0) {
                    foundIdx = k;
                    break;
                }
            }

            if (foundIdx != -1) {
                counts[foundIdx]++;
            } else {
                if (uniqueCount < MAX_WORDS) {
                    strcpy(words[uniqueCount], currentWord);
                    counts[uniqueCount] = 1;
                    uniqueCount++;
                } else if (!warnedFull) {
                    printf("Warning: Word capacity (%d) reached. Extra words ignored.\n", MAX_WORDS);
                    warnedFull = 1;
                }
            }
        }
    }

    fclose(fp);
    sortWords(words, counts, uniqueCount);

    int limit = (topN < uniqueCount) ? topN : uniqueCount;
    for (int i = 0; i < limit; i++) {
        printf("%d. %-15s %d\n", i + 1, words[i], counts[i]);
    }

    return 0;
}

// Replaces all occurrences of oldWord with newWord and prints to stdout (-r option).
// Parameters: filename - input file path, oldWord - target, newWord - replacement and return: 0 on success, 1 on error
int replaceWord(const char* filename, const char* oldWord, const char* newWord) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Cannot open file %s\n", filename);
        return 1;
    }

    int oldLen = (int)strlen(oldWord);
    if (oldLen == 0) {
        fclose(fp);
        return 0;
    }

    char line[MAX_LINE];
    while (fgets(line, sizeof(line), fp) != NULL) {
        char* current = line;
        char* match = NULL;

        while ((match = strstr(current, oldWord)) != NULL) {
            int prefixLen = (int)(match - current);
            for (int i = 0; i < prefixLen; i++) {
                putchar(current[i]);
            }
            printf("%s", newWord);
            current = match + oldLen;
        }
        printf("%s", current);
    }

    fclose(fp);
    return 0;
}

// Prints a horizontal letter frequency histogram (-h option).
// Parameters: filename - input file path and return: 0 on success, 1 on error
int letterHistogram(const char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Cannot open file %s\n", filename);
        return 1;
    }

    int freq[26] = {0};
    char line[MAX_LINE];

    while (fgets(line, sizeof(line), fp) != NULL) {
        for (int i = 0; line[i] != '\0'; i++) {
            char c = toLowerChar(line[i]);
            if (c >= 'a' && c <= 'z') {
                freq[c - 'a']++;
            }
        }
    }
    fclose(fp);

    int maxFreq = 0;
    for (int i = 0; i < 26; i++) {
        if (freq[i] > maxFreq) {
            maxFreq = freq[i];
        }
    }

    for (int i = 0; i < 26; i++) {
        char row[256];
        char stars[101];
        int starCount = freq[i];
        if (maxFreq > 50) {
            starCount = (freq[i] * 50) / maxFreq;
        }
        if (starCount > 100) {
            starCount = 100;
        }

        for (int s = 0; s < starCount; s++) {
            stars[s] = '*';
        }
        stars[starCount] = '\0';

        sprintf(row, "%c (%4d): %s", 'a' + i, freq[i], stars);
        printf("%s\n", row);
    }

    return 0;
}
