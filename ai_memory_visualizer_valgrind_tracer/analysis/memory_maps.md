# AI Memory Visualizer

## 1. Stack Memory Analysis

Program: stack_example.c

The program demonstrates recursive function calls,
automatic storage duration, and stack frame lifetimes.

### Step 1: Main Function

main calls walk_stack(0, 3).

### Step 2: Recursive Function Calls

Each invocation of walk_stack has its own parameters
and local marker variable.

Stack at maximum recursion depth:

    walk_stack(depth=3, max_depth=3)
        marker = 30
    walk_stack(depth=2, max_depth=3)
        marker = 20
    walk_stack(depth=1, max_depth=3)
        marker = 10
    walk_stack(depth=0, max_depth=3)
        marker = 0
    main()

Each marker belongs to a distinct active function
invocation.

### Step 3: dump_frame Memory Map

For example, at depth 2:

    Stack:
        local_int = 102
        local_buf[16] = {'C', '\0', ...}
        p_local ------> local_int

    Heap:
        No dynamic allocation.

p_local contains the address of local_int.
The pointer and the integer are separate local objects.

Only the first two elements of local_buf are initialized.

### Step 4: Object Lifetime

The local objects inside dump_frame cease to exist
when that function returns.

The marker inside walk_stack remains alive until
its corresponding recursive invocation returns.

During recursion unwinding, each marker remains valid
until its own function invocation terminates.

The enter and exit calls to dump_frame create separate
instances of its local objects.

Stack addresses may be reused between function calls.
The C language does not guarantee a particular stack
growth direction or physical frame layout.

## 2. Pointer Aliasing Analysis

Program: aliasing_example.c

### Step 1: Before Allocation

    Stack:
        a = NULL
        b = NULL
        n = 5

    Heap:
        No allocated array.

### Step 2: Dynamic Allocation

make_numbers allocates 5 * sizeof(int) bytes.

For a platform where sizeof(int) is 4, this is 20 bytes.

    Stack:
        arr ------+
                  |
    Heap:         v
        H1 = [0, 11, 22, 33, 44]

The local pointer arr has automatic storage duration.
The allocated array remains alive after make_numbers
returns successfully.

### Step 3: Ownership and Aliasing

After a receives the returned pointer and b = a:

    Stack:
        a ------+
                |
        b ------+
                |
    Heap:       v
        H1 = [0, 11, 22, 33, 44]

Both pointers refer to the same allocation.
There is no second array.

Both a[2] and b[2] access the same integer, 22.

The allocation is managed through a.
The assignment b = a creates an alias.

### Step 4: Deallocation

After free(a):

    Stack:
        a -- dangling
        b -- dangling

    Heap:
        H1 lifetime has ended.

free(a) releases the allocation but does not assign
NULL to either pointer.

Neither pointer may be used to access the freed object.
The old address is not evidence of a live allocation.

### Step 5: Invalid Memory Access

Reading b[2] attempts to access an integer whose
allocated lifetime has already ended.

Writing b[3] = 1234 is a use-after-free write.

Reading b[3] afterward is another use-after-free access.

These operations produce undefined behavior.

The program may appear to work, print unexpected
values, corrupt memory, or crash.

A successful normal execution does not establish
that the memory accesses are valid.

## 3. Heap Memory Analysis

Program: heap_example.c

### Step 1: Allocation

person_new allocates a Person structure and separately
allocates memory for the person's name.

On successful allocation of both people:

    Stack:
        alice ----> H1
        bob ------> H3

    Heap:
        H1: Person
            age = 30
            name ----> H2: "Alice"

        H3: Person
            age = 41
            name ----> H4: "Bob"

H2 requires 6 bytes, including the null terminator.
H4 requires 4 bytes, including the null terminator.

The size of Person depends on the platform,
pointer size, alignment, and padding.

### Step 2: Correct Deallocation of Bob

free(bob->name) releases H4.

free(bob) releases H3.

Both allocations belonging to Bob are released.

### Step 3: Partial Deallocation of Alice

person_free_partial(alice) releases H1 only.

    Stack:
        alice -- dangling
        bob   -- dangling

    Heap:
        H2: "Alice" remains allocated.
        H1, H3, H4 have been released.

The name allocation is not automatically released
when its containing Person structure is freed.

The program loses its valid reference to H2.

This creates a memory leak of 6 bytes on the
successful allocation path.

The correct deallocation order would release
the name before releasing the structure.

## 4. AI Assistance and Critical Review

AI tool: ChatGPT.

Purpose: Generate conceptual memory diagrams and
review object lifetimes, pointer aliasing, and ownership.

### Example 1: Stack Frame Lifetime

An incomplete initial explanation would suggest that
dump_frame local variables remain alive throughout
the recursive walk_stack invocation.

This is incorrect because dump_frame returns before
the next recursive walk_stack call begins.

Correction:

Only the local objects belonging to active walk_stack
invocations remain alive throughout recursion.
Each dump_frame invocation has a separate lifetime.

### Example 2: Pointer Aliasing

An incomplete explanation might state that free(a)
invalidates only a.

This is misleading because a and b refer to the
same dynamically allocated object.

Correction:

free(a) ends the lifetime of the shared allocation.
Neither a nor b can subsequently access that object.

### Example 3: Segmentation Faults

A use-after-free access does not necessarily produce
an immediate segmentation fault.

Correction:

The C language defines such an access as undefined
behavior. A crash is possible but is not guaranteed.

## 5. Validation Method

The programs should be compiled using the provided
Makefile and executed normally before using Valgrind.

The printed addresses can help identify separate
automatic objects and shared heap allocations.

Exact addresses depend on the execution environment.

Memory diagrams use symbolic addresses because actual
addresses may differ between executions.

Runtime observations must be distinguished from
predictions based on source-code analysis.

## 6. References

- Valgrind User Manual:
  https://valgrind.org/docs/manual/manual.html

- SEI CERT C Coding Standard, MEM30-C:
  Do not access freed memory.

- Original project source:
  https://github.com/hbtn-edu/ai_memory_visualizer_valgrind_tracer
