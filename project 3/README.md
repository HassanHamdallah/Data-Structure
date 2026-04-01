# Word Indexer — AVL Tree & Hash Table

A console-based word frequency indexer implemented in C. Reads text from a file, indexes every word into an **AVL tree** for sorted retrieval and a **Hash Table** for fast lookup, and provides statistics on word frequencies.

---

## How It Works

Words are extracted from `input.txt` (only alphabetical characters are kept, case-insensitive). Each unique word is inserted into an AVL tree with a frequency counter. The hash table is then built from the tree for O(1) average-case lookups.

### Data Structures

| Structure | Role |
|-----------|------|
| **AVL Tree** | Self-balancing BST storing words and frequencies; used for sorted display and ordered operations |
| **Hash Table** | Array of word/frequency entries for fast access; collision handled via **quadratic probing** |

### AVL Tree Details

- Supports single and double rotations (left, right, left-right, right-left).
- Balance factor kept within `{-1, 0, 1}` after every insert and delete.
- Delete uses **in-order successor** replacement for two-child nodes.
- Case-insensitive comparison via `stricmp`.

### Hash Table Details

- Size is computed based on the number of unique words in the AVL tree.
- Collision resolution: **quadratic probing** (`(i² + index) % size`).
- **Rehashing** is triggered automatically when the load factor exceeds 60%.

---

## Files

| File | Description |
|------|-------------|
| `P3_1220438_HassanKhaled_3.c` | Source code |
| `input.txt` | Input text file (must be in the same directory as the executable) |

---

## Input Format

Plain text file — any content, any number of lines. Non-alphabetical characters are stripped automatically. `"Hello"` and `"hello"` are treated as the same word.

```
The quick brown fox jumps over the lazy dog.
The dog barked at the fox.
```

---

## Compile & Run

```bash
gcc P3_1220438_HassanKhaled_3.c -o word_indexer -lm
./word_indexer
```

> The `-lm` flag links the math library (used for `floor()` in load factor calculation).  
> **Windows note:** Uses `stricmp` for case-insensitive comparison. On Linux/macOS replace with `strcasecmp`.

---

## Menu Options

| Option | Description |
|--------|-------------|
| 1 | Load text from `input.txt` |
| 2 | Build the AVL tree from loaded text |
| 3 | Insert a word into the AVL tree (adds new or increments frequency) |
| 4 | Delete a word from the AVL tree |
| 5 | Print all words sorted alphabetically with frequency, height, and balance factor |
| 6 | Build the hash table from the AVL tree |
| 7 | Insert a word into the hash table (rehashes if load > 60%) |
| 8 | Delete a word from the hash table |
| 9 | Search for a word in the hash table and print its frequency |
| 10 | Print word statistics (unique words, most frequent, words above a threshold) |
| 11 | Exit |

> **Required order:** option 1 → option 2 → option 6 before using tree/table features.

---

## Example Output (option 5)

```
the , f = 4 , Height = 3 , BF = 0
dog , f = 2 , Height = 1 , BF = 0
fox , f = 2 , Height = 0 , BF = 0
...
```

## Statistics (option 10)

- Total number of words that appear exactly once (unique).
- The most frequent word and its count.
- Words whose frequency in the hash table exceeds a user-defined threshold.
