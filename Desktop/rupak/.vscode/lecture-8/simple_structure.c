#include <stdio.h>


struct Student {
    int id;             
    char name[20];      
    char grade;         
};

int main() {
    // Create and initialize 3 instances of our struct
    struct Student s1 = {101, "Alice", 'A'};
    struct Student s2 = {102, "Bob", 'B'};
    struct Student s3 = {103, "Charlie", 'C'};

    
    printf("--- Student s1 Details ---\n");
    printf("ID:    %d\n", s1.id);
    printf("Name:  %s\n", s1.name);
    printf("Grade: %c\n\n", s1.grade);

    printf("--- Student s2 Details ---\n");
    printf("ID:    %d\n", s2.id);
    printf("Name:  %s\n", s2.name);
    printf("Grade: %c\n\n", s2.grade);

    printf("--- Student s3 Details ---\n");
    printf("ID:    %d\n", s3.id);
    printf("Name:  %s\n", s3.name);
    printf("Grade: %c\n\n", s3.grade);

    
    printf("Total Struct Size: %lu bytes\n", sizeof(s1));

    return 0;
}










