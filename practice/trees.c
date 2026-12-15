#include <stdio.h>
#include <stdlib.h>

/*NOTES: 

    - I understand that this is a pointer... But what TYPE of pointer is it? Sure... A "Node" pointer - but a Node pointer has to be built on some sort of concrete type... What is that type?
    - I have just learnt that a STRUCT POINTER is a type of pointer. Node* is a struct pointer!
    - A struct pointer, like other pointers, is an address, so its 8-byte.

    - Size of Node struct: 4 + 8 + 8 bytes (1 int and 2 addresses) = 20 + 4 (padding) 
        = 20 bytes of actual data.
        = 24 reported size (i.e., what sizeof would report).


    // https://www.youtube.com/watch?v=UbhlOk7vjVY

    // Much of the code here is directly from: https://www.geeksforgeeks.org/c/binary-tree-in-c/

*/

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
}Node;


// Create a new Node. Defined as 
Node *createNode(int data) {
    Node *newNode = (Node*) malloc(sizeof(Node)); // 24 bytes in size.
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// Function for inserting a node in a binary tree
void insert(Node **root, int data) { // Node** = the address of the parent node (which is named 'root' because it BECOMES THE ROOT of the tree that is having a node inserted into it).

    // If root is null insert node right there
    Node *newNode = createNode(data);
    if(*root == NULL) {
        *root = newNode;
        return;
    }

    Node *temp; // Temporary "root" used during while loop.
    Node *queue[20];
    int front = -1, rear = -1;
    queue[++rear] = *root; // Add root immediately to first element of queue.

    while(front != rear) {
        //Increment temp and front to point to first element (which is the virtual "front" of the queue).
        temp = queue[++front]; // Front incremented, access queue element after incrementing, assign to temp.

        if(temp->left == NULL) {  
            temp->left = newNode;
            return;
        } else {
            queue[++rear] = temp->left;
        }

        if(temp-> right == NULL) {
            temp-> right = newNode;
            return;
        } else {
            queue[++rear] = temp->right;
        }
    }
}

// Use BFS to print nodes.
void bfsPrintNodes(Node *root) {
    if (root == NULL) {
        return;   
    }

    Node *temp;
    Node *queue[20];
    int front = -1, rear = -1;
    queue[++rear] = root;  

    while (front != rear) {
        temp = queue[++front];        
        printf("%d\n", temp->data);     

        if (temp->left != NULL) {
            queue[++rear] = temp->left;  
        }

        if (temp->right != NULL) {
            queue[++rear] = temp->right;  
        }
    }
}

int main() {

    Node *first = createNode(7);
    insert(&first, 8);
    insert(&first, 9);
    insert(&first, 10);

    bfsPrintNodes(first);

    return 0;
}

