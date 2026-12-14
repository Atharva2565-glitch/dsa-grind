# Pattern Cheat Sheets

One page per skill: the pattern, when to recognize it, the skeleton idea,
and where to practice it in this repo. Read the pattern first, then solve
the linked problem **without looking at any solution** — recognizing the
pattern *is* the interview skill.

## First: read the constraints

Constraints quietly tell you the intended complexity:

| Constraint size | Likely intended approach |
|---|---|
| n ≤ 20 | Backtracking / bitmask / brute force over subsets |
| n ≤ 500 | O(n²) DP (LCS, edit distance, LIS) |
| n ≤ 5,000 | O(n²) DP or O(n log n) |
| n ≤ 10⁵ | O(n log n): sort, binary search, heap, hash map |
| n ≤ 10⁶ | O(n) or O(n log n) — never O(n²) |

## Universal checklist (before coding)

1. **State the pattern out loud** — "sorted array + pair sum → two pointers".
2. **Name the invariant** — what stays true while your loop runs?
3. **Edge cases** — empty input, single element, all duplicates, negative numbers, overflow.
4. **Complexity target** — derive it from the constraints (table above), then code to it.

---

## Arrays

| Pattern | When you see | Skeleton idea | Practice |
|---|---|---|---|
| Kadane's algorithm | "maximum sum subarray" | `dp = max(a[i], dp + a[i])` | [002](01-arrays/002-maximum-subarray.c) |
| Prefix/suffix products | "product except self", no division | left-product × right-product per index | [017](01-arrays/017-product-of-array-except-self.c) |
| Boyer–Moore voting | "element appearing > n/2 times" | cancel pairs: vote++, else vote−− | [004](01-arrays/004-majority-element.c) |
| Min-so-far scan | "best time to buy and sell" | track minimum price seen, maximize diff | [005](01-arrays/005-best-time-buy-sell-stock.c) |
| Reversal rotation | "rotate by k" | reverse all → reverse first k → reverse rest | [018](01-arrays/018-rotate-array.c) |
| Sort + sweep merge | overlapping "intervals" | sort by start; extend current if overlaps | [021](01-arrays/021-merge-intervals.c) |
| Spiral boundary walk | "spiral matrix" | shrink top/bottom/left/right bounds layer by layer | [020](01-arrays/020-spiral-matrix.c) |

## Strings

| Pattern | When you see | Skeleton idea | Practice |
|---|---|---|---|
| Frequency count | "valid anagram", "first unique" | count letters, compare / find count == 1 | [006](02-strings/006-valid-anagram.c), [008](02-strings/008-first-unique-character.c) |
| Two pointers palindrome | "valid palindrome" | left/right move inward, skip ignored chars | [023](02-strings/023-valid-palindrome.c) |
| Expand around center | "longest palindromic substring" | try every center (odd & even), expand while equal | [026](02-strings/026-longest-palindromic-substring.c) |
| KMP prefix function | "find pattern in text" | build LPS table; on mismatch fall back, never re-scan | [027](02-strings/027-find-first-occurrence.c) |
| Trim + reverse words | "reverse words in a string" | skip spaces → collect word → prepend/append in reverse | [028](02-strings/028-reverse-words-in-a-string.c) |

## Searching & Sorting

| Pattern | When you see | Skeleton idea | Practice |
|---|---|---|---|
| Classic binary search | sorted array, find exact/insert position | `lo/hi/mid` invariant: answer always inside [lo, hi] | [009](03-searching-sorting/009-binary-search.c), [010](03-searching-sorting/010-search-insert-position.c) |
| Lower/upper bound pair | "first and last position" | two binary searches: ≥ target and > target | [056](03-searching-sorting/056-find-first-and-last-position.c) |
| Rotated sorted array | sorted array, unknown pivot | one half is always fully sorted — decide which, then search it | [052](03-searching-sorting/052-search-in-rotated-sorted-array.c), [053](03-searching-sorting/053-find-minimum-in-rotated-sorted-array.c) |
| Binary search on answer | "minimum capacity / speed / days", feasibility monotonic | binary search the *answer*; check `can(mid)` in O(n) | [058](03-searching-sorting/058-koko-eating-bananas.c) |
| Dutch national flag | "sort 0s, 1s, 2s" in one pass | three regions: < lo, [lo..mid], unknown, > hi | [050](03-searching-sorting/050-sort-colors.c) |
| Quickselect / heap | "kth largest" | partition around pivot (avg O(n)) or keep heap of size k | [051](03-searching-sorting/051-kth-largest-element-in-an-array.c) |

