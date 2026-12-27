#include "tray.h"

#include <mach/mach.h>
#include <sys/mount.h>
#include <sys/sysctl.h>

int32_t tray_disk_usage(tray_usage *out) {
    struct statfs fs;
    if (statfs("/", &fs) != 0) return -1;
    out->used = (uint64_t)(fs.f_blocks - fs.f_bfree) * fs.f_bsize;
    out->total = (uint64_t)fs.f_blocks * fs.f_bsize;
    return 0;
}

int32_t tray_cpu_ticks(tray_usage *out) {
    host_cpu_load_info_data_t load;
    mach_msg_type_number_t count = HOST_CPU_LOAD_INFO_COUNT;
    mach_port_t host = mach_host_self();
    kern_return_t result = host_statistics(host, HOST_CPU_LOAD_INFO, (host_info_t)&load, &count);
    mach_port_deallocate(mach_task_self(), host);
    if (result != KERN_SUCCESS) return -1;

    out->used = (uint64_t)load.cpu_ticks[CPU_STATE_USER] + load.cpu_ticks[CPU_STATE_SYSTEM] +
                load.cpu_ticks[CPU_STATE_NICE];
    out->total = out->used + load.cpu_ticks[CPU_STATE_IDLE];
    return 0;
}

int32_t tray_memory_usage(tray_usage *out) {
    uint64_t installed = 0;
    size_t size = sizeof installed;
    if (sysctlbyname("hw.memsize", &installed, &size, NULL, 0) != 0) return -1;

    vm_statistics64_data_t vm;
    vm_size_t page = 0;
    mach_msg_type_number_t count = HOST_VM_INFO64_COUNT;
    mach_port_t host = mach_host_self();
    kern_return_t result = host_statistics64(host, HOST_VM_INFO64, (host_info64_t)&vm, &count);
    if (result == KERN_SUCCESS) result = host_page_size(host, &page);
    mach_port_deallocate(mach_task_self(), host);
    if (result != KERN_SUCCESS) return -1;

    /* App memory, wired memory, and compressed memory. Cached files are left out. */
    uint64_t pages = (uint64_t)vm.internal_page_count + vm.wire_count + vm.compressor_page_count -
                     vm.purgeable_count;
    out->used = pages * page;
    out->total = installed;
    return 0;
}
