# Line Editor in C — Activity 7

A command-line line editor implemented in C using a singly linked list.

## Team members
- Vedanth Kambali — [GitHub](https://github.com/vedanthkambali87-wq)
- Additional team members: add here if applicable.

## Implemented features
1. Insert a line at a chosen position.
2. Delete a line.
3. Edit an existing line.
4. Display all numbered lines.
5. Save text to a file.
6. Load text from a file.
7. Show interactive help.
8. Exit with dynamic memory cleanup.

## Data structure
Each node has `char text[256]` and a `struct Node *next` pointer. The `head` pointer refers to the first line. Dynamic memory is allocated with `malloc` and released with `free`.

## GCC compilation and execution
**Windows (PowerShell):**
```powershell
gcc -std=c11 -Wall -Wextra -pedantic main.c -o line-editor.exe
.\line-editor.exe
```
**Linux/macOS:**
```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c -o line-editor
./line-editor
```

Enter menu commands 1–8. See [HELP.md](HELP.md) for examples for every command.

## Supporting evidence
- [Source code](main.c)
- [Command guide](HELP.md)
- [Design for handwritten paper submission](DESIGN.md)
- [Testing details](TESTS.md)
- [Automated test script](tests/run_tests.sh)

## Limitations
Maximum 255 characters per line; no undo or auto-save. Saving overwrites the chosen file and loading replaces the current document.

## Submission checklist
- [x] Compiling C source code with linked list
- [x] Command guide with examples
- [x] README and GCC instructions
- [x] Local automated tests (passed)
- [ ] Handwrite the design and core logic from DESIGN.md and submit a photograph/scan
- [ ] Add additional team members if applicable
