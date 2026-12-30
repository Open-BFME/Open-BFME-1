"""Historical identity survives an RVA bank move and an owner-name change."""
import json
import subprocess
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import bash_path
import name_regression as N
import name_history as H

FIXTURES = Path(__file__).parent / 'fixtures/name_regression'
BEFORE = (FIXTURES / 'before.cpp').read_text()
AFTER = (FIXTURES / 'after.cpp').read_text()
BANK = 'targets/game/reverse/attempts/0x00695e20.cpp'
CODE = 'game/GameEngine/Source/Common/Rva00695E20LodGate.cpp'
EXPECTED = {
    ('GameLODManager', 'Rva00695E20LodView'),
    ('m_rowFlags', 'm_field174'),
    ('m_activeRow', 'm_field16CC'),
    ('m_lodSelector', 'm_fieldB60'),
}


def git(root, *args):
    return N.git(root, *args)


def put(root, path, text, stage=True):
    p = root / path
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text(text)
    if stage:
        git(root, 'add', '--', path)


@pytest.fixture
def repo(tmp_path):
    git(tmp_path, 'init', '-q')
    git(tmp_path, 'config', 'user.name', 'Fixture')
    git(tmp_path, 'config', 'user.email', 'fixture@example.invalid')
    return tmp_path


def commit(root):
    git(root, 'commit', '-qm', 'fixture')
    return git(root, 'rev-parse', 'HEAD').strip()


def incident(root, keep_bank=False, path=CODE):
    put(root, BANK, BEFORE)
    old = commit(root)
    if not keep_bank:
        git(root, 'rm', '-q', BANK)
    put(root, path, AFTER)
    put(root, 'targets/game/reverse/functions.csv', f'?check@Rva00695E20LodGate@@QBE_NXZ,,0x00695E20,54,{path},matched,evidence\n')
    return old


def test_exact_original_commit_fixture():
    assert set(N.regressions(BEFORE, AFTER)) == EXPECTED


def test_offset_pointer_name_is_already_opaque():
    assert N.opaque('m_p10')
    assert N.regressions('class C { void *m_p10; };',
                         'class C { void *m_reserved; };') == []


def test_header_adoption_does_not_pair_removed_type_with_retained_layout():
    retained = 'class Rva0050F8B0FunctorHolder { void *m_ptr; };'
    before = 'class StringBase { void *m_data; };\n' + retained
    after = '#include "string_base.h"\n' + retained
    assert N.regressions(before, after) == []


def test_new_owner_with_same_layout_still_reports_name_regression():
    assert set(N.regressions('class StringBase { void *m_data; };',
                            'class Rva0050F8B0FunctorHolder { void *m_ptr; };')) == {
        ('StringBase', 'Rva0050F8B0FunctorHolder'), ('m_data', 'm_ptr')}


def test_renamed_type_is_detected_beside_a_retained_type_of_the_same_shape():
    # One file loses a type whose members are renamed to offsets and keeps an
    # unrelated type of the identical layout. The survivor is not a carrier,
    # and it must not hide the rename that really happened.
    retained = 'class Unchanged { int m_count; int m_total; };\n'
    assert set(N.regressions('class MovedType { int m_alpha; int m_beta; };\n' + retained,
                            'class Rva00123456 { int m_field0; int m_field4; };\n' + retained)) == {
        ('MovedType', 'Rva00123456'), ('m_alpha', 'm_field0'), ('m_beta', 'm_field4')}
    # A single removed type is the same case without the surviving sibling.
    assert set(N.regressions('class MovedType { int m_alpha; int m_beta; };',
                            'class Rva00123456 { int m_field0; int m_field4; };')) == {
        ('MovedType', 'Rva00123456'), ('m_alpha', 'm_field0'), ('m_beta', 'm_field4')}


def test_retained_set_does_not_exempt_an_in_place_rename():
    # The retained set names types that stayed in their OWN file, so it is only
    # consulted when the type left. Gating the in-place branch on it too would
    # silently drop the common rename-in-the-same-file case.
    before = 'class MovedType { int m_alpha; int m_beta; };\nclass Kept { int m_count; };\n'
    after = 'class Rva00123456 { int m_field0; int m_field4; };\nclass Kept { int m_count; };\n'
    assert set(N.regressions(before, after, {'Kept'})) == {
        ('MovedType', 'Rva00123456'), ('m_alpha', 'm_field0'), ('m_beta', 'm_field4')}


def test_shared_layout_does_not_suppress_a_genuine_rename():
    # Two removed types share the new layout, so the layout alone cannot say
    # which one moved. Reporting both keeps the real rename reachable; a
    # documented correction closes the false one.
    before = ('class MovedType { int m_alpha; int m_beta; };\n'
              'class Dropped { int m_count; int m_total; };\n')
    after = 'class Rva00123456 { int m_field0; int m_field4; };\n'
    findings = set(N.regressions(before, after))
    assert {('MovedType', 'Rva00123456'), ('m_alpha', 'm_field0'),
            ('m_beta', 'm_field4')} <= findings
    # The member-name tiebreak the old carrier check relied on is not evidence
    # of anything when the new type renamed its own members to offsets.
    assert {('Dropped', 'Rva00123456'), ('m_count', 'm_field0')} <= findings


# The real incident: 0x001246F0 moved out of Bfme5NodeMakers.cpp, whose
# 12-byte Bfme5RefNode stayed behind and whose own 12-byte Bfme5ParseNode12
# disappeared with it. See
# targets/game/reverse/identity_evidence/00125ce0-spawnunit-module-data-ctor.md.
MAKERS = 'game/GameEngine/Source/Common/Bfme5NodeMakers.cpp'
OATHBREAKERS = ('game/GameEngine/Source/GameLogic/Object/Behavior/'
                'OathbreakersFadeAwayBehaviorFriendNewModuleDataThunk.cpp')
MAKERS_BEFORE = '''\
void * __cdecl operator new(unsigned int n);

extern void *g_bfme5RefVtable;

struct Bfme5RefNode
{
\tvoid *m_bfmeVptr;
\tint m_bfmeRefCount;
\tint m_bfmePad;
};

struct Bfme5ParseNode12
{
\tvoid *m_bfmeVptr;
\tint m_bfme04;
\tint m_bfme08;
};

void * __cdecl bfme5MakeParseNodeC(INI *ini)
{
\tBfme5ParseNode12 *q = (Bfme5ParseNode12 *)operator new(12);
\treturn q;
}
'''
MAKERS_AFTER = MAKERS_BEFORE[:MAKERS_BEFORE.index('struct Bfme5ParseNode12')]
OATHBREAKERS_AFTER = '''\
void * __cdecl operator new(unsigned int);

class OathbreakersFadeAwayBehaviorModuleData
{
public:
\tvoid *m_bfmeVptr;
\tint m_bfme04;
\tint m_bfme08;
};

void * __cdecl bfme5MakeParseNodeC(INI *ini)
{
\tOathbreakersFadeAwayBehaviorModuleData *q =
\t\t(OathbreakersFadeAwayBehaviorModuleData *)operator new(0x0c);
\treturn q;
}
'''


def test_type_kept_in_its_own_file_is_not_a_carrier_for_the_new_file():
    # Without the new snapshot of the old path the shared 12-byte layout pairs
    # the untouched reference-counted node with the moved record, which is the
    # false association the correction file has to close today. The m_bfme*
    # fields are invented (owner ruling 2026-10-09), so the carrier logic is
    # exercised with descriptive spellings of the retained node's fields.
    assert N.regressions(MAKERS_BEFORE, OATHBREAKERS_AFTER) == []
    before = (MAKERS_BEFORE.replace('m_bfmeRefCount', 'm_refCount')
              .replace('m_bfmePad', 'm_padTail'))
    assert set(N.regressions(before, OATHBREAKERS_AFTER)) == {
        ('m_padTail', 'm_bfme08'), ('m_refCount', 'm_bfme04')}
    assert N.regressions(before, OATHBREAKERS_AFTER, {'Bfme5RefNode'}) == []


def test_spawn_parse_record_move_is_silent_at_the_pairing_boundary(repo):
    put(repo, MAKERS, MAKERS_BEFORE)
    put(repo, 'targets/game/reverse/functions.csv',
        f'?bfme5MakeParseNodeC@@YAXXPAVINI@@@Z,,0x001246F0,57,{MAKERS},matched,evidence\n')
    commit(repo)
    put(repo, MAKERS, MAKERS_AFTER)
    put(repo, OATHBREAKERS, OATHBREAKERS_AFTER)
    put(repo, 'targets/game/reverse/functions.csv',
        f'?bfme5MakeParseNodeC@@YAXXPAVINI@@@Z,,0x001246F0,57,{OATHBREAKERS},matched,evidence\n')

    assert N.check(repo, 'HEAD', ':') == ([], 0)
    # The boundary is what settles it: the old file still declares the node.
    retained = {}
    paired = N.pairs(repo, 'HEAD', ':', retained)
    assert retained[MAKERS] == {'Bfme5RefNode'}
    assert (MAKERS, OATHBREAKERS) in {(a, b) for a, b, _, _ in paired}


def test_pushed_history_catches_a_regression_restored_later(repo):
    put(repo, BANK, BEFORE)
    old = commit(repo)
    git(repo, 'rm', '-q', BANK)
    put(repo, CODE, AFTER)
    put(repo, 'targets/game/reverse/functions.csv',
        f'?check@Rva00695E20LodGate@@QBE_NXZ,,0x00695E20,54,{CODE},matched,evidence\n')
    bad = commit(repo)
    put(repo, CODE, BEFORE)
    new = commit(repo)

    assert N.check(repo, old, new)[0] == []
    commits, findings, accepted = H.check(repo, old, new)
    assert commits == [bad, new]
    assert {(f.old_name, f.new_name) for sha, f in findings if sha == bad} == EXPECTED
    assert accepted == 0


@pytest.mark.parametrize('old,new', [
    ('GameLODManager', 'Rva00695E20LodView'),
    ('m_activeRow', 'm_field16CC'),
    ('calculateScore', 'sub_00123456'),
    ('calculateScore', 'Rva00123456'),
    ('m_pendingEvents', 'm_unk20'),
])
def test_descriptive_to_opaque_token_substitution(old, new):
    assert (old, new) in N.regressions(f'int {old}();', f'int {new}();')


