# Master Graph Theory Reference & PaperTrail Day 5 Architecture Guide

---

## 1. What is a Graph? (The Core Mental Model)

In Computer Science, a **Graph** $G = (V, E)$ is a **non-linear** data structure that represents **relationships between things**.

A graph consists of two fundamental sets:
1. **$V$ (Vertices / Nodes):** The entities or objects (the "dots").
   * Count of vertices is denoted by $|V| = n$.
2. **$E$ (Edges / Links):** The connections or relationships between pairs of vertices (the "lines").
   * Count of edges is denoted by $|E| = m$.

### Real-World Applications:
* **Web Document Graph:** Vertices = Webpages (1+ trillion), Edges = Hyperlinks ($u \to v$). *(Directly models PaperTrail Day 5!)*
* **Social Networks:** Vertices = Users (1.3+ billion), Edges = Friendships (undirected) or Follows (directed).
* **Driving Maps (GPS):** Vertices = Intersections / Destinations, Edges = Roads (weighted by distance/time).
* **Airline Traffic:** Vertices = Cities / Airports, Edges = Direct flight routes.
* **Computer Networks:** Vertices = Server nodes, end devices, routers, Edges = Physical / wireless data links.

---

## 2. Deconstructing Lecture Slides (Undirected Graph Foundations)

### Slide 1: Vertices Without Edges
```text
  v1         v2
                   v3
       v5
  v4          v6   v7
         v9
       v8
```
* **$V = \{v_1, v_2, v_3, v_4, v_5, v_6, v_7, v_8, v_9\}$** ($|V| = 9$).
* **$|E| = 0$**: Zero connections. In PaperTrail, this represents documents created with `new file.txt` before any `[[...]]` links have been typed into them.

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
* **Adjacency:** If an edge exists between $v_j$ and $v_k$:
  * $v_j$ is adjacent to $v_k$.
  * $v_k$ is adjacent to $v_j$.
* **Degrees:**
  * $\text{deg}(v_4) = 2$
  * $\text{deg}(v_9) = 2$
  * $\text{deg}(v_8) = 1$
  * $\text{deg}(v_5) = \text{deg}(v_3) = \text{deg}(v_1) = \text{deg}(v_2) = 1$
  * $\text{deg}(v_7) = 0 \to$ **Isolated Vertex** (zero connections).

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
* **$V = \{A, B, C, D, E, F, G\}$** ($|V| = 7$).
* **$E = \{\{A,B\}, \{A,D\}, \{A,E\}, \{B,C\}, \{B,D\}, \{B,E\}, \{C,E\}, \{C,F\}, \{D,E\}\}$** ($|E| = 9$).

#### Degrees in this Graph:
1. $\text{deg}(A) = 3$ (edges to $B, D, E$)
2. $\text{deg}(B) = 4$ (edges to $A, C, D, E$) $\to$ **Highest Degree**
3. $\text{deg}(C) = 3$ (edges to $B, E, F$)
4. $\text{deg}(D) = 3$ (edges to $A, B, E$)
5. $\text{deg}(E) = 4$ (edges to $A, B, C, D$) $\to$ **Highest Degree**
6. $\text{deg}(F) = 1$ (edge to $C$) $\to$ **Lowest Connected Degree**
7. $\text{deg}(G) = 0$ $\to$ **Isolated Vertex** (no edges)

#### Handshaking Lemma (Fundamental Theorem of Graph Theory):
The sum of degrees of all vertices equals twice the number of edges:
$$\sum_{v \in V} \text{deg}(v) = 2 \times |E|$$
$$\text{deg}(A) + \text{deg}(B) + \text{deg}(C) + \text{deg}(D) + \text{deg}(E) + \text{deg}(F) + \text{deg}(G) = 3 + 4 + 3 + 3 + 4 + 1 + 0 = 18$$
$$2 \times 9 = 18 \quad \text{(Proven!)}$$

---

## 3. Undirected vs. Directed Graphs

| Concept | Undirected Graph | Directed Graph (Digraph) |
| :--- | :--- | :--- |
| **Edge Notation** | Unordered set: $\{u, v\}$ | Ordered pair: $(u, v)$ or $u \to v$ |
| **Direction** | Two-way connection (Mutual) | One-way connection (Arrow) |
| **Symmetry** | If $A$ connects to $B$, $B$ automatically connects to $A$. | $A$ linking to $B$ does **NOT** mean $B$ links to $A$. |
| **Degree Concept** | Single degree: $\text{deg}(v)$ | **In-degree** (incoming arrows) & **Out-degree** (outgoing arrows) |
| **Real Example** | Facebook Friendship (both must agree) | Twitter / Instagram Follows, Web Hyperlinks |

---

## 4. Maximum Number of Edges in an Undirected Graph

Formula:
$$|E| \le \binom{|V|}{2} = \frac{|V|(|V| - 1)}{2} = O(|V|^2)$$

### Why does this formula exist?
* **Assumptions (Simple Graph):**
  1. A vertex cannot connect to itself (no self-loops like $\{v_1, v_1\}$).
  2. Between any two vertices there is at most 1 edge (no parallel edges).
* If you have $|V| = n$ vertices, the number of distinct 2-vertex pairs you can select is $\binom{n}{2} = \frac{n(n - 1)}{2}$.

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
* **Dense Graph:** Has close to $|V|^2$ edges.
* **Sparse Graph:** Has relatively few edges (e.g. $O(|V|)$ edges).

---

## 5. Subgraphs

### Definition:
A **Subgraph** $G' = (V', E')$ of a graph $G = (V, E)$ is formed by taking:
1. A subset of vertices: $V' \subseteq V$
2. A subset of original edges: $E' \subseteq E$

> [!IMPORTANT]
> **Strict Edge Invariant:** Every edge in $E'$ **must only connect vertices present in $V'$**.

### Slide 3 Visual:
* **Original Graph $G$ (Left):** All 7 vertices, all 9 edges.
* **Subgraph $G'$ (Right):** Keeps all 7 vertices ($V' = \{A, B, C, D, E, F, G\}$), but keeps only 5 edges:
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
  * *(Notice: Vertex $B$ is visited twice $\to$ NOT a simple path).*
* **Example 3 (Slide 6):** $(A)$
  * Single vertex, 0 edges $\to$ **Trivial Path of Length 0**.

---

## 7. Complete Graph Traversal Taxonomy

Understanding the exact distinction between Walk, Trail, Path, Closed Walk, Circuit, Cycle, and Loop:

### 1. Walk
* A sequence of vertices where consecutive vertices are connected by an edge.
* **Vertices CAN repeat.**
* **Edges CAN repeat.**
* *Example:* $(A, B, C, B, A, B)$ (Repeats vertex $B$ and edge $\{A, B\}$).

### 2. Trail
* A walk in which **NO edge is repeated**.
* **Vertices CAN repeat.**
* *Example:* $(A, B, C, D, A)$ (Each edge traversed once; vertex $A$ appears at start and end).

### 3. Path (Simple Path)
* A walk in which **NO vertex is repeated**.
* Consequently, **NO edge is repeated either**.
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
* *Example:* $(A, B, C, D, A)$.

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

| Type | Repeated Vertex Allowed? | Repeated Edge Allowed? | Closed (Start == End)? |
| :--- | :--- | :--- | :--- |
| **Walk** | **YES** | **YES** | Optional |
| **Trail** | **YES** | **NO** | Optional |
| **Path** | **NO** | **NO** | **NO** |
| **Closed Walk** | **YES** | **YES** | **YES** |
| **Circuit** | **YES** | **NO** | **YES** |
| **Cycle** | **Only First/Last** | **NO** | **YES** |
| **Self-Loop** | Same vertex | Self-edge $\{v, v\}$ | **YES** |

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
Two vertices $u$ and $v$ are connected if there is **at least one path** between them.

### 2. Connected Graph (Slide 7 Left):
A graph is **connected** if there exists a path between every pair of vertices. Every vertex can reach every other vertex.

