# PaperTrail Day 4: Deep Architecture, Recycle Bin & 3-Tier Sorting Mastery

## 1. Executive Summary & Day 4 Scope

Day 4 of the PaperTrail C++17 DSA Project implements **Pillar 4: The Recycle Bin** along with document metadata (`props`), favorites management (`star` / `unstar`), and **3-Tier Multi-Criteria Stable Sorting** (`ls`).

### Core Commands Implemented:
* `props <name>`: Displays document name, extension, line count, size in bytes, last modified tick, and starred status.
* `star <name>` & `unstar <name>`: Toggles the starred status flag on documents, enforcing Section 5.13 error constraints.
* `ls [name|modified|size|ext] [asc|desc]`: Enforces 3-tier partitioning:
  1. **Tier 1:** Starred files sorted by chosen key and direction.
  2. **Tier 2:** Folders sorted alphabetically (A–Z) with trailing `/`, invariant across all flags.
  3. **Tier 3:** Unstarred files sorted by chosen key and direction.
* `rm <name>`: Detaches an item (or entire subtree) from the directory tree, allocates a monotonic `binId`, and moves it to the Recycle Bin while retaining its contribution to the 50-document limit.
* `bin`: Lists all active items in the Recycle Bin in monotonic ID order (`1, 2, 3...`).
* `restore <id>`: Re-attaches an item back to the tree with automatic fallbacks for deleted parent folders and duplicate name collisions.
* `emptybin`: Permanently frees all memory of binned items and decrements the global `totalDocuments` count.

---

## 2. Architecture & File Structure

Strict modularization (one class per file, pure C++17, no STL containers):

```text
Headers/
├── binItem.h          # class BinItem (single binned item record)
├── recycleBin.h       # class RecycleBin (container and monotonic counter)
├── dynamicArray.h     # DynamicArray<T> with parallel merge sort (mergeSortedArraysBySizes)
├── fileNode.h         # FileNode (metadata: lineCount, totalBytes, lastModifiedTick, isStarred)
├── explorerNode.h     # ExplorerNode (folder node with DynamicArray<treeNode*> children)
├── tree1.h            # Tree1 (detachNode, countDocuments, reduceTotalDocuments)
└── Interpreter.h      # Command handlers with exact Section 5.2.5 and 5.13 messages
```

---

## 3. Data Structure Decisions & Algorithmic Justifications

### Why `DynamicArray<BinItem>` was chosen over alternatives:

| Data Structure | Asymptotic Complexity | Verdict | Why It Fails or Is Inferior |
| :--- | :--- | :--- | :--- |
| **Stack (LIFO)** | `push`: $O(1)$, `pop`: $O(1)$ | ❌ **Disqualified** | Only allows popping the most recently deleted item. Cannot execute `restore <id>` for arbitrary items in the middle or bottom of the stack without destroying other items. |
| **Queue (FIFO)** | `enqueue`: $O(1)$, `dequeue`: $O(1)$ | ❌ **Disqualified** | Only allows removing the oldest deleted item. Arbitrary `restore <id>` violates FIFO order. |
| **Heap / Min-Heap** | `insert`: $O(\log N)$, `peek`: $O(1)$ | ❌ **Poor Fit** | Only optimizes finding the minimum element. Arbitrary search by `binId` requires $O(N)$ linear scan, and removing an arbitrary element from an array-heap requires manual re-heapification. |
| **Doubly Linked List**| `insert`: $O(1)$, `delete`: $O(1)$ | ⚠️ **Inferior** | Searching for `binId` still takes $O(N)$ pointer chasing. Causes heap memory fragmentation and extra pointer overhead (16 bytes per node + malloc chunk metadata). Poor CPU cache locality. |
| **Hash Table** | `insert`: $O(1)$, `lookup`: $O(1)$ | ⚠️ **Overkill** | Does **not** preserve order. Calling `bin` would require an extra sorting step ($O(N \log N)$). High overhead for small $N \le 50$. |
| **Dynamic Array** | `push`: $O(1)$ amortized, `iterate`: $O(N)$ |  **Optimal Suit** | Contiguous memory allocation (100% L1 CPU cache locality). IDs are monotonic ($1, 2, 3...$), so items are **automatically sorted by `binId` for free**. At $N \le 50$, search and shifts take $< 20$ nanoseconds. |

---

## 4. In-Depth Dry Runs

### Dry Run 1: Monotonic ID Generation (`nextBinId` vs `assignedBinId`)

* **`nextBinId` (inside `RecycleBin`)**: The global generator/counter. Starts at 1, only ever increments, never decrements, never resets.
* **`assignedBinId` (inside `BinItem`)**: The permanent ticket stamped on a specific deleted item.