## Linked Lists

| Pattern | When you see | Skeleton idea | Practice |
|---|---|---|---|
| Reverse in place | "reverse a linked list" | `prev/curr/next` three-pointer walk | [011](04-linked-lists/011-reverse-linked-list.c) |
| Slow/fast pointers | cycle, middle, nth-from-end | fast moves 2×; meeting point reveals cycle/middle | [012](04-linked-lists/012-linked-list-cycle.c), [060](04-linked-lists/060-remove-nth-node-from-end.c), [063](04-linked-lists/063-rotate-list.c) |
| Dummy head | merge/remove without head edge cases | `dummy.next` is the answer; tail pointer appends | [059](04-linked-lists/059-merge-two-sorted-lists.c) |
| Split + reverse + compare | "palindrome linked list" | find middle, reverse second half, compare both | [061](04-linked-lists/061-palindrome-linked-list.c) |
| Pointer rewiring pairs | "swap nodes in pairs", "odd-even list" | save `next` before rewiring; keep a `prev` anchor | [064](04-linked-lists/064-swap-nodes-in-pairs.c), [066](04-linked-lists/066-odd-even-linked-list.c) |

## Recursion & DP

Define these four things before writing any DP: **state** (what do the
indices mean?), **transition** (how does state depend on smaller states?),
**base case**, and **answer location**.

| Pattern | When you see | Skeleton idea | Practice |
|---|---|---|---|
| Memoized recursion | "number of ways", overlapping subproblems | plain recursion + cache keyed by state | [013](05-recursion-dp/013-fibonacci.c) |
| 1D linear DP | "climbing stairs", "max profit with choices" | `dp[i]` from `dp[i-1]`, `dp[i-2]`; keep last 2 vars (O(1) space) | [014](05-recursion-dp/014-climbing-stairs.c) |

## Stacks

| Pattern | When you see | Skeleton idea | Practice |
|---|---|---|---|
| Matching with a stack | parentheses / brackets | push opener; closer must match the top | [015](06-stacks/015-valid-parentheses.c) |
| Stack as evaluator | Reverse Polish / postfix | push operands, pop-and-compute on operators | [016](06-stacks/016-evaluate-reverse-polish-notation.c) |
| Monotonic stack | "next greater/smaller element", "largest rectangle in histogram" | maintain decreasing/increasing order; a new element pops everything it dominates | (pattern to know — no dedicated problem in this bank yet) |

## Hashing

| Pattern | When you see | Skeleton idea | Practice |
|---|---|---|---|
| Complement lookup | "two sum" pairs | store `value → index`; look up `target − value` | [001](01-arrays/001-two-sum.c) |
| XOR cancellation | "every number appears twice except one" | XOR all: pairs cancel to 0 | [030](07-hashing/030-single-number.c) |
| Count map | duplicates, ransom/ad frequencies | count chars/values, decrement on use | [029](07-hashing/029-contains-duplicate.c), [036](07-hashing/036-ransom-note.c) |
| Sorted signature key | "group anagrams" | sort the word → map key → word list | [034](07-hashing/034-group-anagrams.c) |
| Prefix-sum counts | "subarray sum equals k" | `count[prefix]`: subarrays ending here = `count[prefix − k]` | [035](07-hashing/035-subarray-sum-equals-k.c) |
| Sequence-start check | "longest consecutive sequence" | expand only if `x−1` is absent (each run counted once, O(n)) | [033](07-hashing/033-longest-consecutive-sequence.c) |

## Two Pointers & Sliding Window

| Pattern | When you see | Skeleton idea | Practice |
|---|---|---|---|
| Opposite ends (sorted pair) | pair/triple sum in a **sorted** array | `lo/hi`: sum too big → hi−−, too small → lo++; skip duplicates | [039](08-two-pointers-and-sliding-window/039-two-sum-ii-sorted-array.c), [040](08-two-pointers-and-sliding-window/040-three-sum.c) |
| Move the smaller side | container / trapping rain water | area limited by shorter wall; rain uses prefix/suffix maxes | [041](08-two-pointers-and-sliding-window/041-container-with-most-water.c), [042](08-two-pointers-and-sliding-window/042-trapping-rain-water.c) |
| Variable window (shrink) | "minimum size/length satisfying …" | grow right; while invalid, shrink left and update answer | [043](08-two-pointers-and-sliding-window/043-minimum-size-subarray-sum.c), [045](08-two-pointers-and-sliding-window/045-max-consecutive-ones-iii.c) |
| Window with counts | "longest substring without repeating" | last-seen index map, or shrink while a count is invalid | [044](08-two-pointers-and-sliding-window/044-longest-substring-without-repeating-characters.c) |
| Have/want window | "minimum window substring" | track formed/required counts; shrink only while formed == required | [046](08-two-pointers-and-sliding-window/046-minimum-window-substring.c) |

