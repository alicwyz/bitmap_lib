#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "bitmap.h"

// BMP format constants
#define BMP_FILE_HEADER_SIZE 14
#define BMP_INFO_HEADER_SIZE 40
#define BMP_BITS_PER_PIXEL 24
#define BMP_BYTES_PER_PIXEL 3

// Forward declarations
static void write_file_header(const struct Bitmap *bitmap, FILE *file);
static void write_info_header(const struct Bitmap *bitmap, FILE *file);
static void write_pixel_data(const struct Bitmap *bitmap, FILE *file);
static void cprint(int red, int green, int blue);

// Color manipulation helpers
static inline unsigned char get_red(color_t color) {
    return (color >> 16) & 0xFF;
}

static inline unsigned char get_green(color_t color) {
    return (color >> 8) & 0xFF;
}

static inline unsigned char get_blue(color_t color) {
    return color & 0xFF;
}

static inline color_t make_color(unsigned char r, unsigned char g, unsigned char b) {
    return (r << 16) | (g << 8) | b;
}

static inline void cprint(int red, int green, int blue) {
  printf("\033[48;2;%d;%d;%dm \033[0m", red, green, blue);
}

// Init empty bitmap
struct Bitmap init_bitmap(unsigned int width, unsigned int height) {
    // Validate dimensions
    if (width == 0 || height == 0) {
        fprintf(stderr, "Error: Invalid bitmap dimensions\n");
        return (struct Bitmap){0, 0, 0, NULL};
    }

    color_t *pixels = malloc(width * height * sizeof(color_t));
    if (pixels == NULL) {
        fprintf(stderr,"Error: Failed to allocate memory for bitmap\n");
        return (struct Bitmap){0, 0, 0, NULL};
    }

    int row_length = width * BMP_BYTES_PER_PIXEL; //RGB
    // Calculate padding (rows must be multiple of 4 bytes)
    if (row_length % 4 != 0) {
        row_length += 4 - (row_length % 4);
    }
    int size = row_length * height;

    struct Bitmap bitmap = {
        .width = width, 
        .height = height, 
        .size = size,
        .pixels = pixels};

    return bitmap;
}

// Init bitmap from file
struct Bitmap init_bitmap_file(const char *filename) {
    if (filename == NULL) {
        fprintf(stderr, "Error: NULL filename provided\n");
        return (struct Bitmap){0, 0, 0, NULL};
    }

    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        fprintf(stderr, "Error: Failed to open file\n");
        return (struct Bitmap) {0, 0, 0, NULL};
    }

    uint32_t *header_buffer = NULL;

    #define ERROR(error) do { \
        fprintf(stderr, "Error: %s\n", error); \
        if (header_buffer) free(header_buffer); \
        fclose(file); \
        return (struct Bitmap) {0, 0, 0, NULL}; \
    } while(0) \

    // File type
    char bfType[2];
    if(fread(bfType, 2, 1, file) != 1) {
        ERROR("Failed to read file header");
    } else if (strncmp(bfType, "BM", 2) != 0) {
        printf("%s", bfType);
        ERROR("File is not a valid BPM file");
    }

    // Allocate header buffer
    const int buffer_size = (BMP_FILE_HEADER_SIZE + BMP_INFO_HEADER_SIZE - 2)/4;
    header_buffer = malloc(buffer_size * sizeof(uint32_t));
    if (header_buffer == NULL) {
        ERROR("Failed to allocate memory for header");
    }

    // Read header
    if(fread(header_buffer, 4, buffer_size, file) != buffer_size) {
        ERROR("Failed to read file!");
    }

    // Image data
    int width = header_buffer[4];
    int height = header_buffer[5];
    int size = header_buffer[8];

    int padding = (size / height) - BMP_BYTES_PER_PIXEL * width;

    free(header_buffer);
    header_buffer = NULL;

    struct Bitmap result = init_bitmap(width, height);
    if (result.pixels == NULL) {
        fclose(file);
        return result;
    }

    // Read pixel data (BMP stores from bottom to top)
    for (int y = height - 1; y >= 0; y--) {
        for (int x = 0; x < width; x++) {
            // Read 3 byte color (BGR format in file)
            unsigned char bgr[3];

            if(fread(bgr, 3, 1, file) != 1) {
                free_bitmap(result);
                ERROR("Failed to read file!");
            }
            
            // FIXED: Convert BGR to RGB format
            unsigned char blue = bgr[0];
            unsigned char green = bgr[1];
            unsigned char red = bgr[2];
            
            result.pixels[y*width + x] = make_color(red, green, blue);
        }

        if (padding > 0) {
            fseek(file, padding, SEEK_CUR);
        }
    }

    fclose(file);
    #undef ERROR

    return result;
}

