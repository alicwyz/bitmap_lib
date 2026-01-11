# Bitmap Library

A lightweight C library for reading, writing, and manipulating 24-bit BMP images.

Based on [Kay Lack's 0DE5 course](https://www.youtube.com/watch?v=13E0il2zxBA&list=PLEpm7HyVZ61D7ZWp-L01Vlw8_KWgssq2f&index=5) - extended with additional drawing functions, transformations, and filters.

## Features

- Read/write 24-bit BMP files
- Drawing primitives (lines, rectangles, circles)
- Image transformations (flip horizontal/vertical)
- Color filters (grayscale)
- Terminal preview with ANSI colors

## Files

```
.
├── bitmap.c              # Library implementation
├── bitmap.h              # Header file
├── main.c                # Example usage
├── test_bitmap.c         # Test suite
├── print_bitmap.exe      # Windows executable (print BMP to console)
├── test_bitmap.exe       # Windows executable (run tests)
├── bmp_format.pdf        # BMP format specification
└── demo_*.bmp            # Demo images
```

## Quick Start

```c
#include "bitmap.h"

// Create new bitmap
struct Bitmap bmp = init_bitmap(200, 200);
fill_bitmap(&bmp, 0xFFFFFF);

// Draw shapes
draw_rect(&bmp, 50, 50, 100, 100, 0xFF0000);
fill_circle(&bmp, 100, 100, 30, 0x0000FF);
draw_line(&bmp, 0, 0, 200, 200, 0x00FF00);

// Save and cleanup
write_bitmap(&bmp, "output.bmp");
free_bitmap(bmp);

// Load existing file
struct Bitmap loaded = init_bitmap_file("input.bmp");
print_bitmap(&loaded);  // Display in terminal
free_bitmap(loaded);
```

## Compilation

```bash
gcc -o program main.c bitmap.c
gcc -o test_bitmap test_bitmap.c bitmap.c
```

## Color Format

Colors are 32-bit integers in RGB format: `0x00RRGGBB`

```c
#define RED     0xFF0000
#define GREEN   0x00FF00
#define BLUE    0x0000FF
#define WHITE   0xFFFFFF
#define BLACK   0x000000
```

## Testing

Run the test suite to verify functionality and generate demo images:

```bash
./test_bitmap 
```

Generates: `demo_gradient.bmp`, `demo_shapes.bmp`, `demo_color.bmp`, `demo_grayscale.bmp`, `demo_flip_h.bmp`, `demo_flip_v.bmp`

## Notes

- Only supports 24-bit uncompressed BMP files
- Coordinates use standard (0,0) = top-left origin
- Out-of-bounds operations are ignored