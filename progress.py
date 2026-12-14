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
  input[type=search], input[type=text], select { background:#0a0a0a; border:1px solid #3a332c; color:#fff; border-radius:999px; padding:10px 14px; font-size:.95rem; }
  input[type=text] { width:100%; margin:6px 0; }
  #bbHistory { margin:8px 0; padding-left:22px; color:#a8a29a; }
  #bbHistory li { margin:3px 0; font-family:Consolas,monospace; }
  #bbOut { color:#e8e4de; font-family:Consolas,monospace; }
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
  .arena { display:grid; grid-template-columns:repeat(auto-fit,minmax(240px,1fr)); gap:10px; margin:14px 0; }
  .acard { background:#141414; border:1px solid #26241f; border-radius:12px; padding:14px; }
  .acard h3 { margin:0 0 8px; font-size:1rem; color:#fff; }
  .acard p { margin:6px 0; color:#a8a29a; line-height:1.5; }
  .abtn { background:#f04b22; color:#fff; border:none; border-radius:999px; padding:8px 16px; font-weight:bold; cursor:pointer; font-size:.9rem; }
  .abtn:hover { background:#ff6a3d; }
  .abtn.ghost { background:#26241f; color:#e8e4de; }
  .quizopt { display:block; width:100%; text-align:left; margin:5px 0; background:#1d1d1d; color:#e8e4de; border:1px solid #3a332c; border-radius:10px; padding:9px 12px; cursor:pointer; font-size:.95rem; }
  .quizopt:hover:not(:disabled) { border-color:#f04b22; }
  .quizopt.right { background:#14532d; border-color:#22c55e; color:#bbf7d0; }
  .quizopt.wrong { background:#7f1d1d; border-color:#ef4444; color:#fecaca; }
  .quizopt:disabled { cursor:default; }
  #timerText { font-size:2rem; font-weight:bold; color:#ff7a45; font-family:Consolas,monospace; margin:4px 0 10px; }
  .timer-row { display:flex; gap:6px; flex-wrap:wrap; }
  .heat { display:flex; flex-wrap:wrap; gap:4px; }
  .hcell { width:14px; height:14px; border-radius:3px; background:#26241f; }
  .hcell.l1 { background:#134e2e; } .hcell.l2 { background:#166534; }
  .hcell.l3 { background:#22c55e; } .hcell.l4 { background:#86efac; }
  .vizboxes { display:flex; gap:8px; flex-wrap:wrap; margin:14px 0; }
  .vizbox { min-width:54px; text-align:center; }
  .vizval { height:52px; display:flex; align-items:center; justify-content:center; background:#1d1d1d; border:2px solid #3a332c; border-radius:10px; font-size:1.15rem; font-weight:bold; color:#e8e4de; }
  .vizidx { color:#8f8a81; font-size:.75rem; margin-top:4px; font-family:Consolas,monospace; }
  .vizbox.lo .vizval { border-color:#38bdf8; }
  .vizbox.hi .vizval { border-color:#a78bfa; }
  .vizbox.mid .vizval, .vizbox.cur .vizval { background:#713f12; border-color:#f59e0b; color:#fde68a; }
  .vizbox.win .vizval { border-color:#f04b22; background:#3b1d12; }
  .vizbox.edge .vizval { border-color:#38bdf8; }
  .vizbox.done .vizval { opacity:.4; }
  .vizbox.best .vizval, .vizbox.found .vizval { background:#14532d; border-color:#22c55e; color:#bbf7d0; }
  .vizbox.zone0 .vizval { background:#0c2d48; border-color:#38bdf8; color:#bae6fd; }
  .vizbox.zone2 .vizval { background:#2e1065; border-color:#a78bfa; color:#ddd6fe; }
  #vizMsg { min-height:44px; color:#e8e4de; }
  #vizCounter { color:#8f8a81; font-family:Consolas,monospace; font-size:.85rem; }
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
  <h2>Practice Arena</h2>
  <div class="arena">
    <div class="acard">
      <h3>📅 Problem of the Day</h3>
      <p id="dotText">Loading today's problem…</p>
      <button class="abtn" id="dotOpen" type="button">Open in list below</button>
    </div>
    <div class="acard">
      <h3>🎲 Pick for me</h3>
      <p>Can't decide what to solve? Spin for a random pending problem.</p>
      <button class="abtn" id="spinBtn" type="button">Spin a problem</button>
      <p id="pickResult"></p>
    </div>
    <div class="acard">
      <h3>🧠 Pattern Quiz</h3>
      <p id="quizQ">Guess the pattern:</p>
      <div id="quizOpts"></div>
      <p id="quizFeedback"></p>
      <p id="quizScore"></p>
      <button class="abtn ghost" id="quizNext" type="button" hidden>Next question</button>
    </div>
    <div class="acard">
      <h3>⏱ Focus timer (25 min)</h3>
      <div id="timerText">25:00</div>
      <div class="timer-row">
        <button class="abtn" id="timerStart" type="button">Start</button>
        <button class="abtn ghost" id="timerPause" type="button">Pause</button>
        <button class="abtn ghost" id="timerReset" type="button">Reset</button>
      </div>
    </div>
    <div class="acard" style="grid-column:1/-1">
      <h3>🔥 Submission calendar (last 49 days)</h3>
      <div class="heat" id="heatmap"></div>
      <p id="heatCaption"></p>
    </div>
    <div class="acard" style="grid-column:1/-1">
      <h3>🔮 Black Box Lab — reverse-engineer the mystery algorithm</h3>
      <p>A hidden algorithm is running behind this box. Probe it with inputs of your own (integers separated by commas, or a word), study the outputs, then name the algorithm. You get unlimited probes but only <b>3 guesses</b> — fewer probes, sharper deduction. Today's mystery is the same for everyone; hit "New mystery" any time for a fresh one.</p>
      <input type="text" id="bbInput" placeholder="Probe input — e.g. -2, 1, -3, 4, -1, 2, 1 or a word like abcabcbb" aria-label="Probe input">
      <div class="timer-row">
        <button class="abtn" id="bbProbeBtn" type="button">Probe</button>
        <select id="bbGuess" aria-label="Guess the algorithm"></select>
        <button class="abtn" id="bbGuessBtn" type="button">Guess</button>
        <button class="abtn ghost" id="bbRevealBtn" type="button">Reveal</button>
        <button class="abtn ghost" id="bbNewBtn" type="button">New mystery</button>
      </div>
      <p id="bbOut">Mystery machine armed. Probe it with an input below — every answer is a clue.</p>
      <ol id="bbHistory"></ol>
      <p id="bbStatus"></p>
      <p id="bbScore"></p>
    </div>
  </div>
  <h2>🎬 Algorithm Visualizers</h2>
  <div class="acard">
    <div class="timer-row" style="align-items:center">
      <select id="vizSelect" aria-label="Choose a visualizer">
        <option value="binary">Binary Search · #009</option>
        <option value="twosum">Two Sum II (two pointers) · #039</option>
        <option value="kadane">Maximum Subarray · #002</option>
        <option value="sliding">Longest Substring Without Repeating · #044</option>
        <option value="dutch">Sort Colors (Dutch Flag) · #050</option>
        <option value="rain">Trapping Rain Water · #042</option>
        <option value="merge">Merge Intervals · #021</option>
        <option value="reverse">Reverse Linked List · #011</option>
        <option value="bst">BST Inorder Traversal · #067</option>
      </select>
      <button class="abtn" id="vizPlay" type="button">▶ Play</button>
      <button class="abtn ghost" id="vizPrev" type="button">◀ Prev</button>
      <button class="abtn ghost" id="vizNext" type="button">Next ▶</button>
      <button class="abtn ghost" id="vizReset" type="button">Reset</button>
    </div>
    <p id="vizDesc"></p>
    <div class="vizboxes" id="vizBoxes"></div>
    <p id="vizMsg"></p>
    <p id="vizCounter"></p>
    <p>Blue border = left bound · purple = right bound · amber = checking now · orange = current window · green = best/found so far.</p>
  </div>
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

/* ---------- Practice Arena ---------- */
const pending = DATA.problems.filter(p => !p.done);
function openProblem(num) {
  $("search").value = num;
  $("filter").value = "all"; $("topicFilter").value = "all"; $("diffFilter").value = "all";
  render();
  const rows = document.querySelectorAll("#rows tr");
  for (const r of rows) {
    if (r.cells && r.cells[0].textContent === num) { r.scrollIntoView({block: "center"}); r.style.outline = "2px solid #f04b22"; break; }
  }
}
/* Problem of the Day: deterministic pick from pending by date */
let dotProblem = null;
if (pending.length) {
  const now = new Date();
  const seed = now.getFullYear() * 372 + (now.getMonth() + 1) * 31 + now.getDate();
  dotProblem = pending[seed % pending.length];
  $("dotText").innerHTML = "<code>#" + dotProblem.num + "</code> <strong>" + dotProblem.title + "</strong> (" + dotProblem.difficulty + ") · " + dotProblem.topic;
  $("dotOpen").addEventListener("click", () => openProblem(dotProblem.num));
} else {
  $("dotText").textContent = "Everything solved. Legend status.";
  $("dotOpen").style.display = "none";
}
/* Random picker */
let picked = null;
$("spinBtn").addEventListener("click", () => {
  if (!pending.length) { $("pickResult").textContent = "Nothing pending — all solved!"; return; }
  picked = pending[Math.floor(Math.random() * pending.length)];
  $("pickResult").innerHTML = "Grind <code>#" + picked.num + "</code> " + picked.title + " (" + picked.difficulty + ") — click Spin again to open it, or <a href='#' id='pickOpen'>open it now ↓</a>";
  const link = $("pickOpen");
  if (link) link.addEventListener("click", (e) => { e.preventDefault(); openProblem(picked.num); });
});
/* Pattern Quiz */
const QUIZ_PATTERNS = {
  "001": "Hash-map complement lookup", "002": "Kadane's algorithm", "003": "In-place two pointers (swap)",
  "004": "Boyer-Moore majority vote", "005": "Min-so-far scan", "006": "Frequency counting",
  "009": "Binary search", "010": "Binary search (lower bound)", "011": "Three-pointer reversal",
  "012": "Slow/fast pointers (Floyd)", "013": "Memoized recursion / DP", "015": "Stack matching",
  "017": "Prefix/suffix products", "021": "Sort + merge intervals sweep", "023": "Two pointers from both ends",
  "026": "Expand around center", "030": "XOR cancellation", "033": "Hash set consecutive runs",
  "035": "Prefix sums + frequency map", "037": "In-place cycle placement", "039": "Two pointers on sorted array",
  "044": "Sliding window with shrinking", "058": "Binary search on the answer", "081": "Topological sort (Kahn)",
  "093": "Backtracking choose/exclude", "103": "Unbounded knapsack DP", "109": "Brian Kernighan popcount"
};
const quizPool = DATA.problems.filter(p => QUIZ_PATTERNS[p.num]);
let quizCurrent = null, quizAnswer = null;
function quizLoad() { try { return JSON.parse(localStorage.getItem("dsaArenaQuiz")) || {correct: 0, total: 0, streak: 0, best: 0}; } catch (e) { return {correct: 0, total: 0, streak: 0, best: 0}; } }
function quizSave(s) { try { localStorage.setItem("dsaArenaQuiz", JSON.stringify(s)); } catch (e) {} }
function quizPaint(s) { $("quizScore").textContent = "Score " + s.correct + "/" + s.total + " · streak " + s.streak + " · best " + s.best; }
function newQuiz() {
  if (!quizPool.length) { $("quizQ").textContent = "No quiz questions yet."; return; }
  quizCurrent = quizPool[Math.floor(Math.random() * quizPool.length)];
  quizAnswer = QUIZ_PATTERNS[quizCurrent.num];
  const all = Array.from(new Set(Object.values(QUIZ_PATTERNS)));
  const opts = [quizAnswer];
  while (opts.length < 4) { const c = all[Math.floor(Math.random() * all.length)]; if (!opts.includes(c)) opts.push(c); }
  for (let i = opts.length - 1; i > 0; i--) { const j = Math.floor(Math.random() * (i + 1)); const t = opts[i]; opts[i] = opts[j]; opts[j] = t; }
  $("quizQ").innerHTML = "Which pattern solves <code>#" + quizCurrent.num + " " + quizCurrent.title + "</code> (" + quizCurrent.difficulty + ")?";
  $("quizFeedback").textContent = "";
  $("quizNext").hidden = true;
  const wrap = $("quizOpts");
  wrap.innerHTML = "";
  opts.forEach((opt) => {
    const b = document.createElement("button");
    b.type = "button"; b.className = "quizopt"; b.textContent = opt;
    b.addEventListener("click", () => {
      const s = quizLoad();
      s.total++;
      const right = (opt === quizAnswer);
      if (right) { s.correct++; s.streak++; if (s.streak > s.best) s.best = s.streak; }
      else { s.streak = 0; }
      quizSave(s);
      wrap.querySelectorAll(".quizopt").forEach((x) => {
        x.disabled = true;
        if (x.textContent === quizAnswer) x.classList.add("right");
        else if (x === b) x.classList.add("wrong");
      });
      $("quizFeedback").textContent = right ? "Correct — nice pattern sense!" : "Not quite — the pattern is: " + quizAnswer;
      $("quizNext").hidden = false;
      quizPaint(s);
    });
    wrap.appendChild(b);
  });
  quizPaint(quizLoad());
}
$("quizNext").addEventListener("click", newQuiz);
newQuiz();
/* Focus timer */
let timerSec = 1500, timerInt = null;
function timerPaint() {
  const mm = String(Math.floor(timerSec / 60)).padStart(2, "0");
  const ss = String(timerSec % 60).padStart(2, "0");
  $("timerText").textContent = mm + ":" + ss;
}
$("timerStart").addEventListener("click", () => {
  if (timerInt) return;
  if (timerSec === 0) timerSec = 1500;
  timerPaint();
  timerInt = setInterval(() => {
    if (timerSec > 0) { timerSec--; timerPaint(); }
    if (timerSec === 0) { clearInterval(timerInt); timerInt = null; $("timerText").textContent = "DONE"; }
  }, 1000);
});
$("timerPause").addEventListener("click", () => { if (timerInt) { clearInterval(timerInt); timerInt = null; } });
$("timerReset").addEventListener("click", () => { if (timerInt) { clearInterval(timerInt); timerInt = null; } timerSec = 1500; timerPaint(); });
timerPaint();
/* ---------- Algorithm visualizers ---------- */
function buildBinarySteps() {
  const a = [1, 3, 5, 7, 9, 11, 13, 15], target = 11;
  const steps = [{marks: {}, msg: "Target = 11. Invariant: if the target exists, its index is always inside [lo, hi]."}];
  let lo = 0, hi = a.length - 1;
  while (lo <= hi) {
    const mid = Math.floor((lo + hi) / 2);
    const m = {}; m[lo] = "lo"; m[hi] = "hi"; m[mid] = "mid";
    if (a[mid] === target) {
      m[mid] = "found";
      steps.push({marks: m, msg: "a[" + mid + "] = " + a[mid] + " equals the target. Found at index " + mid + " (1-based position " + (mid + 1) + ")."});
      break;
    } else if (a[mid] < target) {
      steps.push({marks: m, msg: "a[" + mid + "] = " + a[mid] + " < 11 — discard the left half, lo becomes " + (mid + 1) + "."});
      lo = mid + 1;
    } else {
      steps.push({marks: m, msg: "a[" + mid + "] = " + a[mid] + " > 11 — discard the right half, hi becomes " + (mid - 1) + "."});
      hi = mid - 1;
    }
  }
  return steps;
}
function buildTwoSumSteps() {
  const a = [2, 7, 11, 15], target = 9;
  const steps = [{marks: {0: "lo", 3: "hi"}, msg: "Sorted array, target = 9. Start with the widest possible pair: indices 0 and 3."}];
  let lo = 0, hi = a.length - 1;
  while (lo < hi) {
    const sum = a[lo] + a[hi];
    const m = {}; m[lo] = "lo"; m[hi] = "hi";
    if (sum === target) {
      m[lo] = "found"; m[hi] = "found";
      steps.push({marks: m, msg: a[lo] + " + " + a[hi] + " = 9 — target! Indices " + lo + " and " + hi + " (1-based positions " + (lo + 1) + " and " + (hi + 1) + ")."});
      break;
    } else if (sum > target) {
      steps.push({marks: m, msg: a[lo] + " + " + a[hi] + " = " + sum + " > 9 — sum too big, move hi left to " + (hi - 1) + "."});
      hi--;
    } else {
      steps.push({marks: m, msg: a[lo] + " + " + a[hi] + " = " + sum + " < 9 — sum too small, move lo right to " + (lo + 1) + "."});
      lo++;
    }
  }
  return steps;
}
function buildKadaneSteps() {
  const a = [-2, 1, -3, 4, -1, 2, 1, -5, 4];
  const steps = [{marks: {}, msg: "cur = best = -infinity. At each element: restart here if cur < 0, else extend the running sum."}];
  let cur = null, best = -Infinity, bestL = 0, bestR = 0, curL = 0;
  for (let i = 0; i < a.length; i++) {
    if (cur === null || cur < 0) { cur = a[i]; curL = i; } else { cur += a[i]; }
    if (cur > best) { best = cur; bestL = curL; bestR = i; }
    const m = {};
    for (let j = 0; j < i; j++) m[j] = "done";
    for (let j = bestL; j <= bestR; j++) m[j] = "best";
    m[i] = "cur";
    steps.push({marks: m, msg: "a[" + i + "] = " + a[i] + " → cur = " + cur + ", best = " + best + " (subarray " + bestL + ".." + bestR + ")."});
  }
  const fm = {};
  for (let j = bestL; j <= bestR; j++) fm[j] = "best";
  steps.push({marks: fm, msg: "Maximum subarray sum = " + best + " — the elements 4, -1, 2, 1 at indices " + bestL + ".." + bestR + "."});
  return steps;
}
function buildSlidingSteps() {
  const s = "abcabcbb";
  const steps = [{marks: {}, msg: "Grow r one character at a time. The window [l, r] always holds distinct characters — shrink l only when a duplicate appears."}];
  let l = 0, bestLen = 0, bestL = 0;
  for (let r = 0; r < s.length; r++) {
    while (s.slice(l, r).includes(s[r])) {
      const m = {};
      for (let j = l; j < r; j++) m[j] = "win";
      m[l] = "win edge";
      steps.push({marks: m, msg: "'" + s[r] + "' at index " + r + " is already in the window — shrink: l moves " + l + " → " + (l + 1) + "."});
      l++;
    }
    const m = {};
    for (let j = l; j <= r; j++) m[j] = "win";
    m[l] = "win edge";
    const len = r - l + 1;
    if (len > bestLen) { bestLen = len; bestL = l; }
    steps.push({marks: m, msg: 'Add "' + s[r] + '" → window "' + s.slice(l, r + 1) + '" (length ' + len + '), best = ' + bestLen + '.'});
  }
  const fm = {};
  for (let j = bestL; j < bestL + bestLen; j++) fm[j] = "best";
  steps.push({marks: fm, msg: 'Longest substring without repeating characters has length ' + bestLen + ' ("' + s.slice(bestL, bestL + bestLen) + '").'});
  return steps;
}
function buildDutchSteps() {
  let a = [2, 0, 2, 1, 1, 0];
  let lo = 0, i = 0, hi = a.length - 1;
  const steps = [];
  function marksNow() {
    const m = {};
    for (let j = 0; j < lo; j++) m[j] = "zone0";
    for (let j = hi + 1; j < a.length; j++) m[j] = "zone2";
    m[lo] = "lo";
    if (i !== lo) m[i] = "cur";
    m[hi] = (hi === i) ? "hi cur" : "hi";
    return m;
  }
  steps.push({values: [...a], marks: marksNow(), msg: "Three zones: [0 .. lo) all 0s · [lo .. hi] unknown · (hi .. end] all 2s. i scans the unknown part."});
  while (i <= hi) {
    if (a[i] === 0) {
      steps.push({values: [...a], marks: marksNow(), msg: "a[" + i + "] = 0 — swap it into the blue zone at lo = " + lo + ", then lo++ and i++."});
      const t = a[lo]; a[lo] = a[i]; a[i] = t;
      lo++; i++;
    } else if (a[i] === 2) {
      steps.push({values: [...a], marks: marksNow(), msg: "a[" + i + "] = 2 — swap it into the purple zone at hi = " + hi + ", then hi--. Do NOT advance i: the swapped-in value is unexamined."});
      const t = a[hi]; a[hi] = a[i]; a[i] = t;
      hi--;
    } else {
      steps.push({values: [...a], marks: marksNow(), msg: "a[" + i + "] = 1 — already in the middle zone. Just advance i."});
      i++;
    }
  }
  const fm = {};
  for (let j = 0; j < a.length; j++) fm[j] = a[j] === 0 ? "zone0" : (a[j] === 2 ? "zone2" : "done");
  steps.push({values: [...a], marks: fm, msg: "Sorted in one pass: 0 0 1 1 2 2 — every element examined at most a constant number of times."});
  return steps;
}
function buildRainSteps() {
  const a = [0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1];
  const steps = [{marks: {0: "lo", 11: "hi"}, msg: "lmax/rmax are the tallest walls seen from each side. The shorter side's water level is already decided — litres trapped there are final."}];
  let l = 0, r = a.length - 1, lmax = 0, rmax = 0, water = 0;
  while (l < r) {
    const m = {};
    for (let j = 0; j < l; j++) m[j] = "done";
    for (let j = r + 1; j < a.length; j++) m[j] = "done";
    if (a[l] < a[r]) {
      lmax = Math.max(lmax, a[l]);
      const add = Math.max(0, lmax - a[l]);
      water += add;
      m[l] = "cur"; m[r] = "hi";
      steps.push({marks: m, msg: "a[" + l + "] = " + a[l] + " < a[" + r + "] = " + a[r] + ": left max = " + lmax + ", traps " + add + " here (total " + water + "). l++."});
      l++;
    } else {
      rmax = Math.max(rmax, a[r]);
      const add = Math.max(0, rmax - a[r]);
      water += add;
      m[r] = "cur"; m[l] = "lo";
      steps.push({marks: m, msg: "a[" + r + "] = " + a[r] + " <= a[" + l + "] = " + a[l] + ": right max = " + rmax + ", traps " + add + " here (total " + water + "). r--."});
      r--;
    }
  }
  const pref = [], suff = [];
  let run = 0;
  for (let j = 0; j < a.length; j++) { run = Math.max(run, a[j]); pref.push(run); }
  run = 0;
  for (let j = a.length - 1; j >= 0; j--) { run = Math.max(run, a[j]); suff[j] = run; }
  const fm = {};
  for (let j = 0; j < a.length; j++) fm[j] = (Math.min(pref[j], suff[j]) - a[j] > 0) ? "cur" : "done";
  steps.push({marks: fm, msg: "Total trapped rain water = " + water + ". Amber bars hold water: level = min(left max, right max) - height."});
  return steps;
}
function buildMergeSteps() {
  return [
    {marks: {0: "cur"}, msg: "Sorted by start already. Sweep once: cur = [1,3]. Amber = the interval currently being built."},
    {marks: {0: "cur", 1: "cur"}, msg: "[2,6] overlaps cur (2 <= 3) — merge: cur becomes [1,6]. Index 1 is swallowed."},
    {marks: {0: "best", 1: "done", 2: "cur"}, msg: "[8,10] starts after 6 — no overlap. Emit [1,6] (green), start a new cur = [8,10]."},
    {marks: {0: "best", 1: "done", 2: "best", 3: "cur"}, msg: "[15,18] starts after 10 — emit [8,10] (green), cur = [15,18]."},
    {marks: {0: "best", 1: "done", 2: "best", 3: "best"}, msg: "Flush the last interval. Merged result: [1,6] [8,10] [15,18]."}
  ];
}
function buildReverseSteps() {
  const a = [1, 2, 3, 4, 5];
  const steps = [{marks: {0: "cur"}, msg: "prev = null, curr = head (1). Each step: save next, flip curr's link to prev, then advance both."}];
  for (let idx = 0; idx < a.length; idx++) {
    const m = {};
    for (let j = 0; j < idx; j++) m[j] = "best";
    m[idx] = "cur";
    if (idx + 1 < a.length) m[idx + 1] = "lo";
    const prevVal = idx === 0 ? "null" : String(a[idx - 1]);
    steps.push({marks: m, msg: "curr = " + a[idx] + ": flip its link to point back to " + prevVal + ", then move curr to " + (idx + 1 < a.length ? a[idx + 1] : "null") + "."});
  }
  const fm = {};
  for (let j = 0; j < a.length; j++) fm[j] = "best";
  steps.push({marks: fm, msg: "Done. The new head is the last box: 5 -> 4 -> 3 -> 2 -> 1, in O(n) time and O(1) space."});
  return steps;
}
function buildBstSteps() {
  return [
    {marks: {}, msg: "Tree: root 1, left child 2 (children 4, 5), right child 3. Inorder = left subtree, root, right subtree. Boxes are in visit order."},
    {marks: {0: "cur"}, msg: "Go left, left: 1 → 2 → 4. Node 4 has no left child — visit 4."},
    {marks: {0: "done", 1: "cur"}, msg: "Back at 2: its left subtree is done — visit 2, then explore its right subtree."},
    {marks: {0: "done", 1: "done", 2: "cur"}, msg: "Node 5 is a leaf — visit 5. The whole left subtree of the root is finished."},
    {marks: {0: "done", 1: "done", 2: "done", 3: "cur"}, msg: "Both subtrees of the root are accounted for — visit the root, 1."},
    {marks: {0: "done", 1: "done", 2: "done", 3: "done", 4: "cur"}, msg: "Right subtree: node 3 is a leaf — visit 3."},
    {marks: {0: "best", 1: "best", 2: "best", 3: "best", 4: "best"}, msg: "Inorder traversal: 4 2 5 1 3 — on a BST this visit order is exactly sorted order."}
  ];
}
const VIZ = {
  binary: {values: [1, 3, 5, 7, 9, 11, 13, 15], desc: "Problem #009 Binary Search: the array is sorted, so each check discards half of what remains. Amber = the middle element being compared.", build: buildBinarySteps},
  twosum: {values: [2, 7, 11, 15], desc: "Problem #039 Two Sum II: on a sorted array, the sum of the two ends tells you exactly which pointer to move — no nested loops needed.", build: buildTwoSumSteps},
  kadane: {values: [-2, 1, -3, 4, -1, 2, 1, -5, 4], desc: "Problem #002 Maximum Subarray (Kadane): keep a running sum, restart it whenever it goes negative, and remember the best stretch seen.", build: buildKadaneSteps},
  sliding: {values: "abcabcbb".split(""), desc: "Problem #044 Longest Substring Without Repeating Characters: the orange window is the current repeat-free stretch; it shrinks from the left only when a duplicate shows up.", build: buildSlidingSteps},
  dutch: {values: [2, 0, 2, 1, 1, 0], desc: "Problem #050 Sort Colors (Dutch National Flag): blue zone (0s) grows from the left, purple zone (2s) from the right, i scans the unknown middle — values swap live.", build: buildDutchSteps},
  rain: {values: [0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1], desc: "Problem #042 Trapping Rain Water: lmax/rmax track the tallest walls from each side; the shorter side decides its own water level on the spot. Amber at the end = bars holding water.", build: buildRainSteps},
  merge: {values: ["[1,3]", "[2,6]", "[8,10]", "[15,18]"], desc: "Problem #021 Merge Intervals: sorted by start, one sweep — an overlap extends the current interval (amber), a gap emits it (green) and starts a new one.", build: buildMergeSteps},
  reverse: {values: [1, 2, 3, 4, 5], desc: "Problem #011 Reverse Linked List: prev/curr walk the list flipping each link. Green = already reversed, amber = curr, blue = next. The last box becomes the new head.", build: buildReverseSteps},
  bst: {values: [4, 2, 5, 1, 3], desc: "Problem #067 Binary Tree Inorder Traversal on the tree 1(2(4,5),3): left subtree, root, right subtree. Boxes are shown in visit order (blue = the node being visited).", build: buildBstSteps}
};
let vizId = "binary", vizSteps = [], vizIdx = 0, vizTimer = null;
function vizStop() { if (vizTimer) { clearInterval(vizTimer); vizTimer = null; } $("vizPlay").textContent = "▶ Play"; }
function vizRender() {
  const v = VIZ[vizId], step = vizSteps[vizIdx] || {marks: {}, msg: ""};
  const vals = step.values || v.values;
  let html = "";
  vals.forEach((val, i) => {
    const cls = (step.marks && step.marks[i]) ? step.marks[i] : "";
    html += '<div class="vizbox ' + cls + '"><div class="vizval">' + val + '</div><div class="vizidx">' + i + '</div></div>';
  });
  $("vizBoxes").innerHTML = html;
  $("vizMsg").textContent = step.msg;
  $("vizCounter").textContent = "Step " + (vizIdx + 1) + " / " + vizSteps.length;
}
function vizLoad(id) {
  vizStop();
  vizId = id;
  vizSteps = VIZ[id].build();
  vizIdx = 0;
  $("vizDesc").textContent = VIZ[id].desc;
  vizRender();
}
$("vizSelect").addEventListener("change", (e) => vizLoad(e.target.value));
$("vizPlay").addEventListener("click", () => {
  if (vizTimer) { vizStop(); return; }
  if (vizIdx >= vizSteps.length - 1) { vizIdx = 0; vizRender(); }
  $("vizPlay").textContent = "⏸ Pause";
  vizTimer = setInterval(() => {
    if (vizIdx < vizSteps.length - 1) { vizIdx++; vizRender(); }
    if (vizIdx >= vizSteps.length - 1) vizStop();
  }, 1200);
});
$("vizNext").addEventListener("click", () => { vizStop(); if (vizIdx < vizSteps.length - 1) { vizIdx++; vizRender(); } });
$("vizPrev").addEventListener("click", () => { vizStop(); if (vizIdx > 0) { vizIdx--; vizRender(); } });
$("vizReset").addEventListener("click", () => { vizStop(); vizIdx = 0; vizRender(); });
vizLoad("binary");
/* ---------- Black Box Lab: reverse-engineer the mystery algorithm ---------- */
const BB_MACHINES = {
  kadane: {name: "Maximum Subarray Sum (Kadane)", desc: "Largest sum of any contiguous subarray.", run: function (a) { let cur = a[0], best = a[0]; for (let i = 1; i < a.length; i++) { cur = Math.max(a[i], cur + a[i]); best = Math.max(best, cur); } return best; }},
  rain: {name: "Trapping Rain Water", desc: "Total rain water trapped between elevation bars.", run: function (a) { let l = 0, r = a.length - 1, lmax = 0, rmax = 0, water = 0; while (l < r) { if (a[l] < a[r]) { lmax = Math.max(lmax, a[l]); water += Math.max(0, lmax - a[l]); l++; } else { rmax = Math.max(rmax, a[r]); water += Math.max(0, rmax - a[r]); r--; } } return water; }},
  consecutive: {name: "Longest Consecutive Sequence", desc: "Length of the longest run of consecutive values (order does not matter).", run: function (a) { const u = Array.from(new Set(a)).sort((x, y) => x - y); let best = u.length ? 1 : 0, cur = 1; for (let i = 1; i < u.length; i++) { if (u[i] === u[i - 1] + 1) { cur++; if (cur > best) best = cur; } else cur = 1; } return best; }},
  container: {name: "Container With Most Water", desc: "Largest area between two bars and the width between them.", run: function (a) { let l = 0, r = a.length - 1, best = 0; while (l < r) { const area = Math.min(a[l], a[r]) * (r - l); if (area > best) best = area; if (a[l] < a[r]) l++; else r--; } return best; }},
  product: {name: "Product of Array Except Self", desc: "For each index, the product of every other element (output is a list).", run: function (a) { const n = a.length, out = new Array(n).fill(1); let suf = 1; for (let i = n - 1; i >= 0; i--) { out[i] = suf; suf *= a[i]; } let pre = 1; for (let i = 0; i < n; i++) { out[i] *= pre; pre *= a[i]; } return out.join(", "); }},
  majority: {name: "Majority Element", desc: "The value appearing more than n/2 times, or -1 when there is none.", run: function (a) { const counts = {}; for (const v of a) counts[v] = (counts[v] || 0) + 1; for (const k in counts) { if (counts[k] > a.length / 2) return Number(k); } return -1; }},
  maxproduct: {name: "Maximum Product Subarray", desc: "Largest product of any contiguous subarray (negatives can flip the sign!).", run: function (a) { let mx = a[0], mn = a[0], best = a[0]; for (let i = 1; i < a.length; i++) { const pmx = mx, pmn = mn; mx = Math.max(a[i], pmx * a[i], pmn * a[i]); mn = Math.min(a[i], pmx * a[i], pmn * a[i]); best = Math.max(best, mx); } return best; }},
  substring: {name: "Longest Substring Without Repeating Characters", desc: "Length of the longest repeat-free substring of the word you probe with.", run: function (s) { const last = {}; let l = 0, best = 0; for (let i = 0; i < s.length; i++) { const c = s[i]; if (last[c] !== undefined && last[c] >= l) l = last[c] + 1; last[c] = i; if (i - l + 1 > best) best = i - l + 1; } return best; }}
};
const BB_ORDER = ["kadane", "rain", "consecutive", "container", "product", "majority", "maxproduct", "substring"];
let bbSecretKey = null, bbProbes = 0, bbLives = 3, bbOver = false;
function bbDailyKey() {
  const n = new Date();
  const seed = n.getFullYear() * 372 + (n.getMonth() + 1) * 31 + n.getDate();
  return BB_ORDER[seed % BB_ORDER.length];
}
function bbLoadScore() { try { return JSON.parse(localStorage.getItem("dsaBlackBox")) || {solved: 0, best: 0}; } catch (e) { return {solved: 0, best: 0}; } }
function bbSaveScore(s) { try { localStorage.setItem("dsaBlackBox", JSON.stringify(s)); } catch (e) {} }
function bbPaintScore() {
  const s = bbLoadScore();
  $("bbScore").textContent = "Black boxes cracked: " + s.solved + (s.best ? " · fewest probes: " + s.best : "");
}
function bbStatus(extra) {
  $("bbStatus").textContent = "Probes used: " + bbProbes + " · Guesses left: " + bbLives + (extra ? " · " + extra : "");
}
function bbStart(key) {
  bbSecretKey = key || bbDailyKey();
  bbProbes = 0; bbLives = 3; bbOver = false;
  $("bbHistory").innerHTML = "";
  $("bbOut").textContent = "Mystery machine armed. Probe it with an input below — every answer is a clue.";
  $("bbGuess").value = "";
  $("bbProbeBtn").disabled = false;
  $("bbGuessBtn").disabled = false;
  bbStatus();
}
function bbRevealText(prefix) {
  const m = BB_MACHINES[bbSecretKey];
  $("bbStatus").textContent = prefix + " It was: " + m.name + " — " + m.desc;
}
$("bbProbeBtn").addEventListener("click", () => {
  if (bbOver) { $("bbOut").textContent = "This mystery is over — hit New mystery."; return; }
  const raw = $("bbInput").value.trim();
  if (!raw) { $("bbOut").textContent = "Type a probe first."; return; }
  const machine = BB_MACHINES[bbSecretKey];
  let result;
  if (bbSecretKey === "substring") {
    result = machine.run(raw.replace(/,/g, ""));
  } else {
    const parts = raw.split(/[\\s,]+/).filter(Boolean);
    const nums = parts.map(Number);
    if (nums.length === 0 || nums.some((x) => !Number.isFinite(x))) {
      $("bbOut").textContent = "That probe looks like words, not numbers. This machine seems to want integers (commas optional).";
      return;
    }
    result = machine.run(nums);
  }
  bbProbes++;
  const li = document.createElement("li");
  li.textContent = raw + "  →  " + result;
  $("bbHistory").appendChild(li);
  $("bbOut").textContent = "Output: " + result;
  bbStatus(bbProbes >= 8 ? "Hint: try negatives, duplicates, zeros, sorted vs reversed orders — each separates different algorithms." : "");
});
$("bbGuessBtn").addEventListener("click", () => {
  if (bbOver) return;
  const chosen = $("bbGuess").value;
  if (!chosen) { bbStatus("Pick a guess from the list first."); return; }
  if (chosen === bbSecretKey) {
    bbOver = true;
    const s = bbLoadScore();
    s.solved++;
    if (!s.best || bbProbes < s.best) s.best = bbProbes;
    bbSaveScore(s);
    bbPaintScore();
    const rating = bbProbes <= 3 ? "Legendary deduction!" : (bbProbes <= 6 ? "Sharp detective work!" : "Solved — fewer probes next time!");
    bbRevealText("Correct! " + rating + " Solved in " + bbProbes + " probe(s).");
    $("bbOut").textContent = "Cracked in " + bbProbes + " probe(s). Hit New mystery for another.";
    $("bbProbeBtn").disabled = true;
    $("bbGuessBtn").disabled = true;
  } else {
    bbLives--;
    if (bbLives <= 0) {
      bbOver = true;
      bbRevealText("Out of guesses.");
      $("bbGuessBtn").disabled = true;
    } else {
      bbStatus("Wrong guess — " + bbLives + " left. Probe smarter before guessing again.");
    }
  }
});
$("bbRevealBtn").addEventListener("click", () => {
  if (bbOver) return;
  bbOver = true;
  bbRevealText("Revealed (does not count as cracked).");
  $("bbGuessBtn").disabled = true;
});
$("bbNewBtn").addEventListener("click", () => {
  let key = bbSecretKey;
  while (key === bbSecretKey) key = BB_ORDER[Math.floor(Math.random() * BB_ORDER.length)];
  bbStart(key);
  $("bbInput").focus();
});
BB_ORDER.forEach((k) => {
  const o = document.createElement("option");
  o.value = k;
  o.textContent = BB_MACHINES[k].name;
  $("bbGuess").appendChild(o);
});
bbStart(bbDailyKey());
bbPaintScore();
/* Submission heatmap: last 49 days */
(function () {
  const counts = {};
  DATA.problems.forEach((p) => { if (p.done && p.date) counts[p.date] = (counts[p.date] || 0) + 1; });
  function iso(d) { return d.getFullYear() + "-" + String(d.getMonth() + 1).padStart(2, "0") + "-" + String(d.getDate()).padStart(2, "0"); }
  const today = new Date(); today.setHours(0, 0, 0, 0);
  let html = "";
  for (let off = 48; off >= 0; off--) {
    const d = new Date(today); d.setDate(d.getDate() - off);
    const key = iso(d), c = counts[key] || 0;
    const cls = c === 0 ? "hcell" : c === 1 ? "hcell l1" : c <= 4 ? "hcell l2" : c <= 9 ? "hcell l3" : "hcell l4";
    html += '<div class="' + cls + '" title="' + key + ": " + c + ' solved"></div>';
  }
  $("heatmap").innerHTML = html;
  $("heatCaption").textContent = Object.keys(counts).length + " active day(s) in your history · hover a square for its date";
})();
</script>
</body>
</html>
"""


if __name__ == "__main__":
    sys.exit(main())
