# PaperTrail

A Collaborative Document Explorer with Version Control.

---

## Project Structure

```text
Headers/
├── allowedLib.h
│   └── Central allowed libraries (<iostream>, <fstream>, <string>, <cstdint>, using namespace std)
│
├── dataStructures/
│   ├── dynamicArray.h     -> DynamicArray<T> (amortised doubling, stableSort)
│   ├── circularqueue.h    -> circularqueue<T> (FIFO ring buffer with capacity doubling)
│   ├── queue.h            -> queueType<T> (FIFO queue adapter)
│   ├── stack.h            -> stackType<T> (LIFO stack with dynamic growth and pop overloads)
│   ├── priorityQueue.h    -> priorityQueue<T> (heap-based priority queue)
│   ├── hashNode.h         -> HashNode<K, V> (bucket node for chaining)
│   ├── hashMap.h          -> HashMap<K, V> (hash table with bucket chaining and rehashing)
│   ├── hashSet.h          -> HashSet<T> (hash set for unique token/document tracking)
│   ├── minHeap.h          -> MinHeap (bounded heap for top-k similarity tracking)
│   ├── similarityPair.h   -> SimilarityPair (pair object for similarity scoring)
│   ├── bPlusNode.h        -> BPlusNode<K, V> (order m=3 B+ tree node)
│   ├── bPlusTree.h        -> BPlusTree<K, V> (B+ tree inverted index and prefix range scanner)
│   ├── posting.h          -> Posting (document and line identifier pair)
│   └── tokenizer.h        -> Tokenizer (alphanumeric lowercase tokenizer)
│
├── explorer/
│   ├── tree1.h            -> Tree1 (N-ary directory explorer tree, path resolution, breadcrumb W=40)
│   ├── explorerNode.h     -> ExplorerNode (folder node with dynamic children array)
│   ├── fileNode.h         -> FileNode (document metadata, fileId, props, star flag)
│   ├── NthtreeArrayNode.h -> treeNode (abstract base node for folder and file polymorphism)
│   ├── recycleBin.h       -> RecycleBin (monotonic item tracking, name collision fallback)
│   └── binItem.h          -> BinItem (recycled document record)
│
├── document/
│   ├── avl.h              -> AVLTree (order-statistic AVL tree, LineID index, select/rank O(log N))
│   ├── lineNode.h         -> linenode (AVL tree line node with subtree sizes and parent pointers)
│   ├── operation.h        -> Operation (InsertLine, EditLine, DeleteLine records and inverse)
│   └── applyOperation.h   -> OperationApplier (applies and rollbacks operations by LineID)
│
├── commit/
│   ├── commit.h           -> Commit (DAG commit node with tick, depth, refCount, dual stamps)
│   ├── commitDag.h        -> CommitDag (commit graph, root/append, cascading free, LCA BFS stamping)
│   └── commitHistory.h    -> CommitHistory (information expert for save, log, view, fork, common)
│
├── graph/
│   ├── linkGraph.h        -> LinkGraph (directed document link graph, [[wiki]] syntax, BFS related)
│   ├── linkVertex.h       -> LinkVertex (adjacency lists for outgoing and incoming links)
│   ├── linkEdge.h         -> LinkEdge (directed edge between documents)
│   ├── unresolvedLink.h   -> UnresolvedLink (broken link tracker for auto-healing)
│   ├── brokenLinkInfo.h   -> BrokenLinkInfo (broken link report record)
│   ├── relatedResult.h    -> RelatedResult (BFS hop distance and document record)
│   ├── bfsItem.h          -> BfsItem (BFS queue state item)
│   └── embedGraph.h       -> EmbedGraph (embed graph, DFS cycle detection, expansion)
│
└── engine/
    ├── runner.h           -> Runner (top-level Facade controller and interactive REPL loop)
    ├── runnerLinker.h     -> RunnerLinker (information expert coordinating all subsystems)
    ├── fileLinker.h       -> FileLinker (information expert for script file parsing and execution)
    └── Interpreter.h      -> Interpreter (explorer and graph CLI parser and execution engine)

main.cpp                   -> Program entry point (pure int main() initializing Runner)

test/
├── test1.h                -> DynamicArray tests
├── test2.h                -> Tree1 & Explorer tests
├── test3.h                -> AVL Tree, Document text & Staging tests
├── test4.h                -> Recycle Bin & Hard edge cases
├── test5.h                -> Link Graph & BFS traversal tests
├── test6.h                -> Merged Facade, Commit DAG, and Adversarial CLI tests
└── runTests.cpp           -> Unified test runner
```

---

## Compilation & Execution

### 1. Build and Run Interactive CLI

```bash
g++ -std=c++17 -Wall -Wextra main.cpp -o papertrail && ./papertrail
```

With memory leak and undefined behavior sanitizers:

```bash
g++ -std=c++17 -Wall -Wextra -fsanitize=address,undefined -g main.cpp -o papertrail && ./papertrail
```

### 2. Build and Run Test Suite

```bash
g++ -std=c++17 -Wall -Wextra test/runTests.cpp -o run_all_tests && ./run_all_tests
```

With sanitizers:

```bash
g++ -std=c++17 -Wall -Wextra -fsanitize=address,undefined -g test/runTests.cpp -o run_all_tests && ./run_all_tests
```