#### Execution Trace:
1. Initial State: `RecycleBin.nextBinId = 1`, Bin is empty.
2. `rm notes.txt`:
   * Assigns `assignedBinId = 1`.
   * Increments `nextBinId` to `2`.
   * Output: `moved notes.txt to the recycle bin as item 1`.
3. `rm draft.txt`:
   * Assigns `assignedBinId = 2`.
   * Increments `nextBinId` to `3`.
   * Output: `moved draft.txt to the recycle bin as item 2`.
4. `restore 1`:
   * Searches for `assignedBinId == 1` $\to$ finds and restores `notes.txt`.
   * `nextBinId` **remains 3**. It does not reset or decrement.
5. `rm report.pdf`:
   * Assigns `assignedBinId = 3`.
   * Increments `nextBinId` to `4`.
   * Output: `moved report.pdf to the recycle bin as item 3`.
   * *Notice:* ID 1 is burned and never reused.
6. `emptybin`:
   * Bin items are cleared.
   * `nextBinId` **remains 4**. Even on a blank bin, the next deletion will receive ID 4.

---

### Dry Run 2: Detach Surgical Extraction (`Tree1::detachNode`)

When `rm <name>` is executed, memory is **not freed**. Instead, the node is safely snipped from the folder tree.

```text
Before Detach:
       [ /university ] (ExplorerNode @ 0x2000)
             │
             ├── [ assignments/ ] (ExplorerNode @ 0x3000)
             └── [ notes.txt ]     (FileNode @ 0x5000)
                   parent = 0x2000
```

1. **Locate Child:** Iterates through `children` of `/university`, finds `notes.txt` at index 1.
2. **Calculate Document Count:**
   * If single file: `count = 1`.
   * If folder: recursively counts all documents in subtree.
3. **Snip Child Pointer:**
   `children.removeAt(1);` $\to$ `/university` no longer contains `notes.txt`.
4. **Snip Parent Pointer:**
   `target->setParent(nullptr);` $\to$ `notes.txt` no longer references `/university`.
5. **Return Pointer:** Hands live `0x5000` pointer to `RecycleBin`.

```text
After Detach:
       [ /university ] (ExplorerNode @ 0x2000)
             │
             └── [ assignments/ ]

       [ notes.txt ] (FileNode @ 0x5000)  <-- Intact in heap, parent = nullptr
             │
             └── Stored inside RecycleBin.items
```

---

### Dry Run 3: The 3 Core Re-Attachment Lines

During `restore <id>`, the node is re-integrated into the tree via three critical operations:

```cpp
item.getNode()->setName(finalName);
destExp->addChild(item.getNode());
item.getNode()->setParent(destExp);
```

#### Step-by-Step RAM State Trace:
* Target node address: `0x5000` (`FileNode`)
* Destination folder address: `0x2000` (`ExplorerNode` for `/university`)
* `finalName` = `"notes_restored.txt"`

| Step | Code Executed | RAM Modification | Why It Is Mandatory |
| :--- | :--- | :--- | :--- |
| **1** | `item.getNode()->setName(finalName);` | Changes string at `0x5000.name` from `"notes.txt"` to `"notes_restored.txt"` | Prevents duplicate sibling names in `/university`, maintaining Section 3.2 tree integrity. |
| **2** | `destExp->addChild(item.getNode());` | Pushes pointer `0x5000` into `0x2000.children` array | Connects downward parent-to-child link. Without this, `ls`, `cd`, and `search` will never see the restored item. |
| **3** | `item.getNode()->setParent(destExp);` | Sets `0x5000.parent = 0x2000` | Connects upward child-to-parent link. Without this, `pwd`, `cd ..`, `absPath()`, and breadcrumbs fail when climbing up. |

---

### Dry Run 4: The 4 Complete Restore Cases

Suppose `draft.txt` originally lived in `/university/assignments` and was moved to bin as **item 1**.

