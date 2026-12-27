/* The C functions that `native.blood` declares. Each int32_t result is 0 on success and -1 on failure. */
#ifndef TRAY_MONITOR_H
#define TRAY_MONITOR_H

#include <stddef.h>
#include <stdint.h>

/* Matches `Usage` in usage.blood. Bytes for memory and disk, clock ticks since boot for CPU. */
typedef struct {
    uint64_t used;
    uint64_t total;
} tray_usage;

/* The root filesystem. */
int32_t tray_disk_usage(tray_usage *out);

/* The rest exist only on macOS. Linux reads CPU and memory from /proc in Blood. */
int32_t tray_cpu_ticks(tray_usage *out);
int32_t tray_memory_usage(tray_usage *out);

/* Sets the menu bar title and the three menu rows. The text is UTF-8 and is copied.
 * Call it only from `tick`, on the main thread. */
void tray_show(const uint8_t *title, size_t title_len,
               const uint8_t *cpu, size_t cpu_len,
               const uint8_t *memory, size_t memory_len,
               const uint8_t *disk, size_t disk_len);

/* Adds the menu bar item, then calls `tick` now and every `interval_ms` until the user picks Quit.
 * Quit ends the process, so this returns only on failure. Call it on the main thread.
 * `tick` is a Blood closure. Blood keeps its captures in a thread-local until this returns, so `tick` takes no
 * context argument and traps on any other thread. */
int32_t tray_run(uint32_t interval_ms, void (*tick)(void));

#endif