### 3. Disconnected Graph (Slide 7 Right):
A graph is **disconnected** if at least one pair of vertices has no path between them. It breaks into independent pieces called **Connected Components**.
* **Slide 7 Right Example:**
  * **Component 1 (Red Triangle):** 3 vertices connected to each other.
  * **Component 2 (Blue Subgraph):** 7 vertices connected to each other.
  * Total Connected Components = 2.
* **Slide 2 Example:**
  * Component 1 = $\{A, B, C, D, E, F\}$
  * Component 2 = $\{G\}$ (Isolated vertex with $\text{deg}(G)=0$ forms its own component).
* **Key Properties:**
  * Every connected component is connected within itself.
  * A disconnected graph has 2 or more connected components.
  * An isolated vertex itself forms a connected component.

---

## 9. Weighted Graphs & The Shortest Path Paradox (Slides 8–11)

In a **Weighted Graph**, each edge has an assigned numerical weight (distance, cost, latency, or bytes).
$$\text{Length of Path} = \sum \text{Weights of all edges along the path}$$

### Hexagonal Graph Problem:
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

* **Shortest Path in an Unweighted Graph:** Minimum number of edges (hops) $\to$ Solved using **BFS (Queue)**.
* **Shortest Path in a Weighted Graph:** Minimum sum of edge weights $\to$ Solved using **Dijkstra's Algorithm (Min-Heap / Priority Queue)**.

---

## 10. Trees as a Special Kind of Graph

### Formal Definition:
A graph $G = (V, E)$ is a **Tree** if and only if:
1. **Connected:** There is a path between every pair of vertices.
2. **Acyclic:** It contains **NO cycles**.

### The Golden Properties of Trees:
1. **Unique Path:** Between any two vertices $u$ and $v$, there is **exactly ONE unique simple path**.
2. **Adding 1 edge creates a cycle:** Adding any new edge between two existing vertices immediately creates a cycle.
3. **Removing 1 edge disconnects the tree:** Cutting any single edge splits the tree into **two disjoint non-empty pieces**.
4. **The Edge Formula:**
   $$|E| = |V| - 1$$
   * For $|V| = 10 \implies |E| = 9$ edges.
   * For $|V| = 50 \implies |E| = 49$ edges.

### Unrooted vs. Rooted Trees:
```text
       UNROOTED TREE                     TREE ROOTED AT 'A'
       (No top or bottom)                        (A) [Root]
                                                ╱   ╲
        (A)          (B)                      (C)   (D)
       ╱   ╲        ╱                         │    ╱ │ ╲
     (C)    (D)────╯                         (F) (B)(E)(G)
      │    ╱ │ ╲                                     │
     (F) (G)(E) (H)                                 (H)
             │
            (H)
```

#### How to Convert Any Tree into a Rooted Tree:
1. **Pick any vertex as Root** (e.g. choose $A$).
2. **Identify Children of Root:** All neighbors of $A$ become its children ($C$ and $D$).
3. **Recursively Identify Children:** For each child, all its neighbors **except its parent** become its children.
   * Neighbors of $D$ are $\{A, B, E, G\}$. Since $A$ is the parent, $\{B, E, G\}$ become the children of $D$.
   * Neighbor of $E$ is $H$, so $H$ becomes the child of $E$.

> [!NOTE]
> **PaperTrail Connection:**
> Our explorer filesystem (`Tree1`) is an **N-ary Rooted Tree** rooted at `/`!

---

## 11. Forests

A **Forest** is a **disjoint collection of trees** (an acyclic graph that is not necessarily connected).

### Forest Properties & Formulas:
1. **Edge Bound:** $|E| < |V|$
2. **Number of Trees in a Forest:**
   $$\text{Number of Trees} = |V| - |E|$$
3. **Cutting an edge:** Removing any single edge adds **+1 tree** to the forest.
4. **Slide 3 Exact Numbers:**
   * $|V| = 22$, $|E| = 18$
   * $\text{Number of Trees} = 22 - 18 = \mathbf{4 \text{ trees}}$.

---

## 12. Directed Graphs (Digraphs)

Edges have an explicit direction (arrows):
$$(u, v) \ne (v, u)$$
* $(u, v)$ means you can travel from $u$ to $v$, but cannot travel backwards unless an explicit return arrow $(v, u)$ exists.

```text
       v1 ──────────> v2
       │
       ▼
       v4 <────────── v8
       │
       ▼
       v5 <─────────> v3  (Two-way mutual link: (v5,v3) and (v3,v5))
```

### In-Degree vs. Out-Degree:
* **Out-Degree ($\text{out-deg}$):** Number of arrows **leaving** a vertex.
* **In-Degree ($\text{in-deg}$):** Number of arrows **entering** a vertex.

#### Slide 5 Exact Values:
* Vertex $v_1$: $\text{in-deg}(v_1) = 0$, $\text{out-deg}(v_1) = 2$ (to $v_2, v_4$)
* Vertex $v_5$: $\text{in-deg}(v_5) = 2$ (from $v_3, v_4$), $\text{out-deg}(v_5) = 3$ (to $v_2, v_3, v_8$)

#### Digraph Handshaking Lemma:
$$\sum_{v \in V} \text{in-deg}(v) = \sum_{v \in V} \text{out-deg}(v) = |E|$$

---

## 13. Directed Paths, Cycles & Connectedness

* **Directed Path:** You must follow the arrow directions:
  $$(v_1 \to v_4 \to v_5 \to v_3 \to v_5 \to v_2) \quad (\text{Length = 5 edges})$$
  *(Vertex $v_5$ is visited twice $\to$ valid path, but not a simple path).*
* **Directed Cycle:** Following arrows returns to the start:
  $$(v_8 \to v_4 \to v_5 \to v_8) \quad (\text{Length = 3 edges})$$

### Strongly Connected vs. Weakly Connected:
| Type | Definition | Slide 8 Example |
| :--- | :--- | :--- |
| **Strongly Connected** | A directed path exists between **every pair** of vertices in both directions ($u \to v$ AND $v \to u$). | Subgraph $\{v_3, v_4, v_5, v_8\}$ is strongly connected. |
| **Weakly Connected** | Connected only when all arrow directions are **ignored** (treated as undirected). | Subgraph $\{v_1, v_2, v_3, v_4, v_5, v_8\}$ is weakly connected ($v_1$ has no incoming arrows). |

---

## 14. Weighted Directed Graphs

* A directed graph where each edge $(u, v)$ has a numerical weight.
* In a directed graph:
  $$\mathbf{Weight}(u \to v) \ne \mathbf{Weight}(v \to u)$$
* *Example:* Walking uphill from $A \to B$ takes 20 minutes, but downhill from $B \to A$ takes 5 minutes.

---

## 15. Graph Representations in Computer Memory

How do we physically store graphs in computer memory?

### 1. Adjacency Matrix
A 2D array `matrix[V][V]`:
* `matrix[u][v] = 1` (or weight) if an edge exists from $u \to v$, otherwise `0`.

```text
       A   B   C
     +---+---+---+
   A | 0 | 1 | 1 |
     +---+---+---+
   B | 0 | 0 | 1 |
     +---+---+---+
   C | 0 | 0 | 0 |
     +---+---+---+
```

* **Memory:** $O(|V|^2)$ always.
* **Edge Check ($u \to v$):** $O(1)$ fast lookup.
* **Find all neighbors of $u$:** $O(|V|)$ (must scan all columns in row $u$).

---

### 2. Adjacency List
Each vertex stores only its actual neighbors using dynamic arrays or linked lists:

```cpp
DynamicArray<int> outgoing[V]; // Edges leaving each vertex
DynamicArray<int> incoming[V]; // Edges entering each vertex
```

```text
Outgoing Lists:
   A: [ B, C ]
   B: [ C ]
   C: [ ]

Incoming Lists:
   A: [ ]
   B: [ A ]
   C: [ A, B ]
```