@pytest.mark.parametrize('before,after', [
    (
        'void calculateScore() {}',
        'static int Rva00123456() { return 0; }',
    ),
    (
        'class Known { public: void calculateScore(); };',
        'class Known { public: void __cdecl Rva00123456(); };',
    ),
])
def test_function_declaration_rename_survives_signature_prefix_change(before, after):
    assert ('calculateScore', 'Rva00123456') in N.regressions(before, after)


@pytest.mark.parametrize('name', ['Gen_00123456', 'Gen00123456'])
def test_address_derived_gen_spellings_are_opaque(name):
    assert N.opaque(name)
    assert ('calculateScore', name) in N.regressions(
        'void calculateScore();', f'void {name}();')


def test_function_declaration_guard_does_not_pair_retained_or_added_functions():
    before = 'void calculateScore();'
    retained = 'static int calculateScore();'
    added = 'void calculateScore(); static int Rva00123456();'
    assert N.regressions(before, retained) == []
    assert N.regressions(before, added) == []


def test_function_declaration_guard_does_not_pair_ambiguous_overloads():
    before = 'void calculateScore(int); void calculateScore(float);'
    after = 'void Rva00123456(double); void Rva00654321(char);'
    assert N._function_declaration_regressions(N.tokens(before), N.tokens(after)) == set()


def test_function_declaration_guard_does_not_pair_calls_or_attributes():
    call_before = 'void run() { calculateScore(); }'
    call_after = 'void run() { Rva00123456(); }'
    qualified_call_before = 'void run() { if (Owner::calculateScore()) {} }'
    qualified_call_after = 'void run() { if (Owner::Rva00123456()) {} }'
    attribute_before = '__declspec(naked) void generated() {}'
    attribute_after = '__declspec(Rva00123456) void generated() {}'
    assert ('calculateScore', 'Rva00123456') in N.regressions(call_before, call_after)
    assert N._function_declaration_regressions(N.tokens(call_before), N.tokens(call_after)) == set()
    assert ('calculateScore', 'Rva00123456') in N.regressions(qualified_call_before, qualified_call_after)
    assert N._function_declaration_regressions(N.tokens(qualified_call_before), N.tokens(qualified_call_after)) == set()
    assert N.regressions(attribute_before, attribute_after) == []


def test_removed_template_helper_is_not_renamed_to_new_plain_class():
    before = ('template <bool threads, int instance> class __node_alloc '
              '{ public: static void deallocate(void *, unsigned); };')
    after = 'class Rva0009F820Host { public: ProfileList copyStringAt14(); };'
    assert N.regressions(before, after) == []


def test_template_class_rename_still_catches_downgrade():
    before = 'template <typename T> class Named { public: int m_count; };'
    after = 'template <typename T> class Rva00123456 { public: int m_count; };'
    assert ('Named', 'Rva00123456') in N.regressions(before, after)


def test_shifted_layout_does_not_invent_field_pairings():
    before = 'class Known { int m_count; int m_total; };'
    after = 'class Rva00123456 { char pad; int m_field0; int m_field4; };'
    findings = N.regressions(before, after)
    assert ('Known', 'Rva00123456') in findings
    assert ('m_count', 'm_field0') not in findings
    assert ('m_total', 'm_field4') not in findings


def test_unknown_member_type_does_not_hide_simple_rename():
    a = 'class Known {\nUnknown m_events;\n};'
    b = a.replace('m_events', 'm_field20')
    assert N.regressions(a, b) == [('m_events', 'm_field20')]


def test_layout_catches_owner_and_field_despite_extra_body_changes():
    a = 'class Known {\nint m_events;\nint m_count;\n};'
    b = 'class Rva00123456 {\nint m_field0;\nint m_field4;\nvoid newlyAdded();\n};'
    assert set(N.regressions(a, b)) >= {('Known', 'Rva00123456'), ('m_events', 'm_field0'), ('m_count', 'm_field4')}


@pytest.mark.parametrize('before,after', [
    ('int m_count;', 'int m_total;'),
    ('float m_viewAngle;', 'float m_fieldOfView;'),
    ('int m_count;', 'int m_reservedCapacity;'),
    ('int m_identifier;', 'int m_id;'),
    ('int m_field0;', 'int m_field4;'),
    ('int m_field0;', 'int m_count;'),
    ('', 'class Rva00123456 { int m_field0; };'),
    ('// Known m_count\nint x;', '// Rva00123456 m_field0\nint x;'),
    ('const char *s = "Known";', 'const char *s = "Rva00123456";'),
    ('/* class Known { int m_count; }; */', '/* class Rva00123456 { int m_field0; }; */'),
    ('int m_count;', ''),
    ('int m_4;', 'int m_pad;'),
    ('int m_bfmeXEQ;', 'int m_x;'),
    ('UnsignedShort m_value;', 'Rva00123456ShortField m_value;'),
])
def test_no_regression_for_preservation_improvement_or_unrelated_changes(before, after):
    assert N.regressions(before, after) == []


def test_old_names_in_comments_do_not_hide_regression():
    assert set(N.regressions(BEFORE, AFTER + '\n// GameLODManager m_activeRow m_rowFlags m_lodSelector\n')) == EXPECTED


def test_staged_bank_move(repo):
    incident(repo)
    findings, accepted = N.check(repo, 'HEAD', ':')
    assert {(f.old_name, f.new_name) for f in findings} == EXPECTED
    assert all(f.old_path == BANK and f.new_path == CODE for f in findings)
    assert accepted == 0


def test_generated_multi_body_source_is_not_paired_with_native_conversion(repo):
    generated = 'game/gen_small/fun_002.cpp'
    native = 'game/VectorCopy.cpp'
    put(repo, generated, 'struct V_ { virtual void v(int); };\n')
    put(repo, 'targets/game/reverse/functions.csv',
        '?m@Gen_003A6290@@QAEPAXHH@Z,,0x003A6290,11,'
        'game/gen_small/fun_002.cpp,matched,gen-shim\n')
    commit(repo)
    put(repo, native, 'struct Gen_t_003ab520_p24cd { int a[6]; };\n')
    put(repo, 'targets/game/reverse/functions.csv',
        '?real@Rva003A6290@@QAEXXZ,,0x003A6290,11,'
        'game/VectorCopy.cpp,matched,authored\n')

    findings, accepted = N.check(repo, 'HEAD', ':')
    assert findings == []
    assert accepted == 0


def test_rehomed_row_does_not_rename_unchanged_multirow_source(repo):
    original = 'game/Owner.cpp'
    extracted = 'game/Rva00527200Wrapper.cpp'
    put(repo, original,
        'class Drawable { public: void clearModelConditionState(int); };\n'
        'void Drawable::clearModelConditionState(int) {}\n')
    put(repo, 'targets/game/reverse/functions.csv',
        '?clearModelConditionState@Drawable@@QAEXH@Z,,0x00527200,15,'
        f'{original},matched,evidence\n')
    commit(repo)

    put(repo, extracted,
        'class Rva00527200Owner { public: void rva00527200(int); };\n'
        'void Rva00527200Owner::rva00527200(int) {}\n')
    put(repo, 'targets/game/reverse/functions.csv',
        '?rva00527200@Rva00527200Owner@@QAEXH@Z,,0x00527200,15,'
        f'{extracted},matched,evidence\n')

    # The old source still contains its original names. Only the ledger row
    # changed identity; comparing whole sources invents unrelated renames.
    assert (original, extracted) not in {
        (old_path, new_path) for old_path, new_path, _, _ in N.pairs(repo, 'HEAD', ':')
    }
    findings, _ = N.check(repo, 'HEAD', ':')
    assert {(f.old_path, f.old_name, f.new_name) for f in findings} == {
        ('targets/game/reverse/functions.csv', 'Drawable', 'Rva00527200Owner'),
        ('targets/game/reverse/functions.csv', 'clearModelConditionState', 'rva00527200'),
    }


def test_changed_source_extraction_still_detects_owner_and_member_downgrades(repo):
    old_path, new_path = 'game/Named.cpp', 'game/Rva00695E20LodGate.cpp'
    put(repo, old_path, BEFORE)
    put(repo, 'targets/game/reverse/functions.csv',
        f'?check@@YAXXZ,,0x00695E20,54,{old_path},matched,evidence\n')
    commit(repo)

    # The source was edited while one of its rows moved. Cross-file comparison
    # is still needed here to catch names absent from the unchanged symbol.
    put(repo, old_path, 'void retainedSibling() {}\n')
    put(repo, new_path, AFTER)
    put(repo, 'targets/game/reverse/functions.csv',
        f'?check@@YAXXZ,,0x00695E20,54,{new_path},matched,evidence\n')
    findings, _ = N.check(repo, 'HEAD', ':')
    assert EXPECTED <= {(f.old_name, f.new_name) for f in findings}


def test_edited_source_keeping_its_names_is_not_renamed_by_a_moved_row(repo):
    old_path, new_path = 'game/InGameUIAddSuperweapon.cpp', 'game/BridgeResolveFX.cpp'
    put(repo, old_path,
        'class InGameUI { public: void addSuperweapon(int); };\n'
        'void InGameUI::addSuperweapon(int) {}\n'
        'void movedHelper() {}\n')
    put(repo, 'targets/game/reverse/functions.csv',
        f'?movedHelper@@YAXXZ,,0x000EE6D0,32,{old_path},matched,evidence\n')
    commit(repo)

    # One row moves out; the old file is edited but still declares InGameUI.
    put(repo, old_path,
        'class InGameUI { public: void addSuperweapon(int); };\n'
        'void InGameUI::addSuperweapon(int) {}\n')
    put(repo, new_path,
        'class Rva000EE6D0StringAccessor { public: void rva000EE6D0(int); };\n'
        'void Rva000EE6D0StringAccessor::rva000EE6D0(int) {}\n')
    put(repo, 'targets/game/reverse/functions.csv',
        f'?movedHelper@@YAXXZ,,0x000EE6D0,32,{new_path},matched,evidence\n')
    findings, _ = N.check(repo, 'HEAD', ':')
    assert not {'InGameUI', 'addSuperweapon'} & {f.old_name for f in findings}


def test_pragma_comment_is_not_an_identifier():
    before = '#pragma comment(linker, "/alternatename:_x=?j_00004d63@@YAXXZ")\nvoid f() { x(); }\n'
    after = 'extern void j_00004d63();\nvoid f() { j_00004d63(); }\n'
    assert ('comment', 'j_00004d63') not in N.regressions(before, after)


