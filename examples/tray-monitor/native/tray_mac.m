#import <AppKit/AppKit.h>

#include "tray.h"

static NSStatusItem *status_item;
static NSMenuItem *cpu_row;
static NSMenuItem *memory_row;
static NSMenuItem *disk_row;

static NSString *string_from(const uint8_t *bytes, size_t len) {
    NSString *text = [[NSString alloc] initWithBytes:bytes length:len encoding:NSUTF8StringEncoding];
    return text != nil ? text : @"";
}

void tray_show(const uint8_t *title, size_t title_len,
               const uint8_t *cpu, size_t cpu_len,
               const uint8_t *memory, size_t memory_len,
               const uint8_t *disk, size_t disk_len) {
    status_item.button.title = string_from(title, title_len);
    cpu_row.title = string_from(cpu, cpu_len);
    memory_row.title = string_from(memory, memory_len);
    disk_row.title = string_from(disk, disk_len);
}

int32_t tray_run(uint32_t interval_ms, void (*tick)(void)) {
    if (!NSThread.isMainThread) return -1;

    @autoreleasepool {
        NSApplication *app = NSApplication.sharedApplication;
        /* Accessory apps have no Dock icon and no main menu. */
        [app setActivationPolicy:NSApplicationActivationPolicyAccessory];

        NSMenu *menu = [[NSMenu alloc] init];
        /* An item without an action is disabled, so the three rows are read-only. */
        cpu_row = [menu addItemWithTitle:@"" action:NULL keyEquivalent:@""];
        memory_row = [menu addItemWithTitle:@"" action:NULL keyEquivalent:@""];
        disk_row = [menu addItemWithTitle:@"" action:NULL keyEquivalent:@""];
        [menu addItem:NSMenuItem.separatorItem];
        NSMenuItem *quit = [menu addItemWithTitle:@"Quit" action:@selector(terminate:) keyEquivalent:@"q"];
        quit.target = app;

        status_item = [NSStatusBar.systemStatusBar statusItemWithLength:NSVariableStatusItemLength];
        /* Digits of equal width keep the neighboring items still as the numbers change. */
        status_item.button.font = [NSFont monospacedDigitSystemFontOfSize:[NSFont menuBarFontOfSize:0].pointSize
                                                                   weight:NSFontWeightRegular];
        status_item.menu = menu;

        tick();
        NSTimer *timer = [NSTimer timerWithTimeInterval:interval_ms / 1000.0
                                                repeats:YES
                                                  block:^(NSTimer *fired) {
                                                      (void)fired;
                                                      tick();
                                                  }];
        /* The common modes include menu tracking, so the rows also update while the menu is open. */
        [NSRunLoop.mainRunLoop addTimer:timer forMode:NSRunLoopCommonModes];
        [app run];
    }
    return -1;
}
