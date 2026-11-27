# Comprehensive Guide to Graphs & PaperTrail Day 5 Bridge

---

## 1. What is a Graph? (The Core Mental Model)

In Computer Science, a **Graph** $G = (V, E)$ is a non-linear data structure that represents **relationships between things**.

A graph consists of two fundamental sets:
1. **$V$ (Vertices / Nodes):** The entities or objects (the "dots").
   * Count of vertices is written as $|V| = n$.
2. **$E$ (Edges / Links):** The connections or relationships between pairs of vertices (the "lines").
   * Count of edges is written as $|E| = m$.

---

## 2. Deconstructing the Lecture Slides

### Slide 1: Vertices Without Edges (Image 1)
```text
  v1         v2
                   v3
       v5
  v4          v6   v7
         v9
       v8
```
* **$V = \{v_1, v_2, v_3, v_4, v_5, v_6, v_7, v_8, v_9\}$**
* Here, $|V| = 9$.
* At this stage, $|E| = 0$. These are isolated entities with zero connections. In our project, this represents creating documents (`new file.txt`) before any links like `[[...]]` have been typed into them.

---

### Slide 2: Adding Undirected Edges (Image 2)
Five edges are drawn between the vertices:
$$E = \{\{v_1, v_2\}, \{v_3, v_5\}, \{v_4, v_8\}, \{v_4, v_9\}, \{v_6, v_9\}\}$$
Total edges: $|E| = 5$.

```text
  v1 ─────── v2
                   v3
                  ╱
       v5 ───────╯
  v4 ─────────── v9 ─── v6      v7 (Isolated!)
   │
   └──────── v8
```

#### Key Observations:
1. **Adjacency:** If an edge exists between $v_j$ and $v_k$:
   * $v_j$ is adjacent to $v_k$.
   * $v_k$ is adjacent to $v_j$.
2. **Degree of a Vertex:** The number of edges connected to it.
   * $\text{deg}(v_4) = 2$ (connected to $v_8$ and $v_9$).
   * $\text{deg}(v_9) = 2$ (connected to $v_4$ and $v_6$).
   * $\text{deg}(v_1) = 1$.
   * $\text{deg}(v_7) = 0$ $\to$ **Isolated Vertex** (has no connections to any other vertex).
   * In PaperTrail, an isolated vertex with no incoming links is called an **orphan**!

---

### Slide 3: Connected Cluster & Isolated Vertex Example (Image 3)

Given:
* **$V = \{A, B, C, D, E, F, G\}$** ($|V| = 7$)
* **$E = \{\{A,B\}, \{A,D\}, \{A,E\}, \{B,C\}, \{B,D\}, \{B,E\}, \{C,E\}, \{C,F\}, \{D,E\}\}$** ($|E| = 9$)

```text
       A ──────────── B
      ╱ │ ╲         ╱ │ ╲
     ╱  │  ╲       ╱  │  ╲
    ╱   │   ╲     ╱   │   C
   ╱    │    ╲   ╱    │  ╱ │
  D ────┼───── E      │ ╱  │
   ╲    │     ╱       │╱   │
    ────┴─────        E    F      G (Isolated!)
```

#### Degrees in this Graph:
* $\text{deg}(A) = 3$ (edges to $B, D, E$)
* $\text{deg}(B) = 4$ (edges to $A, C, D, E$)
* $\text{deg}(C) = 3$ (edges to $B, E, F$)
* $\text{deg}(D) = 3$ (edges to $A, B, E$)
* $\text{deg}(E) = 4$ (edges to $A, B, C, D$)
* $\text{deg}(F) = 1$ (edge to $C$)
* $\text{deg}(G) = 0$ $\to$ **$G$ is completely isolated.**

#### Handshaking Lemma (Fundamental Theorem of Graph Theory):
The sum of degrees of all vertices equals twice the number of edges:
$$\sum_{v \in V} \text{deg}(v) = 2 \times |E|$$
Let's verify:
$$3(A) + 4(B) + 3(C) + 3(D) + 4(E) + 1(F) + 0(G) = 18$$
$$2 \times 9 = 18 \quad \text{(Proven!)}$$