```text
+-------------------------------------------------------------------------------------------------------------------------+
| Case 1: Normal Restore                                                                                                  |
|   - Father folder (/university/assignments): ALIVE                                                                      |
|   - Destination collision: NO                                                                                           |
|   - Action: Restores directly into /university/assignments                                                               |
|   - Console: restored /university/assignments/draft.txt                                                                 |
+-------------------------------------------------------------------------------------------------------------------------+
| Case 2: Fallback 1 Only                                                                                                 |
|   - Father folder (/university/assignments): DELETED (Unavailable)                                                      |
|   - Destination collision: NO in /                                                                                      |
|   - Action: Redirects destination to root (/)                                                                            |
|   - Console: restored /draft.txt (its folder /university/assignments is not available)                                 |
+-------------------------------------------------------------------------------------------------------------------------+
| Case 3: Fallback 1 + Fallback 2 Combined                                                                                |
|   - Father folder (/university/assignments): DELETED (Unavailable)                                                      |
|   - Destination collision: YES (/draft.txt already exists in /)                                                         |
|   - Action: Redirects destination to root (/) AND renames to draft_restored.txt                                         |
|   - Console: restored /draft_restored.txt (its folder is not available; draft.txt was taken)                            |
+-------------------------------------------------------------------------------------------------------------------------+
| Case 4: Fallback 2 Only                                                                                                 |
|   - Father folder (/university/assignments): ALIVE                                                                      |
|   - Destination collision: YES (a new draft.txt was created in /university/assignments)                                 |
|   - Action: Restores into original folder AND renames to draft_restored.txt                                              |
|   - Console: restored /university/assignments/draft_restored.txt (draft.txt was taken)                                   |
+-------------------------------------------------------------------------------------------------------------------------+
```

---

### Dry Run 5: Name Collision Algorithm (`buildRestoredName`)

Rule: Insert `_restored` **before the file extension**; for folders or extensionless files, append `_restored` at the end. Repeat in a loop until unique.

```cpp
while (destExp->findChild(finalName) != nullptr) {
    wasTaken = true;
    finalName = this->buildRestoredName(finalName, item.getNode()->isFolder());
}
```

#### Collision Tracing Table:

| Input Item Name | Is Folder? | 1st Collision Result | 2nd Collision Result |
| :--- | :--- | :--- | :--- |
| `draft.txt` | No | `draft_restored.txt` | `draft_restored_restored.txt` |
| `archive.tar.gz` | No | `archive.tar_restored.gz` | `archive.tar_restored_restored.gz` |
| `README` | No | `README_restored` | `README_restored_restored` |
| `.gitignore` | No | `.gitignore_restored` | `.gitignore_restored_restored` |
| `assignments` | Yes | `assignments_restored` | `assignments_restored_restored` |
| `v1.0` (folder with dot) | Yes | `v1.0_restored` | `v1.0_restored_restored` |

---

### Dry Run 6: 3-Tier Multi-Criteria `ls` Parallel Array Sort

Project specification requires:
1. Starred files first (sorted by key/dir).
2. Folders second (always A–Z alphabetically with `/`).
3. Unstarred files third (sorted by key/dir).

To avoid creating heavy wrapper structs or copying trees, parallel arrays are used:

```cpp
DynamicArray<std::string> starredFiles;
DynamicArray<int>         starredSizes; // stores size or ticks

DynamicArray<std::string> unstarredFiles;
DynamicArray<int>         unstarredSizes;

DynamicArray<std::string> folderNames;
```

#### Parallel Merge Sort (`mergeSortedArraysBySizes`):
* Compares integer values (`sizes[left] <= sizes[right]`).
* Synchronously swaps/moves both `input[k]` and `sizes[k]`.
* Stable sort preserves original insertion ties (e.g., when two files have identical sizes or extensions).

---

### Dry Run 7: The 50-Document Rule & Memory Lifecycle

1. Global limit is 50 documents across active tree + Recycle Bin.
2. When an item is moved to bin via `rm`, `totalDocuments` is **not decremented**.
   * If tree has 48 documents and 2 are in bin, total is 50.
   * Running `new doc51.txt` is rejected: `error: limit of 50 documents reached`.
3. Running `emptybin`:
   * Traverses all binned subtrees and calls `freeNodeRecursive`.
   * Sums all `filesCount` from the destroyed subtrees.
   * Decrements `totalDocuments -= docsFreed`.
   * Now `new doc51.txt` succeeds.

---

## 5. Summary of What We Learned

1. **Encapsulation & Safety:** Using `class BinItem` and `class RecycleBin` with private fields and getters prevents dangling pointer corruption that occurs when returning raw internal pointers from dynamic arrays.
2. **Defensive String-to-Int Conversion:** Manual digit parsing (`binId = binId * 10 + (idStr[i] - '0')`) with overflow protection safeguards against crashes on malicious inputs like `restore 99999999999999999999` or `restore abc`.
3. **Bi-Directional Graph Consistency:** In tree structures, unplugging a node requires severing both downward child pointers and upward parent pointers; re-attaching requires reconnecting both links symmetrically.
4. **Partitioned Sorting:** Multi-tier sorting is most cleanly executed by partitioning nodes into typed buckets (Starred, Folders, Unstarred), sorting each bucket independently according to its specific rules, and printing them sequentially.