* **Memory:** $O(|V| + |E|)$ optimal space.
* **Edge Check ($u \to v$):** $O(\text{deg}(u))$.
* **Find all neighbors of $u$:** $O(\text{deg}(u))$ (visits only actual neighbors, zero wasted loops).

---

### Comparison Matrix:

| Operation | Adjacency Matrix | Adjacency List |
| :--- | :--- | :--- |
| **Storage Structure** | 2D Array `matrix[V][V]` | Array of Dynamic Arrays / Linked Lists |
| **Memory Complexity** | $O(|V|^2)$ | **$O(|V| + |E|)$** |
| **Edge Check ($u \to v$)** | **$O(1)$** | $O(\text{deg}(u))$ |
| **Find All Neighbors of $u$** | $O(|V|)$ | **$O(\text{deg}(u))$** |
| **Add a Vertex** | $O(|V|^2)$ (realloc matrix) | **$O(1)$** (append to array/list) |
| **Add an Edge** | **$O(1)$** | **$O(1)$** (append to list) |

---

## 17. Adjacency Matrix Deep Dive (Lecture Slides Deconstruction)

An **Adjacency Matrix** represents a graph $G = (V, E)$ with $|V| = n$ vertices as a 2-dimensional square grid (matrix) of dimensions $n \times n$.
Each row index represents a source vertex $v_i$, and each column index represents a destination vertex $v_j$.

### Case 1: Unweighted Undirected Graph (Slide 7)
Vertices: $\{0, 1, 2, 3, 4, 5\}$ ($n = 6$).
Edges: $\{0,1\}, \{0,3\}, \{0,5\}, \{1,2\}, \{1,3\}, \{1,4\}, \{1,5\}, \{2,3\}, \{3,4\}$.

```text
       0   1   2   3   4   5
     +---+---+---+---+---+---+
   0 | F | T | F | T | F | T |
     +---+---+---+---+---+---+
   1 | T | F | T | T | T | T |
     +---+---+---+---+---+---+
   2 | F | T | F | T | F | F |
     +---+---+---+---+---+---+
   3 | T | T | T | F | T | F |
     +---+---+---+---+---+---+
   4 | F | T | F | T | F | F |
     +---+---+---+---+---+---+
   5 | T | T | F | F | F | F |
     +---+---+---+---+---+---+
```

#### Core Properties:
1. **Symmetry:** Because an undirected edge connects mutually, the matrix is symmetric along its main diagonal:
   $$A[i, j] = A[j, i] \quad \text{or} \quad A = A^T$$
   * For example, $A[0, 1] = T$ and $A[1, 0] = T$.
2. **Main Diagonal Zeroes (False):** In a simple graph without self-loops, $A[i, i] = F$ for all $i \in \{0, \dots, n-1\}$. A vertex is never adjacent to itself.
3. **Vertex Degree in Matrix:**
   * Degree of vertex $i$ = count of `T` (or 1) values along row $i$ (or column $i$).
   * Degree of vertex 1 = 5 (adjacent to 0, 2, 3, 4, 5).

---

### Case 2: Weighted Undirected Graph (Slide 8)
When edges have costs, weights, or distances, matrix cell $A[j, k]$ stores the numerical weight of edge $(v_j, v_k)$:

```text
       0      1      2      3      4      5
     +------+------+------+------+------+------+
   0 |      | 0.83 |      | 0.65 |      | 0.51 |
     +------+------+------+------+------+------+
   1 | 0.83 |      | 0.67 | 0.72 | 0.46 | 0.90 |
     +------+------+------+------+------+------+
   2 |      | 0.67 |      | 0.39 |      |      |
     +------+------+------+------+------+------+
   3 | 0.65 | 0.72 | 0.39 |      | 0.24 |      |
     +------+------+------+------+------+------+
   4 |      | 0.46 |      | 0.24 |      |      |
     +------+------+------+------+------+------+
   5 | 0.51 | 0.90 |      |      |      |      |
     +------+------+------+------+------+------+
```

#### The Question from the Slide:
> *"How to indicate absence of an edge in the graph?"*
* **If 0 is a valid weight:** You cannot use `0` to denote "no edge".
* **Standard Solutions:**
  1. Use $\infty$ (infinity, such as `INT_MAX`, `1e9`, or infinity sentinel).
  2. Use a sentinel value like `-1` (if all valid weights are non-negative).
  3. Store a pair `struct MatrixCell { bool exists; double weight; }`.

---

### Case 3: Weighted Directed Graph (Slide 9)
In a directed graph, the row is the **source (tail)** and the column is the **destination (head)**: $A[u, v] = \text{weight}(u \to v)$.

```text
       0      1      2      3      4      5
     +------+------+------+------+------+------+
   0 |      |      |      | 0.65 |      |      |
     +------+------+------+------+------+------+
   1 | 0.83 |      |      | 0.72 | 0.46 | 0.90 |
     +------+------+------+------+------+------+
   2 |      | 0.67 |      | 0.39 |      |      |
     +------+------+------+------+------+------+
   3 |      |      |      |      | 0.24 |      |
     +------+------+------+------+------+------+
   4 |      |      |      | 0.24 |      |      |
     +------+------+------+------+------+------+
   5 | 0.51 |      |      |      |      |      |
     +------+------+------+------+------+------+
```

#### Core Insights:
1. **Asymmetry:** $A[i, j] \ne A[j, i]$.
   * Notice row 1, col 0: $A[1, 0] = 0.83$ (arrow from $1 \to 0$).
   * But row 0, col 1: $A[0, 1] = \text{empty}$ (no arrow from $0 \to 1$).
2. **Mutual/Bidirectional Edges:**
   * Arrow between 3 and 4 has two heads with weight 0.24:
   * $A[3, 4] = 0.24$ AND $A[4, 3] = 0.24$.
3. **Row Sum vs. Column Sum:**
   * Out-degree of $u$ = number of non-empty entries in **Row $u$**.
   * In-degree of $u$ = number of non-empty entries in **Column $u$**.

---

### Case 4: Sparsity Analysis of the 9-Vertex Graph (Slide 10)
Let's analyze the $9 \times 9$ matrix shown in Slide 10:
$|V| = 9 \implies \text{Total Matrix Cells} = 9 \times 9 = 81 \text{ cells}$.

```text
       1   2   3   4   5   6   7   8   9
     +---+---+---+---+---+---+---+---+---+
   1 |   | 1 |   | 1 |   |   |   |   |   |  -> Out-deg = 2
   2 |   |   |   |   |   |   |   |   |   |  -> Out-deg = 0
   3 |   |   |   |   | 1 |   |   |   |   |  -> Out-deg = 1
   4 |   | 1 |   |   | 1 |   |   |   |   |  -> Out-deg = 2
   5 |   | 1 | 1 |   |   |   |   | 1 |   |  -> Out-deg = 3
   6 |   |   |   |   |   |   |   |   | 1 |  -> Out-deg = 1
   7 |   |   |   |   |   |   |   |   | 1 |  -> Out-deg = 1
   8 |   |   |   | 1 |   |   |   |   |   |  -> Out-deg = 1
   9 |   |   |   |   |   |   |   |   |   |  -> Out-deg = 0
```

#### The Fundamental Problem: Sparsity!
* **Active Edges (1s):** Exactly **11 cells**.
* **Empty / Zero Cells:** $81 - 11 = \mathbf{70 \text{ cells}}$ (over **86.4% wasted memory!**).
* If $|V| = 10,000$ (e.g. users on a campus network), matrix requires $10,000^2 = 100,000,000$ integers ($\approx 400 \text{ MB}$). If each student only has 5 friends, only 50,000 cells are used and 99.95% of memory is completely wasted.
* **Complexities:**
  * Memory: $O(|V|^2)$
  * Edge check ($v_j$ adjacent to $v_k$): $O(1)$
  * Finding all neighbors of $v_j$: $O(|V|)$ (must inspect all 9 columns of row $j$ even if degree is 0).

---

## 18. Adjacency List Deep Dive & C++ Implementation

