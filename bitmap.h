#ifndef BITMAP_H
#define BITMAP_H

#include <stdint.h>

// Color type: 32-bit RGB format (0x00RRGGBB)
// Upper byte unused, followed by Red, Green, Blue
typedef uint32_t color_t;

// Bitmap structure
struct Bitmap {
    unsigned int width;
    unsigned int height;
    unsigned int size;      // Size in bytes (with padding)
    color_t *pixels;
};

// ============================================================================
// Bitmap Creation and Destruction
// ============================================================================

// Initialize empty bitmap with given dimensions
// Returns bitmap with NULL pixels on error
struct Bitmap init_bitmap(unsigned int width, unsigned int height);

// Initialize bitmap from BMP file
// Returns bitmap with NULL pixels on error
struct Bitmap init_bitmap_file(const char *filename);

// Create a copy of an existing bitmap
// Returns bitmap with NULL pixels on error
struct Bitmap copy_bitmap(const struct Bitmap *source);

// Free bitmap memory
// Safe to call on already freed bitmaps
void free_bitmap(struct Bitmap bitmap);

// ============================================================================
// Bitmap Information and Validation
// ============================================================================

// Check if bitmap is valid (not NULL, has pixels, valid dimensions)
// Returns 1 if valid, 0 otherwise
int is_valid_bitmap(const struct Bitmap *bitmap);

// Print bitmap information to stdout
void print_bitmap_info(const struct Bitmap *bitmap);

// ============================================================================
// Pixel Operations
// ============================================================================

// Get pixel color at (x, y)
// Returns 0 if coordinates are out of bounds or bitmap is invalid
color_t get_pixel(const struct Bitmap *bitmap, int x, int y);

// Set pixel at (x, y) to specified color
// Does nothing if coordinates are out of bounds or bitmap is invalid
void set_pixel(struct Bitmap *bitmap, int x, int y, color_t color);

// ============================================================================
// Fill Operations
// ============================================================================

// Fill entire bitmap with specified color
// Does nothing if bitmap is invalid
void fill_bitmap(struct Bitmap *bitmap, color_t color);

// Clear bitmap (fill with black)
// Does nothing if bitmap is invalid
void clear_bitmap(struct Bitmap *bitmap);

// ============================================================================
// Drawing Functions
// ============================================================================

// Draw line from (x0, y0) to (x1, y1) using Bresenham's algorithm
void draw_line(struct Bitmap *bitmap, int x0, int y0, int x1, int y1, color_t color);

// Draw filled rectangle at (x, y) with given width and height
void draw_rect(struct Bitmap *bitmap, int x, int y, int width, int height, color_t color);

// Draw filled circle at center (cx, cy) with given radius
void fill_circle(struct Bitmap *bitmap, int cx, int cy, int radius, color_t color);

// ============================================================================
// Image Transformations
// ============================================================================

// Flip bitmap horizontally (mirror left-right)
void flip_horizontal(struct Bitmap *bitmap);

// Flip bitmap vertically (mirror top-bottom)
void flip_vertical(struct Bitmap *bitmap);

// ============================================================================
// Color Filters
// ============================================================================

// Convert bitmap to grayscale using standard luminance formula
void grayscale(struct Bitmap *bitmap);

// ============================================================================
// File I/O
// ============================================================================

// Write bitmap to BMP file
// Returns 0 on success, -1 on error
int write_bitmap(struct Bitmap *bitmap, const char *filename);

// Print bitmap to terminal using ANSI colors
// Does nothing if bitmap is invalid
void print_bitmap(struct Bitmap *bitmap);

#endif // BITMAP_H