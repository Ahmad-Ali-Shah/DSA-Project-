# Master Bloom Filters Reference Guide
### Based on Ben Langmead's Lecture Series (Johns Hopkins University, Department of Computer Science)

---

## 1. Conceptual Origin: From Hash Table to Bloom Filter (Pages 1 – 6)

A **Bloom Filter** (invented by Burton Howard Bloom in 1970) is a space-efficient, probabilistic data structure designed to test whether an element is a member of a set.

To understand why Bloom filters exist, consider what happens when we start with a standard **Hash Table** and progressively strip away components to minimize memory consumption:

```text
1. HASH TABLE:
   [Index] ──> [ Key | Value | Pointer ] ──> [ Key | Value | Pointer ]
   * Stores keys, stored values, and linked-list collision pointers.
   * Huge memory overhead per item.

2. HASH SET (Take away values):
   [Index] ──> [ Key | Pointer ] ──> [ Key | Pointer ]
   * Still stores keys and collision pointers.

3. TAKE AWAY KEYS (Take away keys):
   [Index] ──> [ Pointer ] ──> [ Pointer ]

4. BLOOM FILTER (Take away pointers):
   [ 0 | 1 | 0 | 0 | 1 | 0 | 1 | 1 | 0 | ... ]
   * Just a raw array of BITS (0s and 1s)!
   * No keys, no values, no pointers, no collision chains.
```

### The Trade-off:
* **Massive Space Reduction:** Uses a fraction of a byte per element (often 8 to 10 bits total per key).
* **The Cost:** We can no longer retrieve the original key, and false positives become possible.

---

## 2. Insertion in a Bloom Filter (Pages 7 – 10)

Let the Bloom filter be a bit array of size $n$, initialized entirely to zeroes:

```text
Bit Array (size n):
Index:  0   1   2   3   4   5   6   7   8   9  ...  n-1
Bits: [ 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | ... | 0 ]
```

### Insertion Rule:
To insert an item $x$:
1. Pass $x$ through hash function $h_1(x)$ which yields a bucket index in $[0, n-1]$.
2. Set the bit at index $h_1(x)$ to **1** (if it is not already 1).

```text
Insert x1:  h1(x1) = 3   ──> Bit 3 becomes 1
Insert x2:  h1(x2) = 7   ──> Bit 7 becomes 1
Insert x3:  h1(x3) = 12  ──> Bit 12 becomes 1
Insert x4:  h1(x4) = 12  ──> Bit 12 is ALREADY 1!
```

> [!NOTE]
> **Slide 10 Principle:** *"If already 1, this is a collision. Life goes on."*
> When a bit is already 1, it remains 1. We do not chain, rehash, or displace.

---

## 3. Querying & The One-Sided Error (Pages 11 – 13)

To check if an item $y$ is present in the set:
1. Hash $y$ using the exact same hash function: $h_1(y)$.
2. Inspect the bit at index $h_1(y)$.

```text
Case 1: Bit is 0
  * Item is DEFINITELY NOT PRESENT.
  * Why? If item y had been inserted, bit h1(y) would have been flipped to 1.
  * Guarantee: ZERO False Negatives!

Case 2: Bit is 1
  * Item MAY BE PRESENT, or it MAY BE A COLLISION.
  * Another item x could have set that bit to 1 previously.
  * Possibility: False Positives are possible!
```

### The One-Sided Error:
* **False Negative Rate = 0%** (Never says "not present" when it was inserted).
* **False Positive Rate > 0%** (Can say "present" when it was not inserted).
* *Randomized algorithms exploit one-sided errors via repeated independent trials (multiple hash functions).*

---

## 4. Multi-Hash Bloom Filters (Pages 14 – 18)

If we use only 1 hash function, the false positive rate equals the fraction of bits currently set to 1 ($p_1$). If 50% of the bits are set, false positive rate is 50%.

### Using $k$ Independent Hash Functions:
What if each item is checked against $k$ hash functions $h_1, h_2, \dots, h_k$?

