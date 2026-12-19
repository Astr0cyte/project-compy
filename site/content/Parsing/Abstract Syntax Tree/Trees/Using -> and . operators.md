- Arrow operator: `->`
- Dot operator: `.`

> https://www.geeksforgeeks.org/c/structure-pointer-in-c/

> **COMP2100 Week 4:** [[Structure pointer operator]] 

## Dot operator

- A 2-step operation using `*` and then `.`

1. Dereferences the structure pointer to get the structure at the memory address. 
2. Uses the dot operator to access the member of the structure.

- ==🔴Example from GeeksForGeeks==:

```C
#include <stdio.h>
#include <string.h>

struct Student {
    int roll_no;
    char name[30];
    char branch[40];
    int batch;
};

int main() {

    struct Student s1 = {27, "Geek", "CSE", 2019};
  
  	// Pointer to s1
    struct Student* ptr = &s1;

  	// Accessing using dot operator
    printf("%d\n", (*ptr).roll_no);
    printf("%s\n", (*ptr).name);
    printf("%s\n", (*ptr).branch);
    printf("%d", (*ptr).batch);

    return 0;
}

/* OUTPUT

27
Geek
CSE
2019

*/
```

## Arrow operator

- A 1-step operation using `->`

1. Used to **directly access** structure members without using two separate operators (dereference & then dot).

- ==🔵Example from GeeksForGeeks==:

```C
#include <stdio.h>
#include <string.h>

struct Student {
    int roll_no;
    char name[30];
    char branch[40];
    int batch;
};

int main() {

    struct Student s1 = {27, "Geek", "CSE", 2019};
  
  	// Pointer to s1
    struct Student* ptr = &s1;

  	// Accessing using dot operator
    printf("%d\n", ptr->roll_no);
    printf("%s\n", ptr->name);
    printf("%s\n", ptr->branch);
    printf("%d", ptr->batch);

    return 0;
}

/* OUTPUT

27
Geek
CSE
2019

*/
```


