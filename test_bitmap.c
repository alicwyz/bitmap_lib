#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
       #include <windows.h>
#endif

#include "bitmap.h"

// Common colors for testing
#define COLOR_RED     0xFF0000
#define COLOR_GREEN   0x00FF00
#define COLOR_BLUE    0x0000FF
#define COLOR_YELLOW  0xFFFF00
#define COLOR_CYAN    0x00FFFF
#define COLOR_MAGENTA 0xFF00FF
#define COLOR_WHITE   0xFFFFFF
#define COLOR_BLACK   0x000000
#define COLOR_GRAY    0x808080

// Test result tracking
static int tests_passed = 0;
static int tests_failed = 0;

// Helper macros
#define TEST(name) printf("\n=== Testing %s ===\n", name)
#define ASSERT(condition, message) do { \
    if (condition) { \
        printf("✓ PASS: %s\n", message); \
        tests_passed++; \
    } else { \
        printf("✗ FAIL: %s\n", message); \
        tests_failed++; \
    } \
} while(0)

#define ASSERT_NOT_NULL(ptr, message) \
    ASSERT(ptr != NULL, message)

#define ASSERT_NULL(ptr, message) \
    ASSERT(ptr == NULL, message)

#define ASSERT_EQUAL(a, b, message) \
    ASSERT((a) == (b), message)

// ============================================================================
// Test Functions
// ============================================================================

void test_bitmap_creation() {
    TEST("Bitmap Creation");
    
    // Test valid bitmap creation
    struct Bitmap bmp1 = init_bitmap(100, 100);
    ASSERT(is_valid_bitmap(&bmp1), "Create valid 100x100 bitmap");
    ASSERT_EQUAL(bmp1.width, 100, "Width is 100");
    ASSERT_EQUAL(bmp1.height, 100, "Height is 100");
    free_bitmap(bmp1);
    
    // Test invalid dimensions
    struct Bitmap bmp2 = init_bitmap(0, 100);
    ASSERT(!is_valid_bitmap(&bmp2), "Reject zero width");
    
    struct Bitmap bmp3 = init_bitmap(100, 0);
    ASSERT(!is_valid_bitmap(&bmp3), "Reject zero height");
}

void test_pixel_operations() {
    TEST("Pixel Operations");
    
    struct Bitmap bmp = init_bitmap(10, 10);
    
    // Test set and get pixel
    set_pixel(&bmp, 5, 5, COLOR_RED);
    color_t color = get_pixel(&bmp, 5, 5);
    ASSERT_EQUAL(color, COLOR_RED, "Set and get pixel");
    
    // Test bounds checking
    set_pixel(&bmp, -1, 5, COLOR_BLUE); // Should not crash
    set_pixel(&bmp, 5, -1, COLOR_BLUE); // Should not crash
    set_pixel(&bmp, 100, 5, COLOR_BLUE); // Should not crash
    set_pixel(&bmp, 5, 100, COLOR_BLUE); // Should not crash
    ASSERT(1, "Bounds checking doesn't crash");
    
    // Test get_pixel out of bounds returns 0
    color_t oob = get_pixel(&bmp, 100, 100);
    ASSERT_EQUAL(oob, 0, "Out of bounds returns 0");
    
    free_bitmap(bmp);
}

void test_fill_operations() {
    TEST("Fill Operations");
    
    struct Bitmap bmp = init_bitmap(50, 50);
    
    // Test fill
    fill_bitmap(&bmp, COLOR_BLUE);
    int all_blue = 1;
    for (int i = 0; i < 50 * 50; i++) {
        if (bmp.pixels[i] != COLOR_BLUE) {
            all_blue = 0;
            break;
        }
    }
    ASSERT(all_blue, "Fill bitmap with blue");
    
    // Test clear
    clear_bitmap(&bmp);
    int all_black = 1;
    for (int i = 0; i < 50 * 50; i++) {
        if (bmp.pixels[i] != COLOR_BLACK) {
            all_black = 0;
            break;
        }
    }
    ASSERT(all_black, "Clear bitmap (all black)");
    
    free_bitmap(bmp);
}

void test_drawing_functions() {
    TEST("Drawing Functions");
    
    struct Bitmap bmp = init_bitmap(100, 100);
    clear_bitmap(&bmp);
    
    // Test draw_line
    draw_line(&bmp, 10, 10, 90, 90, COLOR_RED);
    ASSERT_EQUAL(get_pixel(&bmp, 10, 10), COLOR_RED, "Line start point");
    ASSERT_EQUAL(get_pixel(&bmp, 90, 90), COLOR_RED, "Line end point");
    
    // Test draw_rect
    clear_bitmap(&bmp);
    draw_rect(&bmp, 20, 20, 30, 40, COLOR_GREEN);
    ASSERT_EQUAL(get_pixel(&bmp, 20, 20), COLOR_GREEN, "Rectangle top-left");
    ASSERT_EQUAL(get_pixel(&bmp, 49, 20), COLOR_GREEN, "Rectangle top-right");
    ASSERT_EQUAL(get_pixel(&bmp, 25, 25), COLOR_GREEN, "Rectangle interior");
    
    // Test fill_circle
    clear_bitmap(&bmp);
    fill_circle(&bmp, 50, 50, 10, COLOR_BLUE);
    ASSERT_EQUAL(get_pixel(&bmp, 50, 50), COLOR_BLUE, "Circle center");
    ASSERT_EQUAL(get_pixel(&bmp, 55, 50), COLOR_BLUE, "Circle interior");
    
    free_bitmap(bmp);
}

