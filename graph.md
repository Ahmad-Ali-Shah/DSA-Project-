# Graph Theory Mastery & PaperTrail Day 5 Architecture Guide

---

## 1. What is a Graph? (The Core Mental Model)

In Computer Science, a **Graph** $G = (V, E)$ is a **non-linear** data structure that represents **relationships between things**.

A graph consists of two fundamental sets:
1. **$V$ (Vertices / Nodes):** The entities or objects (the "dots").
   * Count of vertices is written as $|V| = n$.
2. **$E$ (Edges / Links):** The connections or relationships between pairs of vertices (the "lines").
   * Count of edges is written as $|E| = m$.

### Real-World Applications:
* **Web Document Graph:** Vertices = Webpages (1+ trillion), Edges = Hyperlinks ($u \to v$). (Directly models PaperTrail!).
* **Social Networks:** Vertices = Users (1.3+ billion), Edges = Friendships (undirected) or Follows (directed).
* **Driving Maps (GPS):** Vertices = Intersections / Destinations, Edges = Roads (weighted by distance/time).
* **Airline Traffic:** Vertices = Airports, Edges = Direct flight routes.
* **Computer Networks:** Vertices = Routers / Servers, Edges = Physical / wireless data links.

---

## 2. Deconstructing Slide Examples

### Slide 1: Vertices Without Edges
```text
  v1         v2
                   v3
       v5
  v4          v6   v7
         v9
       v8
```
* **$V = \{v_1, v_2, v_3, v_4, v_5, v_6, v_7, v_8, v_9\}$, $|V| = 9$**.
* **$|E| = 0$**: Zero connections. In PaperTrail, this corresponds to creating fresh files (`new file.txt`) before any `[[...]]` links have been typed into them.

---

### Slide 2: Adding Undirected Edges ($|E| = 5$)
```text
  v1 ─────── v2
                   v3
                  ╱
       v5 ───────╯
  v4 ─────────── v9 ─── v6      v7 (Isolated!)
   │
   └──────── v8
```
* $E = \{\{v_1, v_2\}, \{v_3, v_5\}, \{v_4, v_8\}, \{v_4, v_9\}, \{v_6, v_9\}\}$.
* **Adjacency:** If an edge exists between $v_j$ and $v_k$, then $v_j$ is adjacent to $v_k$ and $v_k$ is adjacent to $v_j$.
* **Degrees:**
  * $\text{deg}(v_4) = 2$, $\text{deg}(v_9) = 2$
  * $\text{deg}(v_8) = 1$, $\text{deg}(v_5) = \text{deg}(v_3) = \text{deg}(v_1) = \text{deg}(v_2) = 1$
  * $\text{deg}(v_7) = 0$ $\to$ **Isolated Vertex** (no connections).

---

### Slide 3: Connected Cluster & Isolated Vertex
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
* $V = \{A, B, C, D, E, F, G\}$ ($|V| = 7$).
* $E = \{\{A,B\}, \{A,D\}, \{A,E\}, \{B,C\}, \{B,D\}, \{B,E\}, \{C,E\}, \{C,F\}, \{D,E\}\}$ ($|E| = 9$).

#### Degrees & Neighbors:
1. $\text{deg}(A) = 3$ $\to$ Neighbors: $\{B, D, E\}$
2. $\text{deg}(B) = 4$ $\to$ Neighbors: $\{A, C, D, E\}$ (Highest degree)
3. $\text{deg}(C) = 3$ $\to$ Neighbors: $\{B, E, F\}$
4. $\text{deg}(D) = 3$ $\to$ Neighbors: $\{A, B, E\}$
5. $\text{deg}(E) = 4$ $\to$ Neighbors: $\{A, B, C, D\}$ (Highest degree)
6. $\text{deg}(F) = 1$ $\to$ Neighbor: $\{C\}$ (Lowest connected degree)
7. $\text{deg}(G) = 0$ $\to$ Neighbors: $\{\}$ (Isolated vertex)

#### Handshaking Lemma (Fundamental Theorem of Graph Theory):
The sum of degrees of all vertices equals twice the number of edges:
$$\sum_{v \in V} \text{deg}(v) = 2 \times |E|$$
$$\text{deg}(A) + \text{deg}(B) + \text{deg}(C) + \text{deg}(D) + \text{deg}(E) + \text{deg}(F) + \text{deg}(G) = 3 + 4 + 3 + 3 + 4 + 1 + 0 = 18$$
$$2 \times 9 = 18 \quad \text{(Proven!)}$$

---

## 3. Undirected vs. Directed Graphs

| Concept | Undirected Graph | Directed Graph (Digraph) |
| :--- | :--- | :--- |
| **Edge Notation** | Unordered pair: $\{u, v\}$ | Ordered pair: $(u, v)$ or $u \to v$ |
| **Direction** | Two-way connection (Mutual) | One-way connection (Arrow) |
| **Symmetry** | If $A$ connects to $B$, $B$ automatically connects to $A$. | $A$ linking to $B$ does **NOT** mean $B$ links to $A$. |
| **Degree Concept** | Single degree: $\text{deg}(v)$ | **In-degree** (incoming) & **Out-degree** (outgoing) |
| **Real Example** | Facebook Friendship (both must accept) | Twitter / Instagram Follows, Web Hyperlinks |

