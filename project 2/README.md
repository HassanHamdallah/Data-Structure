# Text Editor with Differential Undo/Redo

A console-based text editor implemented in C using **stacks** and a **queue** (all built on linked lists). Supports inserting and removing text at arbitrary positions, with full undo/redo history.

---

## How It Works

The program loads text from a file into memory, lets you edit it word by word, and tracks every change in an undo/redo stack. All data structures are implemented from scratch using singly linked lists.

### Data Structures

| Structure | Role |
|-----------|------|
| **Undo Stack** | Stores every insert/remove operation (word + index + type) |
| **Redo Stack** | Stores undone operations so they can be reapplied |
| **Add Queue** | Buffers words from user input before inserting them into the text and undo stack |

### Undo / Redo Logic

- **Insert** → word is added to the text and pushed onto the Undo Stack with its starting index and operation type.
- **Remove** → word is deleted from the text; its position and type are pushed onto the Undo Stack.
- **Undo** → pops from the Undo Stack, reverses the operation on the text, pushes the entry onto the Redo Stack.
- **Redo** → pops from the Redo Stack, reapplies the operation on the text, pushes back onto the Undo Stack.
- Both stacks are **cleared** when the text is saved to the output file.

> Index `-1` means the word was appended to the end of the text.

---

## Files

| File | Description |
|------|-------------|
| `P2_1220438_HassanKhaled_3.c` | Source code |
| `input.txt` | Input file with the initial text (must be in the same directory as the executable) |
| `output.txt` | Output file written when option 8 is selected |

---

## Input / Output Format

**`input.txt`** — plain text file, any content:
```
Welcome to Data Structures and Algorithms.
```

**`output.txt`** — the current state of the text after editing, written on save:
```
Welcome to Data Structures and Algorithms. Course code is COMP 2421.
```

---

## Compile & Run

```bash
gcc P2_1220438_HassanKhaled_3.c -o text_editor
./text_editor
```

> **Windows note:** The code uses `gets()` for input buffering. On newer GCC versions you may see a deprecation warning — it still compiles and runs fine.

---

## Menu Options

| Option | Description |
|--------|-------------|
| 1 | Load text from `input.txt` |
| 2 | Print the original loaded text |
| 3 | Insert a string into the text at a given index (or at the end with `-1`) |
| 4 | Remove a string from the text (finds first occurrence) |
| 5 | Undo the last operation |
| 6 | Redo the last undone operation |
| 7 | Print the current Undo Stack and Redo Stack |
| 8 | Save the current text to `output.txt` and clear both stacks |
| 9 | Exit |

> Option 1 must be run before any editing operation.

---

## Example Walkthrough

Initial text: `Welcome to Data Structures and Algorithms.`

**Insert** `"Course code is COMP 2421."` at end (`-1`):
```
Welcome to Data Structures and Algorithms. Course code is COMP 2421.
```
Undo Stack (top → bottom):
```
(2421.)   Insert   -1
(COMP)    Insert   -1
(is)      Insert   -1
(code)    Insert   -1
(Course)  Insert   -1
```

**Remove** `"Algorithms"`:
```
Welcome to Data Structures and. Course code is COMP 2421.
```
Undo Stack now has `Algorithms   Remove   32` on top.

**3× Undo** moves the last 3 entries to the Redo Stack, restoring the text accordingly.

---

## Notes

- Insert index is **1-based** (character position in the current text).
- Leading/trailing spaces in inserted text are preserved using a `*` placeholder trick internally.
- Printing the stacks does **not** modify their contents — they are rebuilt after printing.
