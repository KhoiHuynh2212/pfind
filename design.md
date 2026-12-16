# pfind: Parallel File Content Search

**Status:** Proposed design · **Target:** C++17 on Linux

## Goal

Build a command-line tool that recursively searches text files for a literal string and prints each matching line. Start with a sequential implementation, then reuse the same search code in a parallel implementation. The experiment: **when does adding workers reduce search time, and when does it stop helping?**

```text
$ pfind ./demo TODO --threads 4
./demo/main.cpp:12:// TODO: handle empty input
./demo/notes.txt:3:TODO write tests
```

## User-facing behavior

- Usage: `pfind <path> <literal> [--threads N]`. Accept a regular file or directory. Omit the flag for sequential mode; `--threads 1` uses the threaded pipeline with one worker.
- Match case-sensitive substrings. Print one record per matching line, even if the literal appears twice. Use one-based line numbers and print `path:line:text`.
- Recursively visit regular files under the given directory. Skip symlinks, including symlinks to files encountered during traversal; reject a symlink supplied as the root. Do not open special files. The first version assumes text input and does not detect binary formats.
- Send matches to stdout and diagnostics to stderr. Reject an empty literal, invalid path, or nonpositive worker count. Report unreadable entries and continue when possible.
- Exit **0** for at least one match with no errors, **1** for a clean scan with no matches, and **2** for bad arguments or any scan error. A scan with errors may still print partial results.
- Parallel result order is unspecified. Regex, indexing, and a GUI are outside this version.

## Components

Start in `main.cpp`; split the code once file search and traversal both work.

| Component | Responsibility |
| --- | --- |
| `main.cpp` | Parse arguments, select execution mode, print results and diagnostics, choose exit status. |
| `search.cpp` / `search.hpp` | Search one file with `std::ifstream`, `std::getline`, and `std::string::find`. Return matches and any open or read error. |
| `scanner.cpp` / `scanner.hpp` | Walk the directory tree with `std::filesystem`. Emit file paths and report traversal errors. |
| `bounded_queue.hpp` | Transfer paths from the scanner to workers. Start with a capacity of 64 paths and keep it fixed in benchmarks. |
| `tests/` and `bench/` | Store small correctness fixtures and instructions for reproducing measurements. |

A match contains a path, a line number, and the line text. For the first implementation, collect matches per file and emit them when that file finishes. Memory used by those matches depends on the file and the query; queue capacity only bounds the number of **pending paths**.

## Sequential and parallel execution

In sequential mode, enumerate files and call the single-file search function immediately. In parallel mode, the main thread enumerates files and pushes paths into a bounded queue. Start the workers before scanning so they can drain a full queue. Each worker pops a path, searches the file outside the queue lock, and acquires an output mutex only when publishing that file's results and diagnostics. Track counts per worker and merge them after joining.

The queue has a mutex, a condition variable for work arriving, and a condition variable for space becoming available. Use predicate-based waits. A push waits for space or closure; a pop waits for work or closure. Once closed, the queue rejects new pushes but still returns queued paths. A pop reports end-of-work only when the queue is **closed and empty**. Closing wakes all waiters.

The producer closes the queue when traversal finishes or must stop early. Main then joins every worker before returning. A file read error is reported as a result so one bad file does not take a worker out of the pool. This is the same **pop until drain** behavior as in the telemetry lab: the job type is now a file path rather than a reading.

## Implementation labs

| Lab | Build | Done when |
| --- | --- | --- |
| 1. One file | Read line by line and match the literal. | A fixture with matches on lines 2 and 5 prints exactly those records. Empty input, a final line without a newline, and a nonexistent path behave as specified. |
| 2. One directory | Traverse nested directories and reuse the single-file function. | A nested matching file is found, a symlink is skipped, and an unreadable entry does not prevent readable files from being searched. Test permissions as an unprivileged user. |
| 3. Worker pool | Introduce the queue, workers, and close/join sequence. | Sorted output matches sequential output including duplicates. Capacity 1, zero files, and more workers than files all terminate. Run ThreadSanitizer separately if available. |
| 4. Benchmark | Compare the sequential mode against 1, 2, 4, and 8 workers. | Publish the fixture, commands, measurements, and one explanation supported by the data. |

## Benchmark plan

Use the same release build and literal for every mode. Prepare two datasets: many small files and fewer large files. For each dataset, verify equivalent results before timing. Redirect stdout to `/dev/null` for every timed run so terminal rendering does not dominate; result formatting still happens in every mode. Use a warm-up and repeat each configuration at least five times. Record median wall-clock time, files per second, worker count, dataset sizes, machine, and cache conditions. Avoid calling results cold-cache unless you controlled caching.

Compute speedup as sequential median time divided by parallel median time. Compare sequential mode with the one-worker pipeline first to see the combined cost of queueing, synchronization, and thread setup. If speedup flattens, use a follow-up measurement to distinguish possible causes such as storage throughput, time spent opening files, or output lock contention. A flat result is useful if you can explain the conditions under which it occurred.

**First session:** Write only the single-file search. Make a five-line fixture, predict the output by hand, and run the program against it. Add directory traversal once you can explain how you handle line numbers, EOF, and file-open failure. 


Search the directories, open every txt file and search for the literal the user want, print it and then go back keep continue until .p
