#include "textstat.h"
#include <cstdio>
#include <cstring>
#include <cstdlib>

// Prints command-line usage instructions.
// Parameters: progName - name of the executable and return: void
void printUsage(const char* progName) {
    printf("Usage:\n");
    printf("  %s <file> -c\n", progName);
    printf("  %s <file> -f <word>\n", progName);
    printf("  %s <file> -t <N>   (1 <= N <= 50)\n", progName);
    printf("  %s <file> -r <old> <new>\n", progName);
    printf("  %s <file> -h\n", progName);
}

// Main entry point for textstat command-line tool.
// Parameters: argc - argument count, argv - argument vector and return: 0 on success, 1 on error
int main(int argc, char* argv[]) {
    if (argc < 3) {
        printUsage(argv[0]);
        return 1;
    }

    const char* filename = argv[1];
    const char* option = argv[2];

    if (strcmp(option, "-c") == 0) {
        if (argc != 3) {
            printUsage(argv[0]);
            return 1;
        }
        return countStats(filename);
    } else if (strcmp(option, "-f") == 0) {
        if (argc != 4) {
            printUsage(argv[0]);
            return 1;
        }
        return findWord(filename, argv[3]);
    } else if (strcmp(option, "-t") == 0) {
        if (argc != 4) {
            printUsage(argv[0]);
            return 1;
        }
        int n = atoi(argv[3]);
        if (n < 1 || n > 50) {
            printUsage(argv[0]);
            return 1;
        }
        return topWords(filename, n);
    } else if (strcmp(option, "-r") == 0) {
        if (argc != 5) {
            printUsage(argv[0]);
            return 1;
        }
        return replaceWord(filename, argv[3], argv[4]);
    } else if (strcmp(option, "-h") == 0) {
        if (argc != 3) {
            printUsage(argv[0]);
            return 1;
        }
        return letterHistogram(filename);
    } else {
        printUsage(argv[0]);
        return 1;
    }
}
