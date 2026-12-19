# PaperTrail

A collaborative document explorer with version control.

## What it is

PaperTrail is a collaborative document explorer with Git-like version control, written in C++17 with **no STL**. Every data structure is built from scratch.

- B+ Tree inverted index for word and prefix search
- Chaining HashMap, HashSet and a bounded MinHeap for top-k similar documents
- AVL tree for document lines, with insert/edit/delete operations that can be reversed
- Commit DAG with fork, history and common-ancestor search
- Folder explorer (N-ary tree) with a recycle bin
- Wiki-link graph for related documents
- Bloom filters, plus a fuzzer and an invariant checker for testing

## Build and run

```bash
g++ -std=c++17 -O2 main.cpp -o papertrail
./papertrail
```

## Run the tests

```bash
g++ -std=c++17 -O2 test/runTests.cpp -o runTests
./runTests
```

---

## Project Structure

```text
Headers/
├── allowedLib.h
│   └── Contains all the allowed libraries, such as iostream, fstream, string and cstdint.
│
├── dataStructures/
│   ├── dynamicArray.h     -> DynamicArray<T> (A resizable array that doubles its capacity when needed and supports stable sorting)
│   ├── circularqueue.h    -> circularqueue<T> (A FIFO queue that uses a circular array and increases its capacity when full)
│   ├── queue.h            -> queueType<T> (A simple FIFO queue)
│   ├── stack.h            -> stackType<T> (A LIFO stack that grows when needed and supports different pop operations)
│   ├── priorityQueue.h    -> priorityQueue<T> (A priority queue implemented using a heap)
│   ├── hashNode.h         -> HashNode<K, V> (A node used to store key and value pairs in a hash table)
│   ├── hashMap.h          -> HashMap<K, V> (A hash table that uses chaining to handle collisions and rehashing to grow)
│   ├── hashSet.h          -> HashSet<T> (Stores unique values, such as tokens and document IDs)
│   ├── minHeap.h          -> MinHeap (A bounded heap used to find the top similar documents)
│   ├── similarityPair.h  -> SimilarityPair (Stores a pair of items along with their similarity score)
│   ├── bPlusNode.h        -> BPlusNode<K, V> (A node used in the order 3 B+ tree)
│   ├── bPlusTree.h        -> BPlusTree<K, V> (A B+ tree used for searching words and prefixes)
│   ├── posting.h          -> Posting (Stores a document ID and line ID together)
│   └── tokenizer.h        -> Tokenizer (Converts text into lowercase alphanumeric words)
│
├── explorer/
│   ├── tree1.h            -> Tree1 (An N-ary tree used to explore folders, navigate paths and display breadcrumbs)
│   ├── explorerNode.h     -> ExplorerNode (Represents a folder and stores its child nodes)
│   ├── fileNode.h         -> FileNode (Stores document information, file ID, properties and star status)
│   ├── NthtreeArrayNode.h -> treeNode (A common abstract base class for folders and files)
│   ├── recycleBin.h       -> RecycleBin (Manages deleted items and handles name conflicts during recovery)
│   └── binItem.h          -> BinItem (Stores information about a deleted document)
│
├── document/
│   ├── avl.h              -> AVLTree (An AVL tree used to manage document lines and find their positions efficiently)
│   ├── lineNode.h         -> linenode (Stores a document line, its position, subtree size and parent pointers)
│   ├── operation.h        -> Operation (Stores insert, edit and delete operations along with their inverse operations)
│   └── applyOperation.h   -> OperationApplier (Applies and reverses document changes using LineID)
│
├── commit/
│   ├── commit.h           -> Commit (Represents a commit with its timestamp, depth, reference count and unique stamps)
│   ├── commitDag.h        -> CommitDag (Manages the commit history, memory cleanup and finding common ancestors using BFS)
│   └── commitHistory.h    -> CommitHistory (Handles saving, viewing, forking and displaying document history)
│
├── graph/
│   ├── linkGraph.h        -> LinkGraph (Manages document links using [[wiki]] syntax and finds related documents using BFS)
│   ├── linkVertex.h       -> LinkVertex (Stores incoming and outgoing document links)
│   ├── linkEdge.h         -> LinkEdge (Represents a directed link between two documents)
│   ├── unresolvedLink.h   -> UnresolvedLink (Tracks broken links so they can be fixed automatically)
│   ├── brokenLinkInfo.h   -> BrokenLinkInfo (Stores information about broken links)
│   ├── relatedResult.h    -> RelatedResult (Stores a document and its BFS distance)
│   ├── bfsItem.h          -> BfsItem (Stores information needed during BFS traversal)
│   └── embedGraph.h       -> EmbedGraph (Manages embedded documents, detects cycles using DFS and expands embedded content)
│
└── engine/
    ├── runner.h           -> Runner (Controls the entire application and runs the interactive command line)
    ├── runnerLinker.h     -> RunnerLinker (Connects and coordinates all the main parts of the application)
    ├── fileLinker.h       -> FileLinker (Reads and executes commands from script files)
    └── Interpreter.h      -> Interpreter (Reads explorer and graph commands and executes them)

main.cpp                   -> The main entry point of the program. It initializes Runner and starts the application.

test/
├── test1.h                -> Tests for DynamicArray
├── test2.h                -> Tests for Tree1 and Explorer
├── test3.h                -> Tests for AVL Tree, document text and staging
├── test4.h                -> Tests for Recycle Bin and difficult edge cases
├── test5.h                -> Tests for Link Graph and BFS traversal
├── test6.h                -> Tests for the combined system, Commit DAG and difficult CLI cases
└── runTests.cpp           -> Runs all the test files together
```

