#!/usr/bin/env python3
"""Verifier and baseline edits must be declared, and baselines only shrink.

WHY. Every other hook check proves the GAME: bytes, ledgers, names. Nothing
looked at the checks themselves. A commit touching tools/build.py,
gate_baseline.py or a *_baseline file got a Python syntax check and nothing
else, so a swarm agent could loosen the gate that was failing it and go
green, and no reviewer would notice among ~1,100 commits a day. Measured over
the 14 days to 2026-09-29: 147 of ~16,000 commits touched a path listed
below (0.9%), so declaring them costs almost nobody anything.

RULES.
  1. A commit that adds, edits or deletes a PROTECTED path must say why in a
     trailer line of its message:  Verifier-Change: <reason, 8+ chars>
     Every such change is listed loudly, declared or not, so the owner can
     audit them with `git log --grep '^Verifier-Change:'`.
  2. SHRINK-ONLY baselines may not grow (a new red row, a raised identity
     count, a new name-oracle finding): the trailer does not excuse growth.
     The exceptions mirror name_oracle --allow-detector-growth:
     name_oracle_baseline.csv may grow in a commit that also changes
     tools/name_oracle.py and carries the trailer (the detector widened).
     A baseline line may also be restored by an explicitly approved
     false-green revert: a record committed in verifier_revert_exceptions.jsonl
     must name the original commit and byte-exact line, that commit must actually
     have removed the line, no later commit may have removed it again, and the
     revert message must carry a matching `Revert-Of: <full-sha>` trailer. The
     record must already be committed; adding an approval and using it in one
     commit is forbidden.
     pin_consistency_baseline.csv has its own key-level check in both hooks
     (pin_consistency --assert-shrink-only) and is only rule 1 here.
  3. A commit that ADDS a `pin-identity-override: <name> 0x<address> ...`
     line to targets/game/reverse/identity_evidence/ must declare each one in
     a trailer `Identity-Override: <name> 0x<address>` (approved by the project
     lead 2026-10-16). pin_consistency --delta honours only override lines the
     judged diff adds and verifies the caller each one cites; this makes every
     use visible in `git log --grep '^Identity-Override:'`.

WHERE. .githooks/commit-msg runs `--commit-msg FILE` on the staged change;
.githooks/pre-push runs `--range BASE TIP` on every outgoing commit, so a
commit made with --no-verify, by cherry-pick or by rebase is still judged.
Both hooks run this checker AS OF THE BASE revision (HEAD, or the remote
tip), never the working copy, so an edit to this file cannot approve itself.

LIMIT. Client-side hooks are advisory against an agent that edits the hooks
or pushes with --no-verify (both forbidden by AGENTS.md). Hard enforcement
needs a server-side or CI run of `--range` over what reaches master.

  python3 tools/protected_paths.py --commit-msg .git/COMMIT_EDITMSG
  python3 tools/protected_paths.py --range BASE TIP
  python3 tools/protected_paths.py --list
"""
import argparse
import fnmatch
import json
import re
import subprocess
import sys

PROTECTED = (
    # the byte gate and its evidence cache
    "build.sh", "build.cmd", "tools/build.py", "tools/gate_baseline.py",
    "tools/marker_reencode.py",
    "tools/verification_cache.py", "tools/delta_sources.py", "tools/header_dependents.py",
    "tools/layout_migration.py", "tools/find_declared_unmatched.py",
    # the publisher decides what reaches master and with which checker
    "tools/publisher.py", "tools/publisher_pre_push.sh", "tools/publisher_fixtures/*",
    # which models may judge, and how they are called (decision record, pillar 5)
    "tools/judges.py", "tools/judges.json",
    "tools/publisher_gate.py", "tools/publisher_hook.py", "tools/publisher_service.py",
    "targets/game/reverse/publisher_mode",
    # the linked-build rules
    "tools/link_census.py", "tools/link_debt.py", "tools/alias_guard.py",
    # cycle measurement, closure credit, local authority and work admission
    "tools/link_cycle.py", "tools/link_cycle_context.py", "tools/cycle_source.py",
    "tools/closure_report.py", "tools/cycle_artifacts.py", "tools/publish_cycle.py",
    "tools/cycle_diff.py", "tools/data_back_rank.py", "tools/cycle_launch.py", "tools/cycle_stamp.py",
    "tools/repair_queue.py", "tools/router_shadow.py", "tools/comdat_families.py",
    # ledger, identity and direction guards the hooks call
    "tools/check_csv.py", "tools/check_case_collisions.py", "tools/conversion_gate.py", "tools/identity_guard.py",
    "tools/multi_name.py", "tools/ctor_vtable.py", "tools/null_reloc.py",
    "tools/size_outlier.py", "tools/one_identity.py", "tools/pin_consistency.py", "tools/class_gate.py", "tools/ledger_guard.py",
    "tools/b_pin_check.py", "tools/name_regression.py", "tools/name_history.py",
    "tools/name_oracle.py", "tools/ea_name_guard.py", "tools/target_hooks.py",
    "tools/eol_guard.py", "tools/retired_guard.py", "tools/doc_budget.py",
    "tools/protected_paths.py", "tools/body_guard.py", "tools/dir32_record_guard.py",
    "tools/progress.py", "tools/hatch_counters.py", "tools/retail_inventory.py",
    # the advisory audit: its judge allowlist (judges.json), canaries and harness
    "tools/audit/*",
    "tools/ilt_oracle.py", "tools/ilt_guard.py", "targets/game/reverse/ilt_windows.tsv",
    "tools/abi_view.py",
    # the owner-approved dir32 operator corrections (tools/dir32_record_guard.py)
    "targets/game/reverse/dir32_operator_corrections.txt",
    # the hooks and CI that run all of the above
    ".githooks/*", ".github/workflows/*",
    # debt registers and exemption lists
    "targets/game/reverse/*baseline*", "targets/game/reverse/*_known_red.txt",
    "targets/game/reverse/*whitelist*", "targets/game/reverse/retail_inventory/*",
    "targets/game/reverse/verifier_revert_exceptions.jsonl",
)

