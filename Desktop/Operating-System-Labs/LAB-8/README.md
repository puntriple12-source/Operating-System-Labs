cd C:\Users\LOQ\Desktop\labs-push
git add Desktop/Operating-System-Labs/LAB-8/README.md
git commit -m "Add LAB-8 README"
git push## Lab 8: Arrays, Strings and Structures in C

## Overview

This lab uses C to study how arrays, strings and structures are stored in memory. It covers 1D and 2D arrays, the link between arrays and pointers, null-terminated strings, and structure padding.

## Learning Objectives


Create, read and modify 1D and 2D arrays.
Calculate the memory address of an array element.
Explain how an array name relates to a pointer.
Use strings and explain the role of the null terminator \0.
Define a structure and access its members with the dot operator.
Explain structure padding.

## 1D array

![array_1d.c](./images/Image-1.png)
![1D array output](./images/Image-2.png)

## Task A: 1D Array

1. **Where is the array saved while the program is running?**
In RAM. numbers is a local variable, so it is stored on the stack in one contiguous block.

2. **How does the computer know how many bytes to skip?**
From the data type. The compiler knows the size of each element (int is usually 4 bytes) and multiplies it by the index.

3. **What equation gives the address of an array slot?**
Address = Base address + (Index × Size of one element) Example: with base 1000, numbers[2] is at 1000 + (2 × 4) = 1008.


