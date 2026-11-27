# Day 2 Core Architecture & Navigation Notes

---

## 1. How This Tree Physically Lives in RAM

```text
                         [ root / ] (Address: 0x1000)
                         /        \
       [ university ] (0x2000)     [ temp ] (0x6000)
          /             \
 [ notes.txt ] (0x3000)  [ assignments ] (0x4000)  <-- Suppose you are standing here!
                             |
                         [ hw.txt ] (0x5000)
```

- In your computer's RAM, these are not text strings or folders on a hard disk.
- They are **heap-allocated C++ objects linked by two-way pointers**:

```text
        0x1000 [ root / ]
        parent: nullptr
        children: [ 0x2000, 0x6000 ]
             ^                 ^
             | parent          | parent
             |                 |
     0x2000 [ university ]    0x6000 [ temp ]
     parent: 0x1000           parent: 0x1000
     children: [ 0x3000, 0x4000 ]
          ^                 ^
          | parent          | parent
          |                 |
  0x3000 [ notes.txt ]    0x4000 [ assignments ] (THIS IS currentFolder)
  parent: 0x2000          parent: 0x2000
  (FileNode, no children) children: [ 0x5000 ]
                               ^
                               | parent
                               |
                       0x5000 [ hw.txt ]
                       parent: 0x4000
```

### Notice the Two Directional Highways:
1. **Downward Highway**:
   - Each folder node has a `children` dynamic array containing memory addresses of its items (`0x2000`, `0x4000`, etc.).
2. **Upward Highway**:
   - Every child has a single `parent` pointer pointing directly back up to its container (`0x2000 -> 0x1000`).

---

## 2. Why Does `resolve` Need Two Starting Points?

### Scenario A: Absolute Path (`path[0] == '/'`)
> *"Go to Pakistan, then Punjab, then Lahore, then Canal Road."*

#### Properties:
1. It starts with `/`.
2. It does not matter where you are standing right now. Whether you are in `assignments` (0x4000), `temp` (0x6000), or at `root` (0x1000), you always teleport to `root` (0x1000) first.
3. Path: `"/university/assignments/hw.txt"`
   - Starting pointer: `current = this->root;`

### Scenario B: Relative Path (`path[0] != '/'`)
> *"Take the next left, then go up two doors."*

#### Properties:
1. It does not start with `/`.
2. It only makes sense relative to your current location (`this->currentFolder`).
3. If you are standing inside `assignments` (0x4000) and type `"hw.txt"`, you don't start from root. You start from `assignments`.
   - Starting pointer: `current = this->currentFolder;`

---

## 3. The 3 Navigation Moves (Walking the Pointers)

Once the starting pointer `current` is chosen, `resolve` executes three possible physical moves for each segment:

```text
                           [ Parent Node ]
                                   ▲
                                   │  .. (Follow parent pointer)
                                   │
                           [ current Node ]
                                   │
                                   │  "childName" (Scan children array)
                                   ▼
                            [ Child Node ]
```

