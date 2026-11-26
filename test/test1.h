#pragma once

// test1: DynamicArray<T> + stableSort (Day 1)

#include "../Headers/dynamicArray.h"

// small test helper: prints PASS/FAIL for every check

inline int passed = 0, failed = 0;

void check(bool ok, std::string what)
{
    if (ok) { passed++; std::cout << "  [PASS] " << what << '\n'; }
    else    { failed++; std::cout << "  [FAIL] " << what << '\n'; }
}

// build a string array from a C array
DynamicArray<std::string> makeStr(const std::string* a, int n)
{
    DynamicArray<std::string> d;
    for (int i = 0; i < n; i++) d.push(a[i]);
    return d;
}

DynamicArray<int> makeInt(const int* a, int n)
{
    DynamicArray<int> d;
    for (int i = 0; i < n; i++) d.push(a[i]);
    return d;
}

// compare array against expected order
template <class T>
bool same(const DynamicArray<T>& d, const T* exp, int n)
{
    if (d.getCount() != n) return false;
    for (int i = 0; i < n; i++) if (d[i] != exp[i]) return false;
    return true;
}

// PART 1: DynamicArray basics
void testBasics()
{
    std::cout << "\n=== PART 1: DynamicArray basics ===\n";

    DynamicArray<int> a;
    check(a.isEmpty() && a.getCount() == 0, "new array is empty");
    check(a.getCapacity() == 4, "starting capacity is 4");

    for (int i = 1; i <= 4; i++) a.push(i * 10);
    check(a.getCount() == 4 && a.getCapacity() == 4, "4 pushes fill capacity, no resize yet");

    a.push(50);
    check(a.getCapacity() == 8, "5th push triggers resize 4 -> 8");
    int e1[] = {10, 20, 30, 40, 50};
    check(same(a, e1, 5), "data kept after resize");

    for (int i = 6; i <= 9; i++) a.push(i * 10);
    check(a.getCapacity() == 16 && a.getCount() == 9, "9th push resizes 8 -> 16");

    check(a.get(0) == 10 && a[8] == 90, "get() and operator[] read correctly");
    a.setData(0, 99);
    a[1] = 77;
    check(a[0] == 99 && a[1] == 77, "setData() and operator[] write correctly");
}

void testRemove()
{
    std::cout << "\n=== PART 2: popBack / removeAt / clear ===\n";

    DynamicArray<int> e;
    e.popBack();
    check(e.getCount() == 0, "popBack on empty does nothing (no negative count)");
    e.removeAt(0);
    check(e.getCount() == 0, "removeAt on empty does nothing");

    int src[] = {1, 2, 3, 4, 5};
    DynamicArray<int> a = makeInt(src, 5);

    a.removeAt(-1);
    a.removeAt(5);
    check(a.getCount() == 5, "removeAt with bad index (-1, count) ignored");

    a.removeAt(0);
    int e1[] = {2, 3, 4, 5};
    check(same(a, e1, 4), "removeAt first shifts left");

    a.removeAt(3);
    int e2[] = {2, 3, 4};
    check(same(a, e2, 3), "removeAt last");

    a.removeAt(1);
    int e3[] = {2, 4};
    check(same(a, e3, 2), "removeAt middle");

    a.popBack();
    int e4[] = {2};
    check(same(a, e4, 1), "popBack removes last");

    a.clear();
    check(a.isEmpty() && a.getCapacity() == 4, "clear resets count 0, capacity 4");
    a.push(7);
    check(a.getCount() == 1 && a[0] == 7, "array usable after clear");
}

void testCopy()
{
    std::cout << "\n=== PART 3: copy constructor / assignment ===\n";

    int src[] = {1, 2, 3};
    DynamicArray<int> a = makeInt(src, 3);

    DynamicArray<int> b(a);
    b[0] = 100;
    check(a[0] == 1 && b[0] == 100, "copy constructor is deep (changing copy keeps original)");

    DynamicArray<int> c;
    c.push(9);
    c = a;
    c[1] = 200;
    check(c.getCount() == 3 && a[1] == 2, "operator= is deep");

    c = c;
    check(c.getCount() == 3 && c[1] == 200, "self assignment safe");
}

