# Contributing a solution

Thanks for helping finish the 108-problem bank! Problems `017`–`108` are
practice stubs with a full statement, sample input/output, a pattern hint
and a `TODO:` marker. Pick any pending problem from
[PROGRESS.md](PROGRESS.md) and solve it.

## Steps

1. **Fork** this repo and clone your fork:
   ```bash
   git clone https://github.com/<your-username>/dsa-grind.git
   cd dsa-grind
   ```
2. **Solve** the problem in its `.c` file (and add/improve the Java mirror
   if the problem has one). Keep the header comment block, solve honestly
   with the hinted pattern, and **remove the `TODO:` marker** when done.
3. **Test it** — compile and run the sample from the header comment:
   ```bash
   gcc 01-arrays/001-two-sum.c -o two-sum
   ./two-sum        # or .\two-sum.exe on Windows
   ```
4. **Mark it done** with the tracker — it re-compiles your file, records
   today's date, and regenerates `PROGRESS.md` + the dashboard:
   ```bash
   python progress.py done 017
   ```
5. **Push and open a pull request** with a clear title, e.g.
   `Solve 017: Container With Most Water`.

## Guidelines

- One problem per PR keeps reviews fast.
- No external libraries — C/Java standard library only, like the seed solutions.
- Match the existing style: stdin input with prompts, labelled output,
  complexity noted in the header comment.
- `python progress.py` (no arguments) shows overall %, per-topic bars,
  your streak, and what's next.

Happy grinding!
