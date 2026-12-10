"""link_check --plan: a greedy fix order that counts multi-blocker files."""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import link_check as C  # noqa: E402


def entry(*names, linked=False, addresses=0):
    return {"object": "x.obj", "linked": linked, "unresolved": list(names), "duplicates": [], "losers": [],
            "addresses": addresses, "wrong_selected": [], "alias_target": [], "alias_unknown": []}


def index(blockers, sizes):
    return {"meta": {"date": "d", "commit": "c"}, "blockers": blockers, "bytes": sizes}


def test_plan_ranks_a_shared_name_above_a_lone_one_and_counts_multi_blocker_files():
    # "shared" blocks three files that each also need "x", "y" or "z";
    # "lone" is one small file's only blocker. The sole-blocker queue sees
    # only "lone"; the plan sees that "shared" plus one more name links 300 B.
    ix = index({"a": entry("shared", "x"), "b": entry("shared", "y"), "c": entry("shared", "z"),
                "d": entry("lone"), "done": entry(linked=True)},
               {"a": 100, "b": 100, "c": 100, "d": 10, "done": 999})
    assert [r["name"] for r in C.queue_rows(ix)] == ["lone"]
    rows = C.plan_rows(ix)
    assert rows[0]["name"] == "shared" and rows[0]["step_bytes"] == 0
    assert {r["name"] for r in rows} == {"shared", "x", "y", "z", "lone"}
    assert rows[-1]["plan_bytes"] == 310  # every unlinked byte once all names are fixed
    assert all(r["files"] for r in rows)


def test_plan_steps_add_up_and_respect_the_limit():
    ix = index({"a": entry("p", "q"), "b": entry("q"), "c": entry("r", addresses=2)},
               {"a": 50, "b": 40, "c": 30})
    rows = C.plan_rows(ix)
    assert sum(r["step_bytes"] for r in rows) == rows[-1]["plan_bytes"] == 120
    assert C.ADDRESSES in {r["name"] for r in rows}
    assert len(C.plan_rows(ix, limit=2)) == 2


def test_plan_skips_files_a_later_census_saw_link():
    ix = index({"a": entry("p"), "b": entry("q")}, {"a": 50, "b": 40})
    rows = C.plan_rows(ix, linked=frozenset({"a"}))
    assert [r["name"] for r in rows] == ["q"]


def test_publish_plan_writes_the_rows_next_plan_reads(tmp_path, monkeypatch):
    import csv
    monkeypatch.setattr(C, "linked_since", lambda census: (frozenset(), "", ""))
    ix = index({"a": entry("shared", "x"), "b": entry("shared")}, {"a": 30, "b": 20})
    out = tmp_path / "plan.csv"
    C.publish_plan(ix, out)
    rows = list(csv.DictReader(out.open(newline="", encoding="utf-8")))
    assert list(rows[0]) == C.PLAN_FIELDS
    assert [r["name"] for r in rows] == ["shared", "x"]
    assert rows[-1]["plan_bytes"] == "50" and rows[0]["census"] == "c"