### Move 1: Downward Step (Child Search)
- **Trigger**: A regular name like `"assignments"`, `"notes.txt"`, or `"hw.txt"`.
- **Action**:
  - We check if `current` is a folder.
  - *(If `current` is `notes.txt`, it's a file—it has no children, so we instantly abort with `nullptr`).*
  - We look inside `current->children`.
  - If found, `current` becomes the child's address:
    $$\text{current} = 0\text{x}4000$$

### Move 2: Upward Step (`..`)
- **Trigger**: Segment is `".."`
- **Action**:
  - We read `current->getParent()`.
  - We climb up the tree:
    $$\text{current} \leftarrow \text{current}\to\text{parent}$$
  - **Safety Shield**:
    - What if you are at root (`0x1000`) where `parent == nullptr`?
    - You cannot climb higher than root!
    - So it stays at root.

### Move 3: Zero Step (`.`)
- **Trigger**: Segment is `"."`
- **Action**:
  - `.` means "the current directory".
  - We do nothing (`continue`).
  - `current` stays pointing to the exact same node.

---

## 4. Tracing Concrete Paths on the Diagram

Suppose your prompt is standing in `[ assignments ]` (`this->currentFolder = 0x4000`).

### Case 1: You type `"hw.txt"` (Relative Descend)
- `path[0] != '/'` $\implies$ Start at `current = 0x4000` (`assignments`).
- Segment: `"hw.txt"`.
- Check: Is `assignments` a folder? **Yes**.
- Search `assignments->children` for `"hw.txt"`.
- Found at `0x5000`!
- `current = 0x5000`.
- Return `0x5000` (`hw.txt`).

### Case 2: You type `"../notes.txt"` (Climb and Cross to Sibling)
You want to access `notes.txt`, which is in the parent folder `university`:
- It is a two-step process:
  1. Go up
  2. Go down

```text
              [ university ] (0x2000)
                 ▲        \
       (Step 1: ..)        \ (Step 2: "notes.txt")
                 │          ▼
          [ assignments ]  [ notes.txt ] (0x3000)
```

- `path[0] != '/'` $\implies$ Start at `current = 0x4000` (`assignments`).
- **Segment 1**: `".."`:
  - Climb up: `current = current->getParent()` $\implies$ `current = 0x2000` (`university`).
- **Segment 2**: `"notes.txt"`:
  - Check: Is `university` a folder? **Yes**.
  - Search `university->children` for `"notes.txt"`.
  - Found at `0x3000`!
  - `current = 0x3000`.
  - Return `0x3000` (`notes.txt`).

### Case 3: You type `"/temp"` (Teleporting from Deep in the Tree)
Even though you are in `assignments` (depth 2):
- `path[0] == '/'` $\implies$ Teleport straight to `root` (`0x1000`).
- **Segment 1**: `"temp"`.
- Search `root->children` for `"temp"`.
- Found at `0x6000`!
- Return `0x6000` (`temp`).

### Case 4: You type `"hw.txt/subfolder"` (Illegal Traversal)
- Start at `assignments` (`0x4000`).
- **Segment 1**: `"hw.txt"` $\implies$ advances `current = 0x5000` (`FileNode`).
- **Segment 2**: `"subfolder"`.
- Check: Is `current` a folder?
- `0x5000` is a `FileNode`! `isFolder()` returns `false`.
- It hits:
  ```cpp
  if (!current->isFolder()) {
      return nullptr; // A file cannot contain children!
  }
  ```
- Immediately returns `nullptr`. No segmentation fault, no bad cast.

---

## 5. Absolute Path (`absPath`)

- `absPath` does the **reverse of navigation**.
- Given any pointer to a node anywhere in the tree (`node`), it finds the node's canonical absolute path (e.g. `/university/assignments/hw.txt`).
- This is what commands like **`pwd`** (Print Working Directory) use to print your current location.

### Why Climb Up? (The Parent-Pointer Trick)
In an N-ary tree, a folder can have many children, so finding a node from top-down requires searching.  
However, **every single node has exactly one parent**.

Therefore, the fastest way to get the full path is to **climb straight UP to the root**:

```text
      [ root ] (parent == nullptr)       <-- 3. STOP here!
         ▲
         │ parent
      [ university ]                     <-- 2. collect "university"
         ▲
         │ parent
      [ assignments ]                    <-- 1. collect "assignments"
         ▲
         │ parent
      [ hw.txt ] (target node)           <-- 0. START here! collect "hw.txt"
```

Because we climb from bottom to top, the names are collected in reverse order:
$$\text{Collected: } [\text{"hw.txt"},\; \text{"assignments"},\; \text{"university"}]$$

To print the path correctly, we simply read them backwards:
$$\text{"/"} + \text{"university"} + \text{"/"} + \text{"assignments"} + \text{"/"} + \text{"hw.txt"}$$
$$\implies \mathbf{"/university/assignments/hw.txt"}$$

---

## 6. Breadcrumb Prompt Rules ($W = 40$)

In the PaperTrail shell, every time you type a command, the prompt displays your current location as a breadcrumb trail (separated by ` > `):

```text
root > 
root > university > assignments > draft.txt
```

### The $W = 40$ Rule (Rubric Feature 17 & Section 5.2.2)

1. **Rule 1 (Full Fit)**:
   - If the entire breadcrumb string is $\le 40$ characters, display it in full.

2. **Rule 2 (Truncation Window)**:
   - If it exceeds 40 characters, shorten it using the prefix:
     ```text
     "root > ... > "
     ```
   - and attach as many trailing segments as possible that fit within the 40-character limit.

3. **Rule 3 (The Last Segment Guarantee)**:
   - The last segment must always be shown, even if `"root > ... > "` + last segment exceeds 40 characters.
