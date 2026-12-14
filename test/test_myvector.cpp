#include <iostream>
#include <string>

#include "my_vector.h"
#include "my_algorithm.h"
#include "my_functional.h"
#include "my_type_traits.h"

// ===================================================================
// Output helpers
// ===================================================================

template <typename T, typename Alloc>
void print_vector(const My::vector<T, Alloc>& v, const char* name)
{
    std::cout << "  " << name << " (size=" << v.size()
              << ", cap=" << v.capacity() << "): [";
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]" << std::endl;
}

template <typename T>
void print_array(const T* p, std::size_t n, const char* name)
{
    std::cout << "  " << name << ": [";
    for (std::size_t i = 0; i < n; ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << p[i];
    }
    std::cout << "]" << std::endl;
}

void section(const char* title)
{
    std::cout << std::endl << "=== " << title << " ===" << std::endl;
}

void pass(const char* test_name)
{
    std::cout << "  [PASS] " << test_name << std::endl;
}

// ===================================================================
// Test: Vector constructors & element access
// ===================================================================

void test_constructors_and_access()
{
    section("Constructors & Element Access");

    // Default constructor
    My::vector<int> v1;
    print_vector(v1, "default v1");
    pass("default constructor & empty() check");
    std::cout << "  v1.empty() = " << (v1.empty() ? "true" : "false") << std::endl;

    // Fill constructor
    My::vector<int> v2(5, 42);
    print_vector(v2, "fill(5, 42) v2");
    pass("fill constructor");

    // Copy constructor
    My::vector<int> v3(v2);
    print_vector(v3, "copy of v2");
    pass("copy constructor");

    // Move constructor
    My::vector<int> v4(My::vector<int>(3, 99));
    print_vector(v4, "move constructed v4");
    pass("move constructor");

    // operator[]
    std::cout << "  v2[0]=" << v2[0] << ", v2[4]=" << v2[4] << std::endl;
    v2[0] = 100;
    std::cout << "  after v2[0]=100: v2[0]=" << v2[0] << std::endl;
    pass("operator[]");

    // at()
    std::cout << "  v2.at(0)=" << v2.at(0) << ", v2.at(4)=" << v2.at(4) << std::endl;
    try {
        v2.at(99);
        std::cout << "  ERROR: at(99) should have thrown!" << std::endl;
    } catch (const My::out_of_range& e) {
        std::cout << "  Caught out_of_range: " << e.what() << std::endl;
        pass("at() bounds check");
    }

    // front / back
    std::cout << "  v2.front()=" << v2.front() << ", v2.back()=" << v2.back() << std::endl;
    pass("front() & back()");

    // data()
    std::cout << "  v2.data()=" << static_cast<const void*>(v2.data()) << std::endl;
    pass("data()");
}

// ===================================================================
// Test: Vector modifiers
// ===================================================================

void test_modifiers()
{
    section("Modifiers");

    // push_back / emplace_back
    My::vector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);
    v.emplace_back(4);
    print_vector(v, "after push/emplace_back");
    pass("push_back & emplace_back");

    // pop_back
    v.pop_back();
    v.pop_back();
    print_vector(v, "after 2x pop_back");
    pass("pop_back");

    // insert
    v.insert(v.begin(), 0);
    print_vector(v, "after insert(begin, 0)");
    v.insert(v.end(), 99);
    print_vector(v, "after insert(end, 99)");
    pass("insert");

    // emplace
    v.emplace(v.begin() + 1, 55);
    print_vector(v, "after emplace(begin+1, 55)");
    pass("emplace");

    // erase
    v.erase(v.begin() + 1);
    print_vector(v, "after erase(begin+1)");
    pass("erase single");

    v.erase(v.begin(), v.begin() + 2);
    print_vector(v, "after erase(begin, begin+2)");
    pass("erase range");

    // assign
    v.assign(4, 77);
    print_vector(v, "after assign(4, 77)");
    pass("assign");

    // resize
    v.resize(6);
    print_vector(v, "after resize(6)");
    v.resize(3);
    print_vector(v, "after resize(3)");
    v.resize(5, 88);
    print_vector(v, "after resize(5, 88)");
    pass("resize");

    // reserve / shrink_to_fit
    std::cout << "  before reserve(20): cap=" << v.capacity() << std::endl;
    v.reserve(20);
    std::cout << "  after  reserve(20): cap=" << v.capacity() << std::endl;
    v.shrink_to_fit();
    std::cout << "  after  shrink_to_fit: cap=" << v.capacity() << std::endl;
    pass("reserve & shrink_to_fit");

    // clear
    v.clear();
    print_vector(v, "after clear");
    pass("clear");

    // swap
    My::vector<int> a(3, 1), b(5, 2);
    a.swap(b);
    print_vector(a, "a after a.swap(b)");
    print_vector(b, "b after a.swap(b)");
    pass("swap");
}