---

## 3. Undirected vs. Directed Graphs

| Concept | Undirected Graph (Slide Examples) | Directed Graph / Digraph (PaperTrail Day 5) |
| :--- | :--- | :--- |
| **Edge Notation** | Set: $\{u, v\}$ | Ordered pair: $(u, v)$ or $u \to v$ |
| **Direction** | Two-way street (Mutual) | One-way street (Arrow) |
| **Symmetry** | If $A$ connects to $B$, $B$ automatically connects to $A$. | $A$ linking to $B$ does **NOT** mean $B$ links to $A$. |
| **Degree Concept**| Single $\text{deg}(v)$ | **In-degree** (incoming arrows) and **Out-degree** (outgoing arrows) |
| **Real Example** | Facebook Friendship (both must agree) | Twitter / Instagram Follows (you can follow someone without them following you back) |

---

## 4. Real-World Applications

1. **Web Document Graph (1 Trillion Pages):**
   * **Vertex:** Webpage URL
   * **Edge:** Hyperlink ($\text{Page } A \to \text{Page } B$)
   * Google's PageRank algorithm runs directly on this graph!
2. **Social Networks (1.3 Billion Users):**
   * **Vertex:** User profile
   * **Edge:** Friendship / Follow connection
3. **Driving Maps (Google Maps / GPS):**
   * **Vertex:** Road intersections, cities, landmarks
   * **Edge:** Roads (with weights representing distance or travel time)
   * Shortest path algorithms (Dijkstra, A*) find the quickest route.
4. **Airline Flight Networks:**
   * **Vertex:** Airports
   * **Edge:** Direct flight routes

---

## 5. Direct Bridge to PaperTrail Day 5 (Section 5.8)

In Day 5, our PaperTrail application builds a **Directed Document Link Graph**:

```text
   [recipes.txt] ───────────────> [breakfast.txt]
         │                              │
         │                              │
         ▼                              ▼
   [shopping.txt] ──────────────> [market.txt]
```

### Mapping the Concepts:

| Graph Theory Term | PaperTrail Section 5.8 Meaning |
| :--- | :--- |
| **Vertex ($V$)** | Each live document in the system (identified by `FileID`). Max 50 vertices. |
| **Directed Edge ($u \to v$)** | Document $u$ contains text writing `[[v]]` (e.g. `[[recipes.txt]]`). |
| **Out-Degree / Outgoing List** | The list of documents that document $u$ links to. Used by `related <h>`. |
| **In-Degree / Incoming List** | The list of documents pointing **back** at document $u$. Called **`backlinks`**! |
| **Edge Count (Multi-edges)** | An edge is stored as `(targetFileId, count)` because a document can link to another multiple times (e.g., `[[recipes.txt]] and [[recipes.txt]]` has count 2). |
| **Isolated / Zero In-Degree** | Documents with 0 incoming links are **`orphans`**. |
| **Unresolved Edges** | Writing `[[ghost.txt]]` when `ghost.txt` doesn't exist yet creates an unresolved edge. Called **`broken`**! |
| **Breadth-First Search (BFS)**| Running `related <h>` uses a **Queue (`RingQueue`)** to visit all neighbors level-by-level up to $h$ hops away. |

---

## 6. How Graphs are Represented in Code

There are two classic ways to represent a graph in memory:

### Approach A: Adjacency Matrix
A 2D array `int matrix[V][V]`:
* `matrix[u][v] = 1` if edge exists, `0` otherwise.
* **Space:** $O(V^2)$ always.
* For sparse graphs ($E \ll V^2$), it wastes massive memory.

### Approach B: Adjacency List (Required for PaperTrail)
Each vertex maintains a dynamic list of its direct neighbors:
```cpp
class LinkVertex {
    DynamicArray<LinkEdge> outgoing; // Links to other docs
    DynamicArray<LinkEdge> incoming; // Backlinks from other docs
};
```
* **Space:** $O(V + E)$ — optimal memory usage.
* **Traversal:** $O(\text{neighbors})$ — only inspects actual existing links, zero wasted loops over empty matrix cells.
