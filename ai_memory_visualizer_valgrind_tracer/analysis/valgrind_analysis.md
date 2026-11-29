# Valgrind & AI Memory Tracer

## 1. Methodology

The programs were analyzed using Valgrind Memcheck
with the following options:

- --leak-check=full
- --show-leak-kinds=all
- --track-origins=yes

The objective is to connect runtime diagnostics to
memory ownership, allocation, and object lifetime.

## 2. Heap Example

Program: heap_example.c

### Memory ownership

The Person structure and its name are stored in
separate dynamically allocated memory blocks.

Freeing the structure does not automatically free
the separately allocated name.

If the structure is released without releasing its
name, the program loses access to that allocation.

### Error classification

Memory leak due to lost ownership.

The expected classification is definitely lost
when no accessible pointer to the allocation remains.

This differs from a use-after-free because the leaked
name remains allocated, but the program can no longer
manage it through the original structure.

## 3. Aliasing Example

Program: aliasing_example.c

### Allocation

The array is allocated by malloc in make_numbers
at line 12, called from main at line 30.

Valgrind identifies an allocation of 20 bytes,
containing five integers of four bytes each.

### Pointer aliasing

Pointers a and b refer to the same heap allocation.

Observed addresses:

    a = 0x4a8d080
    b = 0x4a8d080

Before deallocation:

    a ----+
          +----> [0, 11, 22, 33, 44]
    b ----+

The pointer assignment does not create another array.

### Deallocation

The allocation is released through free(a)
at line 38.

Both pointers lose valid access to the allocated
object because its lifetime has ended.

Pointer b becomes a dangling pointer.

### Error 1: Invalid read

Reading b[2] accesses a previously freed allocation.

The element is located eight bytes from the
beginning of the original allocation.

This is a use-after-free read.

The observed output was 22, but this does not
demonstrate that the access is valid.

### Error 2: Invalid write

Writing 1234 to b[3] modifies memory belonging
to an allocation whose lifetime has ended.

The element is located twelve bytes from the
beginning of the original allocation.

This is a use-after-free write.

It may corrupt allocator data or another object
if the memory has been reused.

### Error 3: Invalid read

Valgrind reports:

    Invalid read of size 4
    main (aliasing_example.c:45)

The accessed address is 0x4a8d08c, which is
12 bytes inside the previously freed 20-byte block.

This corresponds to reading b[3] after deallocation.

### Heap summary

Observed Valgrind results:

- In use at exit: 0 bytes in 0 blocks.
- Total heap usage: 2 allocations and 2 frees.
- Total allocated memory: 4,116 bytes.
- Error summary: 3 errors from 3 contexts.
- No memory leaks were reported.

The absence of memory leaks does not imply that
the program is memory-safe.

All allocations can be released while invalid
memory accesses still occur.

## 4. AI Assistance and Critical Review

AI tool: ChatGPT.

The AI was used to interpret memory diagnostics
and connect them to pointer ownership and lifetime.

### Incomplete AI interpretation

The initial classification described the
aliasing example primarily as a use-after-free
problem without distinguishing its individual
invalid memory operations.

This classification was correct but incomplete.

### Correction

The runtime evidence and memory map identify
three separate invalid operations:

1. Reading b[2].
2. Writing to b[3].
3. Reading b[3].

Each operation accesses the same allocation
after free(a) ends its lifetime.

The observed error summary confirms three
errors from three contexts.

A successful program execution and apparently
correct printed values do not make these
operations valid under the C memory model.

## 5. Conclusion

The heap example demonstrates the importance
of preserving ownership of dynamically
allocated objects.

The aliasing example demonstrates that freeing
an allocation affects every pointer referring
to that allocation.

Memory leaks and use-after-free errors are
different categories of memory misuse.

Valgrind provides runtime evidence that must
be interpreted using allocation history,
object lifetime, and pointer relationships.

## 6. References

- Valgrind User Manual:
  https://valgrind.org/docs/manual/manual.html

- CERT C MEM30-C:
  Do not access freed memory.

- CERT C MEM31-C:
  Free dynamically allocated memory when no
  longer needed.


## 7. Runtime Evidence

### heap_valgrind.log

