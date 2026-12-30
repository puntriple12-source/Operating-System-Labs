## Lab 7: Functions, the Stack Frame, fork and exec

## overview

This lab studies functions in C and what happens in stack memory when one is called. It also shows how fork() and exec() create a new process and run another program in it.


## Learning Objectives


Define and call user-defined functions with arguments and return values.
Tell library functions and user-defined functions apart.
Explain what happens in memory during a function call.
Trace a program and draw its stack frames.
Explain the difference between a program and a process.
Use fork(), exec and wait().


## Files

  File	             Topic
functions.c   	Addition (jode) and subtraction (ghataue)
stack_add.c  	Program traced for the stack frame
fork_exec.c  	Extra: child process runs ls


## Task A: Functions
![functions.c](./images/Image-1.png)
![functions output](./images/Image-2.png)

main() calls jode(15, 10) and ghataue(15, 10). Each returns an int, which main() stores and prints. Both are user-defined functions; printf() is a library function.
There are four forms of function: with or without arguments, each with or without a return value.


## Task B: Function Calls and the Stack
![stack_add.c](./images/Image-3.png)
![stack add output](./images/Image-4.png)


1. **What happens when a function is called?**


The arguments are passed to the function as copies.
The return address (where to continue in the caller) is saved.
Control jumps to the function, which sets up its own stack frame.
The function runs.
The return value is passed back.
The frame is released and the caller continues.

2. **Trace and stack frame**


Step	What happens	Values
1	main() creates its variables	x = 5, y = 10
2	add(x, y) is called	a = 5, b = 10
3	add() calculates	result = 15
4	add() returns	sum = 15
5	main() prints	Sum: 15

While add() is running (conceptual drawing):

```text
Higher addresses
+------------------------------------------+
| main() stack frame                       |
|   Return address: C runtime startup code |
|   Saved FP:       caller's frame pointer |
|   x   = 5                                |
|   y   = 10                               |
|   sum = not yet assigned                 |
+------------------------------------------+
| add() stack frame                        |
|   Return address: back into main()       |
|   Saved FP:       main's frame pointer   |
|   result = 15                            |
|   a = 5                                  |
|   b = 10                                 |
+------------------------------------------+
Lower addresses (the stack grows downwards)
```

After add() returns, its frame is released and sum becomes 15.

3. **What I found from research**

I compiled stack_add.c with gcc -O0 -S (GCC 13.3, x86-64 Linux) and read the assembly.

a and b are passed in registers (edi, esi), then add() copies them into its frame.
call saves the return address on the stack.
push %rbp saves the frame pointer of main().
The result goes back to main() in the eax register.
The stack grows from higher to lower addresses.

The exact layout depends on the CPU, operating system and compiler. With optimisation, the compiler may remove the frame or the whole call.


## References:

Stack frame layout on x86-64 (ACCU)
System V AMD64 calling convention (Harvard CS61)
4. Explanation of the visuals
Stack frame: it holds the return address, the saved frame pointer, local variables and parameters.
Step 1: only main() has a frame, containing x and y.
Step 2: a frame for add() is pushed. a and b are copies of x and y.
Step 3: the frame of add() is popped, the stack pointer is restored and sum is 15.

The stack works as Last In, First Out: the last function called is the first to finish.


## Task C (Extra): 

![fork_exec.c](./images/Image-5.png)
![fork_exec.c output](./images/Image-6.png)

A program is a file on disk. A process is a program that is running.
fork() creates a child process. It returns 0 in the child and the child's process ID in the parent. The child calls execl(), which replaces it with ls. The parent uses wait() until the child finishes.


## Observation


Functions make code shorter and reusable.
Changing a or b inside add() would not change x or y, because C passes copies.
After a successful exec, the old code in that process does not continue.


## Conclusion

Each function call uses its own stack frame, which is released when the function returns. fork() creates a new process and exec changes the program that a process runs.


## Author

Triple Pun Magar (250652)
