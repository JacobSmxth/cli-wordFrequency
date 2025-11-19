# WordFrequency

A C program that analyzes text files and displays the 10 most frequently occurring words.

## What It Demonstrates

- **Hash table implementation** with chaining for collision resolution
- **Custom hash function** using polynomial rolling hash
- **Dynamic memory management** with proper allocation and deallocation
- **File I/O** for reading and parsing text input
- **String tokenization** to split text into words
- **Selection sort** for ordering entries by frequency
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