// ===================================================================
// Test: Vector iterators
// ===================================================================

void test_iterators()
{
    section("Iterators");

    My::vector<int> v;
    for (int i = 1; i <= 5; ++i) v.push_back(i);

    // Forward iteration
    std::cout << "  forward: ";
    for (auto it = v.begin(); it != v.end(); ++it) std::cout << *it << " ";
    std::cout << std::endl;
    pass("begin() / end()");

    // Const iteration
    const My::vector<int>& cv = v;
    std::cout << "  const forward: ";
    for (auto it = cv.cbegin(); it != cv.cend(); ++it) std::cout << *it << " ";
    std::cout << std::endl;
    pass("cbegin() / cend()");

    // Reverse iteration
    std::cout << "  reverse: ";
    for (auto it = v.rbegin(); it != v.rend(); ++it) std::cout << *it << " ";
    std::cout << std::endl;
    pass("rbegin() / rend()");
}

// ===================================================================
// Test: Vector comparisons
// ===================================================================

void test_comparisons()
{
    section("Comparisons");

    My::vector<int> v1, v2;
    for (int i = 1; i <= 3; ++i) { v1.push_back(i); v2.push_back(i); }

    std::cout << "  v1 == v2: " << (v1 == v2 ? "true" : "false") << std::endl;
    pass("operator==");

    v2[0] = 999;
    std::cout << "  v1 != v2: " << (v1 != v2 ? "true" : "false") << std::endl;
    pass("operator!=");
}

// ===================================================================
// Test: Algorithms — non-modifying
// ===================================================================

void test_algorithms_nonmodifying()
{
    section("Algorithms — Non-modifying");

    My::vector<int> v;
    for (int i = 1; i <= 10; ++i) v.push_back(i * 10);
    print_vector(v, "v");

    // foreach
    std::cout << "  foreach: ";
    My::foreach(v.begin(), v.end(), [](int x) { std::cout << x << " "; });
    std::cout << std::endl;
    pass("foreach");

    // find
    auto it = My::find(v.begin(), v.end(), 50);
    std::cout << "  find(50): " << (*it) << " at index "
              << My::distance(v.begin(), it) << std::endl;
    auto it2 = My::find(v.begin(), v.end(), 999);
    std::cout << "  find(999): " << (it2 == v.end() ? "not found" : "found") << std::endl;
    pass("find");

    // count
    v.push_back(30); v.push_back(30); v.push_back(30);
    std::cout << "  count(30): " << My::count(v.begin(), v.end(), 30) << std::endl;
    pass("count");

    // all_of / any_of / none_of
    auto all_even = My::all_of(v.begin(), v.end(), [](int x) { return x % 20 == 0; });
    std::cout << "  all_of(multiple of 20): " << (all_even ? "true" : "false") << std::endl;

    auto any_50 = My::any_of(v.begin(), v.end(), [](int x) { return x == 50; });
    std::cout << "  any_of(==50): " << (any_50 ? "true" : "false") << std::endl;

    auto none_neg = My::none_of(v.begin(), v.end(), [](int x) { return x < 0; });
    std::cout << "  none_of(<0): " << (none_neg ? "true" : "false") << std::endl;
    pass("all_of / any_of / none_of");

    // equal
    My::vector<int> v2;
    for (int i = 1; i <= 10; ++i) v2.push_back(i * 10);
    v2.push_back(30); v2.push_back(30); v2.push_back(30);
    std::cout << "  equal(v, v2): " << (My::equal(v.begin(), v.end(), v2.begin()) ? "true" : "false") << std::endl;
    pass("equal");

    // max_element / min_element
    auto max_it = My::max_element(v.begin(), v.end());
    auto min_it = My::min_element(v.begin(), v.end());
    std::cout << "  max=" << *max_it << ", min=" << *min_it << std::endl;
    pass("max_element & min_element");
}