// PART 4: stableSort on strings (name, ext)
void testSortName()
{
    std::cout << "\n=== PART 4: stableSort by name ===\n";
    DynamicArray<std::string> s; // only used to call stableSort

    DynamicArray<std::string> empty;
    s.stableSort(empty, "name");
    check(empty.getCount() == 0, "empty array: no crash");

    std::string one[] = {"a.txt"};
    DynamicArray<std::string> d1 = makeStr(one, 1);
    s.stableSort(d1, "name");
    check(same(d1, one, 1), "single element: unchanged (base case left >= right)");

    std::string two[] = {"b.txt", "a.txt"};
    std::string twoE[] = {"a.txt", "b.txt"};
    DynamicArray<std::string> d2 = makeStr(two, 2);
    s.stableSort(d2, "name");
    check(same(d2, twoE, 2), "two elements swapped");

    // main example from dry run: case-insensitive + tie stability
    std::string src[] = {"Zebra.txt", "Notes.txt", "apple.txt", "notes.txt"};
    std::string asc[] = {"apple.txt", "Notes.txt", "notes.txt", "Zebra.txt"};
    DynamicArray<std::string> d = makeStr(src, 4);
    s.stableSort(d, "name", true);
    check(same(d, asc, 4), "asc, case-insensitive, Notes stays before notes (stable)");

    std::string desc[] = {"Zebra.txt", "Notes.txt", "notes.txt", "apple.txt"};
    d = makeStr(src, 4);
    s.stableSort(d, "name", false);
    check(same(d, desc, 4), "desc, ties still keep original order");

    // odd count -> uneven halves
    std::string odd[] = {"e", "c", "a", "d", "b"};
    std::string oddE[] = {"a", "b", "c", "d", "e"};
    d = makeStr(odd, 5);
    s.stableSort(d, "name");
    check(same(d, oddE, 5), "odd count (5) sorted, uneven split works");

    std::string sorted[] = {"a", "b", "c"};
    d = makeStr(sorted, 3);
    s.stableSort(d, "name");
    check(same(d, sorted, 3), "already sorted stays same");

    std::string all[] = {"X", "x", "X"};
    d = makeStr(all, 3);
    s.stableSort(d, "name");
    check(same(d, all, 3), "all equal names: order untouched");

    std::string unk[] = {"b", "a"};
    d = makeStr(unk, 2);
    s.stableSort(d, "banana");
    check(same(d, unk, 2), "unknown sort key: array untouched");
}

void testSortExt()
{
    std::cout << "\n=== PART 5: stableSort by extension ===\n";
    DynamicArray<std::string> s;

    // PDF page 7 style example
    std::string src[] = {"notes.txt", "draft.txt", "data.csv", "todo.md"};
    std::string asc[] = {"data.csv", "todo.md", "notes.txt", "draft.txt"};
    DynamicArray<std::string> d = makeStr(src, 4);
    s.stableSort(d, "ext", true);
    check(same(d, asc, 4), "asc by ext, notes.txt stays before draft.txt");

    std::string desc[] = {"notes.txt", "draft.txt", "todo.md", "data.csv"};
    d = makeStr(src, 4);
    s.stableSort(d, "ext", false);
    check(same(d, desc, 4), "desc by ext, .txt tie stable");

    std::string mix[] = {"b.TXT", "a.csv", "c.txt"};
    std::string mixE[] = {"a.csv", "b.TXT", "c.txt"};
    d = makeStr(mix, 3);
    s.stableSort(d, "ext");
    check(same(d, mixE, 3), ".TXT and .txt treated equal (case-insensitive)");

    std::string nodot[] = {"z.md", "README", "a.c"};
    std::string nodotE[] = {"README", "a.c", "z.md"};
    d = makeStr(nodot, 3);
    s.stableSort(d, "ext");
    check(same(d, nodotE, 3), "no extension (\"\") comes first");

    std::string twodot[] = {"x.tar.gz", "y.c"};
    std::string twodotE[] = {"y.c", "x.tar.gz"};
    d = makeStr(twodot, 2);
    s.stableSort(d, "ext");
    check(same(d, twodotE, 2), "last dot used: .gz for x.tar.gz");
}