// Free bitmap
void free_bitmap(struct Bitmap bitmap) {
    if (bitmap.pixels != NULL) {
        free(bitmap.pixels);
    }
}

static void write_file_header(const struct Bitmap *bitmap, FILE *file) {
    const int reserved = 0;
    const int offset = BMP_FILE_HEADER_SIZE + BMP_INFO_HEADER_SIZE; //Header size

    int file_size = offset + bitmap->size;

    fputs("BM", file); //bfType
    fwrite(&file_size, 4, 1, file); //bfSize
    fwrite(&reserved, 4, 1, file); //bfReserved1 bfReserved2
    fwrite(&offset, 4, 1, file); //bfOffBits
}

static void write_info_header(const struct Bitmap *bitmap, FILE *file) {
    const int info_size = BMP_INFO_HEADER_SIZE;
    const int planes = 1;
    const int bits_per_pixel = BMP_BITS_PER_PIXEL;
    const int compression = 0;
    const int x_pixels_per_meter = 0;
    const int y_pixels_per_meter = 0;
    const int colors_used = 0;
    const int important_colors = 0;

    int width = bitmap->width;
    int height = bitmap->height;
    int size = bitmap->size;

    fwrite(&info_size, 4, 1, file);
    fwrite(&width, 4, 1, file);
    fwrite(&height, 4, 1 , file);
    fwrite(&planes, 2, 1, file);
    fwrite(&bits_per_pixel, 2, 1, file);
    fwrite(&compression, 4, 1, file);
    fwrite(&size, 4, 1, file);
    fwrite(&x_pixels_per_meter, 4, 1, file);
    fwrite(&y_pixels_per_meter, 4, 1, file);
    fwrite(&colors_used, 4, 1, file);
    fwrite(&important_colors, 4, 1, file);
}

static void write_pixel_data(const struct Bitmap *bitmap, FILE *file) {
    int width = bitmap->width;
    int height = bitmap->height;
    int size = bitmap->size;

    int padding = (size / height) - BMP_BYTES_PER_PIXEL * width;

    for (int y = height - 1; y >= 0; y--) { //From bottom left -> top right
        for (int x = 0; x < width; x++) {
            // Get color RGB
            color_t color = bitmap->pixels[y*width + x];

            // Extract RGB components and write as BGR
            unsigned char red = get_red(color);
            unsigned char green = get_green(color);
            unsigned char blue = get_blue(color);

            fwrite(&blue, 1, 1, file);
            fwrite(&green, 1, 1, file);
            fwrite(&red, 1, 1, file);
        }

        for (int i = 0; i < padding; i++) {
            fputc(0, file);
        }
    }
}

// Writing to a file
int write_bitmap(struct Bitmap *bitmap, const char* filename) {
    if (bitmap == NULL || bitmap->pixels == NULL) {
        fprintf(stderr, "Error: Invalid bitmap\n");
        return -1;
    }
    if (filename == NULL) {
        fprintf(stderr, "Error: NULL filename provided\n");
        return -1;
    }

    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        fprintf(stderr, "Error: Failed to open file!");
        return -1;
    }

    // File header
    write_file_header(bitmap, file);
    // Info header
    write_info_header(bitmap, file);
    // Pixel data
    write_pixel_data(bitmap, file);

    fclose(file);
    return 0;
}

// Print bitmap to terminal using ANSI colors
void print_bitmap(struct Bitmap *bitmap) {
    if (bitmap == NULL || bitmap->pixels == NULL) {
        fprintf(stderr, "Error: Invalid bitmap\n");
        return;
    }

    for(int y = 0; y < bitmap->height; y++) {
        for(int x = 0; x < bitmap->width; x++) {
            // Get color RGB
            color_t color = bitmap->pixels[y*(bitmap->width) + x];
            unsigned char red = get_red(color);
            unsigned char green = get_green(color);
            unsigned char blue = get_blue(color);

            cprint(red, green, blue);
        }
        puts("");
    }
}

void print_bitmap_info(const struct Bitmap *bitmap) {
    if (bitmap == NULL) {
        printf("Bitmap: NULL\n");
        return;
    }
    
    printf("Bitmap Information:\n");
    printf("  Width: %u pixels\n", bitmap->width);
    printf("  Height: %u pixels\n", bitmap->height);
    printf("  Size: %u bytes\n", bitmap->size);
    printf("  Total pixels: %u\n", bitmap->width * bitmap->height);
}

struct Bitmap copy_bitmap(const struct Bitmap *source) {
    if (source == NULL || source->pixels == NULL) {
        return (struct Bitmap){0, 0, 0, NULL};
    }
    
    struct Bitmap result = init_bitmap(source->width, source->height);
    if (result.pixels == NULL) {
        return result;
    }
    
    memcpy(result.pixels, source->pixels, 
           source->width * source->height * sizeof(color_t));
    
