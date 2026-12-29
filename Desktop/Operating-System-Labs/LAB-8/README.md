## Lab 8: Arrays, Strings and Structures in C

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

![array_1d.c](./images/Image-01.png)
![1D array output](./images/Image-02.png)

## Task A: 1D Array

1. **Where is the array saved while the program is running?**
In RAM. numbers is a local variable, so it is stored on the stack in one contiguous block.

2. **How does the computer know how many bytes to skip?**
From the data type. The compiler knows the size of each element (int is usually 4 bytes) and multiplies it by the index.

3. **What equation gives the address of an array slot?**
Address = Base address + (Index × Size of one element) Example: with base 1000, numbers[2] is at 1000 + (2 × 4) = 1008.

## Array and pointer

![array_pointer.c](./images/Image-03.png)
![array and pointer output](./images/Image-04.png)

## Task B: Arrays and Pointers


arr and &arr[0] print the same address. The actual address can differ between runs.

1. **What is it called when an array acts like a pointer?**
Array decay (array-to-pointer decay).

2. **How far does the computer move for arr + 1?**
One element forward, which is 4 bytes for a 4-byte int.

3. **Where does arr point when used without brackets?**
To the first element, &arr[0]. (With sizeof or &, arr still means the whole array.)

4. **What happens when `arr[0]` becomes `*arr`?** 
Dereferencing. arr[i] means *(arr + i), so arr[0] is *(arr + 0), which is *arr.

## Task C: 2D Array



```c
#include <stdio.h>

int main(void)
{
    int matrix[2][3] = {
        {101, 102, 103},
        {201, 202, 203}
    };

    int val = matrix[1][1];
    printf("The value at matrix[1][1] is: %d\n", val);

    matrix[0][2] = 999;
    printf("The new value at matrix[0][2] is: %d\n", matrix[0][2]);
    return 0;
}
```


![2D array output](./images/Image-06.png)

## Strings



```c
#include <stdio.h>

int main(void)
{
    char name[5] = {'M', 'a', 'n'};  
    char name1[] = "Man";             

    printf("%c%c%c\n", name[0], name[1], name[2]);
    printf("%s\n", name1);
    return 0;
}
```


![string basis output](./images/Image-08.png)

A string is a char array that ends with \0. "Man" needs 4 bytes.

### Task D: Strings


1. **What fills index 4 in char name[5] = {'C', 'a', 't', '\0'};?**
The null character \0. Elements without a value are set to zero.

2. **How is the size found for char name[] = "Cat";?** 
The compiler counts the characters and adds 1 for \0, giving 4 bytes.

3. **Where is the read-only block "Cat\0" stored before it is copied to the stack?**
In the read-only data section (.rodata) of the program. An optimising compiler may instead put such a short string directly into the instructions.

4. **Why are the characters placed one by one for {'C', 'a', 't', '\0'}?**
The source gives a list of separate character values, so a basic compiler stores each one with its own instruction. This is not a rule of C: an optimising compiler may combine them.

## list of strings 



```c
#include <stdio.h>

int main(void)
{
    char list[3][10] = {"Cat", "Computer", "Dog"};

    printf("Word at row index 0: %s\n", list[0]);
    printf("Word at row index 1: %s\n", list[1]);
    printf("Word at row index 2: %s\n", list[2]);
    printf("Letter at row 1, col 3: %c\n", list[1][3]);
    return 0;
}
```


![string list output](./images/Image-10.png)

## Task E: List of Strings


1. **Which index prints "Dog"?**
Index 2: printf("%s", list[2]);

2. **How many bytes does char list[3][10] reserve?** 
3 × 10 = 30 bytes.

3. **Where do the extra \0 characters in row 0 come from?** 
The literal "Cat" supplies one at index 3. The compiler fills indexes 4 to 9 with zeros because the array is only partly initialised.

4. **Why is storing "Supercomputer" in list[2] dangerous?** 
It needs 14 bytes (13 letters and \0) but the row has 10. Copying it with strcpy writes 4 bytes past the row. list[2] is the last row, so this goes outside the whole array and may corrupt other data or crash (buffer overflow).


## structures

![struct_studemt.c](./images/Image-11.png)
![struct student output](./images/Image-12.png)

## Task F: Structures


1. **Which operator accesses a member of a struct variable?** 
The dot operator (.), for example s1.id.

2. **How are struct members arranged in RAM?** 
In one continuous block, in the order they are declared, with padding where needed for alignment.

3. **Why is a struct with 5 bytes of data reported as 8 bytes?**
The compiler adds 3 padding bytes. In the lecture's struct (int and char) they come after grade, so the size is a multiple of 4.

4. **Which keyword starts a structure definition?**
struct

5. Add a name to Student and create 2 more instances.


```c
#include <stdio.h>

struct Student {
    int id;
    char name[20];
    char grade;
};

int main(void)
{
    struct Student s1 = {101, "Ram", 'A'};
    struct Student s2 = {102, "Sita", 'B'};
    struct Student s3 = {103, "Hari", 'C'};

    printf("ID: %d, Name: %s, Grade: %c\n", s1.id, s1.name, s1.grade);
    printf("ID: %d, Name: %s, Grade: %c\n", s2.id, s2.name, s2.grade);
    printf("ID: %d, Name: %s, Grade: %c\n", s3.id, s3.name, s3.grade);

    printf("Total struct size: %zu bytes\n", sizeof(s1));
    return 0;
}
```


![output of new data](./images/Image-14.png)

The new size is 28 bytes: 4 + 20 + 1 = 25, plus 3 bytes of padding.

## Observation
Array elements are stored next to each other, so their addresses can be calculated.
A string stops at \0, so it needs one extra byte.
A struct can be larger than the total of its members because of padding.


## Conclusion

Arrays store items of the same type in contiguous memory, strings are character arrays ending in \0, and structures group different types under one name. Knowing the memory layout helps to avoid errors such as buffer overflow.

## Author

Triple Pun Magar (250652)