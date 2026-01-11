#include <stdio.h>
#include <stdlib.h>

#include "bitmap.h"

int main(int argc, char **argv) {

    if (argc != 2) {
        fprintf(stderr, "Usage: ./print_bitmap.exe FILENAME");
        exit(EXIT_FAILURE);
    }

    struct Bitmap bitmap = init_bitmap_file(argv[1]);
    if(is_valid_bitmap(&bitmap) == 0) {
        return 1;
    }

    print_bitmap_info(&bitmap);
    print_bitmap(&bitmap);
    free_bitmap(bitmap);

    return 0;
}