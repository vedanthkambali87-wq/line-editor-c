# Paper design — Handwrite this for your assignment

**Project:** Line Editor using Singly Linked List in C.

**Objective:** Create a terminal-based editor with insertion, deletion, editing, display, save and load operations.

**Data structure:** Singly linked list. Each node contains an array of 256 characters to store one line of text, and a pointer to the next node.

```text
HEAD
 |
 v
+---------+------+     +---------+------+     +---------+------+
| Line 1  | next | --> | Line 2  | next | --> | Line 3  | NULL |
+---------+------+     +---------+------+     +---------+------+
```

**INSERT(position, text):** Check that position is 1..n+1; allocate a node; at the head update head, otherwise traverse to preceding node and update links.

**DELETE(position):** Validate position; change head or predecessor's next pointer to bypass the deleted node; free it.

**EDIT(position, text):** Validate position; traverse to the required node and replace stored text.

**DISPLAY():** Traverse from head to NULL, printing line numbers and text.

**SAVE(filename):** Open file for writing, traverse the list and write each line, close file.

**LOAD(filename):** Read into a temporary linked list; replace the original list only if file loading succeeds.

**Time complexity:** Insert, delete and edit by position: O(n) worst case. Display/save/load: O(n) node traversal; each text line is limited to 255 characters. Head insertion: O(1).

**Space:** O(n × 256) bytes for n nodes, plus pointers and allocation overhead.

**Submission note:** The college specifically requires hand-written design and core logic. Copy this reference onto paper yourself and capture a photograph or scan.