TRAILER = re.compile(r"^Verifier-Change:[ \t]*(\S.{7,}?)[ \t]*$", re.MULTILINE)
REVERT_RECORD = "targets/game/reverse/verifier_revert_exceptions.jsonl"
REVERT_TRAILER = re.compile(r"^Revert-Of:[ \t]*([0-9A-Fa-f]{40})[ \t]*$", re.MULTILINE)
PLACEHOLDER = re.compile(r"<[^<>]*>")


def lines_set(text):
    return {line.strip() for line in text.splitlines() if line.strip() and not line.startswith("#")}


def exact_lines(text):
    """Lines without their terminators, preserving all other whitespace exactly."""
    return set(text.splitlines())


def counts(text):
    out = {}
    for line in text.splitlines():
        line = line.strip()
        if not line or line.startswith("#") or "=" not in line:
            continue
        key, _, value = line.partition("=")
        try:
            out[key.strip()] = int(value)
        except ValueError:
            continue
    return out


def findings(text):
    import csv
    import io
    return {row.get("finding", "") for row in csv.DictReader(io.StringIO(text))} - {""}


# Each measure returns {key: description} of what `new` adds over `old`, so
# a merge can be judged against every parent (a key grown vs all of them).

def _grown_lines(old, new):
    return {line: line for line in lines_set(new) - lines_set(old)}


def _grown_counts(old, new):
    """A raised count, and a count that is new (or deleted and reintroduced,
    review 2026-09-29: surplus deleted then restored as 1000) above zero."""
    before, after = counts(old), counts(new)
    return {k: f"{k} = {after[k]} (was {before[k] if k in before else 'absent'})"
            for k in after if after[k] > before.get(k, 0)}


def _grown_counts_or_keys(old, new):
    """identity_baseline.txt: its counts may not rise, and its keyed
    `@ <label> <address> <name>` lines may not be added."""
    grown = _grown_counts(old, new)
    grown.update({line: line for line in lines_set(new) - lines_set(old) if line.startswith("@ ")})
    return grown


def _moved_addresses(old, new):
    """dir32_addresses.csv: a recorded name's address never changes in a commit.
    Additions are judged by tools/dir32_record_guard.py in both hooks."""
    import csv
    import io
    before = {r["name"]: r["va"].upper() for r in csv.DictReader(io.StringIO(old))}
    after = {r["name"]: r["va"].upper() for r in csv.DictReader(io.StringIO(new))}
    return {n: f"{n}: {before[n]} -> {after[n]}" for n in before.keys() & after.keys()
            if before[n] != after[n]}


def _grown_findings(old, new):
    return {f: f for f in findings(new) - findings(old)}


# path -> (what grows, detector whose change may excuse growth, or None)
SHRINK_ONLY = {
    "targets/game/reverse/full_gate_baseline.txt": (_grown_lines, None),
    "targets/game/reverse/dir32_known_red.txt": (_grown_lines, None),
    "targets/game/reverse/identity_baseline.txt": (_grown_counts_or_keys, None),
    "targets/game/reverse/body_guard_baseline.csv": (_grown_lines, None),
    "targets/game/reverse/dir32_addresses.csv": (_moved_addresses, None),
    "targets/game/reverse/alias_target_baseline.txt": (_grown_lines, None),
    "targets/game/reverse/name_oracle_baseline.csv": (_grown_findings, "tools/name_oracle.py"),
    "targets/game/reverse/ilt_contradicted_baseline.txt": (_grown_lines, "tools/ilt_guard.py"),
}