def test_bank_need_not_be_deleted_and_filename_need_not_have_rva(repo):
    incident(repo, keep_bank=True, path='game/LodGate.cpp')
    findings, _ = N.check(repo, 'HEAD', ':')
    assert {(f.old_name, f.new_name) for f in findings} == EXPECTED


def test_worktree_fix_does_not_hide_staged_regression(repo):
    incident(repo)
    put(repo, CODE, BEFORE, stage=False)
    assert len(N.check(repo, 'HEAD', ':')[0]) == 4


def test_unstaged_regression_does_not_change_clean_index(repo):
    incident(repo)
    put(repo, CODE, BEFORE)
    put(repo, CODE, AFTER, stage=False)
    assert N.check(repo, 'HEAD', ':')[0] == []


def test_committed_range_reads_snapshots_not_worktree(repo):
    old = incident(repo)
    new = commit(repo)
    put(repo, CODE, BEFORE, stage=False)
    assert len(N.check(repo, old, new)[0]) == 4


def test_same_path_change_without_rva_or_ledger(repo):
    put(repo, 'game/Named.cpp', BEFORE)
    commit(repo)
    put(repo, 'game/Named.cpp', AFTER)
    assert len(N.check(repo, 'HEAD', ':')[0]) == 4


def test_git_move_without_rva_or_ledger(repo):
    put(repo, 'game/Old.cpp', BEFORE)
    commit(repo)
    git(repo, 'rm', '-q', 'game/Old.cpp')
    put(repo, 'game/New.cpp', BEFORE.replace('m_lodSelector', 'm_fieldB60'))
    findings, _ = N.check(repo, 'HEAD', ':')
    assert [(f.old_name, f.new_name) for f in findings] == [('m_lodSelector', 'm_fieldB60')]


def correction(repo, finding, **changes):
    entry = dict(vars(finding), evidence='docs/identity.md', reason='Independent caller contradicts the old owner; see the decoded call in identity.md.')
    entry.update(changes)
    put(repo, 'docs/identity.md', 'Fixture: independently decoded target differs from the old identity.\n')
    put(repo, N.CORRECTIONS, json.dumps([entry]))


def test_documented_correction_is_exact_and_does_not_exempt_other_names(repo):
    incident(repo)
    finding = N.check(repo, 'HEAD', ':')[0][0]
    correction(repo, finding)
    remaining, accepted = N.check(repo, 'HEAD', ':')
    assert len(remaining) == 3 and accepted == 1
    assert finding not in remaining
    put(repo, CODE, AFTER + '\n// changed snapshot\n')
    assert len(N.check(repo, 'HEAD', ':')[0]) == 4


@pytest.mark.parametrize('changes', [{'reason': ''}, {'reason': None}, {'evidence': None}, {'evidence': 'docs/missing.md'}, {'evidence': '/tmp/evidence'}])
def test_correction_requires_tracked_evidence_and_reason(repo, changes):
    incident(repo)
    correction(repo, N.check(repo, 'HEAD', ':')[0][0], **changes)
    with pytest.raises(ValueError, match='evidence and a reason'):
        N.check(repo, 'HEAD', ':')


def test_unstaged_evidence_is_not_accepted(repo):
    incident(repo)
    correction(repo, N.check(repo, 'HEAD', ':')[0][0])
    git(repo, 'rm', '--cached', 'docs/identity.md')
    with pytest.raises(ValueError, match='evidence and a reason'):
        N.check(repo, 'HEAD', ':')


def test_non_source_files_do_not_trigger_name_regressions(repo):
    put(repo, 'docs/example.cpp', BEFORE)
    commit(repo)
    put(repo, 'docs/example.cpp', AFTER)
    assert N.check(repo, 'HEAD', ':') == ([], 0)


def test_invalid_correction_file_fails_closed(repo):
    incident(repo)
    put(repo, N.CORRECTIONS, '{}')
    with pytest.raises(ValueError, match='must contain a list'):
        N.check(repo, 'HEAD', ':')


def test_cli_failure_and_success(repo, monkeypatch, capsys):
    incident(repo)
    monkeypatch.setattr(N, 'ROOT', repo)
    assert N.main(['HEAD', ':']) == 1
    assert '4 descriptive-to-placeholder' in capsys.readouterr().out
    put(repo, CODE, BEFORE)
    assert N.main(['HEAD', ':']) == 0


def test_restore_is_not_a_regression():
    restored = AFTER.replace('Rva00695E20LodView', 'GameLODManager').replace('m_field174', 'm_rowFlags').replace('m_field16CC', 'm_activeRow').replace('m_fieldB60', 'm_lodSelector')
    assert N.regressions(AFTER, restored) == []


def test_rva_ledger_link_between_semantic_paths(repo):
    old_path, new_path = 'game/Named.cpp', 'game/Moved.cpp'
    put(repo, old_path, BEFORE)
    put(repo, 'targets/game/reverse/functions.csv', f'?check@@YAXXZ,,0x00695E20,54,{old_path},matched,evidence\n')
    commit(repo)
    git(repo, 'rm', '-q', old_path)
    put(repo, new_path, AFTER)
    put(repo, 'targets/game/reverse/functions.csv', f'?check@@YAXXZ,,0x00695E20,54,{new_path},matched,evidence\n')
    assert len(N.check(repo, 'HEAD', ':')[0]) == 4


def test_ledger_only_symbol_downgrade_at_same_address(repo):
    path = 'game/Named.cpp'
    put(repo, path, 'class GameLODManager { public: int calculateScore(); };\n')
    put(repo, 'targets/game/reverse/functions.csv',
        f'?calculateScore@GameLODManager@@QAEHXZ,,0x00123456,16,{path},matched,evidence\n')
    commit(repo)
    put(repo, 'targets/game/reverse/functions.csv',
        f'?Rva00123456@Rva00123456Owner@@QAEHXZ,,0x00123456,16,{path},matched,evidence\n')
    findings, accepted = N.check(repo, 'HEAD', ':')
    assert accepted == 0
    assert {(f.old_name, f.new_name) for f in findings} == {
        ('calculateScore', 'Rva00123456'),
        ('GameLODManager', 'Rva00123456Owner'),
    }
    assert all(f.old_path == f.new_path == 'targets/game/reverse/functions.csv' for f in findings)


def test_ledger_symbol_at_different_address_is_not_paired(repo):
    path = 'game/Named.cpp'
    put(repo, 'targets/game/reverse/functions.csv',
        f'?calculateScore@GameLODManager@@QAEHXZ,,0x00123456,16,{path},matched,evidence\n')
    commit(repo)
    put(repo, 'targets/game/reverse/functions.csv',
        f'?Rva00654321@Rva00654321Owner@@QAEHXZ,,0x00654321,16,{path},matched,evidence\n')
    assert N.check(repo, 'HEAD', ':') == ([], 0)


def test_ledger_symbol_correction_requires_exact_row_snapshot(repo):
    path = 'game/Named.cpp'
    put(repo, 'targets/game/reverse/functions.csv',
        f'?calculateScore@Known@@QAEHXZ,,0x00123456,16,{path},matched,evidence\n')
    commit(repo)
    put(repo, 'targets/game/reverse/functions.csv',
        f'?Rva00123456@Known@@QAEHXZ,,0x00123456,16,{path},matched,evidence\n')
    finding = N.check(repo, 'HEAD', ':')[0][0]
    correction(repo, finding)
    assert N.check(repo, 'HEAD', ':') == ([], 1)
    put(repo, 'targets/game/reverse/functions.csv',
        f'?Rva00123456@Known@@QAEHXZ,,0x00123456,16,{path},matched,changed evidence\n')
    assert len(N.check(repo, 'HEAD', ':')[0]) == 1


def test_constructor_owner_name_is_read_from_msvc_symbol():
    assert N._symbol_names('??0GameLODManager@@QAE@XZ') == ('', 'GameLODManager')
    assert N._symbol_names('??0Rva00123456Owner@@QAE@XZ') == ('', 'Rva00123456Owner')


def test_source_path_with_spaces(repo):
    path = 'game/Space In Name.cpp'
    put(repo, path, BEFORE)
    commit(repo)
    put(repo, path, AFTER)
    assert len(N.check(repo, 'HEAD', ':')[0]) == 4


@pytest.mark.parametrize('path', ['game/Owner.cxx', 'game/Owner.cc', 'game/Owner.hh', 'inputs/reference/shims/Owner.h'])
def test_authored_source_and_shim_suffixes(repo, path):
    put(repo, path, BEFORE)
    commit(repo)
    put(repo, path, AFTER)
    assert len(N.check(repo, 'HEAD', ':')[0]) == 4


HOOKS = Path(__file__).resolve().parents[2] / '.githooks'


def hook_fixture(repo):
    # Unrelated gates are inert; run the real hook to verify that it refuses
    # unreviewed checker code even if that local checker would return success.
    for tool in ('name_regression', 'name_history', 'name_oracle', 'check_case_collisions',
                 'conversion_gate', 'check_csv', 'retired_guard', 'one_identity',
                 'eol_guard', 'b_pin_check', 'target_hooks', 'doc_budget', 'link_debt', 'ea_name_guard', 'name_lane',
                 'header_dependents', 'ledger_guard', 'layout_migration', 'empty_commits', 'replay_check'):
        put(repo, f'tools/{tool}.py', 'raise SystemExit(0)\n')
    put(repo, 'game/Names.cpp', BEFORE)
    return commit(repo)


def run_hook(repo, hook, old):
    head = git(repo, 'rev-parse', 'HEAD').strip()
    refs = f'refs/heads/main {head} refs/heads/main {old}\n' if hook == 'pre-push' else ''
    return subprocess.run([bash_path.bash(), str(HOOKS / hook)], cwd=repo,
                          input=refs, text=True, capture_output=True, env=bash_path.env())


@pytest.mark.parametrize('hook', ['pre-commit', 'pre-push'])
@pytest.mark.parametrize('checker', ['name_regression', 'name_oracle'])
def test_real_hooks_refuse_unstaged_checker_changes(repo, hook, checker):
    old = hook_fixture(repo)
    put(repo, 'game/Names.cpp', AFTER)
    if hook == 'pre-push':
        commit(repo)
    put(repo, f'tools/{checker}.py', 'raise SystemExit(0)  # unreviewed\n', stage=False)
    result = run_hook(repo, hook, old)
    assert result.returncode != 0
    assert 'name checker differs from' in result.stderr
    assert f'tools/{checker}.py' in result.stderr