// PART 6: size / modified on int arrays
void testSortInt()
{
    std::cout << "\n=== PART 6: stableSort by size / modified (int) ===\n";
    DynamicArray<int> s;

    int src[] = {300, 100, 200, 100, 50};
    int asc[] = {50, 100, 100, 200, 300};
    int desc[] = {300, 200, 100, 100, 50};

    DynamicArray<int> d = makeInt(src, 5);
    s.stableSort(d, "size", true);
    check(same(d, asc, 5), "size asc with duplicates");

    d = makeInt(src, 5);
    s.stableSort(d, "size", false);
    check(same(d, desc, 5), "size desc with duplicates");

    int mod[] = {5, 3, 9, 1};
    int modA[] = {1, 3, 5, 9};
    int modD[] = {9, 5, 3, 1};
    d = makeInt(mod, 4);
    s.stableSort(d, "modified", true);
    check(same(d, modA, 4), "modified asc");

    d = makeInt(mod, 4);
    s.stableSort(d, "modified", false);
    check(same(d, modD, 4), "modified desc (newest first)");

    int neg[] = {0, -5, 7};
    int negE[] = {-5, 0, 7};
    d = makeInt(neg, 3);
    s.stableSort(d, "size");
    check(same(d, negE, 3), "zero and negative values");

    DynamicArray<int> big;
    for (int i = 1000; i > 0; i--) big.push(i);
    s.stableSort(big, "size");
    bool ok = true;
    for (int i = 0; i < 1000; i++) if (big[i] != i + 1) ok = false;
    check(ok, "1000 reversed values sorted (deep recursion + many resizes)");
}

// PART 7: more string cases
void testMoreStrings()
{
    std::cout << "\n=== PART 7: more string tests ===\n";
    DynamicArray<std::string> s;
    DynamicArray<std::string> d;

    std::string caseMix[] = {"BETA.md", "alpha.md", "Gamma.md", "ALPHA.md"};
    std::string caseMixE[] = {"alpha.md", "ALPHA.md", "BETA.md", "Gamma.md"};
    d = makeStr(caseMix, 4);
    s.stableSort(d, "name");
    check(same(d, caseMixE, 4), "mixed case: alpha before ALPHA (original order kept)");

    std::string digits[] = {"file10.txt", "file2.txt", "file1.txt"};
    std::string digitsE[] = {"file1.txt", "file10.txt", "file2.txt"};
    d = makeStr(digits, 3);
    s.stableSort(d, "name");
    check(same(d, digitsE, 3), "digits compare as text: file10 before file2");

    std::string spaces[] = {"my notes.txt", "my-notes.txt", "mynotes.txt"};
    std::string spacesE[] = {"my notes.txt", "my-notes.txt", "mynotes.txt"};
    d = makeStr(spaces, 3);
    s.stableSort(d, "name");
    check(same(d, spacesE, 3), "space < '-' < letters (ASCII order)");

    std::string prefix[] = {"report.txt", "rep.txt", "report"};
    std::string prefixE[] = {"rep.txt", "report", "report.txt"};
    d = makeStr(prefix, 3);
    s.stableSort(d, "name");
    check(same(d, prefixE, 3), "shorter prefix comes first (report < report.txt)");

    std::string emptyName[] = {"b", "", "a"};
    std::string emptyNameE[] = {"", "a", "b"};
    d = makeStr(emptyName, 3);
    s.stableSort(d, "name");
    check(same(d, emptyNameE, 3), "empty string sorts first");

    std::string rev[] = {"f", "e", "d", "c", "b", "a"};
    std::string revE[] = {"a", "b", "c", "d", "e", "f"};
    d = makeStr(rev, 6);
    s.stableSort(d, "name");
    check(same(d, revE, 6), "fully reversed 6 names");

    std::string sameExt[] = {"z.txt", "a.txt", "m.txt"};
    d = makeStr(sameExt, 3);
    s.stableSort(d, "ext");
    check(same(d, sameExt, 3), "all same ext: order untouched (stable)");

    std::string dotFile[] = {"b.txt", ".gitignore", "a.c"};
    std::string dotFileE[] = {"a.c", ".gitignore", "b.txt"};
    d = makeStr(dotFile, 3);
    s.stableSort(d, "ext");
    check(same(d, dotFileE, 3), ".gitignore ext is the whole name '.gitignore'");

    std::string endDot[] = {"a.c", "weird."};
    std::string endDotE[] = {"weird.", "a.c"};
    d = makeStr(endDot, 2);
    s.stableSort(d, "ext");
    check(same(d, endDotE, 2), "name ending with '.' has ext \".\" (before .c)");

    // sort twice: by ext then by name -> name wins, input array reused
    std::string twice[] = {"b.md", "a.txt", "c.csv"};
    std::string twiceE[] = {"a.txt", "b.md", "c.csv"};
    d = makeStr(twice, 3);
    s.stableSort(d, "ext");
    s.stableSort(d, "name");
    check(same(d, twiceE, 3), "sorting same array twice works");

    // sorter object and input array can be the same object
    DynamicArray<std::string> self = makeStr(rev, 6);
    self.stableSort(self, "name");
    check(same(self, revE, 6), "arr.stableSort(arr, ...) works on itself");

    // big string test: 200 names "n199".."n000"
    DynamicArray<std::string> big;
    for (int i = 199; i >= 0; i--)
    {
        std::string n = std::to_string(i);
        while (n.length() < 3) n = "0" + n;
        big.push("n" + n);
    }
    s.stableSort(big, "name");
    bool ok = true;
    for (int i = 0; i + 1 < big.getCount(); i++) if (big[i] > big[i + 1]) ok = false;
    check(ok && big[0] == "n000" && big[199] == "n199", "200 names sorted");
}