def git(*args, check=False):
    got = subprocess.run(["git", *args], capture_output=True, text=True, encoding="utf-8",
                         errors="replace")
    if check and got.returncode:
        raise SystemExit(f"protected_paths: git {' '.join(args)} failed: {got.stderr.strip()}")
    return got


def blob(rev, path):
    """File text at `rev` (':' = the index); '' when absent."""
    got = git("show", f"{rev}:{path}" if rev != ":" else f":{path}")
    return got.stdout if got.returncode == 0 else ""


def revert_records(rev):
    """Committed false-green revert approvals; malformed records fail closed."""
    records = []
    for lineno, line in enumerate(blob(rev, REVERT_RECORD).splitlines(), 1):
        if not line.strip() or line.lstrip().startswith("#"):
            continue
        try:
            record = json.loads(line)
            sha, path = record["revert_of"], record["path"]
            restored, why = record["line"], record["reason"]
        except (ValueError, KeyError, TypeError) as error:
            raise SystemExit(f"protected_paths: invalid {REVERT_RECORD} at {rev} line {lineno}: {error}")
        if (not isinstance(sha, str) or not re.fullmatch(r"[0-9A-Fa-f]{40}", sha)
                or not all(isinstance(value, str) and value for value in (path, restored, why))):
            raise SystemExit(f"protected_paths: invalid {REVERT_RECORD} at {rev} line {lineno}")
        records.append({"revert_of": sha.lower(), "path": path, "line": restored, "reason": why})
    return records


def revert_removed_lines(sha, path):
    """Exact lines a non-merge commit removed from path."""
    parts = git("rev-list", "--parents", "-n", "1", sha, check=True).stdout.split()
    if len(parts) != 2:
        return set()
    return exact_lines(blob(parts[1], path)) - exact_lines(blob(sha, path))


def removed_after(sha, old, path, line):
    """Whether a later commit removed the line relative to every parent."""
    later = git("log", "--full-history", "--format=%H", f"{sha}..{old}", "--", path,
                check=True).stdout.split()
    for commit in later:
        if line in exact_lines(blob(commit, path)):
            continue
        parts = git("rev-list", "--parents", "-n", "1", commit, check=True).stdout.split()
        parents = parts[1:]
        if parents and all(line in exact_lines(blob(parent, path)) for parent in parents):
            return True
    return False


def approved_revert_lines(old_revs, new_rev, path, lines, message):
    """Exact grown lines approved in every old revision and declared by message.

    message=None is only for body_guard's pre-commit check, which has no commit
    message yet; commit-msg and pre-push always supply it and require Revert-Of.
    Records are read from old_revs, never new_rev, so self-approval is impossible.
    The restoration must be byte-exact and no later commit may have removed the
    line again, so an approval cannot replay after a legitimate fix.
    """
    if not lines or (message is not None and not REVERT_TRAILER.search(message)):
        return set()
    trailers = None if message is None else {sha.lower() for sha in REVERT_TRAILER.findall(message)}
    candidate_lines = exact_lines(blob(new_rev, path))
    approved = None
    for old in old_revs:
        current = set()
        for record in revert_records(old):
            sha = record["revert_of"]
            if (record["path"] != path or record["line"] not in lines
                    or record["line"] not in candidate_lines):
                continue
            if trailers is not None and sha not in trailers:
                continue
            if git("merge-base", "--is-ancestor", sha, old).returncode != 0:
                continue
            if (record["line"] in revert_removed_lines(sha, path)
                    and not removed_after(sha, old, path, record["line"])):
                current.add(record["line"])
        approved = current if approved is None else approved & current
    return approved or set()


def protected(paths):
    return sorted(p for p in set(paths) if any(fnmatch.fnmatchcase(p, pat) for pat in PROTECTED))


HINT = "what changed and why"
ENTITY = re.compile(r"&(?:[A-Za-z]+|#[0-9]+|#x[0-9A-Fa-f]+);")


def placeholder(why):
    """True when a trailer text is no reason: a bare <placeholder>, or, once
    brackets, entities and punctuation are stripped, empty (no letter or
    digit) or the refusal's own hint (review round 2, 2026-10-13)."""
    if PLACEHOLDER.fullmatch(why.strip("`'\" \t.")):
        return True
    bare = re.sub(r"[\W_]+", " ", ENTITY.sub(" ", why))
    return " ".join(bare.split()).lower() in ("", HINT)