```text
To query item z:
Check h1(z), h2(z), h3(z), ..., hk(z)

* If ANY of the k bits is 0:
  The item is GUARANTEED NOT in the set!

* If ALL k bits are 1:
  The item MAY be in the set (or we collided k times in a row).
```

### Error Reduction:
If an item is not present, the probability that a single bit check falsely returns 1 is $p_1$.
The probability that all $k$ independent hash functions falsely return 1 is:
$$\mathbf{P(\text{False Positive})} = p_1^k$$

* Increasing $k$ **reduces the false positive rate exponentially**!
* *Slide 18 Example:* If $p_1 = 50\% = 0.5$ and we use $k = 10$ hash functions:
  $$\text{Error Rate} = \left(\frac{1}{2}\right)^{10} = \frac{1}{1024} < 0.1\%!$$

---

## 5. Modern Bloom Filter: One Shared Bit Array with $k$ Hashes (Pages 19 – 21)

Rather than maintaining $k$ separate bit arrays, production Bloom filters use **one single unified bit array of size $n$** with $k$ hash functions:

```text
Unified Bit Array of size n:
[ 0 | 1 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 ]
  ^   ^           ^                           ^                   ^
      │           │                           │                   │
      set         set                         set                 set
      ▲           ▲                           ▲                   ▲
      │           │                           │                   │
     h1(x)       h2(x)                       h3(x)               h4(x)
                            [ Insert item x ]
```

### Operations:
1. **Insert($x$):**
   * Compute $h_1(x), h_2(x), \dots, h_k(x) \pmod n$.
   * Set `bitArray[h_i(x)] = 1` for all $i \in \{1, \dots, k\}$.
2. **Contains($y$):**
   * Compute $h_1(y), h_2(y), \dots, h_k(y) \pmod n$.
   * If `bitArray[h_i(y)] == 0` for **any** $i$, return `false` (definitely not present).
   * If all $k$ bits are 1, return `true` (probably present).

---

## 6. Mathematical Analysis & False Positive Derivation (Pages 22 – 27)

### Parameters:
* $n$ = Number of bits in the filter (bit array size).
* $m$ = Number of items inserted into the filter.
* $k$ = Number of hash functions.

### Step 1: Probability a Given Bit is Still 0
When hashing an item, the probability that a specific bit is **NOT** selected by one hash function is:
$$1 - \frac{1}{n}$$

Since we insert $m$ items, and each item is hashed $k$ times, there are a total of $mk$ hash insertions.
Assuming hash functions are independent and uniformly distributed, the probability that a specific bit is **still 0** after all $m$ items are inserted is:
$$p_0 = \left(1 - \frac{1}{n}\right)^{mk}$$

Consequently, the probability that a specific bit is **1** is:
$$p_1 = 1 - p_0 = 1 - \left(1 - \frac{1}{n}\right)^{mk}$$

---

### Step 2: False Positive Rate ($f$)
A false positive occurs when querying an item that was **never inserted**, but all $k$ of its hash locations happen to be 1:
$$f = p_1^k = \left(1 - p_0\right)^k = \left(1 - \left(1 - \frac{1}{n}\right)^{mk}\right)^k$$

---

### Step 3: Approximation Using $e$ (Taylor Series / Mercator Series)
We rewrite $\left(1 - \frac{1}{n}\right)^{mk}$ in terms of $e$:
$$\left(1 - \frac{1}{n}\right)^{mk} = e^{\ln\left[\left(1 - \frac{1}{n}\right)^{mk}\right]} = e^{mk \ln\left(1 - \frac{1}{n}\right)}$$

Recall the Taylor expansion (Mercator series) for $\ln(1 + x)$:
$$\ln(1 + x) = x - \frac{x^2}{2} + \frac{x^3}{3} - \dots$$
When $x = -\frac{1}{n}$ and $n$ is reasonably large (e.g. $n \ge 1000$), $\frac{1}{n}$ is very small, so higher-order terms are negligible ($< 10^{-6}$):
$$\ln\left(1 - \frac{1}{n}\right) \approx -\frac{1}{n}$$

