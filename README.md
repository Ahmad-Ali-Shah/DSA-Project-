# PaperTrail — DSA Project (F26)

Pure C++17, custom data structures only (`<iostream>`, `<fstream>`, `<string>`).

## Layout
```
Headers/   allowedLib.h, dynamicArray.h, NthtreeArrayNode.h, fileNode.h, explorerNode.h, tree1.h, binItem.h, recycleBin.h, Interpreter.h
test/      unit tests (test1.h, test2.h, test3.h, test4.h, runTests.cpp)
```

## Run tests
```
mkdir -p output && g++ -std=c++17 -Wall test/runTests.cpp -o output/tests && ./output/tests
```

## Progress

### Ahmad
- [x] Day 1: `DynamicArray<T>` + `stableSort` (name / ext / size / modified, asc/desc, stable) — 64 tests pass
- [x] Day 2: Folder/file tree (`treeNode` in `NthtreeArrayNode.h`, `FileNode`, `ExplorerNode`, `Tree1` — N-ary tree, creation order, parent links, validation, 50-doc limit, `resolve`, `absPath`, breadcrumb) — 119 tests pass
- [x] Day 3: `Interpreter` CLI (`pwd`, `cd`, `mkdir`, `new`, `open`, basic `ls`, breadcrumb prompt, ticks, comments, script echo, Section 5.13 exact errors) — 111 tests pass (Total: 294 tests pass)
- [x] Day 4: `props`, `star`/`unstar`, 3-tier sorted `ls`, Recycle Bin (`BinItem`, `RecycleBin`, `rm`, `bin`, `restore`, `emptybin`, 50-doc retention, collision & fallback handling) — all tests + 34 brutal edge cases pass
- [ ] Day 5: Link graph, `backlinks`, `related`
- [ ] Day 6: `run` scripts + embed graph cycle check
- [ ] Day 7: `broken`, `orphans`, graph healing
- [ ] Day 8: `similar <k>` with MinHeap
- [ ] Day 9–10: scripts, complexity report, final integration

### Laiba
- [ ] Day 1: `RingQueue` + `Stack`
- [ ] Day 2–4: AVL line storage, line ops, select/rank, staging
- [ ] Day 5–6: `CommitDag`, log/view/fork/common, merge
- [ ] Day 7–10: commit Bloom, shingles, report

### Osaid
- [ ] Day 1: `Tokenizer` + `MinHeap`
- [ ] Day 2–4: data formats, `HashMap` / `HashSet`
- [ ] Day 5–6: `BPlusTree` insert/search/delete
- [ ] Day 7–10: Blocklist, similarity, `fptest`, fuzz, report
