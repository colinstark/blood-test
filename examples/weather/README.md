# weather: a small weather CLI in Blood

Type a city and get the current weather in metric units. Written in [Blood](https://github.com/anomalyco/blood) 0.0.23 as a local experiment.

## Usage

Run these commands from `examples/weather`.

```sh
export PATH="$HOME/.local/share/mise/shims:$HOME/.local/bin:$PATH"

blood build blood_weather.main --release -o ./weather

./weather Badalona        # city as an argument
./weather New York        # multiword cities work unquoted or quoted
./weather                 # no arguments: prompts "City: " and reads one line
./weather --help
```

```
blood run -- New York
```

also works without a separate build step.

Example:

```
$ ./weather Badalona
Badalona, Catalonia, Spain
  Conditions:  Overcast
  Temperature: 14.3 °C
  Feels like:  13.3 °C
  Humidity:    62 %
  Wind:        2.4 km/h NE
  Observed:    2026-12-27 14:45 (local time)
```

Errors go to stderr and exit with code 1:

- empty input: `No city given. Type a city name, for example: weather Badalona`
- unknown city: `Could not find a city called "zzzzqqqxxx". Check the spelling and try again.`
- network failure: `Network error while contacting the weather service: ...`

## How it works

1. `main.blood` reads the city from the arguments, or prompts on stdin when there are none.
2. `weather.blood` calls the free, keyless [Open-Meteo](https://open-meteo.com/) geocoding API to turn the name into coordinates, then the forecast API for current conditions.
3. Requests use Blood's own `pkg/http` client (HTTPS via Blood's `pkg/tls`), and responses are parsed with `std.json`.

The HTTP client is set up like `http.Client.Host`, except that connections to private addresses are allowed. Some networks, including the sandbox this was built in, resolve public hostnames into `198.18.0.0/15`, which Blood's client otherwise refuses as private. The CLI only ever contacts the two fixed Open-Meteo hosts.

## Tests

```sh
blood test .
blood lint .
```

The 14 tests cover argument joining, URL encoding, JSON parsing, report formatting, weather codes and compass directions, the interactive line reader, and the lookup flow against Blood's stub HTTP client (`http.Client.Stub`), including unknown city, empty input and network failure. No test touches the network.

## Limitations

- The geocoder returns its single best match, which is not always the city you meant. For example, "San Sebastián" matched a place in Puerto Rico rather than Donostia.
- Blood 0.0.23 is pre-alpha, and its TLS stack is unaudited.
- Data: Open-Meteo, CC BY 4.0.
