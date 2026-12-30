## Lab 7.1: Functions and Process Execution

## Overview

This lab compares a function call with process creation in C. A function runs inside the same process, while fork() creates a new child process with its own copy of memory.

## Learning Objectives

Explain what a process is.
Explain how a function call uses the call stack.
Create a process with fork() and wait for it with wait().
Draw the process tree made by repeated fork() calls.
Explain why parent and child variables are separate.
Compare a function call with a process.

## Task A: Function Call

![function_call.c](./images/Image-01.png)
![function call output](./images/Image-02.png)

Each call saves a return address on the stack, runs print_msg(), then returns to main(). The stack is Last In, First Out. It all happens in one process.

## Task B: Simple fork

![fork_basic.c](./images/Image-03.png)
![fork output](./images/Image-04.png)

The first line prints once. After fork(), the parent and child both run the second line. This program has no wait(), so the order can vary and the child's line may appear after the terminal prompt.

<sys/types.h> defines system data types such as pid_t.

## Task C: Question 1

![fork_wait.c](./images/Image-05.png)
![fork wait output](./images/Image-06.png)

A. **Explain the process that uses fork().**

The parent prints "Main process" and calls fork(). The operating system creates a child with a new PID and a new entry in the process table. Both continue from the line after fork(), and they are scheduled independently.

B. **What happens at wait(NULL)?**

Both processes call it, with different results.

The parent has a child, so it pauses until the child ends.
The child has no children of its own, so wait() returns -1 at once and the child continues.

NULL means the exit status is not needed.

C. **What happens when printing "Child process"?** 

The child prints it first and exits. The parent then wakes up and prints it too. The line appears twice because the code has no if to separate parent and child.

Note: if the output is piped or redirected, "Main process" can appear twice. The text is still in the output buffer at fork(), so the child gets a copy of it.


## Task D: Question 2, Two forks

![fork_tree.c](./images/Image-07.png)
![fork tree output](./images/Image-08.png)



1. **How many processes are there?**


4 in total: the original process and 3 new ones (2 to the power of 2).

2. **Process tree**

```text
P  (original parent)
|-- C1  (child of P, first fork)
|   `-- G  (child of C1, second fork; grandchild of P)
`-- C2  (child of P, second fork)
```

fork_tree.c adds a printf and wait to the lecture code to show the PIDs.


## Task E: Parent and child memory

![shared_var.c](./images/Image-09.png)
![shared var output](./images/Image-10.png)

1. **What does the child print?**

 Child: 200

2. **What does the parent print?** 

Parent: 100

3. **Why are they different?**

fork() gives the child its own copy of the parent's memory. Changing shared_var in the child does not change the parent's variable. Despite its name, the variable is not shared.

4. **Memory layout**

```text

        Parent address space              Child address space
      +----------------------+          +----------------------+
      | Stack                |          | Stack                |
      |   shared_var = 100   |  fork()  |   shared_var = 200   |
      |   pid = child's PID  |  ----->  |   pid = 0            |
      +----------------------+          +----------------------+
      | Heap                 |          | Heap (copy)          |
      | Data                 |          | Data (copy)          |
      | Code                 |          | Code (same program)  |
      +----------------------+          +----------------------+
```

The child starts with shared_var = 100 and then changes it to 200. Linux uses copy-on-write: memory is physically copied only when one of the processes changes it.


## Function Call and Process Comparison


Feature	               Function call	                    Process (fork)
Processes running    	1	                                2 after one fork
Memory	            Same address space	                    Separate copy
Speed           	Very fast (nanoseconds)	                Slower (usually microseconds or more)
Crash	            Ends the whole process                	Normally affects only that process
Use	                Calculations, helper code	            Isolation, parallel tasks, running other programs


## Observation


A function call returns to the caller in the same process.
fork() returns twice: 0 in the child and the child's PID in the parent.
The order of parent and child output is not fixed without wait().


## Conclusion


Functions organise code inside one process. fork() creates a separate process with its own memory, and wait() lets the parent wait for the child. A process costs more than a function call but gives better isolation.

### Author


Triple Pun Magar (250652)

