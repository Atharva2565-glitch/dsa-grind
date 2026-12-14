#!/usr/bin/env python3
"""
DSA Grind - progress tracker.

Solve a problem file, remove its TODO marker, then record it:

    python progress.py done 017        (or: complete / solve 017, or a slug)

The tracker verifies the file no longer contains TODO and compiles with
gcc (if available), saves the completion (with today's date) to
progress.json, and regenerates PROGRESS.md + progress-dashboard.html
+ docs/progress-badge.json (the shields.io endpoint badge in README).

Other commands:
    python progress.py                 overall status + next problem
    python progress.py list            all problems ([x] done / [ ] pending)
    python progress.py list --pending  only pending problems
    python progress.py report          regenerate PROGRESS.md + dashboard
    python progress.py undone 017      mark a problem pending again
    python progress.py done 017 --force  skip the TODO/compile checks

Works with Python 3.8+ standard library only. No dependencies.
"""

import argparse
import datetime
import json
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent
STATE_FILE = ROOT / "progress.json"
REPORT_FILE = ROOT / "PROGRESS.md"
DASHBOARD_FILE = ROOT / "progress-dashboard.html"
BADGE_FILE = ROOT / "docs" / "progress-badge.json"

# The seed run shipped with this repo: problems 001-016 are already solved.
SEED_NUMBERS = [f"{i:03d}" for i in range(1, 17)]
SEED_DATE = "2026-12-10"

PROBLEM_RE = re.compile(r"^(\d{3})-(.+)\.c$")
HEADER_RE = re.compile(
    r"^\s*\*\s*(\d{3})\.\s*(.+?)\s*\((Easy|Medium|Hard)\)", re.MULTILINE
)


TOPIC_TITLES = {
    "searching-sorting": "Searching & Sorting",
    "recursion-dp": "Recursion & DP",
    "advanced-dp": "Advanced DP",
    "two-pointers-and-sliding-window": "Two Pointers & Sliding Window",
}


def folder_title(folder_name):
    key = re.sub(r"^\d+-", "", folder_name)
    if key in TOPIC_TITLES:
        return TOPIC_TITLES[key]
    name = key.replace("-", " ").title().replace(" And ", " and ")
    return name


def scan_problems():
    problems = []
    for path in sorted(ROOT.glob("*/*.c")):
        m = PROBLEM_RE.match(path.name)
        if not m:
            continue
        num, slug = m.group(1), m.group(2)
        title, diff = slug.replace("-", " ").title(), ""
        try:
            text = path.read_text(encoding="utf-8", errors="ignore")
        except OSError:
            text = ""
        hm = HEADER_RE.search(text)
        if hm:
            title, diff = hm.group(2).strip(), hm.group(3)
        problems.append({
            "num": num,
            "slug": slug,
            "title": title,
            "difficulty": diff,
            "folder": path.parent.name,
            "topic": folder_title(path.parent.name),
            "path": path,
            "rel": f"{path.parent.name}/{path.name}",
        })
    problems.sort(key=lambda p: p["num"])
    return problems


def load_state(problems):
    if STATE_FILE.exists():
        try:
            data = json.loads(STATE_FILE.read_text(encoding="utf-8"))
            if isinstance(data, dict) and isinstance(data.get("solved"), dict):
                return data["solved"]
        except (ValueError, OSError):
            pass
    # First run / missing state: seed the shipped solutions as done.
    solved = {}
    by_num = {p["num"]: p for p in problems}
    for num in SEED_NUMBERS:
        if num in by_num:
            solved[num] = {"date": SEED_DATE, "file": by_num[num]["rel"]}
    return solved


def save_state(solved):
    STATE_FILE.write_text(
        json.dumps({"solved": solved}, indent=2, sort_keys=True) + "\n",
        encoding="utf-8",
    )


def find_gcc():
    found = shutil.which("gcc") or shutil.which("cc") or shutil.which("clang")
    if found:
        return found
    # Portable w64devkit previously used on the author's machine.
    candidate = ROOT.parent.parent / "w64kit" / "w64devkit" / "bin" / "gcc.exe"
    return str(candidate) if candidate.exists() else None


