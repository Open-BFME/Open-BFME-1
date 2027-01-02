// Test driver for tools/component_link.py string: BFME's StringBase<char> and
// StringBase<wchar_t>, through StringBase.h only. Every check runs for both
// character types. The expected values are worked out by hand from Zero Hour's
// documented AsciiString behaviour and from what the retail bodies do; where the
// two differ, or retail does something a reader would not expect, a comment says so.
//
// The constructors are private to the library's two friends, AsciiString and
// UnicodeString. The driver has a small class of each name to reach them.
// There are no test doubles. argv[1], the scratch directory, is not needed.
//
// Not run, because it crashes: format() with more than 8192 characters of
// output. _vsnprintf and vswprintf return -1 then, and retail passes that on as
// a length to memcpy.
#include <process.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "StringBase.h"

// The library has bodies of its own for these; the header's inline ones would be
// second, different copies.
template <> void StringBase<char>::swap(StringBase<char> &other);
template <> void StringBase<wchar_t>::swap(StringBase<wchar_t> &other);

class AsciiString : public StringBase<char>
{
public:
    AsciiString() {}
    AsciiString(char c) : StringBase<char>(c) {}
    AsciiString(const char *s) : StringBase<char>(s) {}
    AsciiString(const char *s, int n) : StringBase<char>(s, n) {}
    AsciiString(const AsciiString &s) : StringBase<char>(s) {}
    AsciiString(const AsciiString &s, int start, int n) : StringBase<char>(s, start, n) {}
};

class UnicodeString : public StringBase<wchar_t>
{
public:
    UnicodeString() {}
    UnicodeString(wchar_t c) : StringBase<wchar_t>(c) {}
    UnicodeString(const wchar_t *s) : StringBase<wchar_t>(s) {}
    UnicodeString(const wchar_t *s, int n) : StringBase<wchar_t>(s, n) {}
    UnicodeString(const UnicodeString &s) : StringBase<wchar_t>(s) {}
    UnicodeString(const UnicodeString &s, int start, int n) : StringBase<wchar_t>(s, start, n) {}
};

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *handle, unsigned long ms);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *handle);

static int failures;
static const char *type_name;

static void check(bool ok, const char *what)
{
    printf("%s %s: %s\n", ok ? "PASS" : "FAIL", type_name, what);
    if (!ok)
        failures++;
}

static unsigned long lcg = 12345;

static int random_below(int n)
{
    lcg = lcg * 1103515245UL + 12345UL;
    return (int)((lcg >> 16) & 0x7FFF) % n;
}

// Memory in use in the whole process, in kilobytes. _heapwalk would count the
// blocks, but under Wine it does not see them all.
struct Region
{
    void *base, *allocation;
    unsigned long allocation_protect, size, state, protect, type;
};
extern "C" __declspec(dllimport) unsigned long __stdcall VirtualQuery(const void *address, Region *region, unsigned long size);

static long memory_in_use()
{
    Region region;
    long used = 0;
    for (char *at = 0; VirtualQuery(at, &region, sizeof region) == sizeof region && at + region.size > at; at += region.size)
        if (region.state == 0x1000)  // MEM_COMMIT
            used += region.size / 1024;
    return used;
}

// A literal in the character type under test. The wide ones live in a ring that
// is longer than any single expression needs.
template <typename T> struct Text;
template <> struct Text<char>
{
    static const char *of(const char *s) { return s; }
    static size_t length(const char *s) { return strlen(s); }
};
template <> struct Text<wchar_t>
{
    static const wchar_t *of(const char *s)
    {
        static wchar_t ring[16][256];
        static int next;
        wchar_t *out = ring[next++ & 15];
        int i = 0;
        do
            out[i] = (unsigned char)s[i];
        while (s[i++]);
        return out;
    }
    static size_t length(const wchar_t *s) { return wcslen(s); }
};

// Content, length and terminator, without using any comparison of the library.
template <typename T> static bool is(const StringBase<T> &s, const char *expected)
{
    const T *p = s.str();
    int n = (int)strlen(expected);
    if (s.getLength() != n || Text<T>::length(p) != (size_t)n)
        return false;
    for (int i = 0; i < n; i++)
        if (p[i] != (T)(unsigned char)expected[i])
            return false;
    return true;
}

