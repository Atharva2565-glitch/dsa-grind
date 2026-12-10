# DSA Grind — Daily Problem Solving in C & Java

A daily data-structures & algorithms practice repo: one problem a day, solved cleanly in **C** first (the language of placement tests and lab exams), with **Java mirrors** for core problems so the same pattern is learned twice.

Started: December 2026 · Goal: 100 problems before placements.

## 🔥 Streak

<!-- Update the table below each day you solve.
     Tip: fill the date only after the program compiles AND runs correctly. -->

| Day | Date | Problem | Language | Done |
|---:|---|---|---|:---:|
| 1 | 2026-12-10 | 001 Two Sum | C + Java | ✅ |
| 2 | 2026-12-10 | 002 Maximum Subarray | C + Java | ✅ |
| 3 | 2026-12-10 | 003 Move Zeroes | C | ✅ |
| 4 | 2026-12-10 | 004 Majority Element | C | ✅ |
| 5 | 2026-12-10 | 005 Best Time to Buy and Sell Stock | C | ✅ |
| 6 | 2026-12-10 | 006 Valid Anagram | C | ✅ |
| 7 | 2026-12-10 | 007 Reverse String | C | ✅ |
| 8 | 2026-12-10 | 008 First Unique Character | C | ✅ |
| 9 | 2026-12-10 | 009 Binary Search | C + Java | ✅ |
| 10 | 2026-12-10 | 010 Search Insert Position | C | ✅ |
| 11 | 2026-12-10 | 011 Reverse Linked List | C + Java | ✅ |
| 12 | 2026-12-10 | 012 Linked List Cycle | C + Java | ✅ |
| 13 | 2026-12-10 | 013 Fibonacci Number | C | ✅ |
| 14 | 2026-12-10 | 014 Climbing Stairs | C | ✅ |
| 15 | 2026-12-10 | 015 Valid Parentheses | C | ✅ |
| 16 | 2026-12-10 | 016 Evaluate Reverse Polish Notation | C | ✅ |
| 17 |  | _next problem…_ |  | ⬜ |

**Current streak: 16 solved (seed run) — next: 1 problem/day.**

## 📚 Topics

| # | Topic | Problems | Folder |
|---:|---|---:|---|
| 1 | Arrays | 5 (`001`–`005`) | [`01-arrays/`](01-arrays/) |
| 2 | Strings | 3 (`006`–`008`) | [`02-strings/`](02-strings/) |
| 3 | Searching & Sorting | 2 (`009`–`010`) | [`03-searching-sorting/`](03-searching-sorting/) |
| 4 | Linked Lists | 2 (`011`–`012`) | [`04-linked-lists/`](04-linked-lists/) |
| 5 | Recursion & DP | 2 (`013`–`014`) | [`05-recursion-dp/`](05-recursion-dp/) |
| 6 | Stacks | 2 (`015`–`016`) | [`06-stacks/`](06-stacks/) |

Planned next: Hashing · Two Pointers · Trees (BFS/DFS) · Graphs · Greedy · Backtracking · Sliding Window · Heaps.

## 🧩 Problem list

| # | Problem | Difficulty | Key idea |
|---:|---|---|---|
| 001 | Two Sum | Easy | Brute force → hash-map upgrade |
| 002 | Maximum Subarray | Medium | Kadane's algorithm |
| 003 | Move Zeroes | Easy | Two pointers, in place |
| 004 | Majority Element | Easy | Boyer–Moore voting + verify |
| 005 | Best Time to Buy and Sell Stock | Easy | Track minimum, scan once |
| 006 | Valid Anagram | Easy | Frequency counting |
| 007 | Reverse String | Easy | Swap from both ends |
| 008 | First Unique Character | Easy | Frequency map, then scan |
| 009 | Binary Search | Easy | Halve the search space |
| 010 | Search Insert Position | Easy | Lower-bound binary search |
| 011 | Reverse Linked List | Easy | Three-pointer reversal |
| 012 | Linked List Cycle | Easy | Floyd's tortoise & hare |
| 013 | Fibonacci Number | Easy | Iterative DP, O(1) space |
| 014 | Climbing Stairs | Easy | DP: ways(n) = ways(n−1) + ways(n−2) |
| 015 | Valid Parentheses | Easy | Stack matching |
| 016 | Evaluate Reverse Polish Notation | Medium | Stack evaluation |

Every file starts with a comment block: problem, key idea, complexity and a sample input/output.

## ▶️ How to run

### C

```bash
gcc 01-arrays/001-two-sum.c -o two-sum
./two-sum
# or on Windows: .\two-sum.exe
```

### Java

```bash
javac 01-arrays/TwoSum.java
java -cp 01-arrays TwoSum
```

All programs read from stdin with prompts, validate input, and print a labelled result — so they can be tested by piping input:

```bash
printf "5\n1 2 3 4 5\n9\n" | ./two-sum
```

## ➕ Adding tomorrow's problem

1. Pick a problem (LeetCode/GFG/class sheet) and give it the next number.
2. Copy [`_template.c`](_template.c) into the right topic folder, rename it `017-problem-name.c`.
3. Fill the header comment (idea + complexity + sample).
4. Solve, compile, run the sample, tick the streak table above, commit.

```bash
git add .
git commit -m "Day 17: solve 017 <problem name>"
git push
```

## Author

**Atharva Suryawanshi** — BCA student & developer
Portfolio: https://atharva2565-glitch.github.io/code-with-atharva-portfolio/

## License

MIT — see [LICENSE](LICENSE).
