#include "tray.h"

#include <sys/statvfs.h>

int32_t tray_disk_usage(tray_usage *out) {
    struct statvfs fs;
    if (statvfs("/", &fs) != 0) return -1;
    out->used = (uint64_t)(fs.f_blocks - fs.f_bfree) * fs.f_frsize;
    out->total = (uint64_t)fs.f_blocks * fs.f_frsize;
    return 0;
}