def test_pre_push_refuses_unstaged_history_checker(repo):
    old = hook_fixture(repo)
    put(repo, 'game/Names.cpp', AFTER)
    commit(repo)
    put(repo, 'tools/name_history.py', 'raise SystemExit(0)  # unreviewed\n',
        stage=False)
    result = run_hook(repo, 'pre-push', old)
    assert result.returncode != 0
    assert 'name checker differs from pushed snapshot: tools/name_history.py' in result.stderr


@pytest.mark.parametrize('hook', ['pre-commit', 'pre-push'])
def test_real_hooks_refuse_an_untracked_checker(repo, hook):
    old = hook_fixture(repo)
    git(repo, 'rm', '--cached', 'tools/name_regression.py')
    put(repo, 'game/Names.cpp', AFTER)
    if hook == 'pre-push':
        commit(repo)
    result = run_hook(repo, hook, old)
    assert result.returncode != 0
    assert 'name checker differs from' in result.stderr


def test_real_commit_hook_allows_checker_matching_index(repo):
    old = hook_fixture(repo)
    put(repo, 'docs/change.md', 'Unrelated documentation.\n')
    result = run_hook(repo, 'pre-commit', old)
    assert result.returncode == 0, result.stdout + result.stderr


def test_reordered_retained_class_is_not_renamed_to_added_namespace():
    before = """
    class Logic {
    public:
        int find(int);
     };
     extern Logic *global;
    
    class Thing {
    public:
        char m_head[0x74];
     int m_identifier;
     };
    
    class Host {
    public:
        void run(Thing *thing);
     char m_head[8];
     int *m_object;
     char m_middle[0x14];
     int m_identifier;
     };
    
    void Host::run(Thing *thing) { int old = m_identifier;
     if(old) { int result = global->find(old);
     if (!result) m_identifier=0;
     } if(thing) { m_identifier=thing->m_identifier;
     notify(m_object);
     send(m_object);
     } }
    """
    after = """
    class Thing {
    public:
        void forward(int *m_object);
     char m_head[0x74];
     int m_identifier;
     };
    
    class Logic {
    public:
        int find(int);
     };
     extern Logic *global;
    
    namespace Rva00256AE0 {
    class Host {
    public:
        void run(Thing *thing);
     char m_head[8];
     int *m_object;
     char m_middle[0x14];
     int m_identifier;
     };
    
    void Host::run(Thing *thing) { int old = m_identifier;
     if(old) { int result = global->find(old);
     if (!result) m_identifier=0;
     } if(thing) { m_identifier=thing->m_identifier;
     thing->forward(m_object);
     send(m_object);
     } }
    }
    """
    assert N.regressions(before, after) == []
    # Keeping the type does not exempt a real member-name regression.
    changed = after.replace('int m_identifier;', 'int m_at74;', 1)
    assert ('m_identifier', 'm_at74') in N.regressions(before, changed)


def test_forward_declaration_does_not_preserve_renamed_type():
    before = 'class Thing {\nint m_count;\n};'
    after = 'class Thing;\nnamespace Rva00123456 {\nclass Rva00123456Type {\nint m_count;\n};\n}'
    assert ('Thing', 'Rva00123456Type') in N.regressions(before, after)


def test_retained_class_spelling_does_not_hide_unrelated_method_rename():
    before = """
    class ThingESN { public: int m_countESN; };
    class HostESN {
    public:
        void ThingESN();
    };
    void HostESN::ThingESN() {}
    """
    after = """
    class ThingESN { public: int m_countESN; };
    namespace Rva00256AE0 {
    class HostESN {
    public:
        void Rva00256AE0();
    };
    void HostESN::Rva00256AE0() {}
    }
    """
    assert ('ThingESN', 'Rva00256AE0') in N.regressions(before, after)


def test_bfme_placeholder_respelled_to_ledger_name_is_not_a_regression():
    assert N.regressions('void bfmeThingFoo();', 'void Rva00256AE0();') == []
    assert N.regressions('struct BfmeConv12 *p;', 'struct Gen_00256ae0 *p;') == []


def test_descriptive_name_respelled_to_bfme_placeholder_still_fails():
    assert ('UpdateWeapon', 'bfmeThing00256AE0') in N.regressions(
        'void UpdateWeapon();', 'void bfmeThing00256AE0();')


def test_hand_expanded_macro_parameter_is_not_a_rename():
    # 0x000FB1F0: four 17-byte forwarders were written through a macro whose
    # parameter NAME aligned with the class each expansion stands for.
    before = ('#define FORWARD(NAME, TARGET) \\\n'
              'void NAME::forward() \\\n'
              '{ TARGET(); }\n'
              'FORWARD(Rva000FB1F0, Rva00065A40)\n')
    after = 'void Rva000FB1F0::forward()\n{ Rva00065A40(); }\n'
    assert N.regressions(before, after) == []
    # A one-line helper macro whose parameter is the declared function name.
    before = '#define LOOP(HELPER) int *HELPER(int *p) { return p; }\nLOOP(f)\n'
    after = 'int *Rva000E3C10(int *p) { return p; }\n'
    assert N.regressions(before, after) == []


def test_macro_parameter_spelling_outside_its_define_is_still_checked():
    before = ('#define CALL(count) use(count)\n'
              'struct A { int count; };\nint g(A *a) { return a->count; }\n')
    after = ('#define CALL(count) use(count)\n'
             'struct A { int m_field0; };\nint g(A *a) { return a->m_field0; }\n')
    assert ('count', 'm_field0') in N.regressions(before, after)


def test_method_aligned_with_an_added_destructor_is_not_a_rename():
    # 0x00802330: moving the constructor into the destructors' TU aligned the
    # kept `void *m();` with the file's `virtual ~Rva00802380Base()`.
    before = 'class Gen_00800340 { public: void *m(); };\n'
    after = 'class Rva00802380Base { public: virtual ~Rva00802380Base() {} };\n'
    assert ('m', 'Rva00802380Base') not in N.regressions(before, after)


def test_destructor_of_a_renamed_class_is_still_checked():
    assert ('Foo', 'Rva00123456') in N.regressions(
        'class Foo { public: ~Foo(); };', 'class Rva00123456 { public: ~Rva00123456(); };')
    assert ('Foo', 'Rva00123456') in N.regressions(
        'Foo::~Foo() {}', 'Rva00123456::~Rva00123456() {}')


def test_bfme_field_respelled_to_offset_field_is_not_a_regression():
    before = 'struct A { int m_bfmeCount; }; int g(A *a) { return a->m_bfmeCount; }'
    after = 'struct A { int m_field4; }; int g(A *a) { return a->m_field4; }'
    assert N.regressions(before, after) == []


def test_descriptive_field_respelled_to_bfme_field_still_fails():
    before = 'struct A { int m_health; }; int g(A *a) { return a->m_health; }'
    after = 'struct A { int m_bfmeHealth; }; int g(A *a) { return a->m_bfmeHealth; }'
    assert ('m_health', 'm_bfmeHealth') in N.regressions(before, after)


@pytest.mark.parametrize('spelling', ['__declspec', '_declspec'])
@pytest.mark.parametrize('attribute', ['naked', 'noinline', 'novtable'])
def test_compiler_attribute_is_not_a_name_lost_during_conversion(spelling, attribute):
    before = f'{spelling}({attribute}) void d_004af520() {{ __asm {{ ret }} }}'
    after = 'typedef char Check[sizeof(Rva00344C50CounterMap) == 12 ? 1 : -1];'
    assert N.regressions(before, after) == []


def test_attribute_spelling_does_not_exempt_an_actual_function_name():
    before = '__declspec(naked) void generated() {}\nvoid naked() {}'
    after = '__declspec(naked) void generated() {}\nvoid Rva00123456() {}'
    assert ('naked', 'Rva00123456') in N.regressions(before, after)


def test_attribute_does_not_exempt_the_function_it_annotates():
    before = '__declspec(naked) void calculateScore() {}'
    after = '__declspec(naked) void Rva00123456() {}'
    assert ('calculateScore', 'Rva00123456') in N.regressions(before, after)


def test_qualified_definition_return_type_change():
    assert ('calculateScore', 'Rva00123456') in N.regressions(
        'void Owner::calculateScore() {}',
        'static int Owner::Rva00123456() { return 0; }')


# A lifted `_emit 055h` body replaced by native C++: the tokens of the MASM
# block are not names, and the offset members of the body that replaced it are
# not what they were renamed from. Reduced from
# game/GameEngineDevice/Source/W3DDevice/GameClient/Add_Prototype_Impl.cpp
# against game/GameEngine/Source/Common/BfmeConv2153.cpp, which reported
# `_emit -> m_f140` and `h -> m_at14`.
EMIT_LIFT = '''\
__declspec(naked) void AssetRegistry::Add_Prototype_Impl(void * /*proto*/)
\t\t_emit 055h
\t\t_emit 08Dh
\t\t_emit 04Ch
\t\t_emit 09Ah
\t\t_emit 0EEh
'''
EMIT_NATIVE = ''.join(f'\tunsigned int m_at{offset:X};\n'
                      for offset in range(0x0FC, 0x118, 4))


def test_asm_emit_directive_and_masm_literal_are_not_renamed_members():
    assert N.regressions(EMIT_LIFT, EMIT_NATIVE) == []


def test_asm_emit_directive_is_a_directive_not_a_name():
    # `_emit` is an MSVC intrinsic, so nothing in this tree can declare it and
    # it is a compiler directive, not a descriptive name to preserve.
    assert '_emit' in N.KEYWORDS and '__emit' in N.KEYWORDS
    assert not N.opaque('_emit')
    # A MASM literal is one literal; its `h` suffix is not an identifier.
    assert N.tokens('_emit 08Dh') == ['_emit', '08Dh']


@pytest.mark.parametrize('number', ['0x004063BB', '0XABCD', '42', '077'])
@pytest.mark.parametrize('suffix', ['', 'u', 'U', 'l', 'L', 'ul', 'UL',
                                    'lu', 'LU', 'll', 'LL', 'ull', 'ULL',
                                    'llu', 'LLU'])
def test_integer_suffix_is_part_of_literal(number, suffix):
    literal = number + suffix
    assert N.tokens('use(' + literal + ');') == ['use', '(', literal, ')', ';']


def test_unsigned_callback_address_to_relocatable_symbol_is_not_a_rename():
    before = 'registerModule(reinterpret_cast<CreateFn>(0x004063BBu));'
    after = 'registerModule(reinterpret_cast<CreateFn>(j_000063BB));'
    assert N.regressions(before, after) == []