def compile_check(path):
    """Return (ok, message). ok=None means gcc was not available."""
    gcc = find_gcc()
    if not gcc:
        return None, "gcc not found - compile check skipped"
    with tempfile.TemporaryDirectory() as tmp:
        exe = str(Path(tmp) / "check")
        r = subprocess.run(
            [gcc, "-std=c99", "-Wall", "-Wextra", str(path), "-o", exe],
            capture_output=True, text=True, timeout=120,
        )
    if r.returncode != 0:
        return False, (r.stderr or r.stdout).strip()[:2000]
    return True, "compiles cleanly"


def bar(pct, width=24):
    filled = round(pct / 100 * width)
    return "[" + "#" * filled + "-" * (width - filled) + "]"


def compute_streak(solved):
    """Consecutive-day streak ending at the most recent solve date."""
    dates = sorted({v.get("date") for v in solved.values() if v.get("date")})
    if not dates:
        return 0, dates
    streak = 1
    for i in range(len(dates) - 1, 0, -1):
        try:
            d1 = datetime.date.fromisoformat(dates[i])
            d2 = datetime.date.fromisoformat(dates[i - 1])
        except ValueError:
            break
        if (d1 - d2).days == 1:
            streak += 1
        else:
            break
    return streak, dates


def summarize(problems, solved):
    total = len(problems)
    done = sum(1 for p in problems if p["num"] in solved)
    pct = round(done * 100 / total) if total else 0
    topics = {}
    for p in problems:
        t = topics.setdefault(p["topic"], {"folder": p["folder"], "total": 0, "done": 0})
        t["total"] += 1
        if p["num"] in solved:
            t["done"] += 1
    for t in topics.values():
        t["pct"] = round(t["done"] * 100 / t["total"]) if t["total"] else 0
    next_up = next((p for p in problems if p["num"] not in solved), None)
    streak, active_days = compute_streak(solved)
    return {
        "total": total, "done": done, "pct": pct, "topics": topics,
        "next_up": next_up, "streak": streak, "active_days": active_days,
    }


