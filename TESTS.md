# Line Editor Test Cases

## Run automated tests (Linux/macOS/Git Bash)

```bash
bash tests/run_tests.sh
```

The script uses GCC with C11, warnings enabled, and checks insert, display, edit, save, load, delete, help and invalid-position handling.

## Manual test cases

| Test | Steps | Expected result |
|---|---|---|
| T01 | Insert "Hello" at 1, display | 1: Hello |
| T02 | Insert 2 lines, delete line 1, display | Second line remains |
| T03 | Edit first line, display | Updated text |
| T04 | Delete position 1 when empty | Error; no crash |
| T05 | Save to notes.txt, then load | Saved text restored |
| T06 | Load a nonexistent file | Error; existing lines preserved |
| T07 | Select 7 | Shows help for all commands |
| T08 | Select 8 | Prints Goodbye and exits |
| T09 | Enter invalid command | Error message |
| T10 | Insert at position 1 in nonempty list | New line becomes first |

## GCC verification
The program was compiled and executed locally with GCC using strict warnings; the test script completed successfully.