@pytest.mark.parametrize('name', ['u', 'U', 'l', 'L', 'ul', 'ULL'])
def test_integer_suffix_spelling_as_real_identifier_still_has_protection(name):
    assert (name, 'j_000063BB') in N.regressions(
        f'registerModule({name});', 'registerModule(j_000063BB);')
    assert N.tokens(f'42 + {name}') == ['42', '+', name]


def test_asm_emit_exemption_does_not_exempt_the_names_around_it():
    before = '__declspec(naked) void calculateScore() { __asm { _emit 0C3h } }\n'
    after = '__declspec(naked) void Rva00123456() { __asm { _emit 0C3h } }\n'
    assert ('calculateScore', 'Rva00123456') in N.regressions(before, after)
    members = 'class Known { int m_counter; };\nclass Rva00123456 { int m_field0; };\n'
    assert ('m_counter', 'm_field0') in N.regressions(members, members.replace('m_counter', 'm_field0'))


# The same false positive from the reconstruction of the 0x001F72D0 constructor,
# which is what needed a name_corrections.json entry to be pushed: deleting
# .../ClearanceTestingSlowDeathBehaviorModuleDataCtorThunk.cpp into
# .../ClearanceTestingSlowDeathBehaviorModuleDataConstructor.cpp reported the
# assembly directive as renamed into the float it initializes,
# `_emit -> m_f210`. Reduced from that range, keeping the class the directive
# aligned against; the whole `regressions` result was exactly that one pair.
CTOR_LIFT = '''\
class ClearanceTestingSlowDeathBehaviorModuleData
{
public:
	ClearanceTestingSlowDeathBehaviorModuleData();
};

__declspec(naked) ClearanceTestingSlowDeathBehaviorModuleData::ClearanceTestingSlowDeathBehaviorModuleData()
{
	__asm {
		_emit 6Ah
		_emit 0FFh
		_emit 0A1h
		_emit 0CDh
	}
}
'''

CTOR_NATIVE = '''\
class Rva001F72D0FloatPair
{
public:
	float m_f210;

private:
	float m_f214;
};

class ClearanceTestingSlowDeathBehaviorModuleData
{
public:
	ClearanceTestingSlowDeathBehaviorModuleData();

private:
	Rva001F72D0FloatPair m_pair210;
	Rva001F72D0FloatPair m_pair218;
};

ClearanceTestingSlowDeathBehaviorModuleData::ClearanceTestingSlowDeathBehaviorModuleData()
	: m_pair210(),
	  m_pair218()
{
	m_pair210.m_f210 = 20.0f;
}
'''


def test_emit_directive_is_not_renamed_into_the_member_it_initializes():
    assert N.regressions(CTOR_LIFT, CTOR_NATIVE) == []
    # The member the directive used to align against is an offset name in its
    # own right, so the pairing was reported only because `_emit` read as a
    # descriptive identifier; nothing else in the range was lost.
    assert N.opaque('m_f210')


@pytest.mark.parametrize("text", [
    "// class StillHere { int m_count; };\n",
    'const char *description = "class StillHere { int m_count; };";\n',
    "class StillHere;\n",
])
def test_prose_and_forward_declarations_do_not_prove_retained_layout(tmp_path, text):
    path = 'game/example.cpp'
    assert N.retained_types(tmp_path, ':', {path: text}, [path])[path] == frozenset()


def test_only_actual_layout_definitions_are_retained(tmp_path):
    path = 'game/example.cpp'
    text = 'class Forward; // class Comment {};\nclass Actual { int m_count; };'
    assert N.retained_types(tmp_path, ':', {path: text}, [path])[path] == {'Actual'}


ILT_SRC = 'game/GameEngine/Source/GameLogic/Object/Contain/IltRespell.cpp'
ILT_BEFORE = 'extern "C" void ContestableContainFieldParse();\nvoid* f() { return (void*)&ContestableContainFieldParse; }\n'


def _ilt_case(tmp_path, new_name, ilt_rva=0x00015654, record_va=0x00415654, before=ILT_BEFORE):
    git(tmp_path, 'init', '-q')
    git(tmp_path, 'config', 'user.name', 'Fixture')
    git(tmp_path, 'config', 'user.email', 'fixture@example.invalid')
    put(tmp_path, ILT_SRC, before)
    put(tmp_path, 'targets/game/reverse/dir32_addresses.csv',
        f'name,va\n_ContestableContainFieldParse,0x{record_va:08X}\n')
    put(tmp_path, 'targets/game/reverse/functions.csv',
        f'?j_{ilt_rva:08X}@@YAXXZ,,0x{ilt_rva:08X},5,game/gen_small/thunks_009.cpp,matched,gen-thunk\n')
    commit(tmp_path)
    put(tmp_path, ILT_SRC, ILT_BEFORE.replace('extern "C" ', '').replace(
        'ContestableContainFieldParse', new_name))
    return N.check(tmp_path, 'HEAD', ':')[0]


def test_respelling_recorded_standin_to_ilt_row_at_its_address_passes(tmp_path):
    assert _ilt_case(tmp_path, 'j_00015654') == []


def test_respelling_to_ilt_row_at_a_different_address_still_fails(tmp_path):
    found = _ilt_case(tmp_path, 'j_00005245', ilt_rva=0x00005245)
    assert [(f.old_name, f.new_name) for f in found] == [('ContestableContainFieldParse', 'j_00005245')]


def test_respelling_to_ilt_name_without_ledger_row_still_fails(tmp_path):
    found = _ilt_case(tmp_path, 'j_00015654', ilt_rva=0x00019772)
    assert [(f.old_name, f.new_name) for f in found] == [('ContestableContainFieldParse', 'j_00015654')]


def test_respelling_recorded_standin_to_bfme_or_rva_still_fails(tmp_path):
    for i, name in enumerate(('bfme00415654', 'Rva00015654')):
        root = tmp_path / str(i)
        root.mkdir()
        found = _ilt_case(root, name)
        assert [(f.old_name, f.new_name) for f in found] == [('ContestableContainFieldParse', name)]


# The shape of ContestableContainFriendNewModuleDataThunk.cpp (re_attempts 58818).
ILT_IDENTIFIER_BEFORE = (
    'extern "C" void __cdecl __identifier("ContestableContainFieldParse")(MultiIniFieldParse &parse);\n'
    'void f(INI *ini, void *data) { ini->initFromINIMultiProc(data, &__identifier("ContestableContainFieldParse")); }\n')


def _identifier_after(name):
    # ?j_XXXXXXXX@@YAXXZ takes no parameters; the call site casts it.
    return (f'void __cdecl {name}();\n'
            f'void f(INI *ini, void *data) {{ ini->initFromINIMultiProc(data, (MultiIniFieldParseProc)&{name}); }}\n')


def test_identifier_spelled_standin_to_ilt_row_at_its_address_passes(tmp_path):
    _ilt_case(tmp_path, 'unused', before=ILT_IDENTIFIER_BEFORE)
    put(tmp_path, ILT_SRC, _identifier_after('j_00015654'))
    assert N.check(tmp_path, 'HEAD', ':')[0] == []


def test_identifier_spelled_name_to_bfme_or_rva_still_fails(tmp_path):
    for i, name in enumerate(('bfme00415654', 'Rva00015654')):
        root = tmp_path / str(i)
        root.mkdir()
        _ilt_case(root, 'unused', before=ILT_IDENTIFIER_BEFORE)
        put(root, ILT_SRC, _identifier_after(name))
        found = N.check(root, 'HEAD', ':')[0]
        assert ('ContestableContainFieldParse', name) in [(f.old_name, f.new_name) for f in found]


ADDR_SRC = 'game/GameEngine/Source/GameLogic/Object/AddrRespell.cpp'


def _addr_case(tmp_path, old, new, rows):
    git(tmp_path, 'init', '-q')
    git(tmp_path, 'config', 'user.name', 'Fixture')
    git(tmp_path, 'config', 'user.email', 'fixture@example.invalid')
    body = 'void {0}(void*, void*);\nvoid g(void*a){{ {0}(a, a); }}\n'
    put(tmp_path, ADDR_SRC, body.format(old))
    put(tmp_path, 'targets/game/reverse/functions.csv', rows)
    commit(tmp_path)
    put(tmp_path, ADDR_SRC, body.format(new))
    return [(f.old_name, f.new_name) for f in N.check(tmp_path, 'HEAD', ':')[0]]


GEN_ROW = '?bfmeForward@Gen_004125F0@@QAEXPAX0@Z,,0x004125F0,40,game/x.cpp,matched,evidence\n'


def test_address_named_callee_respelled_to_its_ledger_row_passes(tmp_path):
    assert _addr_case(tmp_path, 'forward4125F0', 'bfmeForward', GEN_ROW) == []


def test_address_named_callee_without_a_row_at_its_address_still_fails(tmp_path):
    rows = GEN_ROW.replace('0x004125F0', '0x004125F4')
    assert _addr_case(tmp_path, 'forward4125F0', 'bfmeForward', rows) == [('forward4125F0', 'bfmeForward')]


def test_descriptive_address_name_to_rva_without_matching_row_still_fails(tmp_path):
    assert _addr_case(tmp_path, 'applyObjectColorIndex383930', 'Rva00383930', GEN_ROW) == [
        ('applyObjectColorIndex383930', 'Rva00383930')]


def test_plain_descriptive_name_to_ledger_row_still_fails(tmp_path):
    assert _addr_case(tmp_path, 'forwardBuffer', 'bfmeForward', GEN_ROW) == [('forwardBuffer', 'bfmeForward')]


def test_glo_address_type_respelled_to_rva_owner_is_not_a_regression():
    before = 'struct Glo012F4B98Type; void f(Glo012F4B98Type *p) { g(p); }\n'
    after = 'struct Rva00592D60Owner; void f(Rva00592D60Owner *p) { g(p); }\n'
    assert N.regressions(before, after) == []


def test_descriptive_type_respelled_to_glo_address_name_still_fails():
    before = 'struct GameWindow; void f(GameWindow *p) { g(p); }\n'
    after = 'struct Glo012F4B98Type; void f(Glo012F4B98Type *p) { g(p); }\n'
    assert ('GameWindow', 'Glo012F4B98Type') in N.regressions(before, after)