def regenerate(problems, solved):
    s = summarize(problems, solved)
    today = datetime.date.today().isoformat()

    # ---------- PROGRESS.md ----------
    lines = []
    lines.append("# DSA Grind - Progress Report")
    lines.append("")
    lines.append(f"_Auto-generated by `progress.py` on {today}. "
                 "Do not edit by hand - run `python progress.py report` after solving._")
    lines.append("")
    lines.append(f"## Overall: {s['done']}/{s['total']} solved ({s['pct']}%)")
    lines.append("")
    lines.append(f"`{bar(s['pct'], 30)}` {s['pct']}%")
    lines.append("")
    lines.append(f"- **Current streak:** {s['streak']} day(s)")
    lines.append(f"- **Active days:** {len(s['active_days'])}"
                 + (f" (first: {s['active_days'][0]}, last: {s['active_days'][-1]})"
                    if s['active_days'] else ""))
    if s["next_up"]:
        p = s["next_up"]
        lines.append(f"- **Next up:** `{p['num']}` {p['title']} "
                     f"({p['difficulty']}) - `{p['rel']}`")
    else:
        lines.append("- **Next up:** everything solved. Legend status.")
    lines.append("")
    lines.append("## By topic")
    lines.append("")
    lines.append("| Topic | Solved | Progress |")
    lines.append("|---|---:|---|")
    for topic in sorted(s["topics"], key=lambda t: s["topics"][t]["folder"]):
        t = s["topics"][topic]
        lines.append(f"| {topic} | {t['done']}/{t['total']} | "
                     f"`{bar(t['pct'], 16)}` {t['pct']}% |")
    lines.append("")
    lines.append("## All problems")
    lines.append("")
    for topic in sorted(s["topics"], key=lambda t: s["topics"][t]["folder"]):
        lines.append(f"### {topic}")
        lines.append("")
        lines.append("| # | Problem | Difficulty | Status |")
        lines.append("|---:|---|---|---|")
        for p in problems:
            if p["topic"] != topic:
                continue
            if p["num"] in solved:
                status = f"Done ({solved[p['num']].get('date', '?')})"
            else:
                status = "Pending"
            lines.append(f"| {p['num']} | [{p['title']}]({p['rel']}) "
                         f"| {p['difficulty']} | {status} |")
        lines.append("")
    lines.append("## How to update")
    lines.append("")
    lines.append("1. Solve the problem in its `.c` file and remove the TODO marker.")
    lines.append("2. Run: `python progress.py done 017` (number or slug).")
    lines.append("3. Commit `progress.json`, `PROGRESS.md` and the solution together.")
    lines.append("")
    REPORT_FILE.write_text("\n".join(lines), encoding="utf-8")

    # ---------- progress-dashboard.html ----------
    diff_stats = {}
    for p in problems:
        d = diff_stats.setdefault(p["difficulty"] or "Unknown", {"done": 0, "total": 0})
        d["total"] += 1
        if p["num"] in solved:
            d["done"] += 1
    data = {
        "done": s["done"], "total": s["total"], "pct": s["pct"],
        "streak": s["streak"], "activeDays": len(s["active_days"]),
        "diffStats": diff_stats,
        "generated": today,
        "topics": [
            {"name": t, "folder": s["topics"][t]["folder"],
             "done": s["topics"][t]["done"], "total": s["topics"][t]["total"],
             "pct": s["topics"][t]["pct"]}
            for t in sorted(s["topics"], key=lambda x: s["topics"][x]["folder"])
        ],
        "problems": [
            {"num": p["num"], "title": p["title"], "difficulty": p["difficulty"],
             "topic": p["topic"], "file": p["rel"],
             "done": p["num"] in solved,
             "date": solved.get(p["num"], {}).get("date", "")}
            for p in problems
        ],
    }
    html = DASHBOARD_TEMPLATE.replace("__DATA_JSON__", json.dumps(data))
    DASHBOARD_FILE.write_text(html, encoding="utf-8")

    # ---------- docs/progress-badge.json (shields.io endpoint) ----------
    if s["pct"] >= 75:
        color = "brightgreen"
    elif s["pct"] >= 50:
        color = "green"
    elif s["pct"] >= 25:
        color = "yellowgreen"
    elif s["pct"] > 0:
        color = "orange"
    else:
        color = "red"
    BADGE_FILE.parent.mkdir(parents=True, exist_ok=True)
    BADGE_FILE.write_text(json.dumps({
        "schemaVersion": 1,
        "label": "DSA Grind progress",
        "message": f"{s['done']}/{s['total']} solved ({s['pct']}%)",
        "color": color,
    }, indent=2) + "\n", encoding="utf-8")
    return s


def print_status(problems, solved):
    s = summarize(problems, solved)
    print(f"DSA Grind progress: {s['done']}/{s['total']} solved ({s['pct']}%)")
    print("Overall " + bar(s["pct"], 30) + f" {s['pct']}%")
    print(f"Streak: {s['streak']} day(s) | Active days: {len(s['active_days'])}")
    print()
    for topic in sorted(s["topics"], key=lambda t: s["topics"][t]["folder"]):
        t = s["topics"][topic]
        print(f"  {topic:<38} {t['done']:>3}/{t['total']:<3} {bar(t['pct'], 16)} {t['pct']}%")
    print()
    if s["next_up"]:
        p = s["next_up"]
        print(f"Next up: {p['num']} {p['title']} ({p['difficulty']}) -> {p['rel']}")
    else:
        print("All problems solved. Legend status.")


def find_problem(problems, ident):
    if not ident:
        return None
    ident = ident.strip()
    if ident.isdigit():
        num = f"{int(ident):03d}"
        for p in problems:
            if p["num"] == num:
                return p
        return None
    needle = ident.lower()
    for p in problems:
        if p["slug"].lower() == needle or p["num"] == needle:
            return p
    matches = [p for p in problems
               if needle in p["slug"].lower() or needle in p["title"].lower()]
    return matches[0] if len(matches) == 1 else None