---

## Compilation & Execution

### 1. Build and Run Interactive CLI

Use this command to compile and start PaperTrail:

```bash
g++ -std=c++17 -Wall -Wextra main.cpp -o papertrail && ./papertrail
```

To also check for memory leaks and undefined behaviour, use sanitizers:

```bash
g++ -std=c++17 -Wall -Wextra -fsanitize=address,undefined -g main.cpp -o papertrail && ./papertrail
```

### 2. Build and Run Test Suite

Use this command to compile and run all automated tests:

```bash
g++ -std=c++17 -Wall -Wextra test/runTests.cpp -o run_all_tests && ./run_all_tests
```

To run the tests with memory and undefined behaviour checks:

```bash
g++ -std=c++17 -Wall -Wextra -fsanitize=address,undefined -g test/runTests.cpp -o run_all_tests && ./run_all_tests
```

---

## Implemented Functionalities & Live Demo

| Subsystem | Commands Covered | Implementation |
|---|---|---|
| **Directory Explorer & Metadata** | `pwd`, `mkdir`, `cd`, `new`, `open`, `star`, `unstar`, `ls`, `props` | [tree1.h](Headers/explorer/tree1.h), [fileNode.h](Headers/explorer/fileNode.h), [Interpreter.h](Headers/engine/Interpreter.h) |
| **Order Statistic AVL Text Engine & Staging** | `as <author> add`, `insert`, `edit`, `delete`, `show`, `authors`, `discard` | [avl.h](Headers/document/avl.h), [operation.h](Headers/document/operation.h), [applyOperation.h](Headers/document/applyOperation.h), [circularqueue.h](Headers/dataStructures/circularqueue.h) |
| **Version Control & Commit DAG** | `save`, `log`, `view c<id>`, `fork`, `common` (finding the lowest common ancestor using BFS) | [commit.h](Headers/commit/commit.h), [commitDag.h](Headers/commit/commitDag.h), [commitHistory.h](Headers/commit/commitHistory.h) |
| **Full Text & Prefix Search (B+ Tree)** | `search <word>`, `search <prefix>*` | [bPlusTree.h](Headers/dataStructures/bPlusTree.h), [bPlusNode.h](Headers/dataStructures/bPlusNode.h), [tokenizer.h](Headers/dataStructures/tokenizer.h) |
| **Wiki Link & Embed Graphs** | `backlinks`, `related <h>`, `broken`, `orphans`, `as <author> embed` | [linkGraph.h](Headers/graph/linkGraph.h), [embedGraph.h](Headers/graph/embedGraph.h), [linkVertex.h](Headers/graph/linkVertex.h), [linkEdge.h](Headers/graph/linkEdge.h) |
| **Recycle Bin & Recovery** | `rm`, `bin`, `restore <id>`, `emptybin` | [recycleBin.h](Headers/explorer/recycleBin.h), [binItem.h](Headers/explorer/binItem.h) |
| **Facade Engine & Script Runner** | `run <file>`, `exit` | [runner.h](Headers/engine/runner.h), [runnerLinker.h](Headers/engine/runnerLinker.h), [fileLinker.h](Headers/engine/fileLinker.h) |