Instead of allocating an empty $n \times n$ table, an **Adjacency List** associates each vertex $v$ with a dynamic list containing **only its actual outgoing neighbors**.

### Structure:
* An array of size $|V|$ where each index $i$ points to the head of a list of neighbors.
* For weighted graphs, each entry in the list is a tuple: `(adjacent_vertex, weight)`.

### Slide Implementation: `SingleNode` Linked List Architecture
The lecture slide demonstrates implementing an adjacency list in C++ using a linked list of `SingleNode` structs:

```cpp
// Node representing an outgoing edge in the adjacency list
struct SingleNode {
    int adjacent_vertex;       // ID of target vertex (0 .. |V|-1)
    double edge_weight;        // Weight/cost of this edge
    SingleNode* next_node;     // Pointer to next neighbor in list

    SingleNode(int v, double w, SingleNode* n = nullptr)
        : adjacent_vertex(v), edge_weight(w), next_node(n) {}
};

// Graph class managing an array of head pointers
class AdjacencyListGraph {
private:
    int num_vertices;
    SingleNode** head_nodes;   // Array of head pointers: new SingleNode*[num_vertices]

public:
    AdjacencyListGraph(int n) : num_vertices(n) {
        head_nodes = new SingleNode*[num_vertices];
        for (int i = 0; i < num_vertices; i++) {
            head_nodes[i] = nullptr;
        }
    }

    ~AdjacencyListGraph() {
        for (int i = 0; i < num_vertices; i++) {
            SingleNode* curr = head_nodes[i];
            while (curr != nullptr) {
                SingleNode* temp = curr;
                curr = curr->next_node;
                delete temp;
            }
        }
        delete[] head_nodes;
    }

    // Insert edge u -> v with weight w at the front of u's list (O(1))
    void addEdge(int u, int v, double w) {
        head_nodes[u] = new SingleNode(v, w, head_nodes[u]);
    }
};
```

#### Memory Complexity:
* Exactly $|V|$ head pointers + $|E|$ total nodes across all lists.
* Total space: **$O(|V| + |E|)$**. For sparse graphs where $|E| \ll |V|^2$, this is orders of magnitude smaller than $O(|V|^2)$.

---

## 19. Classical Graph Problems

The lecture introduces 5 fundamental graph challenges that formed the historical and theoretical pillars of computer science:

```text
                         CLASSICAL GRAPH PROBLEMS
                                    │
       ┌────────────────────────────┼────────────────────────────┐
       ▼                            ▼                            ▼
  TRAVERSALS                     OPTIMIZATION                  PATHS
  1. Euler Tour                  3. Traveling Salesperson      5. Single-Source
     (Every EDGE once)              (Min Weight Ham Cycle)        Shortest Path
  2. Hamiltonian Cycle           4. Minimum Spanning Tree         (Dijkstra/DAG)
     (Every VERTEX once)            (Min Weight Tree)
```

---

### Problem 1: Euler Tour (The 7 Bridges of Königsberg)

#### Definition:
An **Euler Tour** (or Eulerian Circuit) is a closed walk in a graph that visits **every EDGE exactly once** and returns to the starting vertex.
An **Euler Trail** (or Eulerian Path) visits every edge exactly once but may start and finish at different vertices.

#### Historical Origin:
In 1736, in the Prussian city of Königsberg (now Kaliningrad), the Pregel river surrounded an island (Kneiphof) and divided the city into 4 landmasses connected by **7 bridges**.
The citizens asked: *"Can a person take a walk through the city crossing each bridge exactly once and return to the starting point?"*

```text
              Landmass B
              ╱   │   ╲
        Bridge1 Bridge2 Bridge3
            ╱     │     ╲
   Landmass A ─ Bridge7 ─ Landmass C
            ╲     │     ╱
        Bridge4 Bridge5 Bridge6
              ╲   │   ╱
              Landmass D
```

Leonhard Euler modeled the landmasses as **Vertices** and the bridges as **Edges**:
* $\text{deg}(A) = 3$ (odd)
* $\text{deg}(B) = 5$ (odd)
* $\text{deg}(C) = 3$ (odd)
* $\text{deg}(D) = 3$ (odd)

#### Euler's Theorem:
1. Every time a traveler enters a vertex via an edge, they must leave via another edge. Thus, every intermediate vertex must have an **EVEN degree**.
2. **Eulerian Circuit Condition:** A connected undirected graph has an Euler Tour if and only if **EVERY vertex has an EVEN degree**.
3. **Eulerian Path Condition:** A connected undirected graph has an Euler Path if and only if **exactly 0 or 2 vertices have an ODD degree** (the two odd vertices must be the start and end).

#### Conclusion for Königsberg:
All 4 vertices had odd degrees ($3, 5, 3, 3$). Therefore, **no such walk is possible!** This paper founded Graph Theory and Topology.

---

### Problem 2: Hamiltonian Cycle (The Knight's Tour)

#### Definition:
A **Hamiltonian Cycle** is a simple cycle in a graph that visits **every VERTEX exactly once** and returns to the starting vertex.
A **Hamiltonian Path** visits every vertex exactly once without needing to return to the start.

#### Euler Tour vs. Hamiltonian Cycle:
| Feature | Euler Tour | Hamiltonian Cycle |
| :--- | :--- | :--- |
| **Focus** | Traverses every **EDGE** once | Visits every **VERTEX** once |
| **Vertex Repetitions** | Vertices can repeat freely | Vertices can **NEVER** repeat |
| **Algorithmic Complexity** | **$O(|V| + |E|)$ (P - Fast)** via Hierholzer's algorithm | **NP-Complete (Hard)** — No known polynomial algorithm |