def test_glo_prefix_without_an_address_stays_descriptive():
    assert not N.opaque('GlobalData') and not N.opaque('GlowEffect')


def test_unidentified_address_callee_respelled_to_ledger_placeholder_passes():
    # re_attempts 59731: unidentified_0000a272 -> bfmeGet80 is placeholder to placeholder.
    before = 'struct S { float unidentified_0000a272(int); }; float f(S *s) { return s->unidentified_0000a272(1); }\n'
    after = 'struct S { float bfmeGet80(int); }; float f(S *s) { return s->bfmeGet80(1); }\n'
    assert N.regressions(before, after) == []


def test_descriptive_name_respelled_to_unidentified_address_still_fails():
    before = 'struct S { void addExperience(int); }; void f(S *s) { s->addExperience(1); }\n'
    after = 'struct S { void unidentified_00380ee0(int); }; void f(S *s) { s->unidentified_00380ee0(1); }\n'
    assert ('addExperience', 'unidentified_00380ee0') in N.regressions(before, after)


def test_unidentified_without_an_address_stays_descriptive():
    assert not N.opaque('unidentified_owner') and not N.opaque('unidentified_00380ee0Owner')
    assert N.opaque('unidentified_00380EE0')


def test_bank_pairs_already_landed_in_the_source_are_not_reintroduced(repo):
    put(repo, BANK, BEFORE)
    put(repo, CODE, AFTER)
    commit(repo)
    put(repo, CODE, AFTER + '\nint addedLater() { return 1; }\n')
    assert N.check(repo, 'HEAD', ':')[0] == []


def test_bank_pair_introduced_by_this_change_still_fails(repo):
    put(repo, BANK, BEFORE)
    put(repo, CODE, BEFORE)
    commit(repo)
    put(repo, CODE, AFTER)
    findings, _ = N.check(repo, 'HEAD', ':')
    assert EXPECTED <= {(f.old_name, f.new_name) for f in findings}


def test_bank_loss_already_landed_is_not_reported_when_alignment_shifts(repo):
    put(repo, BANK, BEFORE)
    put(repo, CODE, AFTER)
    commit(repo)
    put(repo, CODE, 'extern void d_003e0930();\nextern void d_003e05b0();\n' + AFTER)
    assert N.check(repo, 'HEAD', ':')[0] == []


PIN_SRC = 'game/GameEngine/Source/Common/RTS/PinRespell.cpp'
PIN_BEFORE = ('class Shim { public: void destroy(); };\n'
              'void f(void *p) { ((Shim *)p)->destroy(); }\n')
PIN_AFTER = 'void j_00753450();\nvoid f(void *p) { j_00753450(); }\n'


def _pin_case(tmp_path, pin_rva):
    git(tmp_path, 'init', '-q')
    git(tmp_path, 'config', 'user.name', 'Fixture')
    git(tmp_path, 'config', 'user.email', 'fixture@example.invalid')
    put(tmp_path, PIN_SRC, PIN_BEFORE)
    put(tmp_path, 'targets/game/reverse/symbols.csv',
        f'name,address,notes\n?destroy@Shim@@QAEXXZ,0x{pin_rva:08X},pin\n')
    put(tmp_path, 'targets/game/reverse/functions.csv',
        '?j_00753450@@YAXXZ,,0x00753450,5,game/gen_small/thunks_037.cpp,matched,gen-thunk\n')
    commit(tmp_path)
    put(tmp_path, PIN_SRC, PIN_AFTER)
    return [(f.old_name, f.new_name) for f in N.check(tmp_path, 'HEAD', ':')[0]]


def test_pinned_standin_respelled_to_ilt_row_at_its_address_passes(tmp_path):
    assert ('destroy', 'j_00753450') not in _pin_case(tmp_path, 0x00753450)


def test_pinned_standin_at_another_address_still_fails(tmp_path):
    assert ('destroy', 'j_00753450') in _pin_case(tmp_path, 0x00753454)


def test_pinned_standin_respelled_to_lowercase_ilt_row_passes(tmp_path):
    # Ledger ?j_ rows spell hex in either case (?j_0000955c, re_attempts 59148).
    git(tmp_path, 'init', '-q')
    git(tmp_path, 'config', 'user.name', 'Fixture')
    git(tmp_path, 'config', 'user.email', 'fixture@example.invalid')
    put(tmp_path, PIN_SRC, PIN_BEFORE)
    put(tmp_path, 'targets/game/reverse/symbols.csv',
        'name,address,notes\n?destroy@Shim@@QAEXXZ,0x0075345C,pin\n')
    put(tmp_path, 'targets/game/reverse/functions.csv',
        '?j_0075345c@@YAXXZ,,0x0075345C,5,game/gen_small/thunks_037.cpp,matched,gen-thunk\n')
    commit(tmp_path)
    put(tmp_path, PIN_SRC, 'void j_0075345c();\nvoid f(void *p) { j_0075345c(); }\n')
    assert ('destroy', 'j_0075345c') not in [
        (f.old_name, f.new_name) for f in N.check(tmp_path, 'HEAD', ':')[0]]


LEDGER_SRC = 'game/GameEngine/Source/GameLogic/PinToLedger.cpp'
LEDGER_BEFORE = ('class GameLogic { public: bool isLivingWorld(); };\n'
                 'bool f(GameLogic *g) { return g->isLivingWorld(); }\n')
LEDGER_AFTER = ('class GameLogic { public: bool _bfme_isInLivingWorldCampaign(); };\n'
                'bool f(GameLogic *g) { return g->_bfme_isInLivingWorldCampaign(); }\n')


def _ledger_pin_case(tmp_path, pin_rva, rows):
    git(tmp_path, 'init', '-q')
    git(tmp_path, 'config', 'user.name', 'Fixture')
    git(tmp_path, 'config', 'user.email', 'fixture@example.invalid')
    put(tmp_path, LEDGER_SRC, LEDGER_BEFORE)
    put(tmp_path, 'targets/game/reverse/symbols.csv',
        f'name,address,notes\n?isLivingWorld@GameLogic@@QAE_NXZ,0x{pin_rva:08X},pin\n')
    put(tmp_path, 'targets/game/reverse/functions.csv', rows)
    commit(tmp_path)
    put(tmp_path, LEDGER_SRC, LEDGER_AFTER)
    return [(f.old_name, f.new_name) for f in N.check(tmp_path, 'HEAD', ':')[0]]


BODY_ROW = ('?_bfme_isInLivingWorldCampaign@GameLogic@@QAE_NXZ,,0x00382B50,91,'
            'game/GameEngine/Source/GameLogic/System/X.cpp,matched\n')
ILT_ROW = '?j_0001d1c9@@YAXXZ,,0x0001D1C9,5,game/gen_small/thunks_013.cpp,matched,gen-thunk;target=FUN_00782b50\n'
PAIR = ('isLivingWorld', '_bfme_isInLivingWorldCampaign')


def test_pin_respelled_to_ledger_row_at_its_address_passes(tmp_path):
    assert PAIR not in _ledger_pin_case(tmp_path, 0x00382B50, BODY_ROW)


def test_ilt_pin_respelled_to_ledger_row_at_ilt_target_passes(tmp_path):
    # re_attempts 58979: pin at ILT 0x1D1C9, ledger body at its target 0x382B50.
    assert PAIR not in _ledger_pin_case(tmp_path, 0x0001D1C9, ILT_ROW + BODY_ROW)


def test_pin_at_another_address_than_ledger_row_still_fails(tmp_path):
    assert PAIR in _ledger_pin_case(tmp_path, 0x00382B60, BODY_ROW)


def test_pin_without_ledger_row_at_its_address_still_fails(tmp_path):
    # The ILT row's target is not the pin's address: nothing proves the spelling.
    assert PAIR in _ledger_pin_case(tmp_path, 0x00382B50, ILT_ROW)


def test_name_the_ledger_row_spells_is_not_dropped(tmp_path):
    rows = BODY_ROW + '?isLivingWorld@GameLogic@@QAE_NXZ,,0x00382B50,91,game/x.cpp,matched\n'
    assert PAIR in _ledger_pin_case(tmp_path, 0x00382B50, rows)


PREF_SRC = 'game/GameEngine/Source/GameClient/PrefShim.cpp'


def _pref_case(tmp_path, new_type, pin_rva=0x0000AEAC):
    # re_attempts 59109: a pinned TU shim owner respelled to the types of the
    # ledger row at the pinned ILT's target.
    git(tmp_path, 'init', '-q')
    git(tmp_path, 'config', 'user.name', 'Fixture')
    git(tmp_path, 'config', 'user.email', 'fixture@example.invalid')
    put(tmp_path, PREF_SRC, 'struct CustomPreferenceMapShim { void *find(); };\n'
        'void *f(CustomPreferenceMapShim *m) { return m->find(); }\n')
    put(tmp_path, 'targets/game/reverse/symbols.csv',
        f'name,address,notes\n?find@CustomPreferenceMapShim@@QAEPAXXZ,0x{pin_rva:08X},shim\n')
    put(tmp_path, 'targets/game/reverse/functions.csv',
        '?j_0000aeac@@YAXXZ,,0x0000AEAC,5,game/gen_small/thunks_004.cpp,matched,gen-thunk;target=FUN_00480600\n'
        '??$_M_find@VAsciiString@@@?$_Rb_tree@VAsciiString@@URva00080600Value@@@_STL@@QBEPAU_Rb_tree_node_base@1@ABVAsciiString@@@Z,,0x00080600,90,game/x.cpp,matched\n')
    commit(tmp_path)
    put(tmp_path, PREF_SRC, f'struct {new_type} {{ void *find(); }};\n'
        f'void *f({new_type} *m) {{ return m->find(); }}\n')
    return [(f.old_name, f.new_name) for f in N.check(tmp_path, 'HEAD', ':')[0]]


def test_pinned_owner_respelled_to_decorated_ledger_type_passes(tmp_path):
    assert ('CustomPreferenceMapShim', 'Rva00080600Value') not in _pref_case(tmp_path, 'Rva00080600Value')


def test_pinned_owner_respelled_to_its_address_name_passes(tmp_path):
    assert ('CustomPreferenceMapShim', 'Rva00080600Tree') not in _pref_case(tmp_path, 'Rva00080600Tree')


def test_pinned_owner_respelled_to_another_address_name_fails(tmp_path):
    assert ('CustomPreferenceMapShim', 'Rva00080610Tree') in _pref_case(tmp_path, 'Rva00080610Tree')