// PART 8: more int cases
void testMoreInts()
{
    std::cout << "\n=== PART 8: more int tests ===\n";
    DynamicArray<int> s;
    DynamicArray<int> d;

    DynamicArray<int> empty;
    s.stableSort(empty, "size");
    check(empty.getCount() == 0, "empty int array: no crash");

    int one[] = {42};
    d = makeInt(one, 1);
    s.stableSort(d, "modified", false);
    check(same(d, one, 1), "single int unchanged");

    int two[] = {2, 1};
    int twoE[] = {1, 2};
    d = makeInt(two, 2);
    s.stableSort(d, "size");
    check(same(d, twoE, 2), "two ints swapped");

    int eq[] = {7, 7, 7, 7};
    d = makeInt(eq, 4);
    s.stableSort(d, "size", false);
    check(same(d, eq, 4), "all equal ints");

    int sorted[] = {1, 2, 3, 4, 5};
    d = makeInt(sorted, 5);
    s.stableSort(d, "size");
    check(same(d, sorted, 5), "already sorted ints");

    int desc[] = {5, 4, 3, 2, 1};
    d = makeInt(sorted, 5);
    s.stableSort(d, "size", false);
    check(same(d, desc, 5), "asc input -> desc output");

    int mixed[] = {-1, 100, 0, -50, 7, 7, -1};
    int mixedE[] = {-50, -1, -1, 0, 7, 7, 100};
    d = makeInt(mixed, 7);
    s.stableSort(d, "modified");
    check(same(d, mixedE, 7), "negatives + duplicates (odd count 7)");

    int extremes[] = {2147483647, -2147483647 - 1, 0};
    int extremesE[] = {-2147483647 - 1, 0, 2147483647};
    d = makeInt(extremes, 3);
    s.stableSort(d, "size");
    check(same(d, extremesE, 3), "INT_MIN / INT_MAX handled");

    // name on ints: uses toLowerString(int) -> text compare
    int txt[] = {10, 9, 100};
    int txtE[] = {10, 100, 9};
    d = makeInt(txt, 3);
    s.stableSort(d, "name");
    check(same(d, txtE, 3), "\"name\" on ints compares as text: 10, 100, 9");

    // ext on ints: every ext is "" -> nothing moves
    d = makeInt(txt, 3);
    s.stableSort(d, "ext");
    check(same(d, txt, 3), "\"ext\" on ints: all equal, order untouched");

    // pseudo random 500 values, check sorted both ways
    DynamicArray<int> r;
    int x = 12345;
    for (int i = 0; i < 500; i++) { x = (x * 1103 + 12345) % 10007; r.push(x % 100); }
    DynamicArray<int> r2(r);
    s.stableSort(r, "size", true);
    s.stableSort(r2, "size", false);
    bool okA = true, okD = true;
    for (int i = 0; i + 1 < 500; i++)
    {
        if (r[i] > r[i + 1]) okA = false;
        if (r2[i] < r2[i + 1]) okD = false;
    }
    check(okA && r.getCount() == 500, "500 random ints asc (count kept)");
    check(okD && r2.getCount() == 500, "500 random ints desc");
}

int runTest1()
{
    testBasics();
    testRemove();
    testCopy();
    testSortName();
    testSortExt();
    testSortInt();
    testMoreStrings();
    testMoreInts();

    std::cout << "\nTEST1 RESULT: " << passed << " passed, " << failed << " failed\n";
    return failed;
}
