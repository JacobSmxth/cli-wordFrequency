# WordFrequency

A C program that analyzes text files and displays the 10 most frequently occurring words.

**Built from scratch with custom implementations** - no `string.h` or `ctype.h` dependencies.
> I plan to make my own malloc as well to learn more about heap memory


## What It Demonstrates

- **Hash table implementation** with chaining for collision resolution
- **Custom hash function** using polynomial rolling hash
- **Dynamic memory management** with proper allocation and deallocation
- **File I/O** for reading and parsing text input
- **Custom string library** - implemented `strlen`, `strcpy`, `strcmp`, and `strtok` from scratch
- **Custom tokenization** without relying on standard library functions
- **Selection sort** for ordering entries by frequency
- **Custom case conversion** - implemented `tolower` without `ctype.h`
- **Basic text processing** including case normalization and punctuation handling

## Usage

Compile the program:
```bash
gcc WordFreqChal.c -o WordFreqChal
```

Run with a text file:
```bash
./WordFreqChal file.txt
```

The program outputs the top 10 most common words with their occurrence counts.

## Implementation Details

The hash table uses separate chaining to handle collisions and maintains a capacity of 1000 buckets. Words are normalized to lowercase and stripped of common punctuation before being counted.

### Custom String Library Functions

All string operations are implemented from scratch:
- `string_length()` - replacement for `strlen()`
- `string_copy()` - replacement for `strcpy()`
- `string_compare()` - replacement for `strcmp()`
- `string_token()` - replacement for `strtok()` with static state management
- `to_lowercase()` - replacement for `tolower()` with in-place modification
- `is_delimiter()` - helper function for tokenization

This demonstrates a deep understanding of string manipulation and pointer arithmetic in C without relying on standard library implementations.
