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

## 2. Undirected Graphs & Fundamental Theorems

### Slide 1: Vertices Without Edges
```text
  v1         v2
                   v3
       v5
  v4          v6   v7
         v9
       v8
```
* $V = \{v_1, v_2, v_3, v_4, v_5, v_6, v_7, v_8, v_9\}$, $|V| = 9$, $|E| = 0$.
* In PaperTrail, this represents documents created with `new file.txt` before any `[[...]]` links are added.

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
* **Adjacency:** If an edge exists between $v_j$ and $v_k$, then $v_j$ is adjacent to $v_k$ and $v_k$ is adjacent to $v_j$.
* **Degrees:** $\text{deg}(v_4) = 2, \text{deg}(v_9) = 2, \text{deg}(v_8) = 1, \text{deg}(v_7) = 0$ (Isolated).

---

### Slide 3: Connected Cluster & Handshaking Lemma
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
* $V = \{A, B, C, D, E, F, G\}$ ($|V| = 7$), $|E| = 9$.
* Degrees: $\text{deg}(A)=3, \text{deg}(B)=4, \text{deg}(C)=3, \text{deg}(D)=3, \text{deg}(E)=4, \text{deg}(F)=1, \text{deg}(G)=0$.

#### Handshaking Lemma:
$$\sum_{v \in V} \text{deg}(v) = 2 \times |E|$$
$$3 + 4 + 3 + 3 + 4 + 1 + 0 = 18 = 2 \times 9$$

---

## 3. Maximum Edges Formula & Subgraphs

### Maximum Edges in an Undirected Graph:
$$|E| \le \binom{|V|}{2} = \frac{|V|(|V| - 1)}{2} = O(|V|^2)$$
* $|V| = 4 \implies |E|_{\max} = 6$
* $|V| = 7 \implies |E|_{\max} = 21$
* $|V| = 50 \implies |E|_{\max} = 1,225$

### Subgraph Invariant:
A **Subgraph** $G' = (V', E')$ has $V' \subseteq V$ and $E' \subseteq E$. Every edge in $E'$ **must connect vertices present in $V'$**. Every graph is a subgraph of itself.

---

## 4. Paths, Traversal Taxonomy, and Connectedness

### Path Length:
$$\text{Path Length} = \text{Number of EDGES} = (\text{Number of Vertices} - 1)$$

### Traversal Summary Table:
| Type | Repeated Vertices Allowed? | Repeated Edges Allowed? | Closed (Start == End)? |
| :--- | :--- | :--- | :--- |
| **Walk** | **YES** | **YES** | Optional |
| **Trail** | **YES** | **NO** | Optional |
| **Path (Simple Path)** | **NO** | **NO** | **NO** |
| **Closed Walk** | **YES** | **YES** | **YES** |
| **Circuit** | **YES** | **NO** | **YES** |
| **Cycle (Simple Cycle)** | **Only First & Last** | **NO** | **YES** |
| **Self-Loop** | Same vertex | Single edge $\{v, v\}$ | **YES** |

### Connectedness:
* **Connected Graph:** Every vertex can reach every other vertex.
* **Disconnected Graph:** Splits into independent **Connected Components** (e.g. isolated vertex $G$ forms its own component of size 1).

---

## 5. Trees (Acyclic Connected Graphs)

A **Tree** is a graph that satisfies two conditions:
1. **Connected** (a path exists between any two vertices).
2. **Acyclic** (contains NO cycles).

### Golden Properties of Trees:
1. **Unique Path:** Between any two vertices, there is **exactly ONE unique simple path**.
2. **Adding 1 edge creates a cycle:** Adding any edge between two vertices creates a cycle.
3. **Removing 1 edge disconnects the tree:** Cutting any edge splits the tree into two disjoint subgraphs.
4. **The Edge Formula:**
   $$|E| = |V| - 1$$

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
* **How to Root Any Tree:** Pick any vertex as Root (e.g. $A$). Its neighbors become its children ($C, D$). Recursively, each child's neighbors (other than its parent) become that child's children.
* **PaperTrail Analogy:** Our directory filesystem (`Tree1`) is an **N-ary Rooted Tree** rooted at `/`!

