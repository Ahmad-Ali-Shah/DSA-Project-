# Viva & Study Notes

## Why `unsigned long long` (`ULL`) Instead of `<cstdint>` (`uint64_t` / `uint32_t`)
- `unsigned long long` (`ULL`) is guaranteed by C++ to be at least 64 bits (equivalent to `uint64_t`).
- Because of that, we do not need `#include <cstdint>` for `uint64_t` or `uint32_t` and still get safe 64-bit unsigned arithmetic without overflow.
- Multiplying by `2654435761ULL` or `16777619ULL` stays inside 64-bit unsigned math, and `% 4294967296ULL` (or `& 0xFFFFFFFFULL`) produces the exact same `mod 2^32` result bit-for-bit as `uint32_t`.

## Computing `modValue` (`2^32`) and Automatic `unsigned long long` Promotion
- `unsigned long long modValue = static_cast<unsigned long long>(pow(2.0, 32.0));` (or pure-integer `1ULL << 32`).
- `pow(2.0, 32.0)` returns `double` (`4294967296.0`), which is exact because IEEE-754 `double` represents integers up to `2^53` with zero precision loss.
- Once cast to `unsigned long long`, C++ automatic arithmetic promotion upgrades any smaller integer operands in multiplications and modulo operations to 64-bit `unsigned long long` automatically, preventing 32-bit overflow.

## Why `static_cast<int>(text.length())` in Loops
- `text.length()` returns `size_t` (unsigned), while loop index `index` is a signed `int`.
- Comparing `int < size_t` directly triggers GCC's `-Wsign-compare` warning under `-Wall -Wextra` (Rubric Sr# 2 requires 0 compiler warnings).
- Casting `static_cast<int>(text.length())` makes both sides signed `int` so the build stays 100% warning-free.

## Why `hashSignedIntegerKey(int identifier)` Exists
- In PaperTrail, `HashMap<K, V>` is used with 3 key types:
  1. `string` (path table, exact sets)
  2. `unsigned long long` (`LineID` map, `FileID` maps)
  3. `int` (`CommitID` map in `CommitDag`, e.g., `c4` where `4` is an `int`)
- When hashing an `int` key like `4`, we need an `unsigned long long` to pass into `hashIntegerKey(...)`.
- `hashSignedIntegerKey(int identifier)` cleanly casts `int` → `unsigned long long` via `static_cast<unsigned long long>(identifier)` to avoid signed/unsigned warnings and reuse `hashIntegerKey` without duplicating the hash formula.

## `hashStringDjb2Odd` Step-by-Step Math & 64-Bit Memory Trace (`"hell"`)

Input bytes: `'h' = 104`, `'e' = 101`, `'l' = 108`, `'l' = 108`.

### Why `static_cast<unsigned char>` Matters (Sign-Extension Bug)
- A signed `char` with top bit `1` (e.g., byte `233` = `11101001`) is read as `-23`.
- Without `unsigned char`, widening `-23` to 64-bit `unsigned long long` fills all 56 upper bits with `1`:
  `[11111111 11111111 11111111 11111111] [11111111 11111111 11111111 11101001]` = `18,446,744,073,709,551,593` (corrupted!).
- With `static_cast<unsigned char>`, it zero-extends cleanly:
  `[00000000 00000000 00000000 00000000] [00000000 00000000 00000000 11101001]` = `233` (exact!).

### Step-by-Step Calculation on `"hell"`
1. **Start:** `hashValue = 5381`
   `[00000000 00000000 00000000 00000000] [00000000 00000000 00010101 00000101]`
2. **`index = 0` (`'h' = 104`):** `5381 * 33 + 104 = 177,677` (fits in 32 bits)
   `[00000000 00000000 00000000 00000000] [00000000 00000010 10110110 00001101]`
3. **`index = 1` (`'e' = 101`):** `177,677 * 33 + 101 = 5,863,442` (fits in 32 bits)
   `[00000000 00000000 00000000 00000000] [00000000 01011001 01111000 00010010]`
4. **`index = 2` (`'l' = 108`):** `5,863,442 * 33 + 108 = 193,493,694` (fits in 32 bits)
   `[00000000 00000000 00000000 00000000] [00001011 10001000 01111010 10111110]`
5. **`index = 3` (`'l' = 108`):** `193,493,694 * 33 + 108 = 6,385,292,010` (exceeds `2^32 = 4,294,967,296`!)
   - Before `& 0xFFFFFFFFULL`:
     `[00000000 00000000 00000000 00000001] [01111100 10010111 11010010 11101010]`
   - Mask `& 0xFFFFFFFFULL` (`2^32 - 1`):
     `[00000000 00000000 00000000 00000000] [11111111 11111111 11111111 11111111]`
   - After mask (`6,385,292,010 - 4,294,967,296 = 2,090,324,714` = `6,385,292,010 % 2^32`):
     `[00000000 00000000 00000000 00000000] [01111100 10010111 11010010 11101010]`
6. **Final `return hashValue | 1ULL;`:**
   - `2,090,324,714` ends in bit `0` (even); OR with `1ULL` sets ONLY the last bit to `1` → **`2,090,324,715`** (odd).
   - `[00000000 00000000 00000000 00000000] [01111100 10010111 11010010 11101011]`

## `BrokenLinkInfo` (`broken` — PDF §5.8 Page 19, §5.9 Page 20, Rubric Sr# 43)
```text
-> and similarly:

     chapter1.txt -> diagram.txt (embed)

     here

     chapter1.txt is source

     diagram.txt  is target

     and

     (embed) is basically type string

     therefore we need tto store that too

     which one is which for that broken link info is there
```
- Stores `sourceFileId` (FileID order), `sourceDisplay` (name if in same folder, else absolute path), `targetName`, and `typeStr` (`"(link)"` or `"(embed)"`).

## Why Both `const` and Non-`const` Getters Exist (with Real Code Examples)
In `LinkVertex`, we provide both overloads so callers can either **read** or **modify** the array without copying it:

- **Non-`const` getter (modify / update in place):**
  ```cpp
  // In Headers/graph/linkGraph.h (healing unresolved links):
  DynamicArray<UnresolvedLink> &unresolvedList = currentVertex.getUnresolvedLinks();
  unresolvedList.removeAt(innerIndex); // modifies the vertex's array directly
  ```
- **`const` getter (read-only inside `const` functions):**
  ```cpp
  // In Headers/core/invariantChecker.h (verifyAllInvariants(...) const):
  const DynamicArray<LinkEdge> &outgoing = linkVertices.get(index).getOutgoingEdges();
  // Compiler forbids calling a non-const getter on a const LinkVertex!
  ```
- Without the non-`const` getter → modifying edges/unresolved links won't compile.
- Without the `const` getter → read-only `const` functions (like `InvariantChecker`) won't compile.

## Cascading Reference-Count Freeing in Commit DAG (PDF §5.5 Page 14, Rubric Sr# 31)
- Implemented in `CommitDag::releaseCommitBranch(Commit *commitNode)` (`Headers/commit/commitDag.h`), triggered by `emptybin` (`RunnerLinker::executeEmptyBinCommand` -> `CommitHistory::releaseDocumentHistory`).
- Example (`recipes.txt` forked into `vegan.txt` at `c2`):
  ```text
  c1 (root, refCount = 1  <- child c2)
   |
  c2 (fork, refCount = 2  <- children c3 and c4)
   |\
   | c3 (refCount = 1  <- head of vegan.txt)
   |
  c4 (refCount = 1  <- head of recipes.txt)
  ```
  1. `rm recipes.txt` -> `emptybin`: `c4` drops `1 -> 0` (freed), cascades to `c2` which drops `2 -> 1` (stops — `c2` & `c1` stay alive for `vegan.txt`).
  2. `rm vegan.txt` -> `emptybin`: `c3` drops `1 -> 0` (freed) -> `c2` drops `1 -> 0` (freed) -> `c1` drops `1 -> 0` (freed). Zero leaks!

## Link Graph Vertex & Edge Representation (PDF §5.8 Page 19)
```text
here we consider each different document as one separate node (LinkVertex)
and the edge in between them is represented by LinkEdge (targetFileId, edgeCount)
```
- Because a document can link to the same target more than once (e.g., `Try [[recipes.txt]] or [[recipes.txt]]` -> `edgeCount = 2`), each edge stores `(other FileID, count)` instead of duplicate edges.
- Edges stay in the exact order they were first created; decrementing a link drops `edgeCount`, and when `edgeCount` reaches `0`, the edge is removed.

