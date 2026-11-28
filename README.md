# DSA Project (F26)

## Current Headers in Use

The following standard headers are currently being used:

- `<iostream>`
- `<fstream>`
- `<string>`

---

## Project Structure

```text
DSA-Project/
│
├── Headers/
│   ├── allowedLib.h
│   ├── dynamicArray.h
│   ├── stack.h
│   ├── queue.h
│   ├── priorityQueue.h
│   ├── NthtreeArrayNode.h
│   ├── fileNode.h
│   ├── explorerNode.h
│   ├── tree1.h
│   ├── binItem.h
│   ├── recycleBin.h
│   ├── linkEdge.h
│   ├── unresolvedLink.h
│   ├── linkVertex.h
│   ├── bfsItem.h
│   ├── relatedResult.h
│   ├── brokenLinkInfo.h
│   ├── linkGraph.h
│   └── Interpreter.h
│
├── test/
│   ├── test1.h
│   ├── test2.h
│   ├── test3.h
│   ├── test4.h
│   ├── test5.h
│   └── runTests.cpp
│
└── docs/
    ├── graph.md
    ├── bloom.md
    ├── day2_core_notes.md
    ├── day4_recycle_bin_and_ls_mastery.md
    └── m_array_tree.md
```

---

## Running Tests

Run the following commands from the project root directory:

```bash
mkdir -p output && g++ -std=c++17 -Wall -Wextra test/runTests.cpp -o output/tests && ./output/tests
```

---

## Project Progress

### Ahmad

| Status | Day | Tasks | Testing / Results |
|:---:|:---:|---|---|
| [x] | **Day 1** | `DynamicArray<T>` and `stableSort` (name, extension, size, modified; ascending/descending; stable sorting). | 64 tests passed |
| [x] | **Day 2** | Folder/file tree: `treeNode` in `NthtreeArrayNode.h`, `FileNode`, `ExplorerNode`, `Tree1` (N-ary tree, creation order, parent links, validation, 50-document limit, `resolve`, `absPath`, breadcrumb). | 119 tests passed |
| [x] | **Day 3** | `Interpreter` CLI: `pwd`, `cd`, `mkdir`, `new`, `open`, basic `ls`, breadcrumb prompt, ticks, comments, script echo, Section 5.13 exact errors. | 111 tests passed; **294 total tests passed** |
| [x] | **Day 4** | `props`, `star`/`unstar`, 3-tier sorted `ls`, Recycle Bin (`BinItem`, `RecycleBin`, `rm`, `bin`, `restore`, `emptybin`, 50-document retention, collision and fallback handling). | All tests + 34 brutal edge cases passed |
| [x] | **Day 5** | Link graph: `LinkEdge`, `UnresolvedLink`, `LinkVertex`, `LinkGraph`; direct `queue.h` and `stack.h`; `backlinks`, `related <h>` BFS, `broken`, `orphans`, subtree `rm`/`restore` detachment and cross-folder auto-healing. | 22 tests (10 core + 12 brutal edge cases) passed; 0 ASAN/UBSAN leaks |
| [ ] | **Day 6** | `run` scripts + embed graph cycle check (DFS). | Pending |
| [ ] | **Day 7** | Full graph invariant checks + embed integration. | Pending |
| [ ] | **Day 8** | `similar <k>` with MinHeap + Bloom filters. | Pending |
| [ ] | **Day 9–10** | Scripts, complexity report, final integration. | Pending |

### Laiba

| Status | Day | Tasks |
|:---:|:---:|---|
| [ ] | **Day 1** | `RingQueue` + `Stack` |
| [ ] | **Day 2–4** | AVL line storage, line operations, select/rank, staging |
| [ ] | **Day 5–6** | `CommitDag`, log/view/fork/common, merge |
| [ ] | **Day 7–10** | Commit Bloom, shingles, report |

### Osaid

| Status | Day | Tasks |
|:---:|:---:|---|
| [ ] | **Day 1** | `Tokenizer` + `MinHeap` |
| [ ] | **Day 2–4** | Data formats, `HashMap` / `HashSet` |
| [ ] | **Day 5–6** | `BPlusTree` insert/search/delete |
| [ ] | **Day 7–10** | Blocklist, similarity, `fptest`, fuzz, report |

---

## Progress Summary

- **Ahmad:** Days 1–5 completed; Day 6 is next.
- **Laiba:** Days 1–10 pending.
- **Osaid:** Days 1–10 pending.