Substituting this into the exponent:
$$e^{mk \left(-\frac{1}{n}\right)} = e^{-\frac{mk}{n}}$$

Therefore:
$$\mathbf{p_0 \approx e^{-\frac{mk}{n}} = \tilde{p}_0}$$
$$\mathbf{f \approx \left(1 - e^{-\frac{mk}{n}}\right)^k}$$

Where $\frac{m}{n}$ represents the ratio of data items to bit slots.

---

## 7. Optimizing $k$ (Pages 28 – 35)

How many hash functions $k$ should we choose for a fixed filter size $n$ and item count $m$?

```text
Trade-off:
* If k is TOO SMALL:
  - We don't get enough compounding of p1^k.
  - False positive rate remains high.

* If k is TOO LARGE:
  - Each item sets too many bits.
  - The filter quickly becomes clogged with 1s (p1 -> 1).
  - False positive rate explodes.
```

There is an optimal value $k^*$ that minimizes the false positive rate $f$:

```text
False Positive Rate (f)
     ^
     │  \                               /
     │   \                             /
     │    \                           /
     │     \                         /
     │      \                       /
     │       `._                 _.'
     │          `--.__  k*  __.-'
     │                `---'
     └─────────────────────────────────────> k (# of hashes)
```

---

### Calculus Derivation of Optimal $k^*$ (Slides 30 – 32):
We wish to minimize:
$$f(k) = \left(1 - e^{-\frac{mk}{n}}\right)^k$$
To make differentiation manageable, take the natural logarithm first:
$$\ln f = k \ln\left(1 - e^{-\frac{mk}{n}}\right)$$

Differentiate with respect to $k$ using the product rule:
$$\frac{d}{dk}[\ln f] = \frac{d}{dk}[k] \cdot \ln\left(1 - e^{-\frac{mk}{n}}\right) + k \cdot \frac{d}{dk}\left[\ln\left(1 - e^{-\frac{mk}{n}}\right)\right]$$
$$= 1 \cdot \ln\left(1 - e^{-\frac{km}{n}}\right) + k \cdot \left(\frac{\frac{m}{n} e^{-\frac{km}{n}}}{1 - e^{-\frac{km}{n}}}\right)$$
$$= \ln\left(1 - e^{-\frac{km}{n}}\right) + \frac{km}{n} \cdot \frac{e^{-\frac{km}{n}}}{1 - e^{-\frac{km}{n}}}$$

Set the derivative equal to **0** to find the minimum:
$$\ln\left(1 - e^{-\frac{km}{n}}\right) + \frac{km}{n} \cdot \frac{e^{-\frac{km}{n}}}{1 - e^{-\frac{km}{n}}} = 0$$

Let $u = e^{-\frac{km}{n}}$. The equation becomes:
$$\ln(1 - u) + \frac{km}{n} \cdot \frac{u}{1 - u} = 0$$
Notice what happens when $u = \frac{1}{2}$:
$$e^{-\frac{km}{n}} = \frac{1}{2} \implies -\frac{km}{n} = \ln\left(\frac{1}{2}\right) = -\ln 2 \implies \frac{km}{n} = \ln 2$$
Substitute back:
$$\ln\left(1 - \frac{1}{2}\right) + \ln 2 \cdot \frac{1/2}{1 - 1/2} = \ln\left(\frac{1}{2}\right) + \ln 2 \cdot 1 = -\ln 2 + \ln 2 = 0 \quad \text{(Exact 0!)}$$

Therefore, the derivative is zero when:
$$\mathbf{k^* = \ln 2 \cdot \frac{n}{m} \approx 0.693 \cdot \frac{n}{m}}$$

---

### Slide 33 Example: $n/m = 10$ (10 bits per item)
$$k^* = \ln 2 \cdot 10 = 0.6931 \times 10 = \mathbf{6.93 \approx 7 \text{ hash functions}}$$
At $n/m = 10$ and $k = 7$:
$$f \approx \left(1 - e^{-\frac{7}{10}}\right)^7 = (1 - e^{-0.7})^7 \approx (1 - 0.4966)^7 = (0.5034)^7 \approx \mathbf{0.00819 \ (0.82\%)}$$
*(This exact formula is tested in PaperTrail `fptest bloom` and used in Section 5.10!)*

---

### The 50% Fullness Theorem (Slides 34 – 35)
What fraction of the filter bits do we expect to be 1 when $k$ is chosen optimally?
From our derivation:
$$e^{-\frac{mk^*}{n}} = \frac{1}{2}$$
Since $\tilde{p}_0 = e^{-\frac{mk^*}{n}} = \frac{1}{2}$, the fraction of 0 bits is 50%, and:
$$\mathbf{\tilde{p}_1 = 1 - \tilde{p}_0 = 1 - \frac{1}{2} = 50\%}$$

> [!IMPORTANT]
> **The Golden Theorem of Optimal Bloom Filters:**
> When the number of hash functions $k$ is chosen optimally, **exactly 50% of the bits in the filter are set to 1, and 50% are set to 0**.
> * If $> 50\%$ bits are 1 $\implies$ The filter is overloaded (too many items or too large $k$).
> * If $< 50\%$ bits are 1 $\implies$ The filter is underutilized (too few hashes).

---

## 8. PaperTrail System Architecture Mapping

In PaperTrail, Bloom filters are used in three critical performance systems:

### 1. Commit Bloom Filters (Section 5.7.2)
* **Size:** Default 4 KB ($m = 32,768$ bits), $k = 3$.
* **Fast Path `search <word>`:**
  * Tests the queried word against the head Bloom filter of every live document.
  * If the filter returns 0 $\implies$ The word **definitely does not exist in this document**. The expensive B+ tree lookup is completely skipped!
  * If all filters return 0 $\implies$ Immediately prints `no matches` in $O(1)$ without touching any disk or B+ tree.
* **Filter Inheritance:**
  * New commit = copy of parent filter + bits of inserted/edited text.
  * Merge commit = bitwise OR of parent 1 & parent 2 filters. (Bits are never cleared $\implies$ guarantees 0 false negatives).

### 2. Similarity Shingles (Section 5.10)
* **Sizing Formula:** $m = 10n$ bits, $k = 7$ (derived from Langmead Slide 33: $k^* = \ln 2 \cdot 10 = 6.93$).
* Uses double hashing $h(i) = (h_1 + i \cdot h_2) \pmod m$ across 3-token shingles to compute Jaccard containment estimates in memory without full string comparisons.

### 3. Blocklist Counting Bloom Filter (Section 5.11)
* Standard Bloom filters cannot delete items (clearing a bit might delete another item sharing that bit).
* **Counting Bloom Filter:** Replaces single bits with **4-bit counters** ($0 \dots 15$).
  * Insertion increments $k$ counters (saturating at 15).
  * Deletion decrements $k$ counters (except counters at 15 are never decremented).
  * Allows fast rejection of unblocked words during document edits (`exactLookupsAvoided`).

---

## 9. Master Formula Cheat Sheet

| Metric | Formula |
| :--- | :--- |
| **Probability bit is 0** | $p_0 = (1 - 1/n)^{mk} \approx e^{-mk/n}$ |
| **Probability bit is 1** | $p_1 = 1 - p_0 \approx 1 - e^{-mk/n}$ |
| **False Positive Rate ($f$)** | $f = p_1^k \approx (1 - e^{-mk/n})^k$ |
| **Optimal Hash Functions ($k^*$)** | $k^* = \ln 2 \cdot \frac{n}{m} \approx 0.693 \cdot \frac{n}{m}$ |
| **Filter Size for Target $f$** | $n = -\frac{m \ln f}{(\ln 2)^2} \approx -1.44 \cdot m \log_2 f$ |
| **Optimal Filter Fullness** | Exactly **50% of bits set to 1** ($p_0 = p_1 = 0.5$) |
