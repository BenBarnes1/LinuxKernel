#ifndef FS_SCANNER_H
#define FS_SCANNER_H
#include <sys/types.h>
void prepare_and_scan(void);
int is_readonly(mode_t mode);
#endif