## Trees

| Pattern | When you see | Skeleton idea | Practice |
|---|---|---|---|
| Traversal orders | "inorder / preorder / postorder" | root-left-right · left-root-right · left-right-root | [067](09-trees/067-binary-tree-inorder-traversal.c), [068](09-trees/068-binary-tree-preorder-traversal.c), [069](09-trees/069-binary-tree-postorder-traversal.c) |
| BFS by levels | "level order", shortest depth | queue + snapshot size per level | [070](09-trees/070-binary-tree-level-order-traversal.c) |
| Return-the-height recursion | depth, diameter, balanced | function returns height; answer computed from left/right heights | [071](09-trees/071-maximum-depth-of-binary-tree.c), [077](09-trees/077-diameter-of-binary-tree.c), [073](09-trees/073-symmetric-tree.c) |
| BST bounds | "validate BST", "kth smallest in BST" | inorder of a BST is sorted; carry (min, max) bounds down | [075](09-trees/075-validate-binary-search-tree.c), [076](09-trees/076-kth-smallest-in-bst.c) |
| LCA return-up | "lowest common ancestor" | if root matches return root; search both sides; non-null both sides ⇒ root is LCA | [074](09-trees/074-lowest-common-ancestor.c) |
| Best-downward + global best | "maximum path sum" | return best downward path; update global with left+right+node | [078](09-trees/078-binary-tree-maximum-path-sum.c) |

## Graphs

| Pattern | When you see | Skeleton idea | Practice |
|---|---|---|---|
| Grid BFS/DFS flood | islands, flood fill, regions | mark visited **before** recursing (or the grid loops forever) | [079](10-graphs/079-number-of-islands.c), [080](10-graphs/080-flood-fill.c) |
| BFS = shortest unweighted | "minimum steps", rotting oranges | distance increases by 1 per BFS level — answer is the level | [082](10-graphs/082-rotting-oranges.c), [085](10-graphs/085-shortest-path-in-unweighted-graph.c) |
| Topological sort (Kahn) | prerequisites, course order | indegrees → queue of 0-degree nodes → peel; leftover ⇒ cycle | [081](10-graphs/081-course-schedule.c), [084](10-graphs/084-detect-cycle-in-directed-graph.c) |
| Clone with a map | copy graph with arbitrary pointers | `old → new` map so shared/cyclic references stay consistent | [086](10-graphs/086-clone-graph.c) |

## Greedy

| Pattern | When you see | Skeleton idea | Practice |
|---|---|---|---|
| Sort by end time | activity selection, bursting balloons | earliest finish leaves maximal room for the rest | [091](11-greedy/091-activity-selection.c), [090](11-greedy/090-minimum-number-of-arrows-to-burst-balloons.c) |
| Farthest-reach scan | jump game reachability | track farthest index reachable so far | [087](11-greedy/087-jump-game.c) |
| Level-by-level jumps | "minimum jumps" | expand one jump-range at a time; count levels | [088](11-greedy/088-jump-game-ii.c) |
| Total-diff reset | gas station circuit | if tank drops below 0, restart after this station (total ≥ 0 ⇒ answer exists) | [089](11-greedy/089-gas-station.c) |
| Ratio sort | fractional knapsack | sort by value/weight descending, take fractions | [092](11-greedy/092-fractional-knapsack.c) |

## Backtracking

Skeleton: `dfs(idx) { if done → record; for each choice { apply; dfs; undo } }`.