def reason(message):
    body = "\n".join(line for line in message.splitlines() if not line.startswith("#"))
    # with several trailers, any real one counts
    for found in TRAILER.finditer(body):
        why = found.group(1).strip()
        if not placeholder(why):
            return why
    return None


def banner(title, paths, why, where=""):
    bar = "=" * 72
    print(bar, file=sys.stderr)
    print(f"{title}{where}", file=sys.stderr)
    for path in paths:
        print(f"    {path}", file=sys.stderr)
    print(f"  Verifier-Change: {why}" if why else "  Verifier-Change: MISSING", file=sys.stderr)
    print(bar, file=sys.stderr)


def growth(old_revs, new_rev, touched, excused, message=""):
    """[(path, [grown items])] for shrink-only baselines that grew in ONE
    commit (or the staged change): `new_rev` against each of `old_revs`, its
    parents. An item counts only if it is new against every parent. A
    detector exception applies only when that same commit changes the
    detector and declares it (`excused`); review 2026-09-29 found a detector
    edit in one commit excusing growth in another when the range was pooled.
    Exact false-green revert restorations need their own committed approval
    and Revert-Of declaration in message."""
    out = []
    for path, (measure, detector) in SHRINK_ONLY.items():
        if path not in touched:
            continue
        if detector and detector in excused:
            continue
        new = blob(new_rev, path)
        grown = None
        for old in old_revs:
            items = measure(blob(old, path), new)
            grown = items if grown is None else {k: v for k, v in grown.items() if k in items}
        if grown:
            approved = approved_revert_lines(old_revs, new_rev, path, set(grown), message)
            if approved:
                print(f"protected_paths: approved exact Revert-Of restoration in {path} "
                      f"({len(approved)} line(s))", file=sys.stderr)
                grown = {key: value for key, value in grown.items() if key not in approved}
        if grown:
            out.append((path, sorted(grown.values())))
    return out


def report_growth(grown):
    for path, items in grown:
        print(f"protected_paths: {path} may only SHRINK; this adds:", file=sys.stderr)
        for item in items[:15]:
            print(f"    + {item}", file=sys.stderr)
        if len(items) > 15:
            print(f"    ... {len(items) - 15} more", file=sys.stderr)
    if grown:
        print("  Fix the finding instead. A Verifier-Change trailer does not excuse growth.",
              file=sys.stderr)


HOWTO = ("  Add a trailer line to the commit message saying why the check changes, e.g.\n"
         "      Verifier-Change: build.py masks the new reloc type 0x0007 (was reported red)\n"
         "  (git commit --amend keeps your change; the push hook checks every commit.)")


EVIDENCE_DIR = "targets/game/reverse/identity_evidence/"
OVERRIDE_LINE = re.compile(r"^[ \t]*pin-identity-override:[ \t]*(\S+)[ \t]+0x([0-9A-Fa-f]{1,8})\b",
                           re.MULTILINE)
OVERRIDE_TRAILER = re.compile(r"^Identity-Override:[ \t]*(\S+)[ \t]+0x([0-9A-Fa-f]{1,8})[ \t]*$",
                              re.MULTILINE)


def added_overrides(*diff_args):
    """{(name, address)} of override lines a diff ADDS under identity_evidence/."""
    text = git("diff", "-U0", "--no-color", "--no-renames", "--no-ext-diff", "--no-textconv",
               *diff_args, "--", EVIDENCE_DIR, check=True).stdout
    added = "\n".join(line[1:] for line in text.replace("\r", "").splitlines()
                      if line.startswith("+") and not line.startswith("+++ "))
    return {(name, int(address, 16)) for name, address in OVERRIDE_LINE.findall(added)}


def undeclared_overrides(overrides, message):
    body = "\n".join(line for line in message.splitlines() if not line.startswith("#"))
    declared = {(name, int(address, 16)) for name, address in OVERRIDE_TRAILER.findall(body)}
    return sorted(overrides - declared)


def report_overrides(missing, where=""):
    for name, address in missing:
        print(f"protected_paths: pin-identity-override for {name} 0x{address:08X}{where} has no "
              f"`Identity-Override: {name} 0x{address:08X}` trailer", file=sys.stderr)


