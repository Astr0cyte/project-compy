#include <stdio.h>

struct Node {
    int data;
    struct Node *next;
};

int main(){

    struct Node third = {10, NULL};
    struct Node second = {20, &third};
    struct Node first = {30, &second};

    struct Node *temp = &first;

    while(temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
    return 0;
}