---

## 4. Maximum Number of Edges in an Undirected Graph

In an **undirected simple graph** (no self-loops $\{v, v\}$, no parallel edges between the same two vertices):

$$|E| \le \binom{|V|}{2} = \frac{|V|(|V| - 1)}{2} = O(|V|^2)$$

### Why?
Every edge is formed by selecting an unordered pair of 2 distinct vertices from $|V|$ available vertices:
$$\binom{n}{2} = \frac{n(n - 1)}{2}$$

### Concrete Examples:
1. **$|V| = 4$ vertices $\{A, B, C, D\}$:**
   $$|E|_{\max} = \frac{4 \times 3}{2} = 6 \text{ edges}$$
   $$\{A,B\}, \{A,C\}, \{A,D\}, \{B,C\}, \{B,D\}, \{C,D\}$$
2. **7-Vertex Slide Example ($|V| = 7$):**
   $$|E|_{\max} = \frac{7 \times 6}{2} = 21 \text{ edges}$$
   * Current edges = 9, Remaining possible edges to complete the graph = 12.
3. **PaperTrail System ($|V| \le 50$ documents):**
   $$|E|_{\max} = \frac{50 \times 49}{2} = 1,225 \text{ edges}$$

### Graph Density:
* **Dense Graph:** Number of edges is close to $|E|_{\max} \approx O(|V|^2)$.
* **Sparse Graph:** Number of edges is relatively small (e.g. $O(|V|)$).

---

## 5. Subgraphs

### Definition:
A **Subgraph** $G' = (V', E')$ of a graph $G = (V, E)$ is formed by taking:
1. A subset of vertices: $V' \subseteq V$
2. A subset of original edges: $E' \subseteq E$

> [!IMPORTANT]
> **Strict Edge Invariant:** Every edge in $E'$ **must only connect vertices that exist in $V'$**. You cannot have an edge in $E'$ if either of its endpoints was excluded from $V'$.

* **Slide 3 Visual:**
  * **Original Graph $G$:** All 7 vertices $\{A, B, C, D, E, F, G\}$ and 9 edges.
  * **Subgraph $G'$:** Same 7 vertices, but keeps only 5 edges:
    $$E' = \{\{A,D\}, \{D,B\}, \{D,E\}, \{B,C\}, \{C,F\}\}$$
* **Fundamental Rule:** Every graph is a subgraph of itself ($V' = V, E' = E$).

---

## 6. Paths & Path Length

A **Path** is an ordered sequence of vertices:
$$(v_0, v_1, v_2, \dots, v_k)$$
where every consecutive pair $\{v_{j-1}, v_j\}$ is a valid edge in the graph.

### Rule for Path Length in Unweighted Graphs:
$$\text{Path Length} = \text{Number of EDGES} = (\text{Number of Vertices} - 1)$$

* **Example 1 (Slide 4):** $(A, B, E, C, F)$
  * Edges: $\{A, B\}, \{B, E\}, \{E, C\}, \{C, F\}$
  * Number of edges = 4 $\to$ **Path Length = 4**.
* **Example 2 (Slide 5):** $(A, B, E, C, B, D)$
  * Edges: $\{A, B\}, \{B, E\}, \{E, C\}, \{C, B\}, \{B, D\}$
  * Number of edges = 5 $\to$ **Path Length = 5**.
  * *(Notice: Vertex $B$ is visited twice, so it is a path/walk, but NOT a simple path).*
* **Example 3 (Slide 6):** $(A)$
  * Single vertex, 0 edges traversed $\to$ **Trivial Path of Length 0**.

---

## 7. Complete Graph Traversal Taxonomy

Understanding the exact difference between Walk, Trail, Path, Circuit, and Cycle:

### 1. Walk
* A sequence of vertices where consecutive vertices are connected by an edge.
* **Vertices CAN repeat.**
* **Edges CAN repeat.**
* *Example:* $(A, B, C, B, A, B)$ (Repeats vertex $B$ and edge $\{A, B\}$).

### 2. Trail
* A walk in which **NO edge is repeated**.
* **Vertices CAN repeat.**
* *Example:* $(A, B, C, D, A)$ where each edge is traversed only once, even if $A$ appears at start and end.

### 3. Path (Simple Path)
* A walk in which **NO vertex is repeated**.
* Consequently, **NO edge can repeat either**.
* *Example:* $(A, B, C, D)$ (All vertices and edges are distinct).

### 4. Closed Walk
* A walk that **starts and ends at the SAME vertex**.
* Vertices and edges **CAN repeat**.
* *Example:* $(A, B, C, B, A)$ (Starts and ends at $A$).

### 5. Circuit
* A **closed trail**.
* Starts and ends at the **SAME vertex**.
* **NO edge is repeated.**
* Vertices **MAY repeat** internally.

### 6. Cycle (Simple Cycle)
* A **closed path**.
* Starts and ends at the **SAME vertex**.
* **NO other vertex is repeated.**
* **NO edge is repeated.**
* *Example:* $(A, B, C, A)$ with length 3 edges.

