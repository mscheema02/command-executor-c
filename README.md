# Batch Command Executor (Mini Shell Runner)

A small C program that **reads a list of terminal commands from a text file**, executes them **one-by-one**, and prints each command’s **captured output** in a consistent, easy-to-scan format.

This is useful when you want to:
- run a repeatable set of diagnostic commands (e.g., `pwd`, `ls`, `whoami`, `ps`, `df -h`)
- capture outputs in a clean “command → output” layout
- learn/illustrate how **pipes + fork + exec** work in Unix-like systems

---

## What it does

Given an input file like:

```txt
pwd
ls -la
whoami
```

The program runs each line as a command and prints:

```txt
The output of: pwd : is
>>>>>>>>>>>>>>>
/home/user/projects
<<<<<<<<<<<<<<<

The output of: ls -la : is
>>>>>>>>>>>>>>>
total 12
drwxr-xr-x  3 user user 4096 Jan  1 12:00 .
drwxr-xr-x 10 user user 4096 Jan  1 11:59 ..
-rw-r--r--  1 user user  123 Jan  1 12:00 sample_in.txt
<<<<<<<<<<<<<<<
```

---

## How it works (under the hood)

For each command line:

1. **Create a pipe** with `pipe()`  
   - parent reads from the pipe  
   - child writes into the pipe

2. **Fork a child** with `fork()`

3. In the **child**:
   - redirect `STDOUT` into the pipe using `dup2()`
   - run the command using `execvp()`

4. In the **parent**:
   - `wait()` for the child to finish
   - `read()` from the pipe to capture output
   - print the formatted “command/output” block

> Note: This captures **stdout**. If a command prints to **stderr**, it may not appear unless you redirect stderr (see “Limitations” below).

---

## Build & Run

### Build
```bash
make
```

This builds an executable named:
```txt
Assignment_1
```

### Run
```bash
./Assignment_1 sample_in.txt
```

---

## Input file format

- One command per line
- Commands may include arguments (space-separated), e.g.:
  - `ls -l -a -F`
  - `echo hello`

Example (`sample_in.txt`):
```txt
pwd
ls -l
whoami
```

---

## Project layout (recommended for GitHub)

Keep your repo clean so `make` doesn’t accidentally compile multiple test files:

```txt
.
├── makefile
├── 218033894_a01.c
├── sample_in.txt
└── sample_out.txt   (optional)
```

> If you have extra `.c` files with their own `main()`, `make` may fail due to multiple `main` definitions.

---

## Limitations / Notes

- **Captures stdout only**  
  If you want to capture stderr too, run commands like:
  - `ls does_not_exist 2>&1`
  (or modify the code to redirect stderr to the same pipe).

- **Line endings matter**  
  If your command file was created on Windows, it may contain `CRLF` (`\r\n`).  
  Depending on implementation, you may need to strip `\r` as well as `\n` to avoid commands like `pwd\r`.

- **Output size**  
  If commands generate large outputs, you may need to loop over `read()` until EOF instead of reading once.

---

## Tech

- Language: **C**
- OS model: **Unix / Linux**
- Syscalls & APIs used:
  - `pipe()`, `fork()`, `dup2()`, `execvp()`, `wait()`, `read()`
  - `getline()` for reading command lines

---
