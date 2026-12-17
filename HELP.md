# Line Editor — Command Help

Compile and run the program as described in README.md. Enter a number at `Command (1-8):`.

| Command | Purpose | Usage example |
|---|---|---|
| 1 | Insert line | `1`, position `1`, text `Hello world` |
| 2 | Delete line | `2`, position `1` |
| 3 | Edit line | `3`, position `1`, text `Updated sentence` |
| 4 | Display lines | `4` displays `1: Updated sentence` |
| 5 | Save document | `5`, filename `notes.txt` |
| 6 | Load document | `6`, filename `notes.txt` |
| 7 | View help | `7` prints all commands |
| 8 | Exit | `8` prints `Goodbye.` |

## Full usage example

```text
Command (1-8): 1
Line position: 1
Text: First line
Inserted line 1.

Command (1-8): 1
Line position: 2
Text: Second line
Inserted line 2.

Command (1-8): 4
1: First line
2: Second line

Command (1-8): 3
Line position: 2
Text: Edited second line
Edited line 2.

Command (1-8): 5
File path: notes.txt
Saved 2 line(s) to notes.txt.

Command (1-8): 6
File path: notes.txt
Loaded 2 line(s) from notes.txt.

Command (1-8): 2
Line position: 1
Deleted line 1.

Command (1-8): 4
1: Edited second line

Command (1-8): 7
=== LINE EDITOR COMMANDS ===

Command (1-8): 8
Goodbye.
```

Positions are 1-based. Maximum text length is 255 characters per line. File saving overwrites files; loading replaces all existing lines. Exit does not save automatically.