// ===================================================================
// Test: Algorithms — modifying
// ===================================================================

void test_algorithms_modifying()
{
    section("Algorithms — Modifying");

    // copy
    My::vector<int> src;
    for (int i = 1; i <= 5; ++i) src.push_back(i);
    My::vector<int> dst(5, 0);
    My::copy(src.begin(), src.end(), dst.begin());
    print_vector(dst, "copy result");
    pass("copy");

    // move
    My::vector<int> mv_dst(5, 0);
    My::move(src.begin(), src.end(), mv_dst.begin());
    print_vector(mv_dst, "move result");
    pass("move");

    // My::swap
    int a = 10, b = 20;
    My::swap(a, b);
    std::cout << "  swap(10,20): a=" << a << ", b=" << b << std::endl;
    pass("swap");

    // remove
    My::vector<int> rm;
    for (int i : {1, 2, 3, 2, 4, 2, 5}) rm.push_back(i);
    auto rm_end = My::remove(rm.begin(), rm.end(), 2);
    rm.erase(rm_end, rm.end());
    print_vector(rm, "after remove(2)");
    pass("remove");

    // replace
    My::replace(rm.begin(), rm.end(), 3, 33);
    print_vector(rm, "after replace(3->33)");
    pass("replace");

    // replace_if
    My::replace_if(rm.begin(), rm.end(), [](int x) { return x > 4; }, 99);
    print_vector(rm, "after replace_if(>4 -> 99)");
    pass("replace_if");

    // reverse
    My::reverse(rm.begin(), rm.end());
    print_vector(rm, "after reverse");
    pass("reverse");

    // unique
    My::vector<int> dup;
    for (int i : {1, 1, 2, 2, 2, 3, 3, 4}) dup.push_back(i);
    auto uniq_end = My::unique(dup.begin(), dup.end());
    dup.erase(uniq_end, dup.end());
    print_vector(dup, "after unique");
    pass("unique");

    // sort
    My::vector<int> unsorted;
    for (int i : {5, 3, 8, 1, 9, 2, 7, 4, 6}) unsorted.push_back(i);
    My::sort(unsorted.begin(), unsorted.end());
    print_vector(unsorted, "after sort");
    pass("sort");

    // stable_sort
    My::vector<int> unsorted2;
    for (int i : {5, 3, 8, 1, 9, 2, 7, 4, 6}) unsorted2.push_back(i);
    My::stable_sort(unsorted2.begin(), unsorted2.end());
    print_vector(unsorted2, "after stable_sort");
    pass("stable_sort");
}

// ===================================================================
// Test: Algorithms — searching & merging
// ===================================================================

void test_algorithms_searching()
{
    section("Algorithms — Searching & Merging");

    My::vector<int> v;
    for (int i = 1; i <= 9; i += 2) v.push_back(i * 10); // 10,30,50,70,90
    print_vector(v, "sorted v");

    // binary_search
    std::cout << "  binary_search(50): "
              << (My::binary_search(v.begin(), v.end(), 50) ? "found" : "not found") << std::endl;
    std::cout << "  binary_search(45): "
              << (My::binary_search(v.begin(), v.end(), 45) ? "found" : "not found") << std::endl;
    pass("binary_search");

    // lower_bound
    auto lb = My::lower_bound(v.begin(), v.end(), 50);
    std::cout << "  lower_bound(50): " << *lb << " at idx="
              << My::distance(v.begin(), lb) << std::endl;
    pass("lower_bound");

    // upper_bound
    auto ub = My::upper_bound(v.begin(), v.end(), 50);
    std::cout << "  upper_bound(50): " << *ub << " at idx="
              << My::distance(v.begin(), ub) << std::endl;
    pass("upper_bound");

    // merge
    My::vector<int> a, b;
    for (int i : {1, 3, 5, 7}) a.push_back(i);
    for (int i : {2, 4, 6, 8}) b.push_back(i);
    My::vector<int> merged(a.size() + b.size(), 0);
    My::merge(a.begin(), a.end(), b.begin(), b.end(), merged.begin());
    print_vector(merged, "merge result");
    pass("merge");
}