def cmd_done(problems, solved, ident, force):
    p = find_problem(problems, ident)
    if not p:
        print(f"Error: no problem matches '{ident}'. "
              "Run `python progress.py list` to see all numbers.")
        return 2
    if p["num"] in solved and not force:
        print(f"Already done: {p['num']} {p['title']} "
              f"({solved[p['num']].get('date', '?')})")
        return 0
    if not force:
        text = p["path"].read_text(encoding="utf-8", errors="ignore")
        if re.search(r"TODO\s*:", text):  # the code marker, not header mentions
            print(f"Not marked done: {p['rel']} still contains a TODO marker.")
            print("Solve it first, remove the TODO, then run this command again.")
            print("(Use --force to mark done anyway.)")
            return 2
        ok, msg = compile_check(p["path"])
        if ok is False:
            print(f"Not marked done: {p['rel']} does not compile:\n{msg}")
            print("(Fix the errors, or use --force to mark done anyway.)")
            return 2
        if ok:
            print(f"Compile check: {msg}")
        else:
            print(f"Compile check skipped: {msg}")
    today = datetime.date.today().isoformat()
    solved[p["num"]] = {"date": today, "file": p["rel"]}
    save_state(solved)
    s = regenerate(problems, solved)
    print(f"Done: {p['num']} {p['title']} saved on {today}.")
    print(f"Progress: {s['done']}/{s['total']} ({s['pct']}%) {bar(s['pct'], 30)}")
    print("Regenerated PROGRESS.md, progress-dashboard.html and the README badge.")
    return 0


def cmd_undone(problems, solved, ident):
    p = find_problem(problems, ident)
    if not p:
        print(f"Error: no problem matches '{ident}'.")
        return 2
    if p["num"] not in solved:
        print(f"Already pending: {p['num']} {p['title']}")
        return 0
    del solved[p["num"]]
    save_state(solved)
    s = regenerate(problems, solved)
    print(f"Marked pending again: {p['num']} {p['title']}.")
    print(f"Progress: {s['done']}/{s['total']} ({s['pct']}%)")
    return 0


def cmd_list(problems, solved, mode):
    for p in problems:
        done = p["num"] in solved
        if mode == "done" and not done:
            continue
        if mode == "pending" and done:
            continue
        mark = "x" if done else " "
        date = f" ({solved[p['num']].get('date', '?')})" if done else ""
        print(f"[{mark}] {p['num']} {p['title']} ({p['difficulty']}) "
              f"[{p['topic']}]{date}")
    s = summarize(problems, solved)
    print(f"\n{s['done']}/{s['total']} solved ({s['pct']}%)")


def main(argv=None):
    parser = argparse.ArgumentParser(description="DSA Grind progress tracker")
    sub = parser.add_subparsers(dest="command")

    p_done = sub.add_parser("done", aliases=["complete", "solve", "add"],
                            help="mark a solved problem as done")
    p_done.add_argument("ident", help="problem number (017) or slug/name")
    p_done.add_argument("--force", action="store_true",
                        help="skip TODO and compile checks")

    p_undone = sub.add_parser("undone", aliases=["pending", "remove"],
                              help="mark a problem pending again")
    p_undone.add_argument("ident", help="problem number (017) or slug/name")

    p_list = sub.add_parser("list", help="list problems")
    p_list.add_argument("--pending", action="store_true")
    p_list.add_argument("--done", action="store_true")

    sub.add_parser("report", help="regenerate PROGRESS.md + dashboard + badge")
    sub.add_parser("status", help="show overall progress (default)")

    args = parser.parse_args(argv)
    problems = scan_problems()
    solved = load_state(problems)
    if not STATE_FILE.exists():
        save_state(solved)  # persist the seeded state on first run

    if args.command in ("done", "complete", "solve", "add"):
        return cmd_done(problems, solved, args.ident, args.force)
    if args.command in ("undone", "pending", "remove"):
        return cmd_undone(problems, solved, args.ident)
    if args.command == "list":
        mode = "pending" if args.pending else "done" if args.done else "all"
        cmd_list(problems, solved, mode)
        return 0
    if args.command == "report":
        s = regenerate(problems, solved)
        print(f"Report regenerated: {s['done']}/{s['total']} solved ({s['pct']}%).")
        print("Wrote PROGRESS.md, progress-dashboard.html and docs/progress-badge.json")
        return 0
    # default / status
    print_status(problems, solved)
    return 0