def check_staged(message_file):
    if git("rev-parse", "-q", "--verify", "MERGE_HEAD").returncode == 0:
        return 0                        # a merge is judged per commit by the push hook
    head = "HEAD" if git("rev-parse", "-q", "--verify", "HEAD").returncode == 0 else None
    if head:
        with open(message_file, encoding="utf-8", errors="replace") as handle:
            missing = undeclared_overrides(added_overrides("--cached", head), handle.read())
        if missing:
            report_overrides(missing)
            return 1
    # --no-renames: a protected file moved to an unprotected path is listed under its old name too
    staged = git("diff", "--cached", "--name-only", "--no-renames", "--diff-filter=ACMRDT",
                 check=True).stdout.split()
    hits = protected(staged)
    if not hits:
        return 0
    with open(message_file, encoding="utf-8", errors="replace") as handle:
        message = handle.read()
    why = reason(message)
    head = "HEAD" if git("rev-parse", "-q", "--verify", "HEAD").returncode == 0 else None
    banner("PROTECTED VERIFIER/BASELINE PATHS IN THIS COMMIT", hits, why)
    grown = (growth([head], ":", set(staged), set(staged) if why else set(), message)
             if head else [])
    report_growth(grown)
    if not why:
        print("commit-msg: this commit changes verifier code or a baseline without saying so: "
              "add a `Verifier-Change: <what changed and why>` line to the commit message.",
              file=sys.stderr)
        print(HOWTO, file=sys.stderr)
        return 1
    return 1 if grown else 0


def parents_of(sha):
    return git("rev-list", "--parents", "-n", "1", sha, check=True).stdout.split()[1:]


def commit_paths(sha):
    parents = parents_of(sha)
    if len(parents) > 1:
        # only what the merge itself changed against every parent (a resolution)
        got = git("diff-tree", "--no-commit-id", "--cc", "--name-only", "-r", sha, check=True)
    elif parents:
        got = git("diff-tree", "--no-commit-id", "--name-only", "-r", sha, check=True)
    else:
        got = git("diff-tree", "--no-commit-id", "--root", "--name-only", "-r", sha, check=True)
    return [p for p in got.stdout.splitlines() if p]


def check_range(base, tip):
    commits = git("rev-list", "--reverse", f"{base}..{tip}", check=True).stdout.split()
    bad, grown = 0, []
    undeclared = 0
    for sha in commits:
        # An override line counts only when it is new against EVERY parent, so
        # a merge does not re-declare lines one side already carried.
        added = None
        for parent in parents_of(sha) or ["4b825dc642cb6eb9a060e54bf8d69288fbee4904"]:
            mine = added_overrides(parent, sha)
            added = mine if added is None else added & mine
        missing = undeclared_overrides(added or set(),
                                       git("log", "-1", "--format=%B", sha, check=True).stdout)
        if missing:
            report_overrides(missing, f" in {sha[:10]}")
            undeclared += 1
        paths = commit_paths(sha)
        hits = protected(paths)
        if not hits:
            continue
        message = git("log", "-1", "--format=%B", sha, check=True).stdout
        why = reason(message)
        subject = git("log", "-1", "--format=%s", sha).stdout.strip()
        banner("PROTECTED VERIFIER/BASELINE PATHS", hits, why, f" in {sha[:10]} {subject[:40]}")
        if not why:
            bad += 1
        # every commit against its own parent(s); the exception is this commit's alone
        parents = parents_of(sha) or ["4b825dc642cb6eb9a060e54bf8d69288fbee4904"]   # empty tree
        mine = growth(parents, sha, set(paths), set(paths) if why else set(), message)
        grown += [(f"{path} in {sha[:10]}", items) for path, items in mine]
    report_growth(grown)
    if undeclared:
        print(f"pre-push: {undeclared} outgoing commit(s) add a pin-identity-override line without "
              "its `Identity-Override: <name> 0x<address>` trailer (reword the commit).",
              file=sys.stderr)
    if bad:
        print(f"pre-push: {bad} outgoing commit(s) change verifier code or a baseline "
              "without a Verifier-Change trailer.", file=sys.stderr)
        print(HOWTO.replace("(git commit --amend keeps your change; the push hook checks every commit.)",
                            "(reword the named commit: git commit --amend if it is the last one)"),
              file=sys.stderr)
    return 1 if bad or grown or undeclared else 0


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    mode = ap.add_mutually_exclusive_group(required=True)
    mode.add_argument("--commit-msg", metavar="FILE")
    mode.add_argument("--range", nargs=2, metavar=("BASE", "TIP"))
    mode.add_argument("--list", action="store_true")
    args = ap.parse_args(argv)
    if args.list:
        print("\n".join(PROTECTED))
        return 0
    if args.commit_msg:
        return check_staged(args.commit_msg)
    return check_range(*args.range)


if __name__ == "__main__":
    sys.exit(main())
