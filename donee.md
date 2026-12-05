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
