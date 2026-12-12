#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Sync RESUME-TASK.md task blocks into TASKDETAILS.md.

Convention (since 2026-12-13):
  Write a finished task in RESUME-TASK.md as a normal markdown section whose
  heading starts with the task id, e.g.

      ### S570: some title (2026-12-14)

      ... full body ...

  Run this script (or let the assistant run it at the end of a task). It will:
    1. move the body into TASKDETAILS.md as a "## S570" section (newest first),
    2. replace the block in RESUME-TASK.md with one index node that links to
       TASKDETAILS.md#s570,
    3. update the TASKDETAILS.md table of contents / part-1 date range,
    4. be idempotent: running it twice changes nothing.

Usage:
    python sync_task_docs.py            # sync for real
    python sync_task_docs.py --check    # report only, exit 1 if pending
    python sync_task_docs.py --dry-run  # print the plan, write nothing
    python sync_task_docs.py --root D   # operate on another checkout
"""

import argparse
import datetime
import os
import re
import sys

RESUME = "RESUME-TASK.md"
DETAILS = "TASKDETAILS.md"

TASK_HEAD_RE = re.compile(r"^###[ \t]+(S\d+)(?=[：:\s])")
TASK_END_RE = re.compile(r"^(#{1,3})[ \t]")
DETAIL_HEAD_RE = re.compile(r"^## (S\d+)[ \t]*$")
SYNC_BEGIN = "<!-- SYNC:INDEX:BEGIN -->"
SYNC_END = "<!-- SYNC:INDEX:END -->"
PART1_RE = re.compile(r"^# 第一部分：近期任务详情")
TOC_RE = re.compile(r"^- \*\*近期任务")
DATE_RANGE_RE = re.compile(r"（(\d{4}-\d{2}-\d{2}) ~ (\d{4}-\d{2}-\d{2})）")


def read_lines(path):
    with open(path, encoding="utf-8") as f:
        text = f.read()
    text = text.replace("\r\n", "\n").replace("\r", "\n")
    lines = text.split("\n")
    if lines and lines[-1] == "":
        lines.pop()
    return lines


def write_lines(path, lines):
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(lines) + "\n")


def fence_flags(lines):
    """True for lines inside a fenced code block (fence markers included)."""
    flags = []
    fence = None
    for ln in lines:
        s = ln.lstrip()
        if fence is None:
            if s.startswith("```") or s.startswith("~~~"):
                fence = s[:3]
                flags.append(True)
            else:
                flags.append(False)
        else:
            flags.append(True)
            if s.startswith(fence):
                fence = None
    return flags


def find_blocks(lines):
    in_fence = fence_flags(lines)
    blocks = []
    i = 0
    while i < len(lines):
        if in_fence[i]:
            i += 1
            continue
        m = TASK_HEAD_RE.match(lines[i])
        if not m:
            i += 1
            continue
        sid = m.group(1)
        j = i + 1
        while j < len(lines):
            if not in_fence[j] and TASK_END_RE.match(lines[j]):
                break
            j += 1
        blocks.append({
            "start": i,
            "end": j,
            "sid": sid,
            "title": lines[i].lstrip("#").strip(),
            "body": lines[i + 1:j],
        })
        i = j
    return blocks


def find_details_sections(lines):
    sections = {}
    i = 0
    while i < len(lines):
        m = DETAIL_HEAD_RE.match(lines[i])
        if m:
            j = i + 1
            while j < len(lines):
                if DETAIL_HEAD_RE.match(lines[j]) or re.match(r"^#[ \t]", lines[j]):
                    break
                j += 1
            sections[m.group(1)] = (i, j)
            i = j
        else:
            i += 1
    return sections


def trim_blanks(seq):
    out = list(seq)
    while out and not out[0].strip():
        out.pop(0)
    while out and not out[-1].strip():
        out.pop()
    return out


def render_section(sid, title, body):
    out = ["## %s" % sid, "", "**%s**" % title, ""]
    out += trim_blanks(body)
    return out


def task_date(title, block_body, fallback):
    m = re.search(r"(\d{4}-\d{2}-\d{2})", title)
    if m:
        return m.group(1)
    for ln in block_body:
        m = re.search(r"(\d{4}-\d{2}-\d{2})", ln)
        if m:
            return m.group(1)
    return fallback


def bump_date_range(lines, prefix_re, date):
    for i, ln in enumerate(lines):
        if prefix_re.match(ln):
            m = DATE_RANGE_RE.search(ln)
            if m and date > m.group(2):
                lines[i] = ln[:m.start(2)] + date + ln[m.end(2):]
            return i
    return -1


def update_toc(lines, sid):
    for i, ln in enumerate(lines):
        if not TOC_RE.match(ln):
            continue
        if ("#%s" % sid.lower()) in ln.lower():
            return i
        pos = ln.find("：")
        if pos < 0:
            continue
        lines[i] = ln[:pos + 1] + "[%s](#%s) · " % (sid, sid.lower()) + ln[pos + 1:].lstrip()
        return i
    return -1


def ensure_sync_markers(lines):
    if SYNC_BEGIN in lines and SYNC_END in lines:
        return lines.index(SYNC_BEGIN), lines.index(SYNC_END)
    head = -1
    for i, ln in enumerate(lines):
        if ln.startswith("### 六、已完成任务索引"):
            head = i
            break
    if head < 0:
        raise SystemExit("cannot find the task index section in %s" % RESUME)
    lines[head + 1:head + 1] = ["", SYNC_BEGIN, SYNC_END]
    return head + 2, head + 3


def describe(title, sid):
    rest = title[len(sid):].lstrip()
    rest = rest.lstrip("：:").lstrip()
    return rest or title


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--root", default=os.path.dirname(os.path.abspath(__file__)))
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()

    resume_path = os.path.join(args.root, RESUME)
    details_path = os.path.join(args.root, DETAILS)
    for p in (resume_path, details_path):
        if not os.path.exists(p):
            raise SystemExit("missing %s" % p)

    resume = read_lines(resume_path)
    details = read_lines(details_path)

    if SYNC_BEGIN in resume and SYNC_END in resume:
        s, e = resume.index(SYNC_BEGIN), resume.index(SYNC_END)
    else:
        s = e = -1

    blocks = []
    for b in find_blocks(resume):
        if s >= 0 and s <= b["start"] <= e:
            continue
        if any(ln.strip() for ln in b["body"]):
            blocks.append(b)

    if not blocks:
        print("nothing to sync")
        return 0

    sections = find_details_sections(details)
    today = datetime.date.today().isoformat()
    plan = []
    for b in blocks:
        sid = b["sid"]
        action = "update" if sid in sections else "insert"
        plan.append((b, action))

    if args.check:
        for b, action in plan:
            print("pending %s (%s)" % (b["sid"], action))
        return 1

    new_details = list(details)
    inserted = []
    for b, action in plan:
        section = render_section(b["sid"], b["title"], b["body"])
        if action == "insert":
            head = -1
            for i, ln in enumerate(new_details):
                if PART1_RE.match(ln):
                    head = i
                    break
            if head < 0:
                raise SystemExit("cannot find part 1 heading in %s" % DETAILS)
            pos = head + 1
            while pos < len(new_details) and not new_details[pos].strip():
                pos += 1
            new_details[pos:pos] = section + [""]
        else:
            start, end = find_details_sections(new_details)[b["sid"]]
            old = trim_blanks(new_details[start:end])
            if old != trim_blanks(section):
                new_details[start:end] = section + [""]
                action = "update"
            else:
                action = "same"
        inserted.append((b["sid"], task_date(b["title"], b["body"], today), action))

    last_date = max(d for _, d, _ in inserted)
    bump_date_range(new_details, PART1_RE, last_date)
    for sid, _, _ in inserted:
        update_toc(new_details, sid)

    new_resume = list(resume)
    for b in sorted(blocks, key=lambda x: x["start"], reverse=True):
        del new_resume[b["start"]:b["end"]]
        while b["start"] < len(new_resume) and not new_resume[b["start"]].strip():
            if b["start"] > 0 and not new_resume[b["start"] - 1].strip():
                del new_resume[b["start"]]
            else:
                break

    begin, end = ensure_sync_markers(new_resume)
    nodes = []
    for sid, _, _ in sorted(inserted, key=lambda x: int(x[0][1:]), reverse=True):
        if ("#%s" % sid.lower()) in "\n".join(new_resume).lower():
            continue
        b = next(x for x in blocks if x["sid"] == sid)
        nodes.append("- [%s](TASKDETAILS.md#%s) — %s" % (sid, sid.lower(), describe(b["title"], sid)))
    new_resume[begin + 1:begin + 1] = nodes

    if args.dry_run:
        for sid, d, action in inserted:
            print("would %s %s (%s)" % (action, sid, d))
        print("would add %d index node(s)" % len(nodes))
        return 0

    write_lines(details_path, new_details)
    write_lines(resume_path, new_resume)
    for sid, d, action in inserted:
        print("%s %s -> %s (%s)" % (action, sid, DETAILS, d))
    if nodes:
        print("index nodes added: %d" % len(nodes))
    return 0


if __name__ == "__main__":
    sys.exit(main())
