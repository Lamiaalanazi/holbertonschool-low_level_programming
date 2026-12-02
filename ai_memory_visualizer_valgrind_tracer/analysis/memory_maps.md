# Memory Maps

## Build and run

I compiled the programs with the provided Makefile and ran the memory-visualizer examples normally, without Valgrind:

- `./stack_example`
- `./heap_example`
- `./aliasing_example`

All three ran in this environment. The observed addresses and values are specific to this run and are not guaranteed by C.

## 1. Stack example

`main` calls `walk_stack(0, 3)`. Each recursive call has its own `depth`, `max_depth`, and `marker`. The outer calls stay active while deeper calls run.

| Call depth | `marker` |
|---:|---:|
| 0 | 0 |
| 1 | 10 |
| 2 | 20 |
| 3 | 30 |

Execution enters depths 0, 1, 2, and 3, then returns in reverse order: 3, 2, 1, 0. Each call prints the same marker value on entry and exit because its frame remains alive while the deeper call runs.

`dump_frame` has its own short-lived local variables: `local_int`, `local_buf`, and `p_local`. The printed address of `p_local` equals the address of `local_int`, so `p_local` points to that local integer. It does not point to `walk_stack`'s `marker`. When `dump_frame` returns, its local variables' lifetimes end. This program makes no heap allocations.

The addresses went down as recursion deepened in this run. Address direction is an implementation detail, not a C guarantee.

## 2. Heap example

`alice` and `bob` are pointer variables local to `main`. Each `person_new` call allocates a `Person` structure and a separate character array for its name.

| Pointer | `Person` age | Separate name allocation |
|---|---:|---|
| `alice` | 30 | `"Alice\0"` (6 bytes) |
| `bob` | 41 | `"Bob\0"` (4 bytes) |

The pointer `alice` points to Alice's structure, and that structure's `name` field points to the name allocation. Bob has the same arrangement. The local variables inside `person_new` go out of scope when it returns, but the heap allocations remain alive.

Cleanup releases Bob's name and then Bob's structure. For Alice, `person_free_partial(alice)` releases only the structure. It does not release Alice's separately allocated name, so that allocation is leaked.

## 3. Aliasing example

`make_numbers(5)` allocates one array containing `0, 11, 22, 33, 44`. After `b = a`, both pointers refer to that same array:

```text
a ──┐
    ├──> one live array: [0, 11, 22, 33, 44]
b ──�x
## AI explanation review

An initial AI explanation suggested that `b` could still read the memory until the allocator reused it. This is misleading: `a` and `b` are aliases to the same allocation, and its lifetime ends when `free(a)` releases it. The program must not access the former array through `b` afterwards. The strange value printed in one run does not make the access valid or predictable.

## References

- Valgrind User Manual, Memcheck: https://valgrind.org/docs/manual/mc-manual.html
- CERT C MEM30-C, Do not access freed memory: https://cmu-sei.github.io/secure-coding-standards/sei-cert-c-coding-standard/rules/memory-management-mem/mem30-c/