## `resolveTargetInTree` — `Headers/graph/linkGraph.h`
- **What it does:** Resolves a link/embed target string (`[[target]]` or `{{embed:target}}`) to its target `FileNode *` in `Tree1`, or returns `nullptr` if the target does not exist yet (which makes it an unresolved link/embed).
- **Constraints (PDF §3.2 Page 4 & §5.8 Page 19):**
  - Target must resolve to a **file** (`!node->isFolder()`), never a folder.
  - A target starting with `/` is resolved as an **absolute path** (`tree->resolve(target)` in O(1) expected via `pathTable`).
  - A target without `/` is resolved inside `sourceFolder` (**the folder containing the source document**, not necessarily the user's current `cd` folder).
  - If the file is missing or in the recycle bin, returns `nullptr` so it stays in the source's unresolved list until created/restored.
- **Examples (written inside `/food/menu.txt`, so `sourceFolder = /food`):**
  - `[[recipes.txt]]` → looks in `/food`, resolves to `/food/recipes.txt`.
  - `[[/university/notes.txt]]` → starts with `/`, resolves directly to `/university/notes.txt`.
  - `[[ghost.txt]]` → does not exist, returns `nullptr` (recorded as unresolved `menu.txt -> ghost.txt (link)`).

## `findNodeByFileId` — `Headers/graph/linkGraph.h` (and `Headers/graph/embedGraph.h`)
- **What it does:** Recursively searches the live Explorer N-ary tree (DFS pre-order starting from `node`, usually `tree->getRoot()`) to find and return the `FileNode *` whose `fileId` matches the given `fileId`, or `nullptr` if no live file has that ID.
- **How it works:**
  1. Base case: if `node == nullptr`, return `nullptr`.
  2. File check: if `!node->isFolder()`, cast to `FileNode *`; return `node` if `getFileId() == fileId`, else `nullptr`.
  3. Folder recursion: cast to `ExplorerNode *`, loop through all `children`, recurse on each child, and immediately return the first non-null match.
- **Constraints:**
  - Only searches **live** documents attached to `tree->getRoot()` (documents moved to the Recycle Bin are detached from the tree, so `findNodeByFileId` automatically ignores binned files!).
  - At most 50 live documents exist in PaperTrail (PDF §3.1), so traversal is bounded and fast.
- **Example:**
  - `LinkGraph` stores edges by `int fileId` (e.g., `F2`). When `backlinks` or `related` needs to print the filename/path of `F2`, it calls `findNodeByFileId(tree->getRoot(), 2)` → finds `/food/recipes.txt` → prints `recipes.txt` (or `/food/recipes.txt` if in another folder).

## `formatDocDisplay` — `Headers/graph/linkGraph.h` (and `Headers/graph/embedGraph.h`)
- **What it does:** Formats how a document is printed in graph query outputs (`backlinks`, `related`, `broken`, `orphans`).
- **How it works:**
  1. Null guard: if `targetNode == nullptr` or `tree == nullptr`, return `""`.
  2. Same-folder check: if `targetNode->getParent() == currentFolder`, return just `targetNode->getName()` (e.g., `"recipes.txt"`).
  3. Different folder: return `tree->absPath(targetNode)` (e.g., `"/university/notes.txt"`).
- **Constraint (PDF §5.8 Page 19 & Rubric Sr# 43):**
  - *"A document in the same folder as the current document is printed by name; any other by absolute path."*
- **Example (current folder is `/food`):**
  - `targetNode = /food/recipes.txt` → parent is `/food` → returns `"recipes.txt"`.
  - `targetNode = /university/notes.txt` → parent is `/university` ≠ `/food` → returns `"/university/notes.txt"`.

## `collectAllLiveFiles` — `Headers/graph/linkGraph.h` (Dry Run)
- **What it does:** Recursively traverses the live Explorer tree (DFS pre-order) and pushes every live `FileNode *` into `filesOut` (used by `broken` and `orphans` so they can sort live files by `FileID`).
- **Tree Example:**
  ```text
  / (root folder)
  ├── notes.txt (F1)
  ├── food/ (folder)
  │   ├── menu.txt (F2)
  │   └── sauces/ (folder)
  │       └── mint.txt (F3)
  └── todo.txt (F4)
  ```
- **Step-by-Step Dry Run:**
  1. Call on `/` → folder → loops children `[notes.txt, food/, todo.txt]`.
  2. `index = 0` → `notes.txt` (file) → **`filesOut.push(F1)`** → `filesOut = [F1]`.
  3. `index = 1` → `food/` (folder) → loops children `[menu.txt, sauces/]`:
     - `index = 0` → `menu.txt` (file) → **`filesOut.push(F2)`** → `filesOut = [F1, F2]`.
     - `index = 1` → `sauces/` (folder) → loops children `[mint.txt]`:
       - `index = 0` → `mint.txt` (file) → **`filesOut.push(F3)`** → `filesOut = [F1, F2, F3]`.
  4. `index = 2` → `todo.txt` (file) → **`filesOut.push(F4)`** → `filesOut = [F1, F2, F3, F4]`.
- **Constraint:** Binned files are detached from `/`, so they are never visited or pushed into `filesOut`.

## `isValidLinkSegment` & `isValidLinkTarget` — `Headers/graph/linkGraph.h` (PDF §3.2 Page 4)
- **Why both `"."` and `".."` are rejected:**
  - In `Headers/explorer/tree1.h` (`Tree1::resolve`), `"."` means current folder and `".."` means parent folder — neither is a valid document name.
  - Because `.` is an allowed character inside real filenames (like `notes.txt`), the character loop alone would wrongly accept `"."` and `".."`, so `if (segment == "." || segment == "..") return false;` explicitly rejects both.
  - Matches PDF §3.2 Page 4: `[[my notes]]` (space), `[[../x.txt]]` (`..`), and `[recipes.txt]` (single brackets) are plain text, ignored by `parseWikiLinks` (no error, no edge, no `broken` entry).
- **Fast early exit (`hasPotentialWikiLink`):** Before entering the scan loop in `parseWikiLinks`, checks `length >= 5` (shortest valid link is `[[a]]`) and `line.find("[[") != string::npos && line.find("]]") != string::npos`.

## `parseWikiLinks` Extra-Bracket Trace (`[[[a.txt]]]]]]`)
```text
index:  0   1   2   3   4   5   6   7   8   9  10  11  12  13
char:   [   [   [   a   .   t   x   t   ]   ]   ]   ]   ]   ]
        ^   ^---^   ^---------------^   ^---^   ^-----------^
      extra  [[          "a.txt"         ]]     extra ]]]]
     (plain)                                     (plain)
```
- `while (line[index + 2] == '[') index++;` slides `index` from `0` to `1` (innermost `[[`), leaving `line[0]` as plain text.
- Inner loop stops at the first `]]` (`closeIndex = 8`), extracts `"a.txt"`, validates with `isValidLinkTarget("a.txt")`, and pushes `"a.txt"`.
- `index = closeIndex + 2` jumps to `10`; the remaining `]]]]` have no `[[` and are skipped as plain text (document line text itself is untouched).

## `parseWikiLinks` Full Step-by-Step Dry Runs

### Dry Run 1: `"[[oopp[[l.txt]]]]"` (`length = 17`)
- Pre-check `hasPotentialWikiLink`: `length = 17 >= 5`, `find("[[") = 0`, `find("]]") = 13` -> `true`.
- Outer `index = 0` (`"[["`): `start = 2`. Inner scans `2:"oo"`, `3:"op"`, `4:"pp"`, `5:"p["`, `6:"[["` -> sets `nestedOpenIndex = 6`, `break;`.
- Outer sees `nestedOpenIndex != -1` -> jumps `index = 6`, `continue;` (`"[[oopp"` dropped as plain text).
- Outer `index = 6` (`"[["`): `start = 8`. Inner scans `8:"l."`, `9:".t"`, `10:"tx"`, `11:"xt"`, `12:"t]"`, `13:"]]"` -> sets `closeIndex = 13`, `break;`.
- Outer sees `closeIndex > start` (`13 > 8`) -> `target = substr(8, 5) = "l.txt"` -> `isValidLinkTarget("l.txt") = true` -> pushes `"l.txt"`, sets `index = 15`.
- Outer `15 + 3 < 17` is `false` -> stops (trailing `]]` ignored). Final: `["l.txt"]`.

### Dry Run 2: `"[[my notes]] [[../x.txt]] [[a.txt]]"` (`length = 35`)
- `index = 0`: extracts `"my notes"` -> `isValidLinkSegment` fails on `' '` -> skipped as plain text -> `index = 12`.
- `index = 12`: `' '` -> `index = 13`.
- `index = 13`: extracts `"../x.txt"` -> `isValidLinkSegment` fails on `'/'` -> skipped as plain text -> `index = 25`.
- `index = 25`: `' '` -> `index = 26`.
- `index = 26`: extracts `"a.txt"` -> `isValidLinkSegment` passes -> pushes `"a.txt"` -> `index = 35` -> loop exits. Final: `["a.txt"]`.


---

## LinkGraph Queries & Healing (`linkGraph.h`)

### 1. `healUnresolvedLinks(int newFileId, Tree1 *tree)`
- **When called:** Whenever a document is **created** (`new`), **forked** (`fork`), or **restored** (`restore`).
- **What it does (in 1 line):** Scans every other vertex's `unresolvedLinks` list; if an unresolved target now resolves to `newFileId`, removes it from `unresolvedLinks` and adds it as an **outgoing edge** on the source vertex and an **incoming edge** on `newFileId` (preserving its exact `count`).
- **Before → After example:**
  - Before (`notes.txt` F1 saved `[[ghost.txt]]` twice): `F1.unresolvedLinks = [("ghost.txt", 2)]`, `F1.outgoingEdges = []`.
  - Run `new ghost.txt` (F2) → `healUnresolvedLinks(2, tree)`:
  - After: `F1.unresolvedLinks = []`, `F1.outgoingEdges = [(F2, 2)]`, `F2.incomingEdges = [(F1, 2)]`.
- **3 Viva Gotchas:**
  1. **Why `sourceFolder`?** Relative links like `[[a.txt]]` must resolve relative to the source document's folder so a file created in a *different* folder does not falsely heal.
  2. **Why `innerIndex++` only in `else`?** `unresolvedList.removeAt(innerIndex)` shifts remaining entries left by 1, so the next entry is now at the same `innerIndex`.
  3. **Why `this->vertices.setData(...)`?** `vertices.get(...)` returns a copy by value, so writing back via `setData` is required to save changes.

### 2. `healSubtree(treeNode *node, Tree1 *tree)`
- **When called:** When a **folder** is restored from the recycle bin (`restore <n>`).
- **What it does:** Recursively walks every file inside the restored folder subtree (DFS) and calls `healUnresolvedLinks(fileId, tree)` on each file.

### 3. `getBacklinks(int currentFileId, treeNode *currentFolder, Tree1 *tree)`
- **Command:** `backlinks` — $O(\text{number of backlinks})$.
- Reads `currentVertex.getIncomingEdges()`, skips binned sources (`findNodeByFileId == nullptr`), and formats each live source with `formatDocDisplay` (file name if in `currentFolder`, else `/abs/path`).

### 4. `getRelated(int startFileId, int maxHops, treeNode *currentFolder, Tree1 *tree)`
- **Command:** `related <h>` — BFS over `outgoingEdges` up to `maxHops` using `queueType<BfsItem>` + `visited` array ($O(V + E)$).
- Prints `<dist>  <doc>` in BFS order; cycles are prevented by `visited`.

### 5. `getBrokenLinks(treeNode *currentFolder, Tree1 *tree)`
- **Command:** `broken` — collects all live (non-binned) files, sorts them ascending by `FileID`, and emits every entry in each file's `unresolvedLinks` as `<src> -> <target> (link)`.

### 6. `getOrphans(treeNode *currentFolder, Tree1 *tree)`
- **Command:** `orphans` — collects all live files sorted ascending by `FileID` and returns those with `incomingEdges.getCount() == 0` (embeds live in `EmbedGraph`, so embedded-only files still count as orphans).


---

## LinkGraph & Explorer Viva Quick Reference

### 1. `getRelated` BFS — Why `HashSet<int> visited`?
- **Why not `DynamicArray<int> visited`?** Scanning `visited` linearly per edge makes BFS $O(V \cdot E)$ instead of the required $O(V + E)$.
- **Why not `bool visited[51]`?** `FileID`s are **monotonic and never reused** (`F1..F50`, delete + `emptybin` → `F51..F100`), so indexing a fixed-size array by `FileID` would crash out-of-bounds.
- **Why `HashSet<int> visited` wins:** Direct $O(1)$ lookup by `targetFileId` for any ID (`F1` or `F99999`), true $O(V + E)$ BFS.
- **Real `-O2` benchmark:** At `V=50` (project max), `HashSet<int>` is **1.54× faster** than linear scan; at `V=500`, it is **13.3× faster**.
- **BFS key lines:**
  - `queue.addQueue(BfsItem(startFileId, 0))` → `0` is the starting **hop distance**.
  - `if (current.getDistance() >= maxHops) continue;` → stops expanding past `maxHops`.
  - `results.push(RelatedResult(nextDist, docDisplay))` → records reachable live doc + shortest hop distance.
  - `queue.addQueue(BfsItem(targetFileId, nextDist))` → enqueues neighbor to explore its outgoing links on the next hop level.

### 2. `getOrphans` — Exact Rule
- An orphan is a **live** document with **zero INCOMING `[[links]]`** (`in-degree == 0`), **even if it has outgoing links**.
- `{{embed:...}}` lives in `EmbedGraph` and does **not** count as an incoming link.

### 3. Explorer Node Classes & All Parameters
- **`treeNode` (Base):** `name`, `type` (`"folder"` / `"file"`), `parent`.
- **`ExplorerNode : public treeNode`:** adds `DynamicArray<treeNode *> children` stored in **creation order** (strictly required so `ls` `stableSort` ties stay in creation order!).
- **`FileNode : public treeNode`:** adds:
  - `fileId` — monotonic `F1, F2, ...` (never reused)
  - `starred` — `star`/`unstar`, `* ` prefix in `ls` (starred files always appear first)
  - `createdTick` — logical tick at creation
  - `lastModifiedTick` — tick of last `save` (or `createdTick` if never saved)
  - `lineCount` — current lines (cap 5,000)
  - `totalBytes` — sum of line lengths + 1 byte per line for newline (empty `""` = 1 byte)
- **`Tree1`:** `root`, `currentFolder`, `nextFileId`, `totalDocuments` (cap 50 including bin/forks), `HashMap<string, treeNode *> pathTable` ($O(1)$ expected path lookup).
- **`BinItem` (`RecycleBin`):** `assignedBinId` (never reused), `node` (detached `treeNode *`), `originalParent`, `originalPath`, `filesCount`.

### 4. `FileNode::getExtension()` — Why NO `break;`?
- Spec Section 3.2: extension is everything after the **LAST** dot (`archive.tar.gz` → `gz`).
- Looping forward (`0 → len-1`) without `break;` keeps overwriting `dotIndex` until it holds the last dot. Adding `break;` would stop at the first dot (`tar.gz` ❌).

### 5. `ExplorerNode::addChild` & `removeChild`
- **`addChild(child)`:** Two-way link — `children.push(child)` (downward, preserves creation order) + `child->setParent(this)` (upward). Works for both files and subfolders.
- **`removeChild(child)`:** Cuts both links (`children.removeAt(idx)` + `child->setParent(nullptr)`) **WITHOUT calling `delete child`** — because `rm` detaches the node and hands that exact node to `RecycleBin` so `restore` can re-attach it intact!

### 6. `freeNodeRecursive(treeNode *node)` — Why Post-Order?
- **Post-order (children first → parent last):** Recursively deletes every child first, then executes `delete node;` on the folder itself.
- Pre-order would free the folder before reading `folder->getChildren()` → **use-after-free crash**.


---

## `Tree1::pathTable` & Path Resolution (`tree1.h`)

### 1. Why `pathTable` Exists (PDF & Rubric Citations)
- **Project PDF §5.2 (Page 7) & §8 (Page 25):** *"A hash map from absolute path to node (the path table) makes `open` and link resolution $O(1)$ expected."*
- **Rubric (Pages 2 & 6):** Direct marks in both Code Rubric (Explorer row) and Report Rubric (Complexity row).

### 2. `resolve()` $O(1)$ Fast-Path (`canonicalPath` + `pathTable.get`)
- Runs when `path[0] == '/'` AND no `".."` AND no `"//"` (which also catches `"///"`).
- **`canonicalPath` (clean standard path):** Strips trailing `/` (except for root `"/"`) so `"/food/"` becomes `"/food"`, matching the exact key stored in `pathTable`.
- Calls `this->pathTable.get(canonicalPath, cachedNode)` — **$O(1)$ expected** hash lookup without walking down the N-ary tree!
- Paths with `".."`, `"//"`, `"///"`, relative paths, or missing paths safely fall through to the segment-by-segment tree walk.

### 3. `registerSubtreePaths` & `unregisterSubtreePaths` (Pre-Order vs. Post-Order)
- Both use **PRE-ORDER** traversal (N-ary tree: process `node` first → then `children[0], children[1], ...`):
  - `unregisterSubtreePaths(folder)` on `rm`: removes `"/food"`, then `"/food/recipes.txt"`, then `"/food/menu.txt"` from `pathTable`.
  - `registerSubtreePaths(folder)` on `restore`: inserts all those exact paths back into `pathTable`.
- **Viva Comparison:**
  - `freeNodeRecursive` **MUST** be **post-order** (children first, parent last) because `delete node` destroys the folder's memory.
  - `registerSubtreePaths` / `unregisterSubtreePaths` do **not** delete `node`, so **pre-order** is completely safe and keeps `pathTable` 100% in sync on `createNode`, `rm`, and `restore`.


---

## Document Layer: `linenode`, `Operation`, & `OperationApplier`

### 1. `linenode` (`lineNode.h`) — Visual Tree Example
A 3-line document (`notes.txt`):
```text
1 [alice] Buy milk.         (L1)
2 [bob]   Call mom.         (L2)
3 [carol] Read chapter 4.   (L3)
```

Stored as an **Order-Statistic AVL Tree** (in-order traversal = Line 1 → Line 2 → Line 3):
```text
                  ┌───────────────────────────┐
                  │  L2  | "Call mom." | bob  │  <-- root (Line 2)
                  │  height=2 | subtreeSize=3 │
                  └──────┬─────────────┬──────┘
                    left │             │ right
                         ▼             ▼
  ┌───────────────────────────┐   ┌─────────────────────────────────┐
  │ L1 | "Buy milk." | alice  │   │ L3 | "Read chapter 4." | carol  │
  │ height=1 | subtreeSize=1  │   │ height=1 | subtreeSize=1        │
  └───────────────────────────┘   └─────────────────────────────────┘
         (Line 1)                              (Line 3)
```

- **Line Data (3 fields):** `lineIdentifier` (permanent global `LineID`), `text` (0–200 chars), `author` (last author).
- **Tree Wiring (3 pointers):** `left` (lines above), `right` (lines below), `parent` (upward link for `rank(node)` in $O(\log N)$).
- **Fast Stats (2 ints):** `height` (AVL balance factor `height(left) - height(right)`), `subtreeSize` (`1 + size(left) + size(right)` for $O(\log N)$ `select(k)` and `rank(node)`).
- **Encapsulation:** No `friend` classes — all 8 fields are `private`, accessed via public getters/setters (`getLeft`/`setLeft`, `getRight`/`setRight`, `getParent`/`setParent`, `getHeight`/`setHeight`, `getSize`/`setSize`, `getId`, `getText`/`setText`, `getAuthor`/`setAuthor`).

### 2. `enum OperationType` & `Operation` (`operation.h`)
- **`InsertLine` (0):** `lineID`, `prevLineID` (`0` = top), `newText`, `newAuthor`
- **`EditLine` (1):** `lineID`, `oldText`, `newText`, `oldAuthor`, `newAuthor`
- **`DeleteLine` (2):** `lineID`, `prevLineID` (`0` = was top), `oldText`, `oldAuthor`
- Always stores **`LineID`s** (never line numbers) so `discard`, `view <commit>`, and 3-way `merge` work even when line numbers shift.

### 3. `OperationApplier` (`applyOperation.h`)
- Replays a single `Operation` onto an `AVLTree`:
  - `InsertLine`: `prevLineID == 0` → insert at pos `1`; else `rank(findByID(prevLineID)) + 1` (returns `false` if anchor missing).
  - `DeleteLine`: `deleteLine(rank(findByID(lineID)))` + `delete removed` (returns `false` if missing).
  - `EditLine`: updates `text` and `author` in-place via `setText`/`setAuthor` (returns `false` if missing).


---

## AVL `rotateleft` Two-Way Linking & `Operation` Edge Cases

### 1. Why AVL Uses Two-Way Linking (`left`/`right` + `parent`)
- **PDF §5.3.1 (Page 10) & §5.12 (Page 23):** Every `linenode` stores `left`, `right`, and `parent` pointers (verified by `check on` invariant checker).
- `parent` pointers allow **`rank(node)`** to walk upward from any `linenode *` (found via `lineIdMap`) to `root` in **$O(\log N)$** to get its 1-based line number.

### 2. `rotateleft(pivotNode)` — Before → After (3 Two-Way Links Rewired)
```text
      BEFORE                                    AFTER
    oldparent                                 oldparent
        │                                         │
        ▼                                         ▼
    pivotNode (P)                             targetNode (T)
     /       \                                 /          \
   ...    targetNode (T)                  pivotNode (P)   ...
           /         \                     /        \
   transferred (C)   ...                 ...    transferred (C)
```
1. **`T ↔ P`:** `targetNode->setLeft(pivotNode)` + `pivotNode->setParent(targetNode)`
2. **`P ↔ C`:** `pivotNode->setRight(transferredChild)` + `if (transferredChild) transferredChild->setParent(pivotNode)`
3. **`oldparent ↔ T`:** `targetNode->setParent(oldparent)` + `oldparent->setLeft/Right(targetNode)` (or `root = targetNode` if `oldparent == nullptr`)
4. **Bottom-up stats update:** `updateNode(pivotNode)` first (now child), then `updateNode(targetNode)` (now parent) so `height` and `subtreeSize` stay exact.

### 3. Key `Operation` Edge Cases (`operation.h`)
- **Top of document (`line 1`):** `prevLineID = 0` sentinel → inserts at `position = 1`.
- **Multiple edits + `discard`:** Reverse replay using `inverse()` restores both `oldText` AND `oldAuthor` step-by-step.
- **Line shifts on `merge`:** Always tracks by `LineID` (never line numbers), so `findByID(L2)` finds `L2` even after lines are inserted above it.
- **Missing anchor on `merge`:** If `prevLineID` was deleted on target, `mergeReplay` appends at end and prints `note: L<id> appended at the end because its anchor L<prev> no longer exists`.
- **Merge `EditLine` `oldText`:** Records the target working copy's text at replay time (not incoming commit's original `oldText`).


---

## Why In-Order & Why Order-Statistic AVL Insertion? (Viva Gold)

1. **Why IN-ORDER (`Left → Node → Right`)?**
   - In-order is the **ONLY** traversal **preserved by AVL rotations**!
   - When `rotateleft` or `rotateright` rebalances the tree, pre-order and post-order scramble, **but in-order stays 100% identical** — so your document's lines (`Line 1 → Line N`) never get reordered by rotations!
2. **Why `position`-based AVL insertion instead of Array or Linked List?**
   - **Array:** `select(k)` is $O(1)$, but `insert`/`delete` shifts up to 5,000 lines → **$O(N)$**.
   - **Linked List:** `insert`/`delete` is $O(1)$ at a node, but `select(k)` scans up to 5,000 nodes → **$O(N)$**.
   - **Order-Statistic AVL (`subtreeSize` + `position`):** Gives **$O(\log N)$ for ALL FOUR** (`insert`, `delete`, `select(k)`, `rank(node)`).

---

## 7-Line Order-Statistic AVL Insertion Dry Run (`L1` → `L7`)

### Step 3A: `add "Milk"`, `add "Eggs"`, `add "Flour"` — IMBALANCED (RR Case)
```text
    L1
      \
       L2
         \
          L3
```
| Node | Text | `left` | `right` | `parent` | `height` | `subtreeSize` | `bf` | Status |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| **`L1`** | `"Milk"` | `null` | `L2` | `null` | `3` | `3` | **`-2`** | IMBALANCED (`RR` → `rotateleft(L1)`) |
| **`L2`** | `"Eggs"` | `null` | `L3` | `L1` | `2` | `2` | `-1` | Right child `<= 0` |
| **`L3`** | `"Flour"` | `null` | `null` | `L2` | `1` | `1` | `0` | Balanced |

### Step 3B: After `rotateleft(L1)` — BALANCED
```text
       L2
      /  \
    L1    L3
```
| Node | Text | `left` | `right` | `parent` | `height` | `subtreeSize` | `bf` | Status |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| **`L2`** | `"Eggs"` | `L1` | `L3` | `null` | `2` | `3` | `0` | Balanced (`root = L2`) |
| **`L1`** | `"Milk"` | `null` | `null` | `L2` | `1` | `1` | `0` | Balanced |
| **`L3`** | `"Flour"` | `null` | `null` | `L2` | `1` | `1` | `0` | Balanced |

### Step 5A: After `add "Sugar"` (`L4`) & `insert 4 "Salt"` (`L5`) — IMBALANCED (RL Case)
```text
       L2
      /  \
    L1    L3
            \
             L4
            /
          L5
```
| Node | Text | `left` | `right` | `parent` | `height` | `subtreeSize` | `bf` | Status |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| **`L3`** | `"Flour"` | `null` | `L4` | `L2` | `3` | `3` | **`-2`** | IMBALANCED (`RL` → `rotateright(L4)` then `rotateleft(L3)`) |
| **`L4`** | `"Sugar"` | `L5` | `null` | `L3` | `2` | `2` | **`+1`** | Right child `> 0` |
| **`L5`** | `"Salt"` | `null` | `null` | `L4` | `1` | `1` | `0` | Balanced |

### Step 5C: After RL Double Rotation (`rotateright(L4)` → `rotateleft(L3)`) — BALANCED
```text
         L2
        /  \
      L1    L5
           /  \
         L3    L4
```
| Node | Text | `left` | `right` | `parent` | `height` | `subtreeSize` | `bf` | Status |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| **`L2`** | `"Eggs"` | `L1` | `L5` | `null` | `3` | `5` | `-1` | Balanced (`root = L2`) |
| **`L1`** | `"Milk"` | `null` | `null` | `L2` | `1` | `1` | `0` | Balanced |
| **`L5`** | `"Salt"` | `L3` | `L4` | `L2` | `2` | `3` | `0` | Balanced |
| **`L3`** | `"Flour"` | `null` | `null` | `L5` | `1` | `1` | `0` | Balanced |
| **`L4`** | `"Sugar"` | `null` | `null` | `L5` | `1` | `1` | `0` | Balanced |

### Step 7: After `insert 1 "Title"` (`L6`) & `insert 4 "Butter"` (`L7` at `L3->left`, leftmost of `L2->right`)
```text
           L2
         /    \
       L1      L5
      /       /  \
    L6      L3    L4
           /
         L7
```
| Node | Text | `left` | `right` | `parent` | `height` | `subtreeSize` | `bf` | Status |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| **`L2`** | `"Eggs"` | `L1` | `L5` | `null` | `4` | `7` | `-1` | Balanced (`root = L2`) |
| **`L1`** | `"Milk"` | `L6` | `null` | `L2` | `2` | `2` | `+1` | Balanced |
| **`L6`** | `"Title"` | `null` | `null` | `L1` | `1` | `1` | `0` | Balanced |
| **`L5`** | `"Salt"` | `L3` | `L4` | `L2` | `3` | `4` | `+1` | Balanced |
| **`L3`** | `"Flour"` | `L7` | `null` | `L5` | `2` | `2` | `+1` | Balanced |
| **`L7`** | `"Butter"` | `null` | `null` | `L3` | `1` | `1` | `0` | Balanced |
| **`L4`** | `"Sugar"` | `null` | `null` | `L5` | `1` | `1` | `0` | Balanced |

**Final In-Order Read:** `1: L6 ("Title") → 2: L1 ("Milk") → 3: L2 ("Eggs") → 4: L7 ("Butter") → 5: L3 ("Flour") → 6: L5 ("Salt") → 7: L4 ("Sugar")`


---

## `stageAdd`, `stageInsert`, `stageEdit`, & `authors` (`avl.h`)

### 1. Anchor Line (`prevLineID`)
- Literally means **"the line right above my new line"**.
  - Inserting at Line 3 → anchor is Line 2 (`getline(2)->getId()`).
  - Inserting at Line 1 → nothing above it → anchor is `0` (*top of document*).

### 2. `stageAdd` & `stageInsert` (4 Steps)
- **`stageAdd(text, author)`** computes `position = getSize(root) + 1` and calls `stageInsert(position, text, author)`.
- **`stageInsert(position, text, author)`:**
  1. **Validate limits:** `position` in `1..total+1`, `total < 5000`, `text.size() <= 200` (if any fails → `false`, changes nothing).
  2. **Build `Operation` receipt:** `type = InsertLine`, `lineID = globalNextLineId`, `newText`, `newAuthor`, and `prevLineID` (`0` if pos 1, else `getline(pos - 1)->getId()`).
  3. **Reserve + Insert:** `staging.prepareBack() = operation;` → calls `insert(position, text, author)` (adds node to AVL + `lineIdMap`, increments `globalNextLineId`). If `insert` fails → returns `false` without committing to `staging`.
  4. **Finalize:** `staging.commitBack();` bumps `staging` size by `1` and returns `true`.

### 3. `stageEdit` (1 Line)
- Saves a backup `EditLine` receipt (`oldText`, `oldAuthor`, `newText`, `newAuthor`) into `staging` **first** (so `discard` can undo it), then overwrites `pivotNode->setText` & `pivotNode->setAuthor` in-place.

### 4. `authors` & `countAuthors`
- Walks the AVL tree **in-order** (`Left → Node → Right`) into temporary `names[]` / `counts[]` arrays so authors print in exact **first-appearance order** with singular/plural (`1 line` vs `2 lines`), then frees both arrays via `delete[]`.


---

## AVL `verifyNodeInvariants` & `verifyInvariants` (`avl.h` — PDF §5.12)
For every `linenode` in the AVL tree, it checks:
- **Parent pointer:** `node->getParent()` points to its real parent (`nullptr` for `root`).
- **Hash map entry:** `lineIdMap.get(node->getId(), mappedNode)` succeeds and `mappedNode == node`.
- **Left & right subtrees:** Recursively passes all checks on both children.
- **Height:** `node->getHeight() == 1 + max(leftHeight, rightHeight)`.
- **AVL balance:** `leftHeight - rightHeight` is strictly `-1`, `0`, or `+1`.
- **Subtree size:** `node->getSize() == 1 + size(left) + size(right)`.
- **Exact map count (at the end):** Total visited nodes `== lineIdMap.getSize()` (no extra/ghost keys).


---

## `Tokenizer` (`tokenizer.h` — PDF §2 Page 3)

### 1. Exact Rule (PDF Page 3)
- A **token** is a maximal run of ASCII English letters (`A-Z`, `a-z`) and digits (`0-9`), **lowercased** (`character + 32`).
- **Everything else** (spaces, punctuation, `-`, `_`, `.`, `'`, `[`, `]`, `$`, non-ASCII bytes like `é`) is a **separator** and discarded.
- Repeats are **not** deduplicated here (e.g., `"go go"` → `["go", "go"]`).

### 2. Real-Time Dry Run on `"SPAM-free 5pm! [[notes.txt]]"`
- `charIndex = 0..3` (`SPAM`) → lowercased in-place to `spam`
- `charIndex = 4` (`-`, separator) → `4 > 0` → pushes `"spam"`, sets `tokenStart = 5`
- `charIndex = 5..8` (`free`) → `charIndex = 9` (`' '`) → pushes `"free"`, sets `tokenStart = 10`
- `charIndex = 10..12` (`5pm`, digits + letters = ONE token!) → `charIndex = 13` (`!`) → pushes `"5pm"`, sets `tokenStart = 14`
- `charIndex = 14..16` (`' '`, `[`, `[`) → separators (`charIndex == tokenStart`, nothing pushed), `tokenStart = 17`
- `charIndex = 17..21` (`notes`) → `charIndex = 22` (`.`) → pushes `"notes"`, `tokenStart = 23`
- `charIndex = 23..25` (`txt`) → `charIndex = 26` (`]`) → pushes `"txt"`, `tokenStart = 27`
- Final `if (inputLength > tokenStart)` catches any token that runs all the way to the end of the string (no trailing separator)!
- **Output:** `["spam", "free", "5pm", "notes", "txt"]`

### 3. Where `Tokenizer` Is Used (All 4 Places in PaperTrail)
1. **B+ Tree Index & `search`:** Breaks saved lines into words for postings (`applyIndexOps`).
2. **Commit Bloom Filters:** Adds each line's tokens into the commit's 4 KB Bloom filter.
3. **Blocklist Warnings:** Checks whole tokens on `add`, `insert`, `edit`, `merge` (`"SPAM-free"` → `"spam"` flagged; `"spammer"` → not flagged).
4. **Similarity Engine (`similar`):** Builds `w = 3` consecutive token shingles across the document (shingles can span two lines!).


### `Tokenizer::split` Character-by-Character Dry Run (`"Hi,  5pm"`, length = 8)
| `charIndex` | `character` | Action | `tokenStart` | `tokens` |
| :---: | :---: | :--- | :---: | :--- |
| `0` | `'H'` | Uppercase → `'h'` (`+ 32`) | `0` | `[]` |
| `1` | `'i'` | Lowercase → keep scanning | `0` | `[]` |
| `2` | `','` | Separator, `2 > 0` → push `"hi"` | `3` | `["hi"]` |
| `3` | `' '` | Separator, `3 > 3` false (skip empty) | `4` | `["hi"]` |
| `4` | `' '` | Separator, `4 > 4` false (skip empty) | `5` | `["hi"]` |
| `5..7` | `'5','p','m'` | Digit + letters → keep scanning | `5` | `["hi"]` |
| **After loop** | — | `8 > 5` true → push `"5pm"` | `5` | **`["hi", "5pm"]`** |

- **`+ 32`**: ASCII `'A'` (65) → `'a'` (97), no `<cctype>` needed.
- **`if (charIndex > tokenStart)`**: Prevents empty `""` tokens on consecutive separators (`", "`, `"[["`).
- **Final `if (inputLength > tokenStart)`**: Flushes the last token when the string doesn't end with a separator.


---

## `BloomFilter` & `CountingBloomFilter` (`bloomFilter.h`, `countingBloomFilter.h`)

### 1. Core Concept
- Space-efficient bit array of `m` bits (default `32,768` bits = **4 KB**, `k = 3`) answering membership in **$O(k)$**:
  - **`false` = 100% DEFINITELY NOT present** (zero false negatives — skip B+ tree / exact HashSet!).
  - **`true` = PROBABLY present** (small chance of false positive from bit collisions — verify in B+ tree / exact HashSet).
- **Double hashing (PDF §3.3):** `h1 = FNV-1a(token)`, `h2 = djb2(token) | 1ULL` (odd so never 0), `pos(i) = (h1 + i * h2) % m` in 64-bit arithmetic.
- **Bit packing:** `byteCount = (bitCount + 7) / 8`, byte = `pos / 8`, bit = `1 << (pos % 8)`.
- **`bitwiseOr(other)`:** Used on `merge` to combine both parents' commit filters without rescanning docs.
- **Theoretical false-positive rate (`fptest`):** `(1 - e^(-kn/m))^k`.

### 2. Why Normal Bloom Filters Cannot Delete → `CountingBloomFilter`
- Clearing a `1` bit back to `0` could break another word sharing that bit (causing an illegal **false negative**).
- **`CountingBloomFilter`** (`block`/`unblock`, default `m = 1024`, `k = 3`): uses **4-bit counters (`0..15`)** — `block` increments (saturating at `15`), `unblock` decrements (never decrements a saturated `15` counter so false negatives stay impossible!).

### 3. All 3 Uses in PaperTrail
1. **Commit Bloom Filters (`search <word>`):** `4 KB, k = 3` — skips docs without the word before touching B+ tree.
2. **Similarity Engine (`similar`):** `m = 10n, k = 7` — fast shingle containment estimate.
3. **Blocklist (`block`/`unblock`/`blocked`) & `fptest`:** Counting Bloom filter avoids exact HashSet lookups on clean tokens.


### `BloomFilter` Bit Math & Compiler Flags Cheat Sheet
- **Why `byteCount = (bitCount + 7) / 8`?** Integer `ceil(bitCount / 8)` (egg-carton rule: 8 bits/byte):
  - `8` bits → `1` byte (0 wasted), `32768` bits → `4096` bytes (exact 4 KB), `50` bits (in `similar`) → `7` bytes (56 slots, `% 50` never touches extra 6).
- **Setting bit `pos` (`bits[pos / 8] |= static_cast<unsigned char>(1 << (pos % 8))`):**
  - Example `pos = 13`: byte `13 / 8 = 1` (`bits[1]`), bit slot `13 % 8 = 5`, mask `1 << 5 = 00100000`, `|=` turns ONLY slot 5 ON without disturbing the other 7 bits.
- **Compiler flags (`-Wall -Wextra -Werror`):** `-Wall` (all standard warnings), `-Wextra` (extra strict warnings), `-Werror` (treat every warning as an error — guarantees **Rubric Sr# 2: zero warnings**).


### `BloomFilter`: `bool[32768]` vs `unsigned char[4096]` + `|=` vs `&`
- **Why `unsigned char[4096]`?** `bool[32768]` takes **32 KB** (1 byte per bool, wasting 7 bits/byte). `unsigned char[4096]` packs 8 bits/byte = exact **4 KB** (32,768 bits, PDF §5.7.2).
- **`insert` (`|=` turns 1 bit ON):** `bits[1]` (`00000010`) `|` `1 << 5` (`00100000`) = `00100010` (bit 13 ON, bit 9 kept).
- **`contains` (`&` tests 1 bit):**
  - Check bit 13 (`00100010 & 00100000` = `00100000` != `0`) → bit is ON, keep checking.
  - Check bit 10 (`00100010 & 00000100` = `00000000` == `0`) → bit is OFF, return `false` immediately!


---

## `HashNode`, `HashMap`, & `HashSet` (`hashNode.h`, `hashMap.h`, `hashSet.h`)

### 1. `HashNode<K, V>` (`hashNode.h`)
One singly linked-list node inside a `HashMap` bucket chain:
```text
┌───────────────┬───────────────────┬──────────┐
│   K  key      │     V  value      │  *next   │───► next HashNode (or nullptr)
└───────────────┴───────────────────┴──────────┘
```

### 2. `HashMap<K, V>` (`hashMap.h` — Separate Chaining, PDF §5.1 Page 7)
- **`HashNode<K, V> **buckets`**: dynamic array of linked-list head pointers (`new HashNode<K, V> *[bucketCount]`).
- **`bucketCount`** (starts at `8`), **`count`** (total entries).
- **Hashing:** integers use `(id * 2654435761) mod 2^32`; strings use **FNV-1a 32-bit**.
- **Collision handling:** appends new `HashNode` at the **END** of `buckets[index]`'s chain.
- **Rehash rule:** strictly `count / bucketCount > 0.75` (`count * 4 > bucketCount * 3`) → doubles `bucketCount` (`8 → 16 → ...`) and re-inserts every entry.

### 3. `HashSet<K>` (`hashSet.h` — Adapter Over `HashMap<K, bool>`)
- Wraps `HashMap<K, bool> map;` storing every key with dummy value `true` (directly matches PDF Page 7: *"reused as an exact set (shingles, blocked words, merge sets)"*).
- Gives **$O(1)$ expected** `insert(key)`, `contains(key)`, `remove(key)`, `getKeys(out)`, `getSize()`, `clear()` with **zero duplicated hash-table code** and automatic cleanup via `~HashMap()`.
- **Used in PaperTrail for:** `Blocklist::exactBlockedWords`, `SimilarityEngine` distinct `w=3` shingles, `LinkGraph::getRelated` BFS `visited`, `MergeReplay` `targetTouched` set, and `InvariantChecker` visited sets.


---

## `HashMap::rehash()` & `insert()` + `DynamicArray` Merge Sort

### 1. Why `bucketCount *= 2` in `HashMap::rehash()`?
- **Amortized $O(1)$ insert:** Doubling (`8 → 16 → 32 → ...`) makes rehashes exponentially rarer (`N/2 + N/4 + ... < N` → $O(N)$ total = **$O(1)$ amortized/insert**). Adding a constant (`+ 10`) would rehash $O(N)$ times → **$O(N^2)$**.
- **Load factor halved:** Immediately drops `count / bucketCount` from `> 0.75` to `~0.375`.
- **PDF §5.1 (Page 7):** Explicitly requires *"double the buckets and reinsert every entry"* when `size / buckets > 0.75` (`count * 4 > bucketCount * 3` in pure integer math).
- **`rehash()` relinks existing `HashNode`s in place:** Always saves `nextNode = current->next` **before** calling `appendNode(current)` (which zeroes `next`), then calls `delete[] oldBuckets` (frees only the old pointer array, NOT the nodes).
- **`insert()` upsert:** `V *existing = find(key); if (existing) { *existing = value; return false; }` updates the node's value directly via its memory address without creating a duplicate.

### 2. `DynamicArray` Stable Merge Sort (`dynamicArray.h`)
- **Complexity:** $O(N \log N)$ time, $O(N)$ auxiliary space (`leftArray` + `rightArray`, freed via `delete[]` after every merge).
- **Overflow-safe midpoint:** `mid = left + (right - left) / 2`.
- **Stability:** Uses `<=` (ascending) / `>=` (descending) in `pickLeft`, so equal keys always pick from `leftArray` first (preserving original creation order).

---

## B+ Tree Complete Viva Guide (`posting.h`, `bPlusNode.h`, `bTree.h`, `bPlusTree.h`)

### 1. B-Tree vs B+ Tree + PDF Citations (§5.7.1 Pages 17–18, Rubric Sr# 37, 38, 41, 57)
- **B-Tree:** Keys + data in both internal and leaf nodes; each key appears once; leaves NOT linked.
- **B+ Tree:** Internal nodes hold **routing signposts ONLY** (no data); **ALL keys + `Posting(FileID, LineID)` lists live in leaf nodes**; all leaves are linked via `next` so `search <prefix>*` is a fast $O(\log_m T + \text{postings})$ leaf range scan.
- **Order `m`:** `const int bPlusTreeOrder = 3;` (`global.h`).
- **Fill limits (`bTree.h` — exact integer ceiling math):**
  - `getMaxKeys()` = `m - 1` (`2` for `m = 3`)
  - `getMinLeafKeys()` = `m / 2` = $\lceil (m - 1)/2 \rceil$ (`1` for `m = 3`)
  - `getMinInternalKeys()` = `((m + 1) / 2) - 1` = $\lceil m/2 \rceil - 1$ (`1` for `m = 3`)
- **Overflow slots in `BPlusNode`:** `keys[m]`, `postings[m]`, `children[m + 1]` each have `+1` extra slot so overflow inserts cleanly in sorted order before splitting.
- **`splitLeaf` vs `splitInternal`:**
  - `splitLeaf`: **COPIES UP** `newRight->keys[0]` (key stays in right leaf because all data lives in leaves), relinks `newRight->next = node->next; node->next = newRight;`.
  - `splitInternal`: **MOVES UP** `node->keys[middleIndex]` (removed from both internal halves).
- **`findChildIndex` uses `>=` (NOT `>`):** Because `splitLeaf` copies up the **first key of the right leaf**, an exact match `key == keys[i]` belongs in `children[i + 1]`.
- **`insertSortedUnique`:** One step of Insertion Sort (`O(N)`) keeping each `DynamicArray<Posting>` strictly sorted by `FileID` then `LineID` (`Posting::operator<`) with zero duplicates (`Posting::operator==`).

### 2. Big 7-Key B+ Tree Dry Run (`m = 3`: insert `10, 20, 30, 40, 50, 60, 70`, search `40`, delete `50`)

1. **Insert `10, 20`:** `[L: 10 | 20]`
2. **Insert `30` (Leaf Split 1 — copy up `20`):**
```text
      [I: 20]
      /     \
  [L: 10]->[L: 20 | 30]
```
3. **Insert `40` (Leaf Split 2 — copy up `30`):**
```text
       [I: 20 | 30]
      /     |      \
  [L: 10]->[L: 20]->[L: 30 | 40]
```
4. **Insert `50` (Leaf Split 3 copy up `40` → Internal Root Split 1 MOVE up `30`):**
```text
             [I: 30]
            /       \
       [I: 20]     [I: 40]
       /     \     /     \
  [L: 10]->[L: 20]->[L: 30]->[L: 40 | 50]
```
5. **Insert `60` (Leaf Split 4 — copy up `50` into `[I: 40]`):**
```text
               [I: 30]
             /         \
        [I: 20]       [I: 40 | 50]
        /     \      /      |     \
   [L: 10]->[L: 20]->[L: 30]->[L: 40]->[L: 50 | 60]
```
6. **Insert `70` (Leaf Split 5 copy up `60` → Internal Split 2 MOVE up `50` into root `[I: 30]`):**
```text
                      [I: 30 | 50]
                   /       |        \
             [I: 20]    [I: 40]    [I: 60]
             /     \    /     \    /     \
        [L:10]->[L:20]->[L:30]->[L:40]->[L:50]->[L:60 | 70]
```
7. **`search(40)` (`findChildIndex` trace):**
   - Root `[I: 30 | 50]`: `40 >= 30` (1), `40 < 50` (stop) → `children[1]` (`[I: 40]`).
   - Internal `[I: 40]`: `40 >= 40` (1) → `children[1]` (`[L: 40]`) → found `40`!
8. **`delete(50)` (Borrow from right sibling `[L: 60 | 70]` + `refreshStaleSeparator`):**
   - `[L: 50]` empties → borrows `60` from `[L: 60 | 70]` → leaves become `[L: 60]->[L: 70]`, parent `[I: 60]` updates to `[I: 70]`, root `[I: 30 | 50]` updates stale `50` to **`[I: 30 | 60]`**:
```text
                      [I: 30 | 60]
                   /       |        \
             [I: 20]    [I: 40]    [I: 70]
             /     \    /     \    /     \
        [L:10]->[L:20]->[L:30]->[L:40]->[L:60]->[L:70]
```

### 3. System-Wide Coordination Map (PaperTrail)
- **Explorer (`Tree1` + `pathTable` HashMap):** Path → `FileNode` (`fileID`) in $O(1)$.
- **Document (`AVLTree` + `lineIdMap` HashMap + `undoStack`/`redoStack`):** `LineNode`s in order + $O(\log L)$ `select`/`rank`.
- **Version History (`CommitDAG` + `commitsById` HashMap + per-commit `BloomFilter`):** Commits, forks, merges, and $O(k)$ search pre-filtering.
- **Global Search (`BPlusTree<string, Posting>`):** `word` → sorted `(fileID, lineID)` postings in linked leaves.
- **Graphs & Utilities:** `LinkGraph` (`[[links]]`), `EmbedGraph` (`![[embeds]]`, DAG cycle check), `Blocklist` (`CountingBloomFilter`), `SimilarityEngine` (`MinHeap` / `PriorityQueue`), `RecycleBin`.


---

## `BPlusTree::splitLeaf` — Exact Line-by-Line Dry Run Table & ASCII Boxes (`m = 3`)

### Initial State
- `bPlusTreeOrder = 3`, `node (0x100)`: `keyCount = 3`, `keys = ["ant", "bat", "cat"]`, `postings = [p0, p1, p2]`, `next = 0x900`
- `newRight = nullptr`, `promotedKey = ""`

| Step | Line Executed | `leftCount` | `index` | `node->keyCount` | `node->postings` | `node->next` | `newRight->keyCount` | `newRight->keys` | `newRight->postings` | `newRight->next` | `promotedKey` |
| :---: | :--- | :---: | :---: | :---: | :--- | :---: | :---: | :--- | :--- | :---: | :---: |
| **0** | *(Initial State)* | — | — | `3` | `[p0, p1, p2]` | `0x900` | — | — | — | — | `""` |
| **1** | `int leftCount = bPlusTreeOrder / 2;` | **`1`** | — | `3` | `[p0, p1, p2]` | `0x900` | — | — | — | — | `""` |
| **2** | `newRight = new BPlusNode(true);` *(at `0x200`)* | `1` | — | `3` | `[p0, p1, p2]` | `0x900` | **`0`** | `[_, _, _]` | `[[], [], []]` | **`nullptr`** | `""` |
| **3** | `for`: `index = 1`; `1 < 3` is **true** | `1` | **`1`** | `3` | `[p0, p1, p2]` | `0x900` | `0` | `[_, _, _]` | `[[], [], []]` | `nullptr` | `""` |
| **4** | `newRight->keys[0] = node->keys[1];` | `1` | `1` | `3` | `[p0, p1, p2]` | `0x900` | `0` | **`["bat", _, _]`** | `[[], [], []]` | `nullptr` | `""` |
| **5** | `newRight->postings[0] = node->postings[1];` | `1` | `1` | `3` | `[p0, p1, p2]` | `0x900` | `0` | `["bat", _, _]` | **`[p1, [], []]`** | `nullptr` | `""` |
| **6** | `node->postings[1].clear();` | `1` | `1` | `3` | **`[p0, [], p2]`** | `0x900` | `0` | `["bat", _, _]` | `[p1, [], []]` | `nullptr` | `""` |
| **7** | `newRight->keyCount++;` | `1` | `1` | `3` | `[p0, [], p2]` | `0x900` | **`1`** | `["bat", _, _]` | `[p1, [], []]` | `nullptr` | `""` |
| **8** | `for`: `index++` (`2`); `2 < 3` is **true** | `1` | **`2`** | `3` | `[p0, [], p2]` | `0x900` | `1` | `["bat", _, _]` | `[p1, [], []]` | `nullptr` | `""` |
| **9** | `newRight->keys[1] = node->keys[2];` | `1` | `2` | `3` | `[p0, [], p2]` | `0x900` | `1` | **`["bat", "cat", _]`** | `[p1, [], []]` | `nullptr` | `""` |
| **10** | `newRight->postings[1] = node->postings[2];` | `1` | `2` | `3` | `[p0, [], p2]` | `0x900` | `1` | `["bat", "cat", _]` | **`[p1, p2, []]`** | `nullptr` | `""` |
| **11** | `node->postings[2].clear();` | `1` | `2` | `3` | **`[p0, [], []]`** | `0x900` | `1` | `["bat", "cat", _]` | `[p1, p2, []]` | `nullptr` | `""` |
| **12** | `newRight->keyCount++;` | `1` | `2` | `3` | `[p0, [], []]` | `0x900` | **`2`** | `["bat", "cat", _]` | `[p1, p2, []]` | `nullptr` | `""` |
| **13** | `for`: `index++` (`3`); `3 < 3` is **false** *(exit)* | `1` | **`3`** | `3` | `[p0, [], []]` | `0x900` | `2` | `["bat", "cat", _]` | `[p1, p2, []]` | `nullptr` | `""` |
| **14** | `node->keyCount = leftCount;` | `1` | — | **`1`** | `[p0, [], []]` | `0x900` | `2` | `["bat", "cat", _]` | `[p1, p2, []]` | `nullptr` | `""` |
| **15** | `newRight->next = node->next;` | `1` | — | `1` | `[p0, [], []]` | `0x900` | `2` | `["bat", "cat", _]` | `[p1, p2, []]` | **`0x900`** | `""` |
| **16** | `node->next = newRight;` | `1` | — | `1` | `[p0, [], []]` | **`0x200`** | `2` | `["bat", "cat", _]` | `[p1, p2, []]` | `0x900` | `""` |
| **17** | `promotedKey = newRight->keys[0];` | `1` | — | `1` | `[p0, [], []]` | `0x200` | `2` | `["bat", "cat", _]` | `[p1, p2, []]` | `0x900` | **`"bat"`** |

### ASCII Node Snapshots (Steps 0 → 2 → 7 → 12 → 17)
```text
Step 0 (Initial):
+-----------------------------------+
| node (0x100)       keyCount = 3   |
| keys:     [ "ant" | "bat" | "cat" ]|
| postings: [  p0   |  p1   |  p2   ]|
| next: 0x900 ----------------------+---> [ oldNext (0x900) ]
+-----------------------------------+

Step 2 (newRight created at 0x200):
+-----------------------------------+      +-----------------------------------+
| node (0x100)       keyCount = 3   |      | newRight (0x200)   keyCount = 0   |
| keys:     [ "ant" | "bat" | "cat" ]|      | keys:     [   _   |   _   |   _   ]|
| postings: [  p0   |  p1   |  p2   ]|      | postings: [  []   |  []   |  []   ]|
| next: 0x900                       |      | next: nullptr                     |
+-----------------------------------+      +-----------------------------------+

Steps 3-7 (Pass 1: index=1 moved "bat"+p1):
+-----------------------------------+      +-----------------------------------+
| node (0x100)       keyCount = 3   |      | newRight (0x200)   keyCount = 1   |
| keys:     [ "ant" | "bat" | "cat" ]|      | keys:     [ "bat" |   _   |   _   ]|
| postings: [  p0   |  []   |  p2   ]|      | postings: [  p1   |  []   |  []   ]|
| next: 0x900                       |      | next: nullptr                     |
+-----------------------------------+      +-----------------------------------+

Steps 8-12 (Pass 2: index=2 moved "cat"+p2):
+-----------------------------------+      +-----------------------------------+
| node (0x100)       keyCount = 3   |      | newRight (0x200)   keyCount = 2   |
| keys:     [ "ant" | "bat" | "cat" ]|      | keys:     [ "bat" | "cat" |   _   ]|
| postings: [  p0   |  []   |  []   ]|      | postings: [  p1   |  p2   |  []   ]|
| next: 0x900                       |      | next: nullptr                     |
+-----------------------------------+      +-----------------------------------+

Steps 14-17 (Final: keyCount=1, next relinked, promotedKey="bat"):
                       promotedKey = "bat"  (copied UP to parent)
                                 ^
                                 |
+------------------------+       |      +---------------------------------+
| node (0x100)           |       |      | newRight (0x200)                |
| keyCount = 1           |       |      | keyCount = 2                    |
| keys:     [ "ant" ]    |       +------| keys:     [ "bat" | "cat" ]     |
| postings: [  p0   ]    |              | postings: [  p1   |  p2   ]     |
| next: 0x200 -----------+------------->| next: 0x900 --------------------+---> [ oldNext (0x900) ]
+------------------------+              +---------------------------------+
```


---

## `SimilarityPair`, `MinHeap`, `AllocationTracker`, `main(argc, argv)`, & `stackType`

### 1. `SimilarityPair` (`similarityPair.h` — PDF §5.10 Page 20)
- One row of the `similar <k> [percent]` report: `firstFileID`, `secondFileID`, `score` (Bloom estimate = heap key), `exact` (HashSet containment), `visitNumber` (tie-breaker).

### 2. Bounded `MinHeap` (`minHeap.h` — PDF §5.1 Page 7 & §5.10 Page 20)
- Complete binary tree in `DynamicArray<SimilarityPair>`: parent `(i-1)/2`, left `2i+1`, right `2i+2`.
- **Why MIN-heap for top-`k` LARGEST?** `heap[0]` is the weakest of the top `k` → reject weaker pairs in $O(1)$, replace root + `heapifyDown(0)` in $O(\log k)$ → total $O(P^2 \log k)$.
- **`isSmaller(first, second)`:** Lower `score` is smaller; on equal scores, **higher `visitNumber` (visited later)** is smaller so `getDescending` lists ties in visit order!
- **`heapifyUp(index)`:** After `push`, swaps upward with `(index - 1) / 2` while smaller than parent.
- **`heapifyDown(index)`:** After replacing root or `removeMin`, picks the smaller of `leftChild`/`rightChild` and swaps downward until both children are `>=` parent (`smallestIndex == index` → `break`).
- **`swapNodes`:** Manual 3-line swap (no STL `std::swap`).

### 3. `stackType<Type>` (`stack.h` — Rubric Sr# 7)
- Built directly on `DynamicArray<Type> data;` (LIFO). Used by `EmbedGraph` DFS (`dfsStack`, `parentStack`), `CommitHistory`/`CommitDag` (`view` replay), and `MergeReplay` (`incomingStack`). Unused `priorityQueue.h` removed (49/49 headers active).

### 4. `allocationTracker.h` & `main(int argc, char *argv[])` (PDF §4 Page 5 & §5.12 Page 22)
- Global overrides for `operator new`, `new[]`, `delete` (1-arg + C++17 2-arg), `delete[]` (1-arg + 2-arg) count every heap allocation (`made`/`freed`), guarded by `#if !defined(__SANITIZE_ADDRESS__)` so ASan builds link cleanly.
- `main(int argc, char *argv[])`: `./papertrail script.txt` runs `dispatchLine("run " + argv[1])`; `./papertrail` runs interactive `runner.run()`. Extra `{ Runner runner; ... }` scope ensures all destructors run before `printGlobalAllocationReportAndCheckLeaks()` (`0 live` → exit `0`, leak → exit `1`).

### 5. `MinHeap::removeMin(pair)` Quick Reference
- **Why move `heap[last]` into `heap[0]` + `popBack()` instead of shifting?** Keeps the complete-binary-tree array shape intact in $O(1)$ before fixing order with `heapifyDown(0)` in $O(\log k)$.
- Trace on `[0.10, 0.40, 0.70, 0.90]`:
  1. `pair = heap[0]` (`0.10` saved for caller)
  2. `heap[0] = heap[3]` (`0.90` moved to root) → `popBack()` → `[0.90, 0.40, 0.70]`
  3. `heapifyDown(0)` swaps `0.90 ↔ 0.40` → **`[0.40, 0.90, 0.70]`**, returns `true`.


---

## Section 3 Proof Notes: Console, Input Checks & Output (Sr# 11–14)
- `unknownCommand` → `error: unknown command "unknownCommand"` (Sr# 11 unknown command).
- `new`, `new a b`, `mkdir`, `cd a b` → `error: usage: <syntax>` (Sr# 11 missing & extra args).
- `new notes@home.txt` → `error: invalid name "notes@home.txt"` (Sr# 12 invalid name).
- `new notes.txt` twice → `error: notes.txt already exists in /` (Sr# 12 & 13 duplicate name).
- `as bob-1 add "Hi."` → `error: invalid author "bob-1"` (Sr# 12 author validation).
- `as alice add unquoted` → `error: text must be inside double quotes` (Sr# 12 quote check).
- `as alice add "She said \"hi\"."` → stores `She said "hi".` (Sr# 12 `\"` escape).
- `cd ..` at root → `error: already at the root` (Sr# 12 & 13 path check).
- Script mode (`./papertrail sec03_script_test.txt`): skips blank & `#` lines with no tick/echo, continues after failed commands, advances `now()` once per command (including failed ones), and prints `allocations: ... made, ... freed, 0 live` at the end (Sr# 14).
