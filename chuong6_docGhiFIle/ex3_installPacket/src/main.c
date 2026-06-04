#include <stdio.h>
#include <stdlib.h>
#include "fs_builder.h"
#include "fs_scanner.h"

int main(void) {
    printf("=== CHƯƠNG TRÌNH KHỞI TẠO VÀ QUÉT PHÂN QUYỀN FILE ===\n\n");
    create_tree();
    prepare_and_scan();
    printf("\n=== HOÀN TẤT ===\n");
    return EXIT_SUCCESS;
}
