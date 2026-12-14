# My::vector

A C++17 self-contained STL-style container library — `My::vector` with custom allocator, iterators, algorithms, type traits, function adapters, and exception hierarchy, all under the `My` namespace.

## Project Overview

This project implements a **standard-library-compatible `vector`** from scratch, mimicking the design and API of `std::vector` while adding educational value through explicit implementations of every component.

## Features

### Container: `My::vector<T, Alloc>`
- **Constructors**: default, allocator, fill, copy, move
- **Element access**: `operator[]`, `at()`, `front()`, `back()`, `data()`
- **Capacity**: `size()`, `capacity()`, `empty()`, `reserve()`, `shrink_to_fit()`, `resize()`
- **Modifiers**: `push_back()`, `emplace_back()`, `pop_back()`, `insert()`, `emplace()`, `erase()`, `clear()`, `assign()`, `swap()`
- **Iterators**: `begin()`/`end()`, `cbegin()`/`cend()`, `rbegin()`/`rend()` (forward & reverse)
- **Comparisons**: `operator==`, `operator!=`

### Allocator: `My::allocator<T>`
- Stateless allocator with **small-object memory pool** (free list)
- C++17 allocator traits: `propagate_on_container_move_assignment`, `is_always_equal`
- `rebind` mechanism for container rebinding

### Iterators: `My::reverse_iterator<Iterator>`
- Full reverse iterator adapter with random-access support
- Insert iterators: `back_insert_iterator`, `insert_iterator`
- Iterator category tags: input, output, forward, bidirectional, random-access
- `iterator_traits<T>` with pointer specializations

### Algorithms (in `My::algorithm`)
| Category | Functions |
|----------|-----------|
| Non-modifying | `foreach`, `find`, `count`, `all_of`, `any_of`, `none_of`, `equal`, `mismatch`, `distance`, `max_element`, `min_element` |
| Modifying | `copy`, `move`, `swap`, `remove`, `replace`, `replace_if`, `reverse`, `unique`, `fill` |
| Sorting | `sort` (quicksort), `stable_sort` (mergesort) |
| Searching | `binary_search`, `lower_bound`, `upper_bound`, `merge` |
| Numeric | `accumulate`, `inner_product`, `adjacent_difference`, `partial_sum` |

### Type Traits: `My::type_traits`
- `integral_constant`, `true_type`, `false_type`
- `is_same`, `remove_const`, `remove_reference`, `conditional`, `enable_if`
- `move()`, `forward()` (perfect forwarding)
- `is_integral`, `is_floating_point`, `is_arithmetic`

### Function Adapters: `My::functional`
- Arithmetic: `plus`, `minus`, `multiplies`
- Comparison: `less`, `equal_to`, `not_equal_to`, `greater`
- Binders: `binder1st`, `bind1st`, `bind`
- Negators: `unary_negate`, `not1`, `binary_negate`, `not2`

### Exception Hierarchy: `My::exception`
```
My::exception
├── logic_error
│   ├── out_of_range
│   └── length_error
└── runtime_error
    ├── bad_alloc
    │   └── bad_array_new_length
    ├── overflow_error
    └── underflow_error
```

## Build

```bash
mkdir build && cd build
cmake .. -G "Unix Makefiles"
cmake --build .
```

### Requirements
- CMake >= 3.20
- C++17 compatible compiler (GCC 8+, Clang 7+, MSVC 2017+)

## Project Structure

```
Myvector/
├── CMakeLists.txt          # Root CMake
├── include/                # Headers
│   ├── my_vector.h         #   vector class template
│   ├── my_allocator.h      #   allocator with memory pool
│   ├── my_iterator.h       #   reverse_iterator, insert iterators, iterator_traits
│   ├── my_algorithm.h      #   algorithm declarations
│   ├── my_type_traits.h    #   type traits & utility functions
│   ├── my_functional.h     #   function objects & adapters
│   └── my_exception.h      #   exception hierarchy
├── src/                    # Template implementations
│   ├── my_vector.cpp
│   ├── my_allocator.cpp
│   ├── my_iterator.cpp
│   └── my_algorithm.cpp
├── test/                   # Tests
│   ├── CMakeLists.txt
│   └── test_myvector.cpp
├── .claude/                # Internal documentation
└── build/                  # Build output
```

## Running Tests

```bash
./build/bin/test_myvector
```

## License

Educational project — use freely for learning purposes.
