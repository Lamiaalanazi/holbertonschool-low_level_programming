# Valgrind Analysis

## Commands and environment

Valgrind version: 3.18.1

```sh
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./heap_example
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./aliasing_example
# Valgrind Analysis


Valgrind version: 3.18.1

Commands used:

```sh
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./heap_example
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./aliasing_example
```

## `heap_example`

Valgrind reported **6 bytes in 1 block definitely lost**. The allocation is shown at `person_new`, `heap_example.c:21`, called from `main`, `heap_example.c:51`. No invalid reads or writes and no uninitialized-memory errors were reported.

At line 21, `person_new` allocates `len + 1` bytes for Alice’s name. `"Alice"` has five letters, so the allocation is 6 bytes including the terminating `'\0'`. During cleanup, `person_free_partial(alice)` frees Alice’s `Person` structure but not the separate name allocation. This loses the only pointer to the name while leaving its memory allocated. Memcheck therefore classifies the block as **definitely lost**.

## `aliasing_example`

Valgrind reported three invalid accesses to the same 20-byte array:

| Source line | Diagnostic | Operation |
|---:|---|---|
| 42 | Invalid read of size 4 | Reads `b[2]` after the array was freed. |
| 44 | Invalid write of size 4 | Writes to `b[3]` after the array was freed. |
| 45 | Invalid read of size 4 | Reads `b[3]` to print it after the write. |

The array was allocated in `make_numbers` at line 12 and freed through `free(a)` at line 38. Since `b = a`, both pointers referred to the same allocation; `b` did not own a separate copy. Freeing through `a` ended the array’s lifetime, so the later accesses through `b` are **use-after-free**.

Memcheck reported no leak for this program: its heap summary showed zero bytes in use at exit. It also reported no uninitialized-memory errors. The observed output values (`22` and `1234`) do not make the invalid accesses safe or predictable.

## AI explanation review

An initial AI explanation suggested that `b` could still read the array until the allocator reused the freed block. This is incorrect: the array’s lifetime ended at `free(a)`, so accessing it through `b` is already undefined behavior. Allocator reuse is not required for the access to be invalid. The fact that one run printed `22` does not prove the memory remained valid.

Another possible misreading is to treat the three Memcheck contexts as three different allocations. They are three invalid operations on one array allocation, freed at line 38.

## References

- Valgrind User Manual, Memcheck: https://valgrind.org/docs/manual/mc-manual.html
- CERT C MEM30-C, Do not access freed memory: https://cmu-sei.github.io/secure-coding-standards/sei-cert-c-coding-standard/rules/memory-management-mem/mem30-c/
