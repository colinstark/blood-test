# Blood examples

Small programs written in [Blood](https://github.com/anomalyco/blood) 0.0.23. Each one shows a different part of the language.

| Example | What it does | What it shows |
|---|---|---|
| [weather](#weather) | Prints the current weather for a city | HTTPS requests, JSON parsing, and a stub HTTP client in tests |
| [tray-monitor](#tray-monitor) | Shows CPU, memory, and disk usage in the macOS menu bar | Calling C and AppKit, and a Blood closure as a C callback |
| [month](#month) | Prints the quarter of a month | A refinement type that the compiler and the command line both check |
| [words](#words) | Counts the words on stdin | `std.sys.Stdio`, `Map`, and captured input in tests |
| [race](#race) | Takes the faster of two simulated servers | `race`, cancellation, and virtual time in tests |
| [notes](#notes) | Serves a JSON API that lists, reads, and creates notes | An HTTP server, `@derive(http.Api)`, and a generated client in tests |

## Set up

1. [Install Blood](https://github.com/anomalyco/blood#get-started). It needs macOS 15 or later on Apple Silicon with the Xcode Command Line Tools, or Linux with Clang 16 or later.
2. Check and test every example from the root of this repository:

```sh
blood check
blood test
blood lint
```

To test one example, name its folder, such as `blood test examples/words`. `workspace.blood` pins the compiler to 0.0.23.

## Build and run

Each block starts from the root of this repository. To skip the separate build step, run `blood run -- ARGS` in the example's folder.

### weather

```sh
cd examples/weather
blood build blood_weather.main --release -o ./weather
./weather Badalona
```

It needs a network connection and no API key. The [weather README](examples/weather/README.md) covers the prompt, the errors, and the limitations.

### tray-monitor

```sh
cd examples/tray-monitor
blood build tray_monitor.main --release -o ./tray-monitor
./tray-monitor            # macOS: add the menu bar item, and run until you pick Quit
./tray-monitor --once     # macOS and Linux: print one reading and exit
```

The menu bar item has not been run on a Mac yet. The [tray-monitor README](examples/tray-monitor/README.md) says what was checked, what each number means, and why the example has native code.

### month

```sh
cd examples/month
blood build month.main --release -o ./month
./month 5
```

It prints `Q2`. `./month 13` fails with `expected Month (self >= 1 && self <= 12)`, which is the rule from the type.

### words

```sh
cd examples/words
blood build words.main --release -o ./words
echo "tea milk tea" | ./words
```

It prints `2 tea` and then `1 milk`.

### race

```sh
cd examples/race
blood build race.main --release -o ./race
./race
./race --primary 50 --replica 3000
```

The first run prints `The replica answered first, after 100 ms.` The primary would take 2,000 ms, but `race` cancels it. The servers are simulated with `std.tasks.sleep`, so nothing uses the network.

### notes

Start the server. It listens on `127.0.0.1:8080` until you press Ctrl-C.

```sh
cd examples/notes
blood build notes.main --release -o ./notes
./notes
```

Call it from a second terminal:

```sh
curl http://127.0.0.1:8080/notes
curl -H 'Content-Type: application/json' -d '{"text":"milk"}' http://127.0.0.1:8080/notes
curl http://127.0.0.1:8080/notes/1
```

The first call prints `[]`. The other two print `{"id":1,"text":"milk"}`. The notes are in memory, so they are gone when the server stops. The [notes README](examples/notes/README.md) lists the endpoints and the errors.

## Add an example

1. Create a folder in `examples/` with a `package.blood` and a `main.blood`. `workspace.blood` finds it by itself.
2. If the example adds a package that needs a `Grant`, put the grant in `workspace.blood`. Then run `blood pkg lock`.
3. Add the names of the built program to `.gitignore`.