    return result;
}

void clear_bitmap(struct Bitmap *bitmap) {
    fill_bitmap(bitmap, 0x000000); // Fill with black
}

int is_valid_bitmap(const struct Bitmap *bitmap) {
    return bitmap != NULL && bitmap->pixels != NULL && 
           bitmap->width > 0 && bitmap->height > 0;
}

// Draw functions
// Set pixel color at (x, y)
void set_pixel(struct Bitmap *bitmap, int x, int y, color_t color) {
    if (bitmap == NULL || bitmap->pixels == NULL) return;

    if (x < 0 || y < 0 || x >= bitmap->width || y >= bitmap->height) {
        return;
    }

    bitmap->pixels[y * bitmap->width + x] = color;
}

// Get pixel color at (x, y)
color_t get_pixel(const struct Bitmap *bitmap, int x, int y) {
    if (bitmap == NULL || bitmap->pixels == NULL) {
        return 0;
    }
    if (x < 0 || y < 0 || x >= bitmap->width || y >= bitmap->height) {
        return 0;
    }
    return bitmap->pixels[y * bitmap->width + x];
}

void fill_bitmap(struct Bitmap *bitmap, color_t color) {
    if (bitmap == NULL || bitmap->pixels == NULL) return;

    for(int y = 0; y < bitmap->height; y++) {
        for(int x = 0; x < bitmap->width; x++) {
            bitmap->pixels[y * (bitmap->width) + x] = color;
        }
    }
}

void draw_line(struct Bitmap *bitmap, int x0, int y0, int x1, int y1, color_t color) {
    if (bitmap == NULL || bitmap->pixels == NULL) return;
    
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx - dy;
    
    while (1) {
        set_pixel(bitmap, x0, y0, color);
        
        if (x0 == x1 && y0 == y1) break;
        
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x0 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y0 += sy;
        }
    }
}

void draw_rect(struct Bitmap *bitmap, int x, int y, int width, int height, color_t color) {
    if (bitmap == NULL || bitmap->pixels == NULL) return;
    if (x < 0 || y < 0 || x > bitmap->width || y > bitmap->height) return;

    if (x + width > bitmap->width) {
        width = (bitmap->width) - x - 1;
    }
    if (y + height > bitmap->height) {
        height = (bitmap->height) - y - 1;
    }
    
    for (int j = 0; j < height; j++) {
        for (int i = 0; i < width; i++) {
            set_pixel(bitmap, x + i, y + j, color);
        }
    }
}

void fill_circle(struct Bitmap *bitmap, int cx, int cy, int radius, color_t color) {
    if (bitmap == NULL || bitmap->pixels == NULL) return;
    
    for (int y = -radius; y <= radius; y++) {
        for (int x = -radius; x <= radius; x++) {
            if (x*x + y*y < radius*radius) {
                int px = cx + x;
                int py = cy + y;

                if(px < 0 || py < 0 || px > bitmap->width || py > bitmap->height) continue;

                set_pixel(bitmap, px, py, color);
            }
        }
    }
}

void flip_horizontal(struct Bitmap *bitmap) {
    if (bitmap == NULL || bitmap->pixels == NULL) return;
    
    for (int y = 0; y < bitmap->height; y++) {
        for (int x = 0; x < bitmap->width / 2; x++) {
            int left = y * bitmap->width + x;
            int right = y * bitmap->width + (bitmap->width - 1 - x);
            
            color_t temp = bitmap->pixels[left];
            bitmap->pixels[left] = bitmap->pixels[right];
            bitmap->pixels[right] = temp;
        }
    }
}

void flip_vertical(struct Bitmap *bitmap) {
    if (bitmap == NULL || bitmap->pixels == NULL) return;
    
    for (int y = 0; y < bitmap->height / 2; y++) {
        for (int x = 0; x < bitmap->width; x++) {
            int top = y * bitmap->width + x;
            int bottom = (bitmap->height - 1 - y) * bitmap->width + x;
            
            color_t temp = bitmap->pixels[top];
            bitmap->pixels[top] = bitmap->pixels[bottom];
            bitmap->pixels[bottom] = temp;
        }
    }
}

void grayscale(struct Bitmap *bitmap) {
    if (bitmap == NULL || bitmap->pixels == NULL) return;
    
    for (int i = 0; i < bitmap->width * bitmap->height; i++) {
        color_t color = bitmap->pixels[i];
        unsigned char r = get_red(color);
        unsigned char g = get_green(color);
        unsigned char b = get_blue(color);
        
        // Weighted average (standard luminance formula)
        unsigned char gray = (unsigned char)(0.299 * r + 0.587 * g + 0.114 * b);
        
        bitmap->pixels[i] = make_color(gray, gray, gray);
    }
}
