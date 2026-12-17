#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
gcc -std=c11 -Wall -Wextra -Werror -pedantic "$ROOT/main.c" -o "$TMP/line-editor"
cd "$TMP"
printf '1\n1\nHello world\n1\n2\nSecond line\n4\n3\n2\nEdited line\n5\nnotes.txt\n6\nnotes.txt\n2\n1\n4\n8\n' | ./line-editor > result.txt
grep -Fq '1: Hello world' result.txt
grep -Fq '2: Second line' result.txt
grep -Fq 'Edited line 2.' result.txt
grep -Fq 'Saved 2 line(s) to notes.txt.' result.txt
grep -Fq 'Loaded 2 line(s) from notes.txt.' result.txt
grep -Fq 'Deleted line 1.' result.txt
grep -Fq '1: Edited line' result.txt
grep -Fq 'Goodbye.' result.txt
printf 'Hello world\nEdited line\n' | cmp - notes.txt
printf '2\n1\n1\n1\nKeep me\n6\nmissing-file-does-not-exist.txt\n4\n8\n' | ./line-editor > errors.txt 2>&1
grep -Fq 'Error: position must be between 1 and 0.' errors.txt
grep -Fq '1: Keep me' errors.txt
printf '1\n1\nFirst\n1\n1\nNew first\n4\n8\n' | ./line-editor > front.txt
grep -Fq '1: New first' front.txt
grep -Fq '2: First' front.txt
printf '7\n8\n' | ./line-editor > help.txt
grep -Fq '=== LINE EDITOR COMMANDS ===' help.txt
echo 'PASS: gcc compile and all automated assertions'