template <typename S, typename T> struct Tests
{
    static const T *X(const char *s) { return Text<T>::of(s); }

    static void construct()
    {
        S empty, one((T)'x'), text(X("gondor")), part(X("gondor"), 4), null((const T *)0), copy(text);
        check(is<T>(empty, "") && empty.isEmpty() && !empty.isNotEmpty() && empty.getCharAt(0) == 0, "default string is empty");
        check(is<T>(one, "x"), "from one character");
        check(is<T>(text, "gondor") && !text.isEmpty() && text.isNotEmpty(), "from text");
        check(is<T>(part, "gond"), "from text and length");
        check(is<T>(null, "") && null.isEmpty(), "from a null pointer");
        check(is<T>(copy, "gondor") && copy.str() == text.str(), "a copy shares the buffer");
        check(is<T>(S(text, 1, 3), "ond"), "from part of a string");
        check(text.getCharAt(0) == 'g' && text.getCharAt(5) == 'r' && text.getCharAt(6) == 0, "getCharAt, the terminator included");
        T zero[3] = { 'a', 0, 'b' };
        S embedded(zero, 3);
        check(embedded.getLength() == 3 && embedded.getCharAt(2) == 'b', "a length keeps an embedded zero");
    }

    static void assign()
    {
        S a(X("rohan")), b;
        b = a;
        check(b.str() == a.str() && is<T>(b, "rohan"), "operator= shares the buffer");
        b = b;
        check(is<T>(b, "rohan"), "assigning a string to itself");
        b.set(X("mordor"));
        check(is<T>(b, "mordor") && is<T>(a, "rohan"), "set(text) leaves the other owner alone");
        b.set(b.str());
        check(is<T>(b, "mordor"), "set() with the string's own buffer");
        b.set(X("isengard"), 3);
        check(is<T>(b, "ise"), "set(text, length)");
        b.set((T)'q');
        check(is<T>(b, "q"), "set(character)");
        b.set(X(""));
        check(is<T>(b, "") && b.isEmpty(), "set to an empty text");
        b.set(X("x"));
        b.set((const T *)0);
        check(b.isEmpty(), "set to a null pointer");
        S c(X("one")), d(X("two"));
        c.swap(d);
        check(is<T>(c, "two") && is<T>(d, "one"), "swap");
        c.clear();
        check(c.isEmpty() && is<T>(c, ""), "clear");
        c.clear();
        check(c.isEmpty(), "clear of an empty string");
    }

    static void substring()
    {
        S src(X("0123456789")), s;
        s.set(src, 2, 3);
        check(is<T>(s, "234"), "substring from the middle");
        s.set(src, 7, 100);
        check(is<T>(s, "789"), "substring cut at the end");
        s.set(src, -2, 5);
        check(is<T>(s, "012"), "a negative start shortens the length");
        s.set(src, 10, 1);
        check(s.isEmpty(), "start at the end gives an empty string");
        s.set(X("old"));
        s.set(src, -5, 3);
        check(s.isEmpty(), "a range before the string gives an empty string");
        // Retail takes a range from the start of a buffer for the whole string when
        // the target already has that buffer, and returns without cutting it.
        S same(src), own(X("0123456789"));
        same.set(src, 0, 3);
        check(is<T>(same, "0123456789"), "a range from the start of a shared buffer is not cut (retail)");
        own.set(own.str(), 3);
        check(is<T>(own, "0123456789"), "set(own text, shorter length) is not cut either (retail)");
        src.set(src, 4, 2);
        check(is<T>(src, "45"), "substring of the string itself");
    }

    static void concatenate()
    {
        S a(X("minas")), b(a);
        a.concat(X(" tirith"));
        check(is<T>(a, "minas tirith") && is<T>(b, "minas"), "concat(text) leaves the other owner alone");
        a.concat((T)'!');
        check(is<T>(a, "minas tirith!"), "concat(character)");
        a.concat(b);
        check(is<T>(a, "minas tirith!minas"), "concat(string)");
        a.concat(X("xyz"), 2);
        check(is<T>(a, "minas tirith!minasxy"), "concat(text, length)");
        a.concat(X(""));
        a.concat((const T *)0);
        check(is<T>(a, "minas tirith!minasxy"), "concat of nothing");
        S e;
        e.concat(X("abc"));
        check(is<T>(e, "abc"), "concat to an empty string");
        e.concat(e);
        e.concat(e);
        check(is<T>(e, "abcabcabcabc"), "concat of the string itself, twice");
        S grow;
        bool good = true;
        for (int i = 0; i < 5000; i++) {
            grow.concat((T)('a' + i % 26));
            good = good && grow.getLength() == i + 1;
        }
        for (int j = 0; j < 5000; j++)
            good = good && grow.getCharAt(j) == (T)('a' + j % 26);
        check(good, "5000 single characters in order");
    }

    static void search()
    {
        S s(X("banana")), e;
        check(s.find((T)'n') == s.str() + 2, "find gives the first place");
        check(s.reverseFind((T)'n') == s.str() + 4, "reverseFind gives the last place");
        check(s.find((T)'z') == 0 && s.reverseFind((T)'z') == 0, "find and reverseFind without a hit");
        check(s.find((T)0) == 0 && s.reverseFind((T)0) == 0, "the terminator is not found");
        check(e.find((T)'a') == 0 && e.reverseFind((T)'a') == 0, "find in an empty string");
    }

    static void prefixes()
    {
        S s(X("Helm's Deep")), longer(X("Helm's Deep!")), upper(X("HELM")), tail(X("DEEP")), head(X("Helm")), end(X("Deep")), e;
        check(s.startsWith(X("Helm")) && s.startsWith(head) && s.startsWith(X("Helmet"), 4), "startsWith");
        check(!s.startsWith(X("helm")) && !s.startsWith(upper) && !s.startsWith(longer), "startsWith respects case and length");
        check(s.startsWithNoCase(X("hELM")) && s.startsWithNoCase(upper) && s.startsWithNoCase(X("HELMET"), 4), "startsWithNoCase");
        check(!s.startsWithNoCase(X("deep")) && !s.startsWithNoCase(longer), "startsWithNoCase without a match");
        check(s.endsWith(X("Deep")) && s.endsWith(end) && s.endsWith(s), "endsWith");
        check(!s.endsWith(X("deep")) && !s.endsWith(tail) && !s.endsWith(longer), "endsWith respects case and length");
        check(s.endsWithNoCase(X("dEEP")) && s.endsWithNoCase(tail), "endsWithNoCase");
        check(!s.endsWithNoCase(X("helm")) && !s.endsWithNoCase(longer), "endsWithNoCase without a match");
        check(s.startsWith(X("")) && s.endsWith(X("")) && e.startsWith(X("")) && e.endsWith(X("")) && e.startsWith(e) && e.endsWith(e),
              "every string starts and ends with the empty one");
        check(!e.startsWith(X("a")) && !e.endsWith(X("a")) && !e.startsWithNoCase(X("a")) && !e.endsWithNoCase(X("a")), "an empty string has no other start or end");
    }

    static void compare()
    {
        S a(X("abc")), same(X("abc")), b(X("abd")), prefix(X("ab")), upper(X("ABC")), e, e2;
        check(a.compare(same) == 0 && a.compare(X("abc")) == 0 && a.compare(X("abcd"), 3) == 0, "compare equal");
        check(a.compare(b) < 0 && b.compare(a) > 0 && a.compare(X("abd")) < 0, "compare by character");
        check(a.compare(prefix) > 0 && prefix.compare(a) < 0, "the longer one is greater");
        check(e.compare(e2) == 0 && e.compare(a) < 0 && a.compare(e) > 0, "compare with an empty string");
        check(a.compare((const T *)0) > 0 && e.compare((const T *)0) == 0, "compare with a null pointer");
        check(a.compare(upper) > 0 && a.compareNoCase(upper) == 0 && a.compareNoCase(X("aBc")) == 0 && a.compareNoCase(X("ABCD"), 3) == 0, "compareNoCase");
        check(a.compareNoCase(X("ABD")) < 0 && b.compareNoCase(upper) > 0 && a.compareNoCase(X("AB")) > 0, "compareNoCase keeps the order");
        T high[2] = { (T)0xE9, 0 };
        S accent(high);
        check(accent.compare(X("z")) > 0, "characters above 127 are greater than letters");
        check(a == same && !(a == b) && a != b && !(a != same) && a < b && !(b < a) && !(a < same), "operators ==, != and <");
        S none(X("nOnE")), some(X("Nonesuch"));
        check(none.isNone() && !none.isNotNone() && !some.isNone() && some.isNotNone() && !e.isNone(), "isNone is the word None in any case");
    }

    static void modify()
    {
        S s(X("MiXed 42")), shared(s);
        s.toLower();
        check(is<T>(s, "mixed 42") && is<T>(shared, "MiXed 42"), "toLower leaves the other owner alone");
        shared.toUpper();
        check(is<T>(shared, "MIXED 42"), "toUpper");
        S t(X(" \t two words \r\n"));
        t.trim();
        check(is<T>(t, "two words"), "trim keeps the inner space");
        t.trim();
        check(is<T>(t, "two words"), "trim of a trimmed string");
        S blank(X("  \t ")), e;
        blank.trim();
        e.trim();
        check(blank.isEmpty() && e.isEmpty(), "trim of blanks and of nothing");
        S r(X("ab")), keep(r);
        r.removeLastChar();
        check(is<T>(r, "a") && is<T>(keep, "ab"), "removeLastChar leaves the other owner alone");
        r.removeLastChar();
        r.removeLastChar();
        check(r.isEmpty(), "removeLastChar down to nothing and beyond");
        e.toLower();
        e.toUpper();
        check(e.isEmpty(), "toLower and toUpper of an empty string");
    }

    static void tokens()
    {
        S s(X("  move  unit\t7\n")), tok;
        bool a = s.nextToken(&tok, 0) && is<T>(tok, "move");
        check(a && is<T>(s, "  unit\t7\n"), "nextToken takes a word and leaves the rest");
        bool b = s.nextToken(&tok, 0) && is<T>(tok, "unit");
        bool c = s.nextToken(&tok, 0) && is<T>(tok, "7");
        check(b && c, "nextToken goes on over blanks, tabs and line ends");
        check(!s.nextToken(&tok, 0) && s.isEmpty() && tok.isEmpty(), "nextToken at the end empties both strings");
        S list(X("a,b;;c"));
        check(list.nextToken(&tok, X(",;")) && is<T>(tok, "a") && list.nextToken(&tok, X(",;")) && is<T>(tok, "b") &&
                  list.nextToken(&tok, X(",;")) && is<T>(tok, "c") && !list.nextToken(&tok, X(",;")),
              "nextToken with separators of its own");
        S self(X("a b"));
        check(!self.nextToken(&self, 0) && is<T>(self, "a b"), "nextToken into the string itself does nothing");
        S whole(X("one")), copy(whole);
        check(whole.nextToken(&tok, 0) && whole.isEmpty() && is<T>(copy, "one"), "nextToken leaves the other owner alone");
    }

    static void buffers()
    {
        S s(X("abc")), other(s);
        T *p = s.getBufferForRead(5);
        check(p != other.str() && s.getLength() == 5 && p[5] == 0 && is<T>(other, "abc"), "getBufferForRead gives a buffer of its own");
        for (int i = 0; i < 5; i++)
            p[i] = (T)('v' + i);
        check(is<T>(s, "vwxyz"), "text written into that buffer");
        check(s.getBufferForRead(2) == p && is<T>(s, "vw"), "a smaller request keeps the buffer");
        // The header takes 8 bytes and the limit is 32767 for the whole block.
        int most = (32767 - 8) / (int)sizeof(T) - 1, caught = 0;
        check(s.getBufferForRead(most) != 0 && s.getLength() == most, "the largest buffer");
        S small(X("abc"));
        try {
            small.getBufferForRead(most + 1);
        } catch (int value) {
            caught = value;
        }
        check(caught == 1 && is<T>(small, "abc"), "one character more throws int 1 and changes nothing");
        s.debugIgnoreLeaks();
        // concat() makes room for half as much again when it needs a new buffer. Above
        // two thirds of the limit that alone is too much, so one character more
        // throws although it would fit (retail).
        S large;
        int size = 22000 / (int)sizeof(T);
        memset(large.getBufferForRead(size), 'x', size * sizeof(T));
        caught = 0;
        try {
            for (int i = 0; i < 4; i++)  // the block is rounded up to four bytes
                large.concat((T)'y');
        } catch (int value) {
            caught = value;
        }
        check(caught == 1 && large.getLength() < size + 4, "concat to a string above two thirds of the limit throws int 1 (retail)");
    }

    static S *volatile common;

    static unsigned __stdcall copier(void *)
    {
        for (int i = 0; i < 20000; i++) {
            S a(*common), b;
            b = a;
            a.clear();
        }
        return 0;
    }

    // The buffers are counted under a lock. If a count got lost, the string would
    // not be the only owner afterwards, or its buffer would already be freed.
    static void threads()
    {
        S s(X("shared by all"));
        const T *before = s.str();
        void *handle[4];
        int i, started = 0;
        common = &s;
        for (i = 0; i < 4; i++) {
            handle[i] = (void *)_beginthreadex(0, 0, copier, 0, 0, 0);
            started += handle[i] != 0;
        }
        for (i = 0; i < 4; i++)
            if (handle[i]) {
                WaitForSingleObject(handle[i], 0xFFFFFFFF);
                CloseHandle(handle[i]);
            }
        check(started == 4 && is<T>(s, "shared by all") && s.getBufferForRead(13) == before, "four threads copying one string");
    }

    // 30000 random operations on six strings that keep sharing buffers, next to
    // the same operations on plain arrays. Every string is compared after each.
    static void model()
    {
        enum { COUNT = 6, MOST = 200 };
        static const char letters[] = "aBc dE\tz9";
        S real[COUNT];
        T plain[COUNT][2 * MOST + 1], piece[9];
        int length[COUNT], step, i, j, k, n, bad = -1;
        for (i = 0; i < COUNT; i++)
            length[i] = 0;
        for (step = 0; step < 30000 && bad < 0; step++) {
            i = random_below(COUNT), j = random_below(COUNT), n = random_below(9);
            for (k = 0; k < n; k++)
                piece[k] = (T)letters[random_below(sizeof letters - 1)];
            int op = length[i] + length[j] > MOST ? 0 : random_below(9);
            if (op == 0) {
                real[i].set(piece, n);
                memcpy(plain[i], piece, n * sizeof(T)), length[i] = n;
            } else if (op == 1) {
                real[i].concat(piece, n);
                memcpy(plain[i] + length[i], piece, n * sizeof(T)), length[i] += n;
            } else if (op == 2) {
                real[i] = real[j];
                memmove(plain[i], plain[j], length[j] * sizeof(T)), length[i] = length[j];
            } else if (op == 3) {
                int old = length[j];
                real[i].concat(real[j]);
                memmove(plain[i] + length[i], plain[j], old * sizeof(T)), length[i] += old;
            } else if (op == 4) {
                real[i].removeLastChar();
                length[i] -= length[i] > 0;
            } else if (op == 5) {
                int start = random_below(12);
                bool whole = start == 0 && length[j] > 0 && real[i].str() == real[j].str();  // see substring()
                real[i].set(real[j], start, n);
                int take = whole ? length[j] : start >= length[j] ? 0 : n < length[j] - start ? n : length[j] - start;
                memmove(plain[i], plain[j] + start, take * sizeof(T)), length[i] = take;
            } else if (op == 6) {
                real[i].toUpper();
                for (k = 0; k < length[i]; k++)
                    if (plain[i][k] >= 'a' && plain[i][k] <= 'z')
                        plain[i][k] -= 32;
            } else if (op == 7) {
                real[i].trim();
                for (k = 0; k < length[i] && (plain[i][k] == ' ' || plain[i][k] == '\t'); k++)
                    ;
                length[i] -= k;
                memmove(plain[i], plain[i] + k, length[i] * sizeof(T));
                while (length[i] > 0 && (plain[i][length[i] - 1] == ' ' || plain[i][length[i] - 1] == '\t'))
                    length[i]--;
            } else {
                real[i].swap(real[j]);
                if (i != j) {
                    T hold[MOST + 1];
                    memcpy(hold, plain[i], length[i] * sizeof(T));
                    memcpy(plain[i], plain[j], length[j] * sizeof(T));
                    memcpy(plain[j], hold, length[i] * sizeof(T));
                    n = length[i], length[i] = length[j], length[j] = n;
                }
            }
            for (k = 0; k < COUNT; k++)
                if (real[k].getLength() != length[k] || memcmp(real[k].str(), plain[k], length[k] * sizeof(T)) != 0 || real[k].str()[length[k]] != 0)
                    bad = step;
        }
        char what[80];
        sprintf(what, "%d random operations agree with plain arrays", step);
        check(bad < 0, what);
    }

    // Every member that allocates, 1000 times with a string of 20 kilobytes. One
    // buffer lost per round would leave 20 megabytes behind.
    static void leaks()
    {
        const int n = 20000 / (int)sizeof(T);
        T *big = new T[n];
        for (int k = 0; k < n; k++)
            big[k] = (T)(k == 0 || k == n - 1 ? ' ' : 'x');
        long before = memory_in_use();
        for (int i = 0; i < 1000; i++) {
            S a(big, n), b(a), c(a, 1, n - 2), token;
            b.set(big, n - 1);
            b.concat(big, 1);
            b = c;
            b.toUpper();
            a.toLower();
            a.trim();
            a.removeLastChar();
            a.getBufferForRead(n + 100);
            c.nextToken(&token, 0);
            b.swap(token);
            token.clear();
        }
        check(memory_in_use() - before < 10 * 1024, "1000 rounds of every allocating member lose no buffer");
        delete[] big;
    }

    static void all(const char *name)
    {
        type_name = name;
        construct();
        assign();
        substring();
        concatenate();
        search();
        prefixes();
        compare();
        modify();
        tokens();
        buffers();
        threads();
        model();
        leaks();
    }
};
template <typename S, typename T> S *volatile Tests<S, T>::common;

