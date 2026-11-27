# M-ary Tree Architecture & Pointer Links (PaperTrail Day 2)

## 1. Overview
The PaperTrail document explorer filesystem is structured as an **M-ary (N-ary) Tree** where any folder can dynamically branch into $M$ children while preserving their strict **creation order** via `DynamicArray<treeNode*>`.

Every node maintains **bidirectional links**:
- **Downward Link**: `ExplorerNode::children` dynamic array of pointers (`treeNode*`).
- **Upward Link**: `treeNode::parent` pointer (`treeNode*`), terminating at `root->parent == nullptr`.

---

## 2. Structural Hierarchy

```mermaid
graph TD
    Root["0x1000: root ('/')<br/>parent: nullptr<br/>type: 'folder'"]
    Uni["0x2000: university ('university')<br/>parent: 0x1000<br/>type: 'folder'"]
    Food["0x5000: food ('food')<br/>parent: 0x1000<br/>type: 'folder'"]
    Assign["0x3000: assignments ('assignments')<br/>parent: 0x2000<br/>type: 'folder'"]
    AssignFile["0x4000: assign.txt<br/>parent: 0x3000<br/>fileId: 1 (F1)<br/>ext: 'txt'"]
    NotesFile["0x6000: notes.txt<br/>parent: 0x3000<br/>fileId: 2 (F2)<br/>ext: 'txt'"]

    Root -->|children[0]| Uni
    Root -->|children[1]| Food
    Uni -->|children[0]| Assign
    Assign -->|children[0] (created first)| AssignFile
    Assign -->|children[1] (created second)| NotesFile

    AssignFile -.->|parent| Assign
    NotesFile -.->|parent| Assign
    Assign -.->|parent| Uni
    Uni -.->|parent| Root
    Food -.->|parent| Root
```

---

## 3. Physical Node Memory Map

### A. Root Directory (`0x1000`)
```
[0x1000] ExplorerNode: "/"
  ├── name:               "/"
  ├── type:               "folder"
  ├── parent:             nullptr
  └── children:           [ 0x2000, 0x5000 ]  (DynamicArray count = 2)
```

### B. First-Level Folders (`0x2000`, `0x5000`)
```
[0x2000] ExplorerNode: "university"
  ├── name:               "university"
  ├── type:               "folder"
  ├── parent:             0x1000  (points up to root)
  └── children:           [ 0x3000 ]  (DynamicArray count = 1)

[0x5000] ExplorerNode: "food"
  ├── name:               "food"
  ├── type:               "folder"
  ├── parent:             0x1000  (points up to root)
  └── children:           [ empty ]  (count = 0)
```

### C. Nested Directory (`0x3000`)
```
[0x3000] ExplorerNode: "assignments"
  ├── name:               "assignments"
  ├── type:               "folder"
  ├── parent:             0x2000  (points up to university)
  └── children:           [ 0x4000, 0x6000 ]  (DynamicArray count = 2, creation order)
```

### D. File Leaf Nodes (`0x4000`, `0x6000`)
```
[0x4000] FileNode: "assign.txt"
  ├── name:               "assign.txt"
  ├── type:               "file"
  ├── parent:             0x3000  (points up to assignments)
  ├── fileId:             1  (F1)
  ├── createdTick:        10
  ├── lastModifiedTick:   10
  ├── starred:            false
  └── children:           NONE (Leaf node)

[0x6000] FileNode: "notes.txt"
  ├── name:               "notes.txt"
  ├── type:               "file"
  ├── parent:             0x3000  (points up to assignments)
  ├── fileId:             2  (F2)
  ├── createdTick:        11
  ├── lastModifiedTick:   11
  ├── starred:            false
  └── children:           NONE (Leaf node)
```

---

## 4. Key Traversal Mechanisms Enabled by Links

1. **Downward Navigation (`resolve(path)`):**
   - Given `/university/assignments/notes.txt`:
     - Starts at `root` (`0x1000`).
     - Scans `children` for `"university"` $\rightarrow$ reaches `0x2000`.
     - Scans `children` for `"assignments"` $\rightarrow$ reaches `0x3000`.
     - Scans `children` for `"notes.txt"` $\rightarrow$ reaches `0x6000`.

2. **Upward Navigation (`absPath` & Breadcrumb):**
   - From any node (e.g. `0x4000`), follows `parent` pointers until `nullptr`:
     `0x4000 ("assign.txt")` $\rightarrow$ `0x3000 ("assignments")` $\rightarrow$ `0x2000 ("university")` $\rightarrow$ `0x1000 ("/")`.
   - Assembled path: `"/university/assignments/assign.txt"`.

3. **Subtree Deletion & Safety:**
   - Deleting a folder recursively frees all children in its subtree.
   - If `currentFolder` is inside that subtree, `isAncestorOrSame()` detects it and relocates `currentFolder` to the surviving parent folder, preventing dangling pointers.
