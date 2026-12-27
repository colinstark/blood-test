# tray-monitor: CPU, memory, and disk in the macOS menu bar

The menu bar item shows CPU, memory, and disk usage and refreshes every 2 seconds. Click it for the sizes and for **Quit**.

> The menu bar item has not been run on a Mac yet. It was written on Linux, where only `--once` and the tests can run. See [What was checked](#what-was-checked).

## Usage

Run these commands from `examples/tray-monitor`. On a Mac, Blood needs macOS 15 or later on Apple Silicon and the Xcode Command Line Tools.

```sh
blood build tray_monitor.main --release -o ./tray-monitor

./tray-monitor            # macOS: add the menu bar item, and run until you pick Quit
./tray-monitor --once     # macOS and Linux: print one reading and exit
./tray-monitor --help
```

`blood run -- --once` prints a reading without a separate build step.

```
$ ./tray-monitor --once
CPU: 0.5%
Memory: 10.9 GiB of 15.6 GiB (70.0%)
Disk: 8.8 GiB of 253.3 GiB (3.5%)
```

On Linux, `./tray-monitor` without `--once` prints this error and exits with code 1:

```
The menu bar item needs macOS. Run with --once to print one reading here.
```

## What the numbers mean

| | Linux | macOS |
|---|---|---|
| CPU | The `cpu` line of `/proc/stat`. Idle and iowait count as free. | `host_statistics` with `HOST_CPU_LOAD_INFO` |
| Memory | `MemTotal` minus `MemAvailable` from `/proc/meminfo` | App, wired, and compressed memory from `host_statistics64`, out of `hw.memsize` |
| Disk | `statvfs` on `/` | `statfs` on `/` |

- The system counts CPU ticks since boot, so a load needs two readings. The program waits 500 ms between the first two. After that, each load covers the time since the last refresh.
- `--` in place of the CPU load means that no CPU time passed between two readings, or that a counter wrapped.
- If a reading fails, the title is `--` and the menu names the source that could not be read.
- Disk covers only the root filesystem. Used space is everything that is not free, so on macOS it includes the other volumes that share the disk.

## Why there is native code

Blood 0.0.23 has no menu bar or tray API. `pkg/ui` draws windows, and `pkg/ui/desktop` adds dialogs, notifications, and a Dock badge. This example follows the way `pkg/ui/desktop` links a small AppKit file. Blood takes the readings, formats the text, and parses the command line. The native code does only what needs a system API.

| File | Contents |
|---|---|
| `main.blood` | The command line, the refresh callback, and error messages |
| `usage.blood` | Parsing, CPU load, percentages, and text, with no system access |
| `native.blood` | The `extern service` that declares the C functions, and the readings for each system |
| `native/tray.h` | The C functions and the rules for calling them |
| `native/tray_mac.m` | The status item, menu, timer, and AppKit run loop |
| `native/usage_mac.c` | CPU, memory, and disk readings on macOS |
| `native/usage_linux.c` | The disk reading on Linux |

`package.blood` lists every C function under `ffi.symbols`.

## Tests

```sh
blood test .
blood lint .
```

The 13 tests cover parsing, CPU load, formatting, the command line, and the `--once` and Linux error paths. They read `/proc` text from an in-memory file system. None of them opens a window or a menu bar item. Three of them run only on Linux.

## What was checked

On Linux x86-64:

- `--once` agreed with `free`, `df`, and `top`.
- Blood generated code for `macos-arm64` and `macos-x64` with `--emit ir`.
- `usage_mac.c` compiled and linked for both Mac architectures against the Darwin headers that Zig ships.
- A stand-in C `tray_run` called the refresh callback, which produced the expected text.

`tray_mac.m` got only a syntax check against GNUstep's AppKit headers, which lack three of the methods it calls. Nobody has yet seen the menu bar item, its refresh, or **Quit** work.

## Limitations

- macOS hides menu bar items when the bar is full, and the title is about 24 characters wide.
- The program does not start at login, and it is a bare executable, not an `.app`.
- Windows is not supported.
