# Crash Report: `crash_example`

## Crash description

I ran `./crash_example` without modifying the source. It printed that it was requesting `n=0`, then terminated with a segmentation fault on this Linux environment.

## Root cause and causal chain

In `main`, `n` is initialized to zero and passed to `allocate_numbers(n)`. The function checks `if (n <= 0)` and returns `NULL` before calling `malloc`. The returned null pointer is assigned to `nums`.

Execution then reaches:

```c
nums[0] = 42;
```

Since `nums` is `NULL`, this attempts to write an `int` through a null pointer. No array element exists at that address. This invalid write is undefined behavior and is the root cause of the crash.

## Memory category

`nums` is an automatic pointer variable in `main` and therefore has stack storage. However, the attempted target is not a valid stack object or heap allocation: the function returned `NULL` and allocated no array. This is a null-pointer dereference, not a stack overflow, use-after-free, or heap-buffer overflow.

On this Linux run, the invalid write typically results in a segmentation fault because address zero is not mapped for ordinary program access. C does not guarantee that every null-pointer dereference produces that exact signal; the language classifies the operation as undefined behavior.

## AI explanation review

An AI might suggest stack overflow or heap corruption as possible causes. Those explanations are unsupported by this code: the program makes no recursive calls, and `allocate_numbers` does not call `malloc` when `n` is zero. The direct cause is the write through `nums == NULL`.

A valid optional fix would be to check `nums` before using it, or reject zero as an invalid input. For example:

```c
if (nums == NULL)
    return 1;
```

This is a suggested fix only; the source was not modified for this analysis.