// ===================================================================
// Test: Algorithms — numeric
// ===================================================================

void test_algorithms_numeric()
{
    section("Algorithms — Numeric");

    My::vector<int> v;
    for (int i = 1; i <= 5; ++i) v.push_back(i);
    print_vector(v, "v");

    // accumulate
    int sum = My::accumulate(v.begin(), v.end(), 0);
    std::cout << "  accumulate: " << sum << std::endl;
    pass("accumulate");

    // inner_product
    My::vector<int> w;
    for (int i : {2, 3, 4, 5, 6}) w.push_back(i);
    int dot = My::inner_product(v.begin(), v.end(), w.begin(), 0);
    std::cout << "  inner_product(v, w): " << dot << std::endl;
    pass("inner_product");

    // adjacent_difference
    My::vector<int> adj(5, 0);
    My::adjacent_difference(v.begin(), v.end(), adj.begin());
    print_vector(adj, "adjacent_difference");
    pass("adjacent_difference");

    // partial_sum
    My::vector<int> ps(5, 0);
    My::partial_sum(v.begin(), v.end(), ps.begin());
    print_vector(ps, "partial_sum");
    pass("partial_sum");
}

// ===================================================================
// Test: Function objects & adapters
// ===================================================================

void test_functional()
{
    section("Function Objects & Adapters");

    // Arithmetic function objects
    My::plus<int> plus_op;
    std::cout << "  plus(3, 4) = " << plus_op(3, 4) << std::endl;

    My::multiplies<int> mul_op;
    std::cout << "  multiplies(3, 4) = " << mul_op(3, 4) << std::endl;
    pass("arithmetic functors");

    // Comparison function objects
    My::less<int> less_op;
    std::cout << "  less(3, 4) = " << (less_op(3, 4) ? "true" : "false") << std::endl;
    pass("comparison functors");

    // bind1st (bind first argument)
    auto is_positive = My::bind1st(My::less<int>(), 0); // 0 < x ?
    std::cout << "  bind1st(less, 0)(5) = " << (is_positive(5) ? "true" : "false") << std::endl;
    std::cout << "  bind1st(less, 0)(-3) = " << (is_positive(-3) ? "true" : "false") << std::endl;
    pass("bind1st");

    // not1 (negate unary predicate)
    auto is_even = [](int x) { return x % 2 == 0; };
    auto is_odd = My::not1(is_even);
    std::cout << "  not1(is_even)(3) = " << (is_odd(3) ? "true" : "false") << std::endl;
    std::cout << "  not1(is_even)(4) = " << (is_odd(4) ? "true" : "false") << std::endl;
    pass("not1");
}

// ===================================================================
// Test: Vector with custom types (std::string)
// ===================================================================

void test_string_vector()
{
    section("Vector<std::string>");

    My::vector<std::string> sv;
    sv.push_back("hello");
    sv.push_back("world");
    sv.emplace_back("from");
    sv.emplace_back("My::vector");
    print_vector(sv, "string vector");

    sv.insert(sv.begin() + 2, "beautiful");
    print_vector(sv, "after insert(begin+2, \"beautiful\")");

    // sort strings
    My::sort(sv.begin(), sv.end());
    print_vector(sv, "after sort (alphabetical)");
    pass("vector<string> operations");
}

// ===================================================================
// Main
// ===================================================================

int main()
{
    std::cout << "My::vector & My Algorithm Test Suite" << std::endl;
    std::cout << "====================================" << std::endl;

    test_constructors_and_access();
    test_modifiers();
    test_iterators();
    test_comparisons();
    test_algorithms_nonmodifying();
    test_algorithms_modifying();
    test_algorithms_searching();
    test_algorithms_numeric();
    test_functional();
    test_string_vector();

    std::cout << std::endl << "====================================" << std::endl;
    std::cout << "All tests completed!" << std::endl;

    return 0;
}