| Pattern | When you see | Skeleton idea | Practice |
|---|---|---|---|
| Choose/exclude subsets | all subsets | at each index: take it, or skip it — snapshot at the leaf | [093](12-backtracking/093-subsets.c) |
| Permutations with used[] | all orderings | boolean `used[]`; append unused, recurse, remove | [094](12-backtracking/094-permutations.c) |
| Combination sum | sum to target, reuse allowed | sorted candidates; prune when sum > target; reuse same index | [095](12-backtracking/095-combination-sum.c) |
| Position mapping | letter combinations | recursion depth = digit position; `%` and `/` pick letters | [096](12-backtracking/096-letter-combinations-of-a-phone-number.c) |
| Constraint sets | N-Queens | track used columns + both diagonals; place row by row | [097](12-backtracking/097-n-queens.c) |
| Mark/unmark grid | word search | mark cell visited, recurse 4-directionally, unmark on return | [098](12-backtracking/098-word-search.c) |

## Heaps

| Pattern | When you see | Skeleton idea | Practice |
|---|---|---|---|
| Size-k heap | top-k frequent / kth largest | min-heap of size k: keep the k best seen so far | [054](03-searching-sorting/054-top-k-frequent-elements.c) |
| Max-heap simulation | last stone weight | always combine the two largest (in C: max-heap or sort-descending list) | [100](13-heaps/100-last-stone-weight.c) |
| Two heaps | median of a stream | max-heap (lower half) + min-heap (upper half), sizes balanced | [101](13-heaps/101-find-median-from-data-stream.c) |
| Merge k heads | merge k sorted lists | heap holds each list's current head; pop smallest, push its next | [099](13-heaps/099-merge-k-sorted-lists.c) |

## Advanced DP

| Pattern | When you see | Skeleton idea | Practice |
|---|---|---|---|
| Unbounded knapsack | coin change (min coins / combos) | `dp[x] = min(dp[x−c] + 1)` for every coin c | [103](14-advanced-dp/103-coin-change.c) |
| LIS O(n²) / O(n log n) | longest increasing subsequence | `dp[i] = 1 + max(dp[j])` for j<i, or tails + binary search | [104](14-advanced-dp/104-longest-increasing-subsequence.c) |
| Skip/take rolling DP | house robber | `take = dp[i−2] + a[i]`, `skip = dp[i−1]`; keep 2 variables | [105](14-advanced-dp/105-house-robber.c) |
| Grid DP | unique paths in a grid | `dp[r][c] = dp[r−1][c] + dp[r][c−1]` | [106](14-advanced-dp/106-unique-paths.c) |
| Two-string DP | longest common subsequence | match → diag+1; else max(top, left) | [107](14-advanced-dp/107-longest-common-subsequence.c) |
| String decoding DP | decode ways | `dp[i]` from letter at i; guard leading zeros (the classic trap) | [108](14-advanced-dp/108-decode-ways.c) |

## Bit Manipulation

| Pattern | When you see | Skeleton idea | Practice |
|---|---|---|---|
| Brian Kernighan popcount | "number of 1 bits" | `while (n) { n &= n - 1; count++; }` — clears lowest set bit | [109](15-bit-manipulation/109-number-of-1-bits.c) |
| XOR cancel / range XOR | missing number, single number | `x ^ x = 0`, `x ^ 0 = x` — XOR all candidates, survivor remains | [110](15-bit-manipulation/110-missing-number.c), [030](07-hashing/030-single-number.c) |
| Single-set-bit test | "power of two / four" | `n > 0 && (n & (n - 1)) == 0` | [111](15-bit-manipulation/111-power-of-two.c) |
| Bit reversal loop | "reverse bits" | 32 fixed rounds: feed low bit of input into low bit of result | [112](15-bit-manipulation/112-reverse-bits.c) |
| DP on `i >> 1` | "count bits for 0..n" | `bits[i] = bits[i >> 1] + (i & 1)` | [113](15-bit-manipulation/113-counting-bits.c) |
| XOR + popcount | "hamming distance" | differing bits = popcount(x ^ y) | [114](15-bit-manipulation/114-hamming-distance.c) |
| Per-bit counts mod k | "appears thrice except one" | count ones per bit position over all numbers; `% 3` rebuilds the answer | [115](15-bit-manipulation/115-single-number-ii.c) |
| Common-prefix shift | "AND of range [m, n]" | shift both ends right together until equal; shift back left | [116](15-bit-manipulation/116-bitwise-and-of-numbers-range.c) |

---

**How to use this file:** before solving a problem, scan the tables and say
the pattern name out loud. After solving, come back and check you picked
the same pattern — that 10-second habit is what interviewers are testing.