// operator<< sends the text to slot 14 of the game's Debug object.
class Recorder
{
public:
#define PAD(n) virtual void pad##n() {}
    PAD(0) PAD(1) PAD(2) PAD(3) PAD(4) PAD(5) PAD(6) PAD(7) PAD(8) PAD(9) PAD(10) PAD(11) PAD(12) PAD(13)
    virtual Recorder &write(const char *text)
    {
        strcat(log, text);
        return *this;
    }
    char log[64];
};

static void narrow_only()
{
    type_name = "char";
    AsciiString s;
    s.format("%s has %d of %04x", "Gimli", 42, 0xbeef);
    check(is<char>(s, "Gimli has 42 of beef"), "format");
    s.format("%s", "");
    check(s.isEmpty(), "format to nothing");
    s.format("%8192s", "x");
    check(s.getLength() == 8192 && s.getCharAt(0) == ' ' && s.getCharAt(8191) == 'x' && s.getCharAt(8192) == 0, "format of 8192 characters, the most that fit");
    AsciiString text("equal");
    check(text != "other" && !(text != "equal") && "other" != text && !("equal" != text), "operator != with plain text on either side");
    Recorder recorder;
    recorder.log[0] = 0;
    Debug &debug = reinterpret_cast<Debug &>(recorder);
    AsciiString empty;
    check(&(debug << text << empty << text) == &debug && strcmp(recorder.log, "equalequal") == 0, "operator << writes to the debug object and returns it");
}

static void wide_only()
{
    type_name = "wchar_t";
    UnicodeString s;
    s.format(L"%d of %s", 7, L"nine");
    check(is<wchar_t>(s, "7 of nine"), "format");
    static const wchar_t big[] = { 0x0416, 0x0101, 0 }, small_[] = { 0x0436, 0x0100, 0 };
    UnicodeString a(big), b(small_);
    check(a.getLength() == 2 && a.getCharAt(0) == 0x0416 && a.compare(b) < 0, "characters beyond one byte");
}

int main()
{
    setvbuf(stdout, 0, _IONBF, 0);  // no buffer of stdio's own in the heap
    Tests<AsciiString, char>::all("char");
    Tests<UnicodeString, wchar_t>::all("wchar_t");
    narrow_only();
    wide_only();
    printf("%s: %d failure(s)\n", failures ? "FAIL" : "PASS", failures);
    return failures ? 1 : 0;
}