---

## Implemented Functionalities & Live Demo

| Subsystem | Commands Covered | Implementation |
|---|---|---|
| **Directory Explorer & Metadata** | `pwd`, `mkdir`, `cd`, `new`, `open`, `star`, `unstar`, `ls`, `props` | [tree1.h](Headers/explorer/tree1.h), [fileNode.h](Headers/explorer/fileNode.h), [Interpreter.h](Headers/engine/Interpreter.h) |
| **Order-Statistic AVL Text Engine & Staging** | `as <author> add`, `insert`, `edit`, `delete`, `show`, `authors`, `discard` | [avl.h](Headers/document/avl.h), [operation.h](Headers/document/operation.h), [applyOperation.h](Headers/document/applyOperation.h), [circularqueue.h](Headers/dataStructures/circularqueue.h) |
| **Version Control & Commit DAG** | `save`, `log`, `view c<id>`, `fork`, `common` (dual-head BFS LCA) | [commit.h](Headers/commit/commit.h), [commitDag.h](Headers/commit/commitDag.h), [commitHistory.h](Headers/commit/commitHistory.h) |
| **Full-Text & Prefix Search (B+ Tree)** | `search <word>`, `search <prefix>*` | [bPlusTree.h](Headers/dataStructures/bPlusTree.h), [bPlusNode.h](Headers/dataStructures/bPlusNode.h), [tokenizer.h](Headers/dataStructures/tokenizer.h) |
| **Wiki-Link & Embed Graphs** | `backlinks`, `related <h>`, `broken`, `orphans`, `as <author> embed` | [linkGraph.h](Headers/graph/linkGraph.h), [embedGraph.h](Headers/graph/embedGraph.h), [linkVertex.h](Headers/graph/linkVertex.h), [linkEdge.h](Headers/graph/linkEdge.h) |
| **Recycle Bin & Recovery** | `rm`, `bin`, `restore <id>`, `emptybin` | [recycleBin.h](Headers/explorer/recycleBin.h), [binItem.h](Headers/explorer/binItem.h) |
| **Facade Engine & Script Runner** | `run <file>`, `exit` | [runner.h](Headers/engine/runner.h), [runnerLinker.h](Headers/engine/runnerLinker.h), [fileLinker.h](Headers/engine/fileLinker.h) |

### 1. Interactive Command Input
![Interactive Command Input](docs/screenshots/demo_1_commands.png)

### 2. Explorer, AVL Line Editing, Staging/Rollback & Commit DAG (`save`, `log`, `view`, `fork`, `common`)
![AVL Editing and Commit DAG Output](docs/screenshots/demo_2_avl_commits.jpg)

### 3. B+ Tree Search (`search`, `search *`), Link Graph & Recycle Bin (`rm`, `bin`, `restore`, `emptybin`)
![Search, Link Graph and Recycle Bin Output](docs/screenshots/demo_3_search_recyclebin.png)

### 4. Live CLI — PDF §5.2 Explorer, Properties, Stars, Stable Sort & Recycle Bin
Verifies directory navigation (`mkdir`, `cd`, `pwd`, `new`, `open`), exact error messages (`invalid name`, `already exists`, `already at the root`, `no document is open`), file properties (`lines`, `size` in bytes, `last modified` tick), `star`/`unstar`, stable `ls ext asc` sorting, and recycle bin (`rm`, `bin`, `restore` with missing parent fallback, `emptybin`).
![PDF Section 5.2 Live CLI Output](docs/screenshots/demo_4_explorer_bin_cli.png)

### 5. Live CLI — PDF §5.8 Link Graph, Backlinks, Related BFS, Broken, Orphans & Auto-Healing
Verifies the exact 6-document `food` graph (`breakfast.txt`, `recipes.txt`, `shopping.txt`, `market.txt`, `dessert.txt`, `notes.txt`), `backlinks`, `related 2` ring-queue BFS hop distances, `broken`, `orphans`, auto-healing on `new ghost.txt`, `rm market.txt` $\to$ `broken` $\to$ `restore 1`, and multi-edge count decrements (`2 -> 1 -> 0`).
![PDF Section 5.8 Live CLI Output](docs/screenshots/demo_5_linkgraph_cli.png)

### 6. Live CLI — PDF §5.9 Embed Graph, DFS Cycle Detection & Recursive `show`
Verifies `menu.txt` $\to$ `starters.txt` $\to$ `sauces.txt` embed graph, explicit-stack DFS cycle rejection on both `as carol embed menu.txt` and manual `add "{{embed:menu.txt}}"` + `save` with the exact cycle path, recursive 4-space and 8-space `show` expansion, and `props`.
![PDF Section 5.9 Live CLI Output](docs/screenshots/demo_6_embed_dfs_cli.png)

### 7. Full ASan/UBSan Automated Test Suite (`TEST1`–`TEST6`)
Verifies all unit and adversarial edge-case test suites (`TEST1` 64/64, `TEST2` 119/119, `TEST3` 111/111, `TEST4` & `TEST5` complete, `TEST6` 136/136) with zero warnings and zero memory leaks.
![Full Automated Test Suite Output](docs/screenshots/demo_4_harsh_tests.png)