### 7. Loop (Self-Loop)
* An edge connecting a vertex directly to itself: $\{v, v\}$.
* Simple graphs forbid self-loops.

---

### Traversal Summary Table:

| Traversal Type | Repeated Vertices Allowed? | Repeated Edges Allowed? | Closed (Start == End)? |
| :--- | :--- | :--- | :--- |
| **Walk** | **YES** | **YES** | Optional |
| **Trail** | **YES** | **NO** | Optional |
| **Path** | **NO** | **NO** | **NO** |
| **Closed Walk** | **YES** | **YES** | **YES** |
| **Circuit** | **YES** | **NO** | **YES** |
| **Cycle** | **Only First & Last** | **NO** | **YES** |
| **Self-Loop** | Same single vertex | Single edge to self | **YES** |

### Structural Hierarchy:
```text
           WALK (Anything goes)
             │
      ┌──────┴────────────────────────┐
      ▼                               ▼
    TRAIL (No repeated edges)       PATH (No repeated vertices)
      │                               │
      ▼                               ▼
   CIRCUIT (Closed trail)           CYCLE (Closed path)
```

---

## 8. Connectedness & Connected Components (Slide 7)

### 1. Connected Vertices:
Two vertices $u$ and $v$ are connected if there exists **at least one path** between them.

### 2. Connected Graph (Slide 7 Left):
A graph is **connected** if there exists a path between every pair of vertices. Every vertex can reach every other vertex.

### 3. Disconnected Graph (Slide 7 Right):
A graph is **disconnected** if at least one pair of vertices has no path between them. It breaks into independent pieces called **Connected Components**.
* **Slide 7 Right Example:**
  * **Component 1 (Red Triangle):** 3 vertices connected to each other.
  * **Component 2 (Blue Subgraph):** 7 vertices connected to each other.
  * Zero edges between Red and Blue $\to$ Graph is disconnected. Total components = 2.
* **Slide 2 Example:**
  * Component 1 = $\{A, B, C, D, E, F\}$
  * Component 2 = $\{G\}$ (Isolated vertex with $\text{deg}(G)=0$ forms its own component).

---

## 9. Weighted Graphs & The Shortest Path Paradox (Slides 8–11)

In a **Weighted Graph**, each edge has an assigned numerical weight (distance, cost, latency, or bytes).
$$\text{Length of Path} = \sum \text{Weights of all edges along the path}$$

### The Hexagonal Graph Problem:
Find the shortest path from **$A$** to **$G$**:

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

#### Comparing the 3 Candidate Paths:
1. **Path 1 (Slide 9): $(A, D, G)$**
   * Edges: $A \to D$ (5.1) + $D \to G$ (3.7)
   * Number of edges = **2 hops**
   * Total Weight = **8.8**
2. **Path 2 (Slide 10): $(A, C, F, G)$**
   * Edges: $A \to C$ (1.2) + $C \to F$ (1.4) + $F \to G$ (4.5)
   * Number of edges = **3 hops**
   * Total Weight = **7.1**
3. **Path 3 (Slide 11): $(A, C, F, D, E, G)$ — THE WINNER!**
   * Edges: $A \to C$ (1.2) + $C \to F$ (1.4) + $F \to D$ (1.3) + $D \to E$ (0.2) + $E \to G$ (1.6)
   * Number of edges = **5 hops**
   * Total Weight = **5.7**

### The Core Principle:
$$\mathbf{Fewest\ Hops\ \ne\ Lowest\ Total\ Weight}$$

* **In Unweighted Graphs:** Shortest path = Path with minimum number of edges (hops) $\to$ Solved using **BFS (Queue)**.
* **In Weighted Graphs:** Shortest path = Path with minimum sum of weights $\to$ Solved using **Dijkstra's Algorithm (Min-Heap / Priority Queue)**.

---

## 10. The Direct Bridge to PaperTrail Day 5 (Section 5.8)

In PaperTrail, the link graph is an **unweighted directed multigraph**:

```text
   [recipes.txt] ───────────────> [breakfast.txt]
         │                              │
         │                              │
         ▼                              ▼
   [shopping.txt] ──────────────> [market.txt]
```

1. **Vertices ($V$):** Every live document in the explorer tree (identified by `FileID`). At most 50.
2. **Directed Edges ($u \to v$):** Document $u$ contains `[[v]]` (e.g. `[[breakfast.txt]]`).
3. **In-Degree / Incoming List:** The **`backlinks`** command (prints all documents pointing to the open document).
4. **Out-Degree / Outgoing List:** Used by **`related <h>`** via **Breadth-First Search (BFS)** with a **`RingQueue`** up to $h$ hops.
5. **Orphans:** Documents with **in-degree = 0** (no incoming links, exactly like isolated vertex $G$).
6. **Broken:** An edge pointing to a target name that does not exist in the system (stored in the unresolved list).
7. **Multi-Edges (Reference Counting):** If `dessert.txt` contains `[[recipes.txt]]` twice, edge count = 2. It only gets deleted when count drops to 0.