```text
==1282== Memcheck, a memory error detector
==1282== Copyright (C) 2002-2017, and GNU GPL'd, by Julian Seward et al.
==1282== Using Valgrind-3.18.1 and LibVEX; rerun with -h for copyright info
==1282== Command: ./heap_example
==1282== 
heap_example: allocations and a deliberate leak
  alice=0x4a8d080 name=0x4a8d0d0 age=30
  bob=0x4a8d120 name=0x4a8d170 age=41
==1282== 
==1282== HEAP SUMMARY:
==1282==     in use at exit: 6 bytes in 1 blocks
==1282==   total heap usage: 5 allocs, 4 frees, 4,138 bytes allocated
==1282== 
==1282== 6 bytes in 1 blocks are definitely lost in loss record 1 of 1
==1282==    at 0x4848899: malloc (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==1282==    by 0x109211: person_new (heap_example.c:21)
==1282==    by 0x1092FA: main (heap_example.c:51)
==1282== 
==1282== LEAK SUMMARY:
==1282==    definitely lost: 6 bytes in 1 blocks
==1282==    indirectly lost: 0 bytes in 0 blocks
==1282==      possibly lost: 0 bytes in 0 blocks
==1282==    still reachable: 0 bytes in 0 blocks
==1282==         suppressed: 0 bytes in 0 blocks
==1282== 
==1282== For lists of detected and suppressed errors, rerun with: -s
==1282== ERROR SUMMARY: 1 errors from 1 contexts (suppressed: 0 from 0)

```

### aliasing_valgrind.log

```text
==1302== Memcheck, a memory error detector
==1302== Copyright (C) 2002-2017, and GNU GPL'd, by Julian Seward et al.
==1302== Using Valgrind-3.18.1 and LibVEX; rerun with -h for copyright info
==1302== Command: ./aliasing_example
==1302== 
==1302== Invalid read of size 4
==1302==    at 0x1092F5: main (aliasing_example.c:42)
==1302==  Address 0x4a8d088 is 8 bytes inside a block of size 20 free'd
==1302==    at 0x484B27F: free (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==1302==    by 0x1092D1: main (aliasing_example.c:38)
==1302==  Block was alloc'd at
==1302==    at 0x4848899: malloc (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==1302==    by 0x1091E4: make_numbers (aliasing_example.c:12)
==1302==    by 0x109272: main (aliasing_example.c:30)
==1302== 
==1302== Invalid write of size 4
==1302==    at 0x109315: main (aliasing_example.c:44)
==1302==  Address 0x4a8d08c is 12 bytes inside a block of size 20 free'd
==1302==    at 0x484B27F: free (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==1302==    by 0x1092D1: main (aliasing_example.c:38)
==1302==  Block was alloc'd at
==1302==    at 0x4848899: malloc (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==1302==    by 0x1091E4: make_numbers (aliasing_example.c:12)
==1302==    by 0x109272: main (aliasing_example.c:30)
==1302== 
==1302== Invalid read of size 4
==1302==    at 0x109323: main (aliasing_example.c:45)
==1302==  Address 0x4a8d08c is 12 bytes inside a block of size 20 free'd
==1302==    at 0x484B27F: free (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==1302==    by 0x1092D1: main (aliasing_example.c:38)
==1302==  Block was alloc'd at
==1302==    at 0x4848899: malloc (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
==1302==    by 0x1091E4: make_numbers (aliasing_example.c:12)
==1302==    by 0x109272: main (aliasing_example.c:30)
==1302== 
aliasing_example: aliasing and use-after-free (Valgrind should report it)
  a=0x4a8d080 b=0x4a8d080 a[2]=22 b[2]=22
  after free(a): b=0x4a8d080 (dangling)
  reading b[2]=22
  wrote b[3]=1234
==1302== 
==1302== HEAP SUMMARY:
==1302==     in use at exit: 0 bytes in 0 blocks
==1302==   total heap usage: 2 allocs, 2 frees, 4,116 bytes allocated
==1302== 
==1302== All heap blocks were freed -- no leaks are possible
==1302== 
==1302== For lists of detected and suppressed errors, rerun with: -s
==1302== ERROR SUMMARY: 3 errors from 3 contexts (suppressed: 0 from 0)

```
