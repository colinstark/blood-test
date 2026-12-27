# notes: a small JSON API in Blood

An HTTP server that lists, reads, and creates notes. It keeps them in memory, so they are gone when the server stops.

## Run the server

Run these commands from `examples/notes`.

```sh
blood build notes.main --release -o ./notes
./notes
```

The server prints `http://127.0.0.1:8080/notes` and runs until you press Ctrl-C. `blood run` builds and starts it in one step. If another program already uses port 8080, the server exits with `blood failure: std.sys.IoError`.

## Call the API

Run these commands in a second terminal.

```sh
curl http://127.0.0.1:8080/notes
# []

curl -H 'Content-Type: application/json' -d '{"text":"milk"}' http://127.0.0.1:8080/notes
# {"id":1,"text":"milk"}

curl http://127.0.0.1:8080/notes
# [{"id":1,"text":"milk"}]

curl http://127.0.0.1:8080/notes/1
# {"id":1,"text":"milk"}

curl http://127.0.0.1:8080/notes/99
# {"title":"Not Found","status":404}
```

Add `-i` to a command to see the status and the headers.

## Endpoints

| Request | Success | Errors |
|---|---|---|
| `GET /notes` | 200 and every note | |
| `GET /notes/{id}` | 200 and the note | 404 if no note has that id, or if the id is not a number |
| `POST /notes` with `{"text": "..."}` | 201 and the new note | 422 if the text is empty or only whitespace, or if the body is not the expected JSON |

Error bodies are `application/problem+json`.

## How it works

- `Notes` in `main.blood` is a Blood `service`. `@derive(http.Api)` generates its router and the typed client that the tests use.
- `NotesInMemory` is the `layer` that answers the calls. It holds the notes in one mutex.
- `impl http.Status for EmptyText` turns the `EmptyText` error into a 422. `http` already maps `std.NotFound` to 404.
- `http.serve` listens on `127.0.0.1`, so other machines cannot reach the server.

## Test

```sh
blood test
```

The tests use `http.Call.Loopback` and `http.call`, which pass requests to the API without a socket.

## Limitations

- The API has no authentication and cannot change or delete a note.
- Ctrl-C ends the server at once, without waiting for open requests. Blood's [`http` README](https://github.com/anomalyco/blood/blob/v0.0.23/pkg/http/README.md) shows how to stop cleanly with `http.serve_on_signals`.
