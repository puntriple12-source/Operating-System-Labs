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

