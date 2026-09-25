# Image Denoising in C++

A C++ program that removes noise from grayscale images using a 3x3 mean filter, built for EECE 2140: Computing Fundamentals for Engineers at Northeastern University. Images are stored as text files of pixel values from 0 to 255.

## How it works

- Replaces each pixel with the average of itself and its 8 neighbors
- Uses border clamping (repeating edge pixels) so pixels on the edges are handled without going out of bounds
- Can run the filter for multiple iterations for stronger smoothing

## How to run

```bash
clang++ src/main.cpp -o main
./main <input.txt> <output.txt> mean <iterations>
```

Example:

```bash
./main tests/test1.txt output.txt mean 1
cat output.txt
```

## Input format

The first line is `rows cols`, followed by the pixel values:

```
3 3
25 25 25
25 200 25
25 25 25
```

## Testing

`TESTING.md` walks through three test cases:
1. A small 3x3 matrix with hand-checked expected output
2. Salt-and-pepper noise (extreme 0 and 255 values) smoothed toward the middle
3. Border handling, confirming edge pixels don't crash the program

## Using GitHub Copilot

This project was an exercise in working with an AI assistant and checking its output.

**Copilot helped with:** file reading and writing structure, the nested loops for the mean filter, and command-line argument checking.

**I handled:** the overall structure and logic, writing and hand-verifying all test cases, and the documentation.

**Bugs I caught that Copilot missed:**
- It left out `#include <algorithm>`, which `min` and `max` need
- It didn't pass `rows` and `cols` by reference in `readMatrix`, so the dimensions never made it back to `main`
- It accessed neighbors directly with `matrix[row + dr][col + dc]` with no bounds checking, which would crash on edge pixels. I added border clamping to fix it.

## Author

Presthika Vijaykumar
