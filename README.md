# CLI Task Manager in C — Input Buffer Bug Fix

A beginner-friendly command-line task manager demonstrating C structures, file handling, and a common input-buffer issue when mixing `scanf()` and `fgets()`.

## Files

- `main.c` — corrected task manager.
- `buggy_main.c` — intentionally buggy version for comparison.
- `BUG_FIX_REPORT.md` — project and bug-fix report.

## Compile and run

Using GCC:

```bash
gcc main.c -o task_manager
./task_manager
```

On Windows:

```bash
gcc main.c -o task_manager.exe
task_manager.exe
```

## Bug explanation

When `scanf("%d", ...)` reads an integer, it leaves the Enter key's newline character in standard input. A following `fgets()` can read that newline immediately and return an empty line.

The corrected version consumes the remainder of the numeric input line before calling `fgets()`. It then uses `strcspn()` to remove the newline captured by `fgets()`.

## Data storage

Tasks are appended to `tasks.txt` in the format:

```text
101, Complete C assignment
```

The file is created automatically when the first task is added.

## Academic note

This repository is a small educational demonstration. The buggy version is included deliberately so the input issue can be reproduced and compared with the corrected implementation.
