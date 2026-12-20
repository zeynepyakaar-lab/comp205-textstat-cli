# textstat

Unix `wc`/`grep`-style command-line text analysis tool written in C++ using C-strings (`char[]`, `<cstring>`) and `argc`/`argv`.

## Usage
```bash
./textstat <file> -c               # Count lines, words, and characters
./textstat <file> -f <word>        # Search lines containing <word>
./textstat <file> -t <N>           # Top N most frequent words (1-50)
./textstat <file> -r <old> <new>   # Replace word and print to stdout
./textstat <file> -h               # Letter frequency histogram
```

## Build
```bash
make
```