---

## 6. Forests

A **Forest** is an acyclic graph (a disjoint collection of trees).

### Forest Properties & Formulas:
1. **Edges:** $|E| < |V|$
2. **Number of Trees in a Forest:**
   $$\text{Number of Trees} = |V| - |E|$$
3. **Cutting an edge:** Removing 1 edge adds +1 tree to the forest.
4. **Slide Example:** Forest with $|V| = 22$ vertices and $|E| = 18$ edges:
   $$\text{Trees} = 22 - 18 = \mathbf{4 \text{ trees}}$$

---

## 7. Directed Graphs (Digraphs)

Edges have an explicit direction: $(u, v)$ means an arrow from $u$ to $v$.
$$(u, v) \ne (v, u)$$

```text
       v1 ──────────> v2
       │
       ▼
       v4 <────────── v8
       │
       ▼
       v5 <─────────> v3  (Mutual link: (v5,v3) and (v3,v5))
```

### In-Degree vs. Out-Degree:
* **Out-Degree ($\text{out-deg}$):** Number of arrows **leaving** the vertex.
* **In-Degree ($\text{in-deg}$):** Number of arrows **entering** the vertex.

#### Slide Example:
* $v_1$: $\text{in-deg}(v_1) = 0$ (source), $\text{out-deg}(v_1) = 2$
* $v_5$: $\text{in-deg}(v_5) = 2$, $\text{out-deg}(v_5) = 3$

### Handshaking Lemma for Digraphs:
$$\sum_{v \in V} \text{in-deg}(v) = \sum_{v \in V} \text{out-deg}(v) = |E|$$

---

## 8. Directed Paths, Cycles & Connectedness

* **Directed Path:** Sequence of vertices following arrow directions: $(v_1 \to v_4 \to v_5 \to v_3 \to v_5 \to v_2)$ (Length = 5).
* **Directed Cycle:** Path following arrows that returns to the start: $(v_8 \to v_4 \to v_5 \to v_8)$ (Length = 3).

### Strongly Connected vs. Weakly Connected:
| Type | Definition | Example from Slide |
| :--- | :--- | :--- |
| **Strongly Connected** | A directed path exists between **every pair** of vertices in both directions ($u \to v$ AND $v \to u$). | Subgraph $\{v_3, v_4, v_5, v_8\}$ is strongly connected. |
| **Weakly Connected** | Vertices are connected only if you **ignore arrow directions** (treat edges as undirected). | Subgraph $\{v_1, v_2, v_3, v_4, v_5, v_8\}$ is weakly connected ($v_1$ has no incoming edges). |

---

## 9. Weighted Directed Graphs & Representations

* In a weighted directed graph, $\text{Weight}(u \to v)$ does **not** have to equal $\text{Weight}(v \to u)$.
* **Adjacency Matrix ($O(|V|^2)$):** 2D array, fast $O(1)$ edge test, but wastes space for sparse graphs.
* **Adjacency List ($O(|V| + |E|)$):** Optimal for sparse graphs, stores only actual edges.

---

## 10. The Direct Bridge to PaperTrail Day 5 (Section 5.8)

In PaperTrail:

```text
   [recipes.txt] ───────────────> [breakfast.txt]
         │                              │
         │                              │
         ▼                              ▼
   [shopping.txt] ──────────────> [market.txt]
```

1. **Vertices ($V$):** Every live document (`FileID`). Maximum 50 documents.
2. **Directed Edges ($u \to v$):** Document $u$ contains `[[v]]` (e.g. `[[breakfast.txt]]`).
3. **In-Degree:** The **`backlinks`** command (all documents linking into current document).
4. **Out-Degree:** The **`related <h>`** command (runs **BFS** using `RingQueue` along outgoing edges up to $h$ hops).
5. **Orphans:** Documents with **In-Degree = 0** (no incoming links).
6. **Broken:** An edge pointing to a non-existent document name.
7. **Embed Cycle Prevention (Day 6):** Uses DFS to detect **directed cycles** before adding an embed.
