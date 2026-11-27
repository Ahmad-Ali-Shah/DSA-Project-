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

## 2. Maximum Number of Edges Formula

In an **undirected simple graph** (no self-loops $\{v, v\}$, no parallel edges between the same two vertices):

$$|E| \le \binom{|V|}{2} = \frac{|V|(|V| - 1)}{2} = O(|V|^2)$$

### Why?
Every edge is formed by choosing an unordered pair of 2 distinct vertices from $|V|$ available vertices.
* For $|V| = 4$: $\frac{4 \times 3}{2} = 6$ max edges.
* For $|V| = 7$: $\frac{7 \times 6}{2} = 21$ max edges.
* For $|V| = 50$ (PaperTrail's document limit): $\frac{50 \times 49}{2} = 1,225$ max edges.

---

## 3. Degree of a Vertex & Neighbors

* **Adjacent / Neighbors:** Two vertices connected by an edge are adjacent.
* **Degree ($\text{deg}$):** The number of edges incident to a vertex (number of neighbors).

### Degree Example from Slides:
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

* $\text{deg}(A) = 3$ (Neighbors: $B, D, E$)
* $\text{deg}(B) = 4$ (Neighbors: $A, C, D, E$)
* $\text{deg}(C) = 3$ (Neighbors: $B, E, F$)
* $\text{deg}(D) = 3$ (Neighbors: $A, B, E$)
* $\text{deg}(E) = 4$ (Neighbors: $A, B, C, D$)
* $\text{deg}(F) = 1$ (Neighbor: $C$)
* $\text{deg}(G) = 0$ $\to$ **Isolated Vertex** (zero connections).

### Handshaking Lemma:
$$\sum_{v \in V} \text{deg}(v) = 2 \times |E|$$
Sum of degrees = $3 + 4 + 3 + 3 + 4 + 1 + 0 = 18 = 2 \times 9$.

---

## 4. Subgraphs

A **Subgraph** $G' = (V', E')$ of a graph $G = (V, E)$ consists of:
1. $V' \subseteq V$ (a subset of vertices).
2. $E' \subseteq E$ (a subset of edges that only connect vertices present in $V'$).
* **Property:** Every graph is a subgraph of itself ($V'=V, E'=E$).

---

## 5. Paths, Cycles, and Lengths

A **Path** is an ordered sequence of vertices $(v_0, v_1, \dots, v_k)$ where $\{v_{j-1}, v_j\} \in E$ for all $j=1 \dots k$.

### Length of an Unweighted Path:
$$\text{Path Length} = \text{Number of Edges} = (\text{Number of Vertices} - 1)$$

* **Standard Path (Slide 4):** $(A, B, E, C, F)$ $\to$ 4 edges $\to$ Length = 4.
* **Non-Simple Path (Slide 5):** $(A, B, E, C, B, D)$ $\to$ 5 edges $\to$ Length = 5 (visits $B$ twice).
* **Trivial Path (Slide 6):** $(A)$ $\to$ 0 edges $\to$ Length = 0.

### Path Classifications:
* **Simple Path:** No vertices are repeated (all visited vertices are unique).
* **Simple Cycle:** A path of length $\ge 2$ where the start and end vertex are the same, but no other vertex repeats (e.g. $A \to B \to E \to A$).
* **Loop (Self-loop):** An edge from a vertex to itself $\{v, v\}$.

---

## 6. Connectedness

* Two vertices $u, v$ are **connected** if there exists at least one path between them.
* A graph is **connected** if there exists a path between every pair of vertices.
* If not, the graph is **unconnected** and splits into multiple independent **Connected Components** (like isolated vertex $G$, or the red 3-vertex triangle in Slide 7).

---

## 7. Weighted Graphs & The Shortest Path Paradox

In a **Weighted Graph**, each edge has a numerical weight (distance, cost, time).
$$\text{Length of Path} = \sum \text{Edge Weights}$$

### Hexagon Example (Slides 8–11) — Finding the Shortest Path from $A$ to $G$:

```text
         A ───── 3.5 ───── B
        ╱ ╲               ╱ ╲
     1.2   5.1         1.3   2.1
      ╱     ╲         ╱       ╲
     C ──4.2── D ─── 0.2 ───── E
      ╲     ╱   ╲             ╱
     1.4   1.3   3.7         1.6
        ╲ ╱         ╲       ╱
         F ───── 4.5 ───── G
```

| Path | Vertices Visited | Number of Edges (Hops) | Total Path Weight |
| :--- | :--- | :--- | :--- |
| **Path 1 (Slide 9)** | $(A, D, G)$ | **2 hops** | $5.1 + 3.7 = \mathbf{8.8}$ |
| **Path 2 (Slide 10)**| $(A, C, F, G)$ | **3 hops** | $1.2 + 1.4 + 4.5 = \mathbf{7.1}$ |
| **Path 3 (Slide 11)**| $(A, C, F, D, E, G)$ | **5 hops** | $1.2 + 1.4 + 1.3 + 0.2 + 1.6 = \mathbf{5.7}$ |

### The Paradox:
* In an **unweighted graph**, Path 1 is shortest (only 2 edges).
* In a **weighted graph**, Path 3 is the **true shortest path (weight 5.7)** even though it takes **5 hops**!

---

## 8. The Direct Bridge to PaperTrail Day 5 (Section 5.8)

In PaperTrail, the link graph is a **Directed Unweighted Multigraph**:

```text
   [recipes.txt] ───────────────> [breakfast.txt]
         │                              │
         │                              │
         ▼                              ▼
   [shopping.txt] ──────────────> [market.txt]
```

1. **Vertices ($V$):** Every live document (identified by `FileID`). Max 50.
2. **Directed Edges ($u \to v$):** Document $u$ contains `[[v]]` (e.g. `[[breakfast.txt]]`).
3. **Incoming List (`backlinks`):** All documents pointing at current document ($u$).
4. **Outgoing List (`related <h>`):** BFS traversal up to $h$ hops using a **`RingQueue`**.
5. **Orphan:** Document with in-degree = 0 (no incoming links).
6. **Broken:** Edge pointing to a document that doesn't exist yet.