def test_symbol_pairs_pair_method_with_method_and_owner_with_owner():
    assert N.symbol_pairs('?release@CodecState@@QAEXXZ', '?release@BfmeThingJT@@QAEXXZ') == [
        ('CodecState', 'BfmeThingJT')]
    assert N.symbol_pairs('??1BfmeErasedValue_00627200@@QAE@XZ', '??1QueuedDownload@@QAE@XZ') == [
        ('BfmeErasedValue_00627200', 'QueuedDownload')]
    assert N.symbol_pairs('_releaseState', '?release@@YAXXZ') == [('releaseState', 'release')]
    assert N.symbol_pairs('?f@A@@QAEXXZ', '?f@A@@QAEXH@Z') == []
    # an operator's owner and an argument's type are renames too (GPT-6.1-Sol, review round 1)
    assert N.symbol_pairs('??RCodecState@@QBE_NH@Z', '??RBfmeThingJT@@QBE_NH@Z') == [('CodecState', 'BfmeThingJT')]
    assert N.symbol_pairs('?releaseCodecState@@YAXPAPAUCodecState@@@Z',
                          '?releaseCodecState@@YAXPAPAUBfmeThingJT@@@Z') == [('CodecState', 'BfmeThingJT')]
    # names that do not line up, or that the reader cannot parse, get no pairs at all
    assert N.symbol_pairs('?run@Display@@QAEXPBVImage@@H@Z', '?run@Bfme5Host@@QAEXHH@Z') is None
    assert N.symbol_pairs('?f@C@@W3AEXXZ', '?f@D@@W3AEXXZ') is None


def test_declaration_shape_abstracts_names_and_resolves_parameter_back_references():
    shape = N.declaration_shape
    assert shape('?release@CodecState@@QAEXXZ') == shape('?release@BfmeThingJT@@QAEXXZ') == (
        'named', '::', 'member', 'E', 'X', ('X',))
    assert shape('??RCodecState@@QBE_NH@Z') == shape('??RBfmeThingJT@@QAE_NH@Z')   # `this` const-ness aside
    # (Foo*, Foo*) spells its second parameter as a back-reference; (Bar*, Baz*) cannot
    assert shape('?f@@YAXPAVFoo@@0@Z') == shape('?f@@YAXPAVBar@@PAVBaz@@@Z') == (
        'named', '', 'free', 'A', 'X', ('PAC', 'PAC'))
    # another form, kind, return or parameter list is another declaration
    assert shape('?bfmeDeleteVMP@@YAXPAXI@Z') == ('named', '', 'free', 'A', 'X', ('PAX', 'I'))
    assert shape('??3Gen007F0170@@SAXPAX@Z') == ('operator 3', '', 'static', 'A', 'X', ('PAX',))
    assert shape('?bfmeCallDQF@BfmeSubDQF@@QAEXPAVBfmeOtherDQF@@@Z') != shape(
        '?Get_Texture@ParticleBufferClass@@QBE?AVTextureHandleClass@1@XZ')
    assert shape('??0Foo@@QAE@ABV0@@Z') == ('operator 0', '', 'member', 'E', '@', ('ABC',))
    assert shape('?f@@YAXHZZ') == ('named', '', 'free', 'A', 'X', ('H', '...'))
    assert shape('?TheGlobalData@@3PAVGlobalData@@A') == ('named', '', 'data3', 'PAC')
    assert shape('_memcpy') is None and shape('?f@C@@W3AEXXZ') is None


def test_name_back_references_keep_template_arguments():
    """Compiled by MSVC: Box<int>::f(Box<int>*) and Crate<float>::g(Crate<float>*).
    The parameter's class is a name back-reference to the scope's template
    instance; resolving it keeps <int> against <float> (GPT-6.1-Sol, round 3)."""
    box, crate = '?f@?$Box@H@@QAEXPAU1@@Z', '?g@?$Crate@M@@QAEXPAU1@@Z'
    assert N.declaration_shape(box) == ('named', '::<H>', 'member', 'E', 'X', ('PAC<H>',))
    assert N.declaration_shape(crate) == ('named', '::<M>', 'member', 'E', 'X', ('PAC<M>',))
    assert N.mangled_identifiers(box) == (['f', 'Box'], ['Box'])
    # the symbol's own template name is not numbered; the scope's names are (MSVC, as LLVM reads it)
    assert N.mangled_identifiers(
        '??$_M_append_dispatch@PAG@?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@_STL@@'
        'AAEAAV01@PAG0ABU__false_type@1@@Z')[1][-4:] == ['basic_string', '_STL', '__false_type', '_STL']
    assert N.mangled_identifiers('?f@A@@QAEXPAV2@@Z') is None              # a back-reference past the table


def test_shape_keeps_each_scope_slot_and_the_convention():
    """GPT-6.1-Sol, round 4: B<int>::A::f() is not D::C<int>::g(), and a
    thiscall Box<int>::f(int) is not a cdecl Crate<int>::g(int)."""
    assert N.declaration_shape('?f@A@?$B@H@@QAEXXZ') != N.declaration_shape('?g@?$C@H@D@@QAEXXZ')
    assert N.declaration_shape('?f@?$Box@H@@QAEXH@Z') != N.declaration_shape('?g@?$Crate@H@@QAAXH@Z')
    assert N.declaration_shape('?f@A@?$B@H@@QAEXXZ') == N.declaration_shape('?g@C@?$D@H@@QAEXXZ')


def test_mangled_identifiers_reads_scope_then_type_names():
    assert N.mangled_identifiers('?queueFileForDownload@DownloadManager@@QAEXVAsciiString@@00000_N@Z') == (
        ['queueFileForDownload', 'DownloadManager'], ['AsciiString'])
    assert N.mangled_identifiers('?find@Rva009CA040Owner@@QBE?AURva009CA040Result@@ABVAsciiString@@@Z') == (
        ['find', 'Rva009CA040Owner'], ['Rva009CA040Result', 'AsciiString'])
    assert N.mangled_identifiers('??0Foo@@QAE@ABV0@@Z') == (['Foo'], ['Foo'])     # a back-reference repeats Foo
    assert N.mangled_identifiers('??_GFoo@@UAEPAXI@Z') == (['Foo'], [])
    assert N.mangled_identifiers('??2@YAPAXI@Z') == ([], [])
    assert N.mangled_identifiers('?TheGlobalData@@3PAVGlobalData@@A') == (['TheGlobalData'], ['GlobalData'])
    assert N.mangled_identifiers('?set@ScreenZoomFilter@@UAEHW4FilterModes@@@Z') == (
        ['set', 'ScreenZoomFilter'], ['FilterModes'])
    assert N.mangled_identifiers('?compareNoCase@?$StringBase@D@@QBEHABV1@@Z') == (
        ['compareNoCase', 'StringBase'], ['StringBase'])
    assert N.mangled_identifiers('?f@?$pair@$$CBVAsciiString@@H@_STL@@QAEXXZ') == (
        ['f', 'pair', '_STL'], ['AsciiString'])
    assert N.mangled_identifiers('_memcpy') == (['memcpy'], [])
    for unread in ('?f@C@@W3AEXXZ',                        # an adjustor thunk
                   '?f@@YAXP6AXH@Z@Z',                      # a function pointer argument
                   '??_7Foo@@6B@',                          # a vftable
                   '?f@?A0x12345678@@YAXXZ'):               # an anonymous namespace
        assert N.mangled_identifiers(unread) is None, unread


def test_refused_respellings_is_check_on_a_rename_pair(tmp_path):
    # an upgrade never reaches git; a downgrade is refused unless check() would accept it
    assert N.refused_respellings([('BfmeErasedValue_00627200', 'QueuedDownload')], root=tmp_path / 'absent') == set()
    git(tmp_path, 'init', '-q')
    git(tmp_path, 'config', 'user.name', 'Fixture')
    git(tmp_path, 'config', 'user.email', 'fixture@example.invalid')
    put(tmp_path, 'targets/game/reverse/symbols.csv', 'name,address,notes\n?destroy@Shim@@QAEXXZ,0x00753450,pin\n')
    put(tmp_path, 'targets/game/reverse/functions.csv',
        '?j_00753450@@YAXXZ,,0x00753450,5,game/gen_small/thunks_037.cpp,matched,gen-thunk\n')
    commit(tmp_path)
    # the pinned stand-in respelled to the ILT row at its own address: accepted, as by check()
    assert N.refused_respellings([('destroy', 'j_00753450')], root=tmp_path) == set()
    assert N.refused_respellings([('destroy', 'j_00753454'), ('CodecState', 'BfmeThingJT')], root=tmp_path) == {
        ('destroy', 'j_00753454'), ('CodecState', 'BfmeThingJT')}


APT_SRC = 'game/Libraries/Source/Apt/StringPool.cpp'
APT_ROW = ('?get@Rva8CB820Cache@@QAEPAUBfmeStringPool3AF0@@XZ,,0x008CB830,16,'
           'game/x.cpp,matched\n')


def _short_rva_case(repo, new_type, base_rows='', new_rows=None):
    put(repo, APT_SRC, 'struct Rva8CB820StringPool { int m_count; };\n'
        'int f(Rva8CB820StringPool *p) { return p->m_count; }\n')
    put(repo, 'targets/game/reverse/functions.csv', base_rows)
    commit(repo)
    put(repo, APT_SRC, f'struct {new_type} {{ int m_count; }};\n'
        f'int f({new_type} *p) {{ return p->m_count; }}\n')
    if new_rows is not None:
        put(repo, 'targets/game/reverse/functions.csv', new_rows)
    return [(f.old_name, f.new_name) for f in N.check(repo, 'HEAD', ':')[0]]


def test_short_rva_address_type_respelled_to_ledger_placeholder_passes(repo):
    # owner-queue row 123 (0835ab92be): the base ledger spells the new type.
    assert N.opaque('Rva8CB820StringPool') and N.opaque('Rva08CB820StringPool')
    assert _short_rva_case(repo, 'BfmeStringPool3AF0', APT_ROW) == []


def test_short_rva_type_respelled_to_its_own_address_passes(repo):
    assert _short_rva_case(repo, 'Rva008CB820StringPool') == []


def test_short_rva_type_respelled_to_unbacked_placeholder_fails(repo):
    assert _short_rva_case(repo, 'BfmeStringPool3AF0') == [
        ('Rva8CB820StringPool', 'BfmeStringPool3AF0')]