#### Classical Example: The Knight's Tour
On an $8 \times 8$ chessboard (64 squares/vertices), a chess Knight moves in an "L-shape" (2 squares in one direction, 1 square perpendicular).
* **The Problem:** Find a sequence of 64 knight moves such that the knight visits **every square on the board exactly once** and optionally returns to the start square (a closed knight's tour).
* Solved using **Backtracking** with Warnsdorff's heuristic (always choose the square with the lowest move degree).

---

### Problem 3: Traveling Salesperson Problem (TSP)

#### Definition:
Given a complete weighted graph of $n$ cities and the distance (weight) between every pair of cities:
Find a **Hamiltonian Cycle** that visits every city exactly once and returns to the origin city with the **minimum total weight (cost)**.

#### Why is TSP so hard?
* Total possible Hamiltonian tours for $n$ vertices = $\frac{(n - 1)!}{2}$.
* For $n = 10 \implies 181,440$ tours.
* For $n = 20 \implies 6 \times 10^{16}$ tours (impossible for brute force).
* **Complexity:** **NP-Hard**.
* **Approaches:** Dynamic programming (Held-Karp $O(n^2 2^n)$), Branch and Bound, 2-Approximation via MST + preorder walk, simulated annealing, genetic algorithms.

---

### Problem 4: Minimum Spanning Tree (MST)

#### Definition:
Given a connected, undirected weighted graph $G = (V, E)$, a **Spanning Tree** is a subgraph $T = (V, E')$ that:
1. Connects **all $|V|$ vertices**.
2. Is **acyclic** (contains no cycles), so $|E'| = |V| - 1$.
A **Minimum Spanning Tree (MST)** is a spanning tree whose sum of edge weights is minimized:
$$\text{Cost}(T) = \sum_{e \in E'} \text{weight}(e) \to \text{MINIMUM}$$

#### Classic Algorithms (Both Greedy, Polynomial Time):
1. **Kruskal's Algorithm:**
   * Sort all edges in ascending order of weight.
   * Pick edges one by one from lightest to heaviest using a **Disjoint Set Union (DSU / Union-Find)** data structure.
   * If adding edge $\{u, v\}$ does not create a cycle, include it. Stop when $|V|-1$ edges are added.
   * Time complexity: $O(|E| \log |E|)$.
2. **Prim's Algorithm:**
   * Start at an arbitrary vertex $s$. Maintain a cut between visited and unvisited vertices.
   * Repeatedly select the lightest edge crossing the cut into an unvisited vertex using a **Min-Heap (Priority Queue)**.
   * Time complexity: $O(|E| \log |V|)$.

---

### Problem 5: Single-Source Shortest Path (SSSP)

#### Definition:
Given a weighted graph $G = (V, E)$ and a designated source vertex $s \in V$:
Find the path from $s$ to every other vertex $v \in V$ that minimizes the sum of edge weights.

#### Classical Algorithms:
1. **Unweighted Graphs:** **Breadth-First Search (BFS)** using a FIFO Queue in $O(|V| + |E|)$. *(Used in PaperTrail `related <h>`!)*
2. **Non-negative Weighted Graphs:** **Dijkstra's Algorithm** using a Min-Heap (Priority Queue) in $O((|V| + |E|) \log |V|)$.
3. **Directed Acyclic Graphs (DAGs):** Topological Sort + single relaxation pass in $O(|V| + |E|)$.
4. **General Graphs with Negative Weights:** **Bellman-Ford Algorithm** in $O(|V| \cdot |E|)$ (detects negative weight cycles).

---

## 20. Graph Traversal Algorithms: BFS vs. DFS (Lecture Slides Deconstruction)

Graph traversal means methodically exploring every vertex and every edge in a graph $G = (V, E)$, directed or undirected. Traversals are also known as **graph searches**.

Because graphs can contain cycles and multiple alternate paths to the same node, every traversal **must maintain a `visited` state** to avoid infinite loops and redundant exploration.

```text
                           GRAPH TRAVERSALS
                                  │
                 ┌────────────────┴────────────────┐
                 ▼                                 ▼
      BREADTH-FIRST SEARCH (BFS)         DEPTH-FIRST SEARCH (DFS)
      - Frontier: FIFO Queue             - Frontier: LIFO Stack / Recursion
      - Pattern:  Level-by-level         - Pattern:  Dives deep along branches
      - Finds:    Fewest hops (Shortest) - Finds:    Cycles, Backtracks
      - Engine:   Day 5 (related <h>)    - Engine:   Day 6 (Embed Cycle Check)
```

---

### A. Breadth-First Search (BFS) & Step-by-Step Slide Trace

BFS explores a graph in concentric ripples starting from a chosen source vertex $S$.

#### The Core BFS Algorithm:
```text
1: Create a Queue Q
2: Mark S as visited and put S into Q
3: While Q is not empty:
4:     v = Dequeue Q
5:     For each vertex u adjacent to v:
6:         If u has not been visited:
7:             Mark u as visited
8:             Enqueue u into Q
```

> [!NOTE]
> **Connectedness Test:** The algorithm continues until the queue is empty. If at the end there are no unvisited vertices, the graph is **connected**. If unvisited vertices remain, they belong to different connected components.

---

### Step-by-Step Simulation of the Slide Graph (9 Vertices: S, 2, 3, 4, 5, 6, 7, 8, 9)

#### Slide Color Legend:
* **Black:** Undiscovered (unvisited).
* **Blue:** Discovered (marked visited and in queue).
* **Red:** Top of queue (currently being dequeued and processed).
* **Green:** Finished (all outgoing neighbors inspected).

```text
Initial Graph Structure:
          (2) ──────────> (4) ──────────> (8)
         ↗   ↘           ↗   ↘           ↗   ↑
       ╱       ↘       ╱       ↘       ╱     │
     (S) ──────> (5) <────────── (7) <───────┘
       ╲       ↗   ↘           ↗   ↘
         ↘   ↗       ↘       ↗       ↘
          (3) ──────────> (6) ──────────> (9)
```

#### Complete Queue & State Trace:

| Step | Current Node Processed | Action Taken & Neighbors Checked | Queue State ($Q$) |
| :---: | :--- | :--- | :--- |
| **1** | Init | Create queue $Q$. | `[ ]` |
| **2** | **Start at $S$** | Mark $S$ visited (dist 0), push $S$. | `[ S ]` |
| **3** | **Dequeue $S$** | Outgoing neighbors: $2, 5, 3$. All undiscovered $\to$ mark Blue, enqueue. | `[ 2, 3, 5 ]` |
| **4** | **Dequeue $2$** | Outgoing neighbors: $5$ (**already discovered $\to$ do NOT enqueue!**), $4$ (undiscovered $\to$ enqueue $4$). | `[ 3, 5, 4 ]` |
| **5** | **Dequeue $3$** | Outgoing neighbors: $5$ (**already discovered $\to$ do NOT enqueue!**), $6$ (undiscovered $\to$ enqueue $6$). | `[ 5, 4, 6 ]` |
| **6** | **Dequeue $5$** | Outgoing neighbor: $6$ (**already discovered $\to$ do NOT enqueue!**). | `[ 4, 6 ]` |
| **7** | **Dequeue $4$** | Outgoing neighbors: $5$ (already discovered), $8$ (undiscovered $\to$ enqueue $8$). | `[ 6, 8 ]` |
| **8** | **Dequeue $6$** | Outgoing neighbors: $7, 9$ (both undiscovered $\to$ enqueue $7, 9$). | `[ 8, 7, 9 ]` |
| **9** | **Dequeue $8$** | Outgoing neighbor: none (or $9$ already discovered $\to$ do NOT enqueue). | `[ 7, 9 ]` |
| **10**| **Dequeue $7$** | Outgoing neighbors: $4, 5, 8$ (**all already discovered $\to$ do NOT enqueue!**). | `[ 9 ]` |
| **11**| **Dequeue $9$** | Outgoing neighbors: $7, 8$ (**both already discovered $\to$ do NOT enqueue!**). | `[ ]` (Empty!) |

---

### Resulting BFS Spanning Tree (Slide 13)
The tree of discovery edges rooted at $S$ containing all reachable nodes:

```text
                  ( S ) [Root, dist = 0]
                 ╱  │  ╲
                v   v   v
              (2)  (5)  (3)    [Distance 1 / 1 Hop]
               │         │
               v         v
              (4)       (6)    [Distance 2 / 2 Hops]
               │        ╱ ╲
               v       v   v
              (8)     (7)  (9) [Distance 3 / 3 Hops]
```

#### Core BFS Properties (Slide 14):
1. **Systematic Discovery:** Systematically explores edges of $G$ to discover every vertex reachable from $S$.
2. **BFS Tree:** Creates a spanning tree rooted at $S$ containing all discovered vertices.
3. **Distance Invariant (Golden Rule):** **Discovers ALL vertices at distance $k$ from $S$ before discovering ANY vertices at distance $k+1$.**
4. **Shortest Path Guarantee:** In unweighted graphs, the path in the BFS tree from $S$ to $v$ is the **absolute shortest path** (minimum number of hops).

---

### B. Depth-First Search (DFS) & Tree Exploration (Slides 15 – 17)

A **Depth-First Search (DFS)** explores a path **all the way to a leaf (dead end) before backtracking** and exploring another path.

```text
                      (A)
                     ╱   ╲
                   (B)   (C)
                  ╱  ╲   ╱  ╲
                (D)  (E)(F) (G)
                    ╱  ╲    ╱ ╲
                  (H)  (I) (J)(K)
                 ╱│╲   ╱╲      │
               (L)(M)(N)(O)(P) (Q)
```

#### Exact Slide DFS Traversal Order:
$$\mathbf{A \to B \to D \to E \to H \to L \to M \to N \to I \to O \to P \to C \to F \to G \to J \to K \to Q}$$

#### Why is $N$ found before $J$?
* In DFS, after visiting $A$, it dives into the left subtree rooted at $B$.
* From $B$, it explores $D$ (leaf, dead end), backtracks to $B$, dives into $E \to H \to L$ (leaf).
* Backtracks to $H$, visits $M$ (leaf), backtracks to $H$, visits **$N$**.
* Because $N$ is inside the left subtree of $A$, DFS finishes exploring **all descendants of $B$** ($L, M, N, I, O, P$) **before it ever visits $C$ and reaches $J$!**
* Therefore, **$N$ is discovered long before $J$**.

---

### C. Explicit Stack-Based DFS Trace (Slides 70 – 78 Deconstruction)

While BFS uses a FIFO Queue, **iterative DFS uses a LIFO Stack**. The newly uploaded slides provide an exact visual trace of DFS using an explicit stack on a weighted graph.

```text
The Graph (Nodes: S, A, B, C, D, E, F, G, H):

          (A) ───3─── (D) ───5─── (F)
         ╱           ╱           ╱ ╲
        3           4           6   5
       ╱           ╱           ╱     ╲
     (S) ───6─── (B) ───9─── (G)      (G)
       ╲           ╲                 ╱
        2           2               8
         ╲           ╲             ╱
          (C) ───1─── (E) ───5─── (H)
```

#### The LIFO Stack Neighbor Ordering Pattern:
Because a Stack is **Last-In, First-Out (LIFO)**:
* To explore neighbors in preferred order (e.g., $A$ before $B$ before $C$), we **push neighbors in REVERSE order onto the stack**:
  * Pushing $C$, then $B$, then $A \implies \mathbf{A}$ **sits at the TOP of the stack** and is popped first!

---

#### Step-by-Step Stack Trace Table (Slides 70 – 78):

| Slide | Action / Event | Active Node (Top) | Stack Contents (Left = Bottom, Right = Top) | Order of Visit |
| :---: | :--- | :---: | :--- | :--- |
| **70** | Start at source $S$ | $S$ | `[ S ]` | (Starting) |
| **71** | Pop $S$, visit $S$. Push neighbors $A, B, C$ (push $C, B$, then $A$ on top). | $A$ | `[ S \| C \| B \| A ]` | `S` |
| **72** | Pop $A$, visit $A$. Neighbor of $A$ is $D$. Push $D$ on top. | $D$ | `[ S \| C \| B \| A \| D ]` | `S  A` |
| **73** | Pop $D$, visit $D$. Neighbors of $D$ are $B$ (already in stack) and $F$. Push $F$ on top. | $F$ | `[ S \| C \| B \| A \| D \| F ]` | `S  A  D` |
| **74** | Pop $F$, visit $F$. Neighbors of $F$ are $G$ and $E$. Push $G$, then push $E$ on top! | $E$ | `[ S \| C \| B \| A \| D \| F \| G \| E ]` | `S  A  D  F` |
| **75** | Pop $E$, visit $E$. Neighbors of $E$ are $C, B$ (in stack), and $H$. Push $H$ on top! | $H$ | `[ S \| C \| B \| A \| D \| F \| G \| E \| H ]` | `S  A  D  F  E` |
| **76** | Pop $H$, visit $H$. Neighbor of $H$ is $G$ (already on stack). No new unvisited neighbors. | $H$ | `[ S \| C \| B \| A \| D \| F \| G \| E \| H ]` | `S  A  D  F  E  H` |
| **78** | $H$ finishes (dead end). Stack backtracks and pops next element on top: $\mathbf{G}$! Visit $G$. | $G$ | `[ S \| C \| B \| A \| D \| F \| G \| E \| H ]` | `S  A  D  F  E  H  G` |

---

#### Key Observations of the Stack Pattern:
1. **The Deep Dive:** Notice how the search goes $S \to A \to D \to F \to E \to H$ without touching $B$ or $C$, because new neighbors keep getting pushed directly onto the top of the stack and popped immediately.
2. **Backtracking via Stack Pop:** When $H$ has no undiscovered neighbors to push, the algorithm naturally "backtracks" by popping whoever was waiting on top of the stack ($G$, which was pushed back when visiting $F$ in Slide 74).
3. **Pending Nodes:** $B$ and $C$ remain safely preserved deep in the stack (`[ S | C | B ... ]`) and will only be popped if all paths from $A$ and its descendants are fully exhausted.
4. **Resulting DFS Tree Edges:**
   $$\mathbf{S \to A \to D \to F \to E \to H \quad \text{and} \quad F \to G}$$

---

### D. BFS vs. DFS: The Trade-off & Family Tree Problem (Slide 18)

Depending on the problem domain, either BFS or DFS can be dramatically more efficient:

#### Slide Problem: The Family Tree
> *"Consider your family tree. If you are searching for some of your sibling's cousins, it would be safe to assume that person is at the bottom of the tree (youngest generation). Which approach is better in this case?"*

#### Analysis:
1. **Structure of Family Tree:**
   * Top levels = Ancient ancestors (great-grandparents, grandparents).
   * Middle levels = Parents, aunts, uncles.
   * Bottom level = Siblings, first cousins, second cousins.
2. **If you use BFS:**
   * BFS searches level-by-level (all grandparents, then all aunts/uncles, then finally cousins).
   * It visits every single ancestor across the entire family tree before checking the cousin generation.
3. **If you use DFS:**
   * DFS dives straight down to the bottom generation in a single branch in $O(h)$ steps.
   * However, if DFS dives down the wrong ancestral line, it will search that distant branch thoroughly before backtracking.
4. **Conclusion:**
   * If you know the target is near the **bottom (deep)**, DFS or depth-targeted search dives deep quickly.
   * If the target is **shallow (few hops from start)**, BFS finds it immediately without getting lost in deep branches.
   * In the worst case, **both algorithms have the exact same time complexity: $O(|V| + |E|)$** because both may need to visit all vertices and edges.

---

### D. Practical Applications of Graph Traversals (Slide 19)

1. **Determining Connectedness:** Running BFS/DFS from $s$ reveals whether all vertices can be reached (connected graph) or identifies individual connected components.
2. **Constructing Spanning Trees:** Builds a BFS or DFS tree/forest representing reachability.
3. **Determining Path Length:** Computes exact hop distances from one vertex to all others.
4. **Single-Source Shortest Path (SSSP):** BFS guarantees finding the path with the minimum number of hops from $s$ to $v$. *(The exact algorithm of PaperTrail `related <h>`!)*
5. **Cycle Detection:** DFS detects back-edges pointing to active ancestors on the call stack. *(The exact algorithm of PaperTrail Day 6 embed cycle detection!)*

---

## 21. The Master Bridge to PaperTrail Day 5 (Section 5.8)

In PaperTrail:

```text
   [recipes.txt] ───────────────> [breakfast.txt]
         │                              │
         │                              │
         ▼                              ▼
   [shopping.txt] ──────────────> [market.txt]
```

1. **Vertices ($V$):** Every live document (identified by `FileID`). At most 50 documents.
2. **Directed Edges ($u \to v$):** Document $u$ contains `[[v]]` (e.g. `[[breakfast.txt]]`).
3. **Edge Reference Counting:** An edge is stored as `(otherFileId, count)` because a document can link to another multiple times (e.g., `[[recipes.txt]] and [[recipes.txt]]` has count 2).
4. **In-Degree / Incoming List:** The **`backlinks`** command (prints all documents pointing into the open document).
5. **Out-Degree / Outgoing List:** The **`related <h>`** command (runs **BFS** using `RingQueue` along outgoing links up to $h$ hops).
6. **Orphans:** Documents with **In-Degree = 0** (no incoming links, like isolated vertex $G$).
7. **Broken:** An edge pointing to a document that does not exist in the system (kept in an unresolved list).
8. **Embed Cycle Prevention (Day 6):** Uses DFS to detect **directed cycles** before allowing an embed.

---

## 22. Master Final Exam & Project Revision Cheat Sheet

```text
================================================================================
                    GRAPH THEORY EXAM QUICK REFERENCE
================================================================================

1. FORMULAS:
   * Max edges in simple undirected graph:  |E| <= |V|(|V|-1) / 2 = O(|V|^2)
   * Handshaking Lemma (Undirected):        SUM(deg(v)) = 2 * |E|
   * Handshaking Lemma (Directed):          SUM(in-deg(v)) = SUM(out-deg(v)) = |E|
   * Tree edge formula:                     |E| = |V| - 1  (Connected + Acyclic)
   * Forest formula:                        Number of Trees = |V| - |E|
   * Cut edge in tree/forest:               Always adds +1 tree to the forest

2. REPRESENTATIONS:
   * Adjacency Matrix:
     - Space: O(|V|^2)
     - Edge lookup: O(1)
     - Find neighbors: O(|V|)
     - Best for: Dense graphs
     - Undirected matrix: Symmetric (A[i,j] = A[j,i]), diagonal = False (no loops)
     - Directed matrix: Asymmetric; Row = Out-degree, Column = In-degree
   * Adjacency List:
     - Space: O(|V| + |E|)
     - Edge lookup: O(deg(u))
     - Find neighbors: O(deg(u))
     - Best for: Sparse graphs (like PaperTrail documents)

3. TRAVERSAL TAXONOMY:
   * Walk:       Vertices CAN repeat, Edges CAN repeat.
   * Trail:      Vertices CAN repeat, Edges CANNOT repeat.
   * Path:       Vertices CANNOT repeat (Simple Path).
   * Closed Walk:Start == End, Vertices & Edges CAN repeat.
   * Circuit:    Closed Trail (Start == End, Edges CANNOT repeat).
   * Cycle:      Closed Path (Start == End, No internal repeats).
   * Loop:       Self-edge {v, v}.

4. CLASSICAL PROBLEMS:
   * Euler Tour:        Traverse every EDGE once. (All degrees must be EVEN). Fast O(V+E).
   * Hamiltonian Cycle: Visit every VERTEX once. NP-Complete. (Knight's Tour).
   * TSP:               Min weight Hamiltonian cycle. NP-Hard.
   * MST:               Min weight tree connecting all vertices (|V|-1 edges).
                        Kruskal O(E log E) & Prim O(E log V).
   * SSSP:              Shortest path from source. Unweighted -> BFS O(V+E);
                        Non-negative weighted -> Dijkstra O((V+E)log V).

5. PAPERTRAIL DAY 5 & 6 MAPPING:
   * Vertices = Live FileIDs (at most 50)
   * Edges = Wiki-links [[target.txt]] with reference count
   * In-degree = backlinks
   * Out-degree = forward links
   * Orphans = Files with In-degree == 0
   * BFS (RingQueue) = related <h> (unweighted shortest paths)
   * DFS = Embed cycle detection (Day 6)
================================================================================
```

---

## 23. Graph Search Algorithms: Developer's Guide & Advanced Pathfinding

*(Synthesized from Vlasta Pavicic's Developer Guide & Graph Theory Handbook)*

Graph search algorithms form the core backbone of production applications: from social network analysis and route planning to web crawling and recommendation systems.

```text
                     GRAPH SEARCH ALGORITHMS
                                │
        ┌───────────────────────┴───────────────────────┐
        ▼                                               ▼
BASIC SEARCH ALGORITHMS                         ADVANCED SHORTEST PATHS
1. Breadth-First Search (BFS)                   1. Dijkstra's Algorithm
   - Level-wise exploration                        - Non-negative weights
   - Queue-driven (FIFO)                           - Greedy / Min-Heap
   - Unweighted shortest path                      - O((V + E) log V)
2. Depth-First Search (DFS)                     2. Bellman-Ford Algorithm
   - Branch-exhaustive exploration                 - Handles negative edge weights
   - Stack-driven / Recursion                      - Detects negative cycles
   - Pre-order, In-order, Post-order               - O(V * E)
```

---

### A. Graph Taxonomy for Developers

1. **Directed Graphs (Digraphs):**
   * Edges have a designated source and target: $u \to v$.
   * *Applications:* Web page hyperlinks, task dependencies, social media follower graphs (Twitter, Instagram).
2. **Undirected Graphs:**
   * Relationships are bidirectional / symmetric: $\{u, v\}$.
   * *Applications:* Mutual friendships (Facebook, LinkedIn), physical network links.
3. **Weighted Graphs:**
   * Edges carry numerical values (weights) representing cost, distance, latency, or capacity.
   * *Applications:* GPS route navigation, airline pricing, network packet routing.
4. **Bipartite Graphs:**
   * Vertices can be partitioned into two disjoint sets $V_1$ and $V_2$ such that every edge connects a node in $V_1$ to a node in $V_2$ (no edges between nodes in the same set).
   * *Applications:* Recommendation engines (Users $\leftrightarrow$ Products), course registration (Students $\leftrightarrow$ Courses), job matching (Applicants $\leftrightarrow$ Skills).
5. **Cyclic vs. Acyclic Graphs:**
   * **Cyclic:** Contains at least one path that starts and ends at the same node.
   * **Acyclic (DAG):** Contains zero cycles. Crucial for topological sorting, task scheduling, and parse trees.

---

### B. DFS Traversal Strategies in Tree Structures

When traversing hierarchical/tree graphs with DFS, the timing of node processing defines three fundamental strategies:

```text
               [ Root (A) ]
               ╱          ╲
        [ Left (B) ]   [ Right (C) ]
```

1. **Pre-Order DFS (Node $\to$ Left $\to$ Right):**
   * Process (visit/print) the current node **before** traversing its children.
   * *Applications:* Cloning/copying tree structures, serializing/saving documents, directory tree indentation printing.
2. **In-Order DFS (Left $\to$ Node $\to$ Right):**
   * Process the left subtree, **then** process the current node, **then** traverse the right subtree.
   * *Applications:* Binary Search Trees (BST) — visits all elements in strictly **ascending sorted order**.
3. **Post-Order DFS (Left $\to$ Right $\to$ Node):**
   * Recursively process all children **before** processing the parent node.
   * *Applications:* Bottom-up tree evaluation, mathematical expression parse trees (RPN / Postfix), directory disk size calculation (must sum child folder sizes before parent folder size), deleting a tree safely.

---

### C. Advanced Shortest Path Algorithms

#### 1. Dijkstra's Algorithm (Greedy Single-Source Shortest Path)
* **Precondition:** All edge weights **must be non-negative** ($w(u, v) \ge 0$).
* **Mechanism:**
  * Maintains tentative distance array `distances[V]` initialized to $\infty$, with `distances[start] = 0`.
  * Uses a **Min-Heap (Priority Queue)** storing pairs `(distance, vertex)`.
  * Greedily extracts the node with the minimum tentative distance, marks it settled, and relaxes all its outgoing edges:
    $$\text{If } \text{distances}[u] + w(u, v) < \text{distances}[v] \implies \text{distances}[v] = \text{distances}[u] + w(u, v)$$
* **Complexities:**
  * Adjacency Matrix: $O(|V|^2)$
  * Adjacency List + Min-Heap: **$O((|V| + |E|) \log |V|)$**
* **Real-World Uses:** Link-state network routing (OSPF, IS-IS), Google Maps / GPS vehicle routing.

#### Pseudocode:
```text
function dijkstra(graph, start):
    distances = array of size |V| filled with INFINITY
    distances[start] = 0
    priorityQueue.enqueue(start, priority=0)
    
    while priorityQueue is not empty:
        current = priorityQueue.dequeue()
        visited[current] = true
        
        for each (neighbor, weight) in graph.adjacentNodes(current):
            if not visited[neighbor]:
                newDist = distances[current] + weight
                if newDist < distances[neighbor]:
                    distances[neighbor] = newDist
                    priorityQueue.enqueue(neighbor, priority=newDist)
```

---

#### 2. Bellman-Ford Algorithm (Dynamic Programming Shortest Path)
* **Precondition:** Can handle **negative edge weights**, provided there are **no negative cycles**.
* **Negative Cycle Detection:** If a cycle has a negative total weight, an algorithm could loop infinitely to reduce distance to $-\infty$.
* **Mechanism:**
  * Relaxes **all $|E|$ edges** in the graph repeatedly for **$|V| - 1$ rounds**.
  * After $|V| - 1$ rounds, all shortest paths with up to $|V|-1$ edges are guaranteed to be converged.
  * **Pass $|V|$ (Verification Pass):** If any distance can *still* be reduced in round $|V|$, a **Negative Weight Cycle exists**!
* **Complexity:** **$O(|V| \cdot |E|)$** (slower than Dijkstra, but significantly more robust).
* **Real-World Uses:** Distance-vector network routing protocols (RIP, BGP), currency arbitrage detection in financial forex graphs.

#### Pseudocode:
```text
function bellmanFord(graph, start):
    distances = array of size |V| filled with INFINITY
    distances[start] = 0
    
    // Step 1: Relax all edges |V| - 1 times
    for i from 1 to |V| - 1:
        for each edge (u -> v, weight) in graph.edges:
            if distances[u] != INFINITY and distances[u] + weight < distances[v]:
                distances[v] = distances[u] + weight
                
    // Step 2: Check for negative-weight cycles
    for each edge (u -> v, weight) in graph.edges:
        if distances[u] != INFINITY and distances[u] + weight < distances[v]:
            report "Error: Graph contains a negative-weight cycle!"
            return NEGATIVE_CYCLE_DETECTED
```

---

### D. Production Performance Optimizations for Graph Search

1. **Heuristic Guidance ($A^*$ Search):**
   * Instead of exploring uniformly like Dijkstra, $A^*$ adds an admissible heuristic $h(u)$ estimating the distance to target:
     $$f(u) = g(u) + h(u)$$
   * Prioritizes nodes moving towards the goal, cutting search space by up to 90%.
2. **Search Pruning:**
   * Eliminating branches from exploration based on bounding conditions (e.g. hop limits like `related <h>` in PaperTrail, or $\alpha$-$\beta$ pruning in minimax game trees).
3. **Memoization / Path Caching:**
   * Caching shortest paths between high-degree hub nodes to eliminate redundant traversals in dynamic networks.
4. **Early Termination:**
   * In BFS/Dijkstra, terminating immediately when the destination node is dequeued rather than exhausting all reachable vertices.
   * In Bellman-Ford, tracking whether any distance was updated in the current pass; if no relaxations occurred, breaking early.

---

## 24. Day 5 Implementation & Adversarial Edge-Case Verification (`test/test5.h`)

The PaperTrail Day 5 Link Graph (`LinkEdge`, `UnresolvedLink`, `LinkVertex`, `LinkGraph`) uses direct `queueType<BfsItem>` from `Headers/queue.h` (circular buffer with dynamic doubling) and `stackType` from `Headers/stack.h`, with zero STL containers and zero memory leaks (verified under AddressSanitizer & UndefinedBehaviorSanitizer).

### Adversarial Edge Cases Audited & Hardened:

| Test ID | Scenario (from `graph.md` & PDF 5.8) | Bug Caught / Invariant Verified | Status |
| :--- | :--- | :--- | :--- |
| **Hard 5.11** | Self-loop `[[self.txt]]` | Must not infinite-loop in BFS, counts as in-degree 1 (not orphan), detaches cleanly on `rm`. | PASS |
| **Hard 5.12** | Cross-folder `rm` $\to$ `broken` $\to$ `restore` | **Caught Bug:** `detachDocument` previously stored bare `docName` instead of `docAbsPath` for cross-folder incoming links, breaking `restore` auto-healing. Fixed! | PASS |
| **Hard 5.13** | Folder subtree `rm food` & `restore 1` | **Caught Bug:** `handleRm` and `handleRestore` only handled single files, ignoring nested files inside folders. Added recursive `detachSubtree` & `healSubtree`. | PASS |
| **Hard 5.14** | Relative path auto-healing `[[sub/target.txt]]` | **Caught Bug:** `healUnresolvedLinks` only matched bare names or leading `/`. Fixed by resolving via `resolveTargetInTree`. | PASS |
| **Hard 5.15** | Malformed wiki syntax (`[[]]`, `[[[nested]]]`, `[[unclosed [[real.txt]]`) | **Caught Bug:** Empty `[[]]` inside text pushed `""`, and nested `[[` swallowed the real target. Hardened `parseWikiLinks`. | PASS |
| **Hard 5.16** | Diamond & multi-path BFS shortest distance | Node `C` reachable at dist 2 (two paths) and dist 3 (longer path) appears exactly once at dist 2. | PASS |
| **Hard 5.17** | Disconnected components & isolated vertices | BFS never leaks across components; orphans listed strictly in ascending `FileID` order. | PASS |
| **Hard 5.18** | Directed Handshaking Lemma ($\sum \text{in-deg} = \sum \text{out-deg} = |E|$) | Verified across multi-edges, decrements, and mid-cycle `rm` detachment. | PASS |
| **Hard 5.19** | Edge creation order preservation | Incrementing an existing edge preserves its original position; removing to 0 and re-adding appends it at the end. | PASS |
| **Hard 5.20** | Linking to a folder name `[[notes_dir]]` | Treated as unresolved/broken (folders are not live documents). | PASS |
| **Hard 5.21** | Max scale 50-doc chain ($h=49$) & star ($49$ neighbors) | Stresses `queueType` circular resizing and verifies exact hop distances `1..49` and `related 0`. | PASS |
| **Hard 5.22** | CLI overflow (`related 999999999999999999999`) & usage errors | **Caught Bug:** Signed int overflow risk in `handleRelated`. Clamped safely; all Section 5.13 usage errors verified. | PASS |

---

## 25. Days 6–10 Graph Subsystem & Parser Deep-Dive

### 25.1 Representation & Adjacency Model (PDF §5.8 Grounding)
The PaperTrail graph model implements the specification in Section 5.8 (Page 19):
* **Nodes / Vertices**: Every live document in the system tree is a vertex in the link graph, identified uniquely by `fileId`.
* **Directed Edges (`LinkEdge`)**:
  * An edge is a pair `(targetFileId, edgeWeight)`.
  * `targetFileId` stores the unique ID of the target document (`other FileID` in PDF).
  * `edgeWeight` represents the link multiplicity (`count` in PDF).
  * As stated in Section 5.8: *"An edge is (other FileID, count), because a document can link to the same target more than once; edges stay in the order they were first created."*
* **Double Adjacency Lists (`LinkVertex`)**:
  * `outgoingEdges`: Links originating from this document.
  * `incomingEdges`: Backlinks pointing into this document.
  * `unresolvedLinks`: Links inside this document pointing to targets not yet created in the directory tree.
  * Guarantees $O(1)$ response time for `backlinks` and linear exploration for `related <h>` BFS.

### 25.2 Supporting Graph Data Packets
1. **`BfsItem`**: Lightweight queue element `(fileId, distance)` used internally during breadth-first search traversal.
2. **`BrokenLinkInfo`**: Output carrier `(sourceFileId, sourceDisplay, targetName, typeStr)` used by the `broken` command, sorted in ascending `fileId` order.
3. **`RelatedResult`**: Formatted result element `(distance, displayDoc)` where `displayDoc` displays a bare name if the target is in the current folder, or an absolute path if in another folder.
4. **`UnresolvedLink`**: Stores raw string targets awaiting resolution when documents are created, forked, or restored.

### 25.3 Wiki-Link Tokenizer & Syntax Invariants
* **Two-Pointer Scan (`parseWikiLinks`)**: Scans lines in linear $O(N)$ time with strictly $O(1)$ auxiliary space (zero heap allocations), outperforming stack-based alternatives while avoiding nested-link corruption bugs on malformed input (e.g. `[[broken [[valid.txt]]`).
* **Plain Text Invariant (PDF §3.2 Page 4 & §3.1 Page 3)**:
  * Malformed or partial link syntax does not trigger command errors. Lines are saved normally into the document text.
  * Tokens failing validation (e.g. `[recipes.txt]`, `[[my notes]]`, `[[../x.txt]]`, `[ABV]]]`) are treated as plain text and ignored by the graph linker.
  * Brackets `[`, `]`, `{`, `}` are treated as word separators and discarded during text tokenization: *"link markup is ordinary text; the brackets just separate"*.



