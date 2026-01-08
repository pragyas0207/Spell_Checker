# Overview
This project implements a Spell Checker using the Trie (Prefix Tree) data structure in C language.
It verifies whether a word exists in a dictionary and provides spelling suggestions for incorrect words using the edit distance algorithm.
The system also supports dynamic insertion and deletion of words.
# Features
- Fast word lookup using Trie

- Add new words dynamically

- Remove existing words

- Suggest similar words for misspelled inputs

- Dictionary loaded from a file (dictionary.txt)

- Efficient memory usage due to shared prefixes

# Data Structure Used: *Trie*
- A Trie stores words character by character, where:

- Each node has 26 child pointers (for letters a–z)

- A boolean flag marks the end of a valid word

# Why Trie?

- O(length of word) search time

- Memory-efficient for large dictionaries

- Ideal for spell checking and prefix-based matching

# Algorithms Used
- Trie Traversal for insert, search, and delete

- Recursive deletion for safe node removal

- Levenshtein (Edit Distance) algorithm for spelling suggestions

- Depth-First Search (DFS) for traversing the Trie during suggestions

# Functionalities
| Function           | Description                         |
| ------------------ | ----------------------------------- |
| `createNode()`     | Creates a new Trie node             |
| `insert()`         | Inserts a word into the Trie        |
| `search()`         | Checks if a word exists             |
| `removeWord()`     | Deletes a word from the Trie        |
| `hasChildren()`    | Checks if a node has children       |
| `editDistance()`   | Calculates similarity between words |
| `suggest()`        | Displays spelling suggestions       |
| `loadDictionary()` | Loads words from file               |

# How To Run

### Prerequisites
- GCC Compiler (`gcc --version` 11+)

### Build and Run
1. **Compile:**
   \```
   gcc proj.c -o spellchecker
   \```
2. **Execute:**
   \```
   ./spellchecker
\```

# Menu Options
1. Check word
2. Add word
3. Remove word
4. Suggest corrections
5. Exit