void test_transformations() {
    TEST("Image Transformations");
    
    struct Bitmap bmp = init_bitmap(20, 20);
    clear_bitmap(&bmp);
    
    // Create a simple pattern
    for (int x = 0; x < 10; x++) {
        set_pixel(&bmp, x, 0, COLOR_RED);
    }
    for (int x = 10; x < 20; x++) {
        set_pixel(&bmp, x, 0, COLOR_BLUE);
    }
    
    // Test horizontal flip
    flip_horizontal(&bmp);
    ASSERT_EQUAL(get_pixel(&bmp, 0, 0), COLOR_BLUE, "Horizontal flip left");
    ASSERT_EQUAL(get_pixel(&bmp, 15, 0), COLOR_RED, "Horizontal flip right");
    
    // Flip back
    flip_horizontal(&bmp);
    ASSERT_EQUAL(get_pixel(&bmp, 0, 0), COLOR_RED, "Flip back to original");
    
    // Create vertical pattern
    clear_bitmap(&bmp);
    for (int y = 0; y < 10; y++) {
        set_pixel(&bmp, 0, y, COLOR_GREEN);
    }
    for (int y = 10; y < 20; y++) {
        set_pixel(&bmp, 0, y, COLOR_YELLOW);
    }
    
    // Test vertical flip
    flip_vertical(&bmp);
    ASSERT_EQUAL(get_pixel(&bmp, 0, 0), COLOR_YELLOW, "Vertical flip top");
    ASSERT_EQUAL(get_pixel(&bmp, 0, 15), COLOR_GREEN, "Vertical flip bottom");
    
    free_bitmap(bmp);
}

void test_copy_bitmap() {
    TEST("Bitmap Copy");
    
    struct Bitmap original = init_bitmap(30, 30);
    fill_bitmap(&original, COLOR_MAGENTA);
    set_pixel(&original, 15, 15, COLOR_CYAN);
    
    struct Bitmap copy = copy_bitmap(&original);
    
    ASSERT(is_valid_bitmap(&copy), "Copy is valid");
    ASSERT_EQUAL(copy.width, original.width, "Copy has same width");
    ASSERT_EQUAL(copy.height, original.height, "Copy has same height");
    ASSERT_EQUAL(get_pixel(&copy, 0, 0), COLOR_MAGENTA, "Copy has same fill color");
    ASSERT_EQUAL(get_pixel(&copy, 15, 15), COLOR_CYAN, "Copy has same pixel");
    
    // Modify copy and ensure original is unchanged
    set_pixel(&copy, 15, 15, COLOR_RED);
    ASSERT_EQUAL(get_pixel(&original, 15, 15), COLOR_CYAN, "Original unchanged after copy modification");
    
    free_bitmap(original);
    free_bitmap(copy);
}

void test_grayscale() {
    TEST("Grayscale Conversion");
    
    struct Bitmap bmp = init_bitmap(10, 10);
    
    // Set some colored pixels
    set_pixel(&bmp, 0, 0, COLOR_RED);
    set_pixel(&bmp, 1, 0, COLOR_GREEN);
    set_pixel(&bmp, 2, 0, COLOR_BLUE);
    set_pixel(&bmp, 3, 0, COLOR_WHITE);
    set_pixel(&bmp, 4, 0, COLOR_BLACK);
    
    grayscale(&bmp);
    
    // Check that pixels are now grayscale (R == G == B)
    color_t gray1 = get_pixel(&bmp, 0, 0);
    unsigned char r1 = (gray1 >> 16) & 0xFF;
    unsigned char g1 = (gray1 >> 8) & 0xFF;
    unsigned char b1 = gray1 & 0xFF;
    ASSERT(r1 == g1 && g1 == b1, "Red converted to grayscale (R==G==B)");
    
    // White should stay white
    ASSERT_EQUAL(get_pixel(&bmp, 3, 0), COLOR_WHITE, "White stays white");
    
    // Black should stay black
    ASSERT_EQUAL(get_pixel(&bmp, 4, 0), COLOR_BLACK, "Black stays black");
    
    free_bitmap(bmp);
}