DASHBOARD_TEMPLATE = """<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta name="description" content="DSA Grind progress dashboard — 108 C & Java problems across arrays, hashing, trees, graphs and DP, with % complete, streak, and filters by topic, difficulty and status.">
<meta name="theme-color" content="#111111">
<meta property="og:type" content="website">
<meta property="og:title" content="DSA Grind - Progress Dashboard">
<meta property="og:description" content="108-problem C & Java DSA bank with an auto-generated progress dashboard: % complete, per-topic bars, streak, and topic/difficulty/status filters.">
<meta property="og:url" content="https://atharva2565-glitch.github.io/dsa-grind/progress-dashboard.html">
<meta property="og:image" content="https://atharva2565-glitch.github.io/dsa-grind/docs/social-preview.png">
<link rel="icon" href="data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 64 64'%3E%3Crect width='64' height='64' rx='14' fill='%23f04b22'/%3E%3Ctext x='32' y='45' font-family='monospace' font-size='34' font-weight='bold' text-anchor='middle' fill='%23ffffff'%3ED%3C/text%3E%3C/svg%3E">
<title>DSA Grind - Progress Dashboard</title>
<style>
  * { box-sizing: border-box; }
  body { margin:0; font-family: Arial, Helvetica, sans-serif; background:#070707; color:#e8e4de; }
  main { max-width: 960px; margin: 0 auto; padding: 28px 18px 60px; }
  .eyebrow { color:#f04b22; letter-spacing:.35em; font-family:Consolas,monospace; font-size:.72rem; margin:0; text-transform:uppercase; }
  h1 { font-size:2.4rem; margin:4px 0 2px; color:#fff; }
  .sub { color:#a8a29a; margin:0 0 18px; }
  .stats { display:grid; grid-template-columns:repeat(auto-fit,minmax(150px,1fr)); gap:10px; margin:18px 0; }
  .stat { background:#141414; border:1px solid #2b2926; border-radius:14px; padding:16px; }
  .stat b { display:block; font-size:1.7rem; color:#ff7a45; }
  .stat span { color:#a8a29a; font-size:.85rem; }
  .barwrap { background:#0a0a0a; border:1px solid #33312c; border-radius:999px; height:18px; overflow:hidden; }
  .barfill { height:100%; background:linear-gradient(90deg,#f04b22,#ff7a45); width:0; transition:width .6s ease; }
  h2 { color:#fff; margin:28px 0 10px; font-size:1.15rem; }
  .topic { display:grid; grid-template-columns:1fr auto; gap:4px 12px; background:#111; border:1px solid #26241f; border-radius:12px; padding:12px 14px; margin-bottom:8px; }
  .topic .barwrap { grid-column:1 / -1; height:10px; }
  .topic small { color:#8f8a81; }
  .controls { display:flex; gap:8px; flex-wrap:wrap; margin:14px 0; }
  input[type=search], select { background:#0a0a0a; border:1px solid #3a332c; color:#fff; border-radius:999px; padding:10px 14px; font-size:.95rem; }
  input[type=search] { flex:1; min-width:200px; }
  table { width:100%; border-collapse:collapse; font-size:.92rem; }
  th, td { text-align:left; padding:9px 10px; border-bottom:1px solid #26241f; }
  th { color:#a8a29a; font-size:.8rem; text-transform:uppercase; letter-spacing:.06em; }
  tr.done td:first-child { color:#ff7a45; font-weight:bold; }
  .pill { border-radius:999px; padding:3px 10px; font-size:.78rem; border:1px solid #3a332c; }
  .pill.done { background:linear-gradient(135deg,#f04b22,#ff7a45); color:#160b06; border-color:transparent; font-weight:bold; }
  .pill.pending { color:#a8a29a; }
  code { color:#ffb59d; font-family:Consolas,monospace; font-size:.82rem; }
  a { color:#ff7a45; }
  @media (prefers-reduced-motion: reduce) { .barfill { transition:none; } }
</style>
</head>
<body>
<main>
  <p class="eyebrow">Atharva's</p>
  <h1>DSA Grind Progress</h1>
  <p class="sub">Generated by <code>python progress.py report</code> - open this file any time to see where you stand. Read the <a href="https://github.com/Atharva2565-glitch/dsa-grind/blob/main/CHEAT-SHEETS.md">pattern cheat sheets</a> or browse the <a href="https://github.com/Atharva2565-glitch/dsa-grind">GitHub repo</a>.</p>
  <div class="stats">
    <div class="stat"><b id="stPct">0%</b><span>overall complete</span></div>
    <div class="stat"><b id="stDone">0</b><span>solved</span></div>
    <div class="stat"><b id="stStreak">0</b><span>day streak</span></div>
    <div class="stat"><b id="stDays">0</b><span>active days</span></div>
    <div class="stat"><b id="stEasy">0/0</b><span>Easy solved</span></div>
    <div class="stat"><b id="stMedium">0/0</b><span>Medium solved</span></div>
    <div class="stat"><b id="stHard">0/0</b><span>Hard solved</span></div>
  </div>
  <div class="barwrap" role="progressbar" aria-label="Overall progress"><div class="barfill" id="mainBar"></div></div>
  <p class="sub" id="nextUp" style="margin-top:10px"></p>
  <h2>By topic</h2>
  <div id="topics"></div>
  <h2>All problems</h2>
  <div class="controls">
    <input type="search" id="search" placeholder="Search number, title or topic..." aria-label="Search problems">
    <select id="filter" aria-label="Filter by status">
      <option value="all">All</option><option value="done">Done</option><option value="pending">Pending</option>
    </select>
    <select id="topicFilter" aria-label="Filter by topic"><option value="all">All topics</option></select>
    <select id="diffFilter" aria-label="Filter by difficulty">
      <option value="all">All difficulties</option><option value="Easy">Easy</option><option value="Medium">Medium</option><option value="Hard">Hard</option>
    </select>
  </div>
  <table><thead><tr><th>#</th><th>Problem</th><th>Topic</th><th>Difficulty</th><th>Status</th></tr></thead>
  <tbody id="rows"></tbody></table>
</main>
<script>
const DATA = __DATA_JSON__;
const $ = id => document.getElementById(id);
$("stPct").textContent = DATA.pct + "%";
$("stDone").textContent = DATA.done + "/" + DATA.total;
$("stStreak").textContent = DATA.streak;
$("stDays").textContent = DATA.activeDays;
if (DATA.diffStats) {
  ["Easy", "Medium", "Hard"].forEach(function (d) {
    const el = $("st" + d);
    if (el && DATA.diffStats[d]) el.textContent = DATA.diffStats[d].done + "/" + DATA.diffStats[d].total;
  });
}
requestAnimationFrame(() => { $("mainBar").style.width = DATA.pct + "%"; });
const next = DATA.problems.find(p => !p.done);
$("nextUp").innerHTML = next ? ("Next up: <code>" + next.num + "</code> " + next.title + " - solve <code>" + next.file + "</code>, then run <code>python progress.py done " + next.num + "</code>") : "All problems solved. Legend status.";
$("topics").innerHTML = DATA.topics.map(t =>
  "<div class=\\"topic\\"><span><strong>" + t.name + "</strong></span><small>" + t.done + "/" + t.total + " (" + t.pct + "%)</small>" +
  "<div class=\\"barwrap\\"><div class=\\"barfill\\" style=\\"width:" + t.pct + "%\\"></div></div></div>").join("");
const tf = $("topicFilter");
DATA.topics.forEach(t => { const o = document.createElement("option"); o.value = t.folder; o.textContent = t.name; tf.appendChild(o); });
function render() {
  const q = $("search").value.toLowerCase(), f = $("filter").value, tfv = $("topicFilter").value, dv = $("diffFilter").value;
  $("rows").innerHTML = DATA.problems.filter(p =>
    (f === "all" || (f === "done") === p.done) &&
    (dv === "all" || p.difficulty === dv) &&
    (tfv === "all" || p.file.startsWith(tfv + "/")) &&
    (!q || ("#" + p.num + " " + p.title + " " + p.topic + " " + p.difficulty + " " + p.file).toLowerCase().includes(q))
  ).map(p => "<tr class=\\"" + (p.done ? "done" : "") + "\\"><td>" + p.num + "</td><td>" + p.title +
    "<br><code>" + p.file + "</code></td><td>" + p.topic + "</td><td>" + p.difficulty +
    "</td><td>" + (p.done ? "<span class=\\"pill done\\">Done " + p.date + "</span>" : "<span class=\\"pill pending\\">Pending</span>") + "</td></tr>").join("");
}
["search","filter","topicFilter","diffFilter"].forEach(id => $(id).addEventListener("input", render));
render();
</script>
</body>
</html>
"""


if __name__ == "__main__":
    sys.exit(main())