### 1. Interactive Command Input

![Interactive Command Input](docs/screenshots/demo_1_commands.png)

### 2. Explorer, AVL Line Editing, Staging/Rollback & Commit DAG (`save`, `log`, `view`, `fork`, `common`)

![AVL Editing and Commit DAG Output](docs/screenshots/demo_2_avl_commits.jpg)

### 3. B+ Tree Search (`search`, `search *`), Link Graph & Recycle Bin (`rm`, `bin`, `restore`, `emptybin`)

![Search, Link Graph and Recycle Bin Output](docs/screenshots/demo_3_search_recyclebin.png)

### 4. Live CLI: PDF §5.2 Explorer, Properties, Stars, Stable Sort & Recycle Bin

This demo shows how to navigate folders using `mkdir`, `cd` and `pwd`, create and open documents using `new` and `open`, and manage files.

It also checks error messages such as `invalid name`, `already exists`, `already at the root` and `no document is open`.

The properties command displays the number of lines, file size in bytes and last modified tick. The demo also shows how to star and unstar documents, sort files using `ls ext asc`, and manage deleted files using `rm`, `bin`, `restore` and `emptybin`.

During recovery, it also tests what happens when the original parent folder no longer exists.

![PDF Section 5.2 Live CLI Output](docs/screenshots/demo_4_explorer_bin_cli.png)

### 5. Live CLI: PDF §5.8 Link Graph, Backlinks, Related BFS, Broken Links, Orphans & Auto Healing

This demo tests the link graph using six documents: `breakfast.txt`, `recipes.txt`, `shopping.txt`, `market.txt`, `dessert.txt` and `notes.txt`.

It demonstrates how to view backlinks, find related documents within two BFS hops, identify broken links and find orphan documents.

It also checks automatic link recovery. When `ghost.txt` is created, its previously broken link is automatically fixed.

The demo then deletes `market.txt`, checks the resulting broken link and restores the document using `restore 1`.

Finally, it verifies that multiple links to the same document are counted correctly. The count decreases from 2 to 1 and then to 0 as links are removed.

![PDF Section 5.8 Live CLI Output](docs/screenshots/demo_5_linkgraph_cli.png)

### 6. Live CLI: PDF §5.9 Embed Graph, DFS Cycle Detection & Recursive `show`

This demo shows how documents can embed other documents.

It uses the following structure: `menu.txt` embeds `starters.txt`, which embeds `sauces.txt`.

It tests cycle detection using DFS. The application rejects an embed command if it creates a cycle, whether the command is entered through `as carol embed menu.txt` or manually added using `add "{{embed:menu.txt}}"` followed by `save`.

The demo also checks that the application displays the exact cycle path when a cycle is detected.

Finally, it verifies recursive document expansion using four space and eight space indentation, along with the document properties command.

![PDF Section 5.9 Live CLI Output](docs/screenshots/demo_6_embed_dfs_cli.png)

### 7. Full ASan/UBSan Automated Test Suite (`TEST1`–`TEST6`)

This demo shows the results of all six automated test suites.

It verifies the following results:

- `TEST1`: 64/64 tests passed.
- `TEST2`: 119/119 tests passed.
- `TEST3`: 111/111 tests passed.
- `TEST4` and `TEST5`: Completed successfully.
- `TEST6`: 136/136 tests passed.

All tests were run with AddressSanitizer and UndefinedBehaviorSanitizer. The final run reported zero warnings and zero memory leaks.

![Full Automated Test Suite Output](docs/screenshots/demo_4_harsh_tests.png)