void test_file_io() {
    TEST("File I/O");
    
    const char *test_file = "test_output.bmp";
    
    // Create a test bitmap
    struct Bitmap original = init_bitmap(50, 50);
    fill_bitmap(&original, COLOR_BLUE);
    draw_rect(&original, 10, 10, 30, 30, COLOR_RED);
    fill_circle(&original, 25, 25, 8, COLOR_YELLOW);
    
    // Write to file
    int write_result = write_bitmap(&original, test_file);
    ASSERT_EQUAL(write_result, 0, "Write bitmap to file");
    
    // Read back from file
    struct Bitmap loaded = init_bitmap_file(test_file);
    ASSERT(is_valid_bitmap(&loaded), "Load bitmap from file");
    ASSERT_EQUAL(loaded.width, original.width, "Loaded width matches");
    ASSERT_EQUAL(loaded.height, original.height, "Loaded height matches");
    
    // Compare some pixels
    ASSERT_EQUAL(get_pixel(&loaded, 0, 0), COLOR_BLUE, "Background color matches");
    ASSERT_EQUAL(get_pixel(&loaded, 25, 25), COLOR_YELLOW, "Circle center matches");
    
    free_bitmap(original);
    free_bitmap(loaded);
    
    // Clean up test file
    remove(test_file);
}

void test_validation() {
    TEST("Validation Functions");
    
    struct Bitmap valid = init_bitmap(10, 10);
    ASSERT(is_valid_bitmap(&valid), "Valid bitmap recognized");
    
    struct Bitmap invalid = {0, 0, 0, NULL};
    ASSERT(!is_valid_bitmap(&invalid), "Invalid bitmap recognized");
    
    ASSERT(!is_valid_bitmap(NULL), "NULL bitmap recognized as invalid");
    
    free_bitmap(valid);
}

void create_demo_images() {
    TEST("Creating Demo Images");
    
    // Demo 1: Gradient
    struct Bitmap gradient = init_bitmap(256, 100);
    for (int y = 0; y < 100; y++) {
        for (int x = 0; x < 256; x++) {
            color_t color = (x << 16) | (x << 8) | x; // Gray gradient
            set_pixel(&gradient, x, y, color);
        }
    }
    write_bitmap(&gradient, "demo_gradient.bmp");
    printf("Created: demo_gradient.bmp\n");
    free_bitmap(gradient);
    
    // Demo 2: Shapes
    struct Bitmap shapes = init_bitmap(200, 200);
    fill_bitmap(&shapes, COLOR_WHITE);
    draw_rect(&shapes, 20, 20, 60, 60, COLOR_RED);
    fill_circle(&shapes, 140, 50, 30, COLOR_BLUE);
    draw_line(&shapes, 10, 100, 190, 190, COLOR_GREEN);
    write_bitmap(&shapes, "demo_shapes.bmp");
    printf("Created: demo_shapes.bmp\n");
    free_bitmap(shapes);
    
    // Demo 3: Color to Grayscale
    struct Bitmap colorful = init_bitmap(150, 150);
    draw_rect(&colorful, 0, 0, 50, 150, COLOR_RED);
    draw_rect(&colorful, 50, 0, 50, 150, COLOR_GREEN);
    draw_rect(&colorful, 100, 0, 50, 150, COLOR_BLUE);
    write_bitmap(&colorful, "demo_color.bmp");
    printf("Created: demo_color.bmp\n");
    
    grayscale(&colorful);
    write_bitmap(&colorful, "demo_grayscale.bmp");
    printf("Created: demo_grayscale.bmp\n");
    free_bitmap(colorful);
    
    // Demo 4: Flips
    struct Bitmap pattern = init_bitmap(100, 100);
    fill_bitmap(&pattern, COLOR_WHITE);
    for (int i = 0; i < 100; i += 20) {
        draw_line(&pattern, i, 0, i, 100, COLOR_BLACK);
        draw_line(&pattern, 0, i, 100, i, COLOR_BLACK);
    }
    fill_circle(&pattern, 25, 25, 15, COLOR_RED);
    write_bitmap(&pattern, "demo_original.bmp");
    printf("Created: demo_original.bmp\n");
    
    flip_horizontal(&pattern);
    write_bitmap(&pattern, "demo_flip_h.bmp");
    printf("Created: demo_flip_h.bmp\n");
    
    flip_vertical(&pattern);
    write_bitmap(&pattern, "demo_flip_v.bmp");
    printf("Created: demo_flip_v.bmp\n");
    free_bitmap(pattern);
}

// ============================================================================
// Main Test Runner
// ============================================================================

int main(int argc, char *argv[]) {
    #ifdef _WIN32
       SetConsoleOutputCP(CP_UTF8);
    #endif

    printf("╔════════════════════════════════════════╗\n");
    printf("║   Bitmap Library Test Suite           ║\n");
    printf("╚════════════════════════════════════════╝\n");
    
    // Run all tests
    test_bitmap_creation();
    test_pixel_operations();
    test_fill_operations();
    test_drawing_functions();
    test_transformations();
    test_copy_bitmap();
    test_grayscale();
    test_file_io();
    test_validation();
    
    // Create demo images
    printf("\n");
    create_demo_images();
    
    // Print summary
    printf("\n╔════════════════════════════════════════╗\n");
    printf("║   Test Results                         ║\n");
    printf("╚════════════════════════════════════════╝\n");
    printf("Tests Passed: %d\n", tests_passed);
    printf("Tests Failed: %d\n", tests_failed);
    printf("Total Tests:  %d\n", tests_passed + tests_failed);
    
    if (tests_failed == 0) {
        printf("\n✓ All tests passed!\n");
        return 0;
    } else {
        printf("\n✗ Some tests failed.\n");
        return 1;
    }
}