def test_short_rva_type_backed_only_by_a_row_added_with_it_fails(repo):
    assert ('Rva8CB820StringPool', 'BfmeStringPool3AF0') in _short_rva_case(
        repo, 'BfmeStringPool3AF0', '', APT_ROW)


def test_rva_without_an_address_stays_descriptive():
    assert not N.opaque('RvaFace') and not N.opaque('Rva8CB82String')
    assert N.downgrade('StringPool', 'Rva8CB820StringPool')


@pytest.mark.parametrize('keyword', ['__declspec', '__cdecl', '__stdcall', '__fastcall',
                                     '__thiscall', '__inline', '__forceinline', '__int8',
                                     '__int16', '__int32', '__int64', '__asm', '__try',
                                     '__except', '__finally', 'inline', 'virtual'])
def test_msvc_keyword_is_not_a_renamed_name(keyword):
    # 10 commits of 10-12 aligned `__declspec` against an ILT row's j_000070B3.
    assert not N.downgrade(keyword, 'j_000070B3')


def test_keyword_lookalike_is_still_a_name():
    assert N.downgrade('declspecHelper', 'j_000070B3')
    assert N.downgrade('virtualCall', 'j_000070B3')


CTOR_SRC = 'game/GameEngine/Source/GameLogic/AI/AIGuardMachineCtor.cpp'
CTOR_PIN = '??0AIGuardMachine@@QAE@PAVStateMachine@@@Z'


def _ctor_case(repo, row, new_type='Rva0015D1D0', new_row=None):
    put(repo, CTOR_SRC, 'class AIGuardMachine { public: AIGuardMachine(); };\n'
        'AIGuardMachine::AIGuardMachine() {}\n')
    put(repo, 'targets/game/reverse/symbols.csv', f'name,address,notes\n{CTOR_PIN},0x0015D1D0,pin\n')
    put(repo, 'targets/game/reverse/functions.csv', f'{row},,0x0015D1D0,64,{CTOR_SRC},matched\n')
    commit(repo)
    put(repo, CTOR_SRC, f'class {new_type} {{ public: {new_type}(); }};\n'
        f'{new_type}::{new_type}() {{}}\n')
    if new_row is not None:
        put(repo, 'targets/game/reverse/functions.csv', f'{new_row},,0x0015D1D0,64,{CTOR_SRC},matched\n')
    return [(f.old_name, f.new_name) for f in N.check(repo, 'HEAD', ':')[0]]


def test_pinned_ctor_class_respelled_to_its_address_fails(repo):
    # The row still spells ??0AIGuardMachine@@: the pin is not dropped there.
    assert ('AIGuardMachine', 'Rva0015D1D0') in _ctor_case(repo, CTOR_PIN)


def test_pinned_ctor_class_respelled_to_base_row_name_passes(repo):
    assert ('AIGuardMachine', 'Rva0015D1D0') not in _ctor_case(
        repo, '??0Rva0015D1D0@@QAE@PAVStateMachine@@@Z')


def test_row_renamed_with_its_source_does_not_certify_itself(repo):
    # The exemption reads the BASE ledger, which still spells the old name.
    found = _ctor_case(repo, CTOR_PIN, new_row='??0Rva0015D1D0@@QAE@PAVStateMachine@@@Z')
    assert ('AIGuardMachine', 'Rva0015D1D0') in found


DATUM_SRC = 'game/GameEngine/Source/Common/UnicodeString.cpp'


def _base_pin_case(repo, pins):
    put(repo, DATUM_SRC, 'extern const unsigned short *g_emptyUnicode;\n'
        'const unsigned short *f() { return g_emptyUnicode; }\n')
    put(repo, 'targets/game/reverse/symbols.csv', 'name,address,notes\n' + pins)
    put(repo, 'targets/game/reverse/functions.csv', '')
    commit(repo)
    put(repo, DATUM_SRC, 'extern const unsigned short *BFMEEmptyUnicodeString;\n'
        'const unsigned short *f() { return BFMEEmptyUnicodeString; }\n')
    return [(f.old_name, f.new_name) for f in N.check(repo, 'HEAD', ':')[0]]


def test_respelling_to_base_pin_at_the_same_address_passes(repo):
    # 5ec282b785: no base row there, but the base pins the new name at the address.
    assert _base_pin_case(repo, '?g_emptyUnicode@@3PBGB,0x00ABC000,pin\n'
                          '?BFMEEmptyUnicodeString@@3PBGB,0x00ABC000,pin\n') == []


def test_respelling_to_base_pin_at_the_image_base_relative_address_passes(repo):
    assert _base_pin_case(repo, '?g_emptyUnicode@@3PBGB,0x00EBC000,pin\n'
                          '?BFMEEmptyUnicodeString@@3PBGB,0x00ABC000,pin\n') == []


def test_respelling_to_base_pin_at_another_address_fails(repo):
    assert _base_pin_case(repo, '?g_emptyUnicode@@3PBGB,0x00ABC000,pin\n'
                          '?BFMEEmptyUnicodeString@@3PBGB,0x00ABC004,pin\n') == [
        ('g_emptyUnicode', 'BFMEEmptyUnicodeString')]


ILT_SRC = 'game/GameEngine/Source/GameClient/GUI/GameListBox.cpp'


def _ilt_signature_case(repo, row):
    put(repo, ILT_SRC, 'void RefreshGameListBox(void *w, bool b);\n'
        'void f(void *w) { RefreshGameListBox(w, true); }\n')
    put(repo, 'targets/game/reverse/symbols.csv',
        'name,address,notes\n?RefreshGameListBox@@YAXPAVGameWindow@@_N@Z,0x0000FD1C,pin\n')
    put(repo, 'targets/game/reverse/functions.csv', '')
    commit(repo)
    put(repo, ILT_SRC, 'void j_0000fd1c(void *w, bool b);\n'
        'void f(void *w) { j_0000fd1c(w, true); }\n')
    put(repo, 'targets/game/reverse/functions.csv',
        f'{row},,0x0000FD1C,5,game/gen_small/thunks_009.cpp,matched,gen-thunk\n')
    return [(f.old_name, f.new_name) for f in N.check(repo, 'HEAD', ':')[0]]


def test_respelling_to_ilt_row_with_a_signature_passes(repo):
    # d30e390803: the ILT row carries its target's signature.
    assert _ilt_signature_case(repo, '?j_0000fd1c@@YAXPAVGameWindow@@_N@Z') == []


def test_respelling_to_ilt_row_of_another_address_fails(repo):
    assert _ilt_signature_case(repo, '?j_0000fd1d@@YAXPAVGameWindow@@_N@Z') == [
        ('RefreshGameListBox', 'j_0000fd1c')]


def _ledger_change(repo, path, before, after):
    put(repo, path, before)
    commit(repo)
    put(repo, path, after)
    return {(f.old_name, f.new_name) for f in N.check(repo, 'HEAD', ':')[0]}


FN = 'targets/game/reverse/functions.csv'


def test_ledger_rename_hidden_by_a_size_change_fails(repo):
    assert _ledger_change(repo, FN,
                          '?calculateScore@Known@@QAEHXZ,,0x00123456,16,game/a.cpp,matched\n',
                          '?Rva00123456@Known@@QAEHXZ,,0x00123456,20,game/a.cpp,matched\n') == {
        ('calculateScore', 'Rva00123456')}


def test_ledger_rows_are_not_paired_by_overlap(repo):
    # 28fed15086: a false-tail retirement with a corrected start.
    assert _ledger_change(repo, FN,
                          '?onStructureUndone@Known@@QAEXXZ,,0x00C3546B,11,game/a.cpp,matched\n',
                          '?dup_00C35468@@YAXXZ,,0x00C35468,14,game/a.cpp,matched\n') == set()


def test_ledger_rename_of_an_outer_scope_fails(repo):
    assert _ledger_change(repo, FN,
                          '?update@Object@Game@@QAEXXZ,,0x00500100,16,game/a.cpp,matched\n',
                          '?update@Object@Rva00500100@@QAEXXZ,,0x00500100,16,game/a.cpp,matched\n') == {
        ('Game', 'Rva00500100')}


def test_ledger_row_of_another_shape_compares_two_parts_only(repo):
    # 95e52e3366: a ctor row converted to a ?j_ thunk lines up by position only.
    assert _ledger_change(repo, FN,
                          '??0SimpleParameterClass@@QAE@XZ,,0x00002874,5,game/a.cpp,matched\n',
                          '?j_00002874@@YAXXZ,,0x00002874,5,game/a.cpp,matched\n') == set()


SYM = 'targets/game/reverse/symbols.csv'
DATA = 'targets/game/reverse/data_rows.csv'
DATA_HEAD = 'name,address,address_kind,size,section,source,status,evidence,model\n'


def test_symbols_only_rename_fails(repo):
    assert _ledger_change(repo, SYM, 'name,address,notes\n?g_cameraPos@@3HA,0x01337A30,pin\n',
                          'name,address,notes\n?Glo01337A30@@3HA,0x01337A30,pin\n') == {
        ('g_cameraPos', 'Glo01337A30')}


def test_symbols_pins_at_different_addresses_are_not_paired(repo):
    assert _ledger_change(repo, SYM, 'name,address,notes\n?g_cameraPos@@3HA,0x01337A30,pin\n',
                          'name,address,notes\n?Glo01337A34@@3HA,0x01337A34,pin\n') == set()


def test_data_rows_only_rename_fails(repo):
    assert _ledger_change(repo, DATA, DATA_HEAD + '?g_cameraPos@@3HA,0x01337A30,va,4,.data,game/a.cpp,matched,e,m\n',
                          DATA_HEAD + '?Glo01337A30@@3HA,0x01337A30,va,4,.data,game/a.cpp,matched,e,m\n') == {
        ('g_cameraPos', 'Glo01337A30')}


def test_data_rows_at_different_addresses_are_not_paired(repo):
    assert _ledger_change(repo, DATA, DATA_HEAD + '?g_cameraPos@@3HA,0x01337A30,va,4,.data,game/a.cpp,matched,e,m\n',
                          DATA_HEAD + '?Glo01337A40@@3HA,0x01337A40,va,4,.data,game/a.cpp,matched,e,m\n') == set()


def test_ci_workflow_watches_symbols_and_data_rows():
    workflow = (Path(__file__).resolve().parents[2] / '.github/workflows/name-regression.yml').read_text()
    for path in (SYM, DATA):
        assert workflow.count(f"- '{path}'") == 2
