#include <stdio.h>
#include <stdlib.h>

/* ── BST Node ── */
typedef struct Node {
    char data;
    struct Node* left;
    struct Node* right;
} Node;

/* ── Queue of Node* (for Level-Order) ── */
#define MAX_QUEUE 256

typedef struct {
    Node* items[MAX_QUEUE];
    int front, rear;
} Queue;

void initQueue(Queue* q) {
    q->front = 0;
    q->rear  = 0;
}

int isEmpty(Queue* q) {
    return q->front == q->rear;
}

void enqueue(Queue* q, Node* node) {
    q->items[q->rear++] = node;
}

Node* dequeue(Queue* q) {
    return q->items[q->front++];
}
int isSubtreeLesser(Node* node, char value) {
    if (node == NULL) return 1; // An empty tree is a BST
    if ((node->data <= value) &&  // Current node must be less than value
        isSubtreeLesser(node->left, value) &&
        isSubtreeLesser(node->right, value))
               return 1;
    else
        return 0;
}

int isSubtreeGreater(Node* node, char value) {
    if (node == NULL) return 1; // An empty tree is a BST
    if ((node->data > value) && // Current node must be greater than value
        isSubtreeGreater(node->left, value) &&
        isSubtreeGreater(node->right, value))
           return 1;
        else
        return 0;
}

int isBinarySearchTree(Node* node) {
    if (node == NULL) return 1; // An empty tree is a BST
    if (isSubtreeLesser(node->left,node->data)&& 
        isSubtreeGreater(node->right,node->data)&&
        isBinarySearchTree(node->left ) &&
        isBinarySearchTree(node->right)) 
        return  1;
    else
        return 0;
}



/* ── BST Insert ── */
void insert(Node** root, char data) {
    if (*root == NULL) {
        *root = (Node*)malloc(sizeof(Node));
        (*root)->data  = data;
        (*root)->left  = NULL;
        (*root)->right = NULL;
    } else if (data <= (*root)->data) {
        insert(&(*root)->left,  data);
    } else {
        insert(&(*root)->right, data);
    }
}

/* ── Level-Order Traversal ── */
void LevelOrder(Node* root) {
    if (root == NULL) return;

    Queue q;
    initQueue(&q);
    enqueue(&q, root);

    while (!isEmpty(&q)) {
        Node* temp = dequeue(&q);
        printf("%c ", temp->data);
        if (temp->left  != NULL) enqueue(&q, temp->left);
        if (temp->right != NULL) enqueue(&q, temp->right);
    }
}

/* ── Main ── */
int main(void) {
    Node* root = NULL;

    insert(&root, 'F');
    insert(&root, 'D');
    insert(&root, 'J');
    insert(&root, 'B');
    insert(&root, 'E');
    insert(&root, 'G');
    insert(&root, 'K');
    insert(&root, 'A');
    insert(&root, 'C');
    insert(&root, 'I');
    insert(&root, 'H');

    printf("Level Order Traversal: ");
    LevelOrder(root);
    printf("\n");

    Node* root2=NULL;

    insert(&root2,'M');
      insert(&root2,'C');
        insert(&root2,'K');
          insert(&root2,'L');
            insert(&root2,'B');
              insert(&root2,'H');
                insert(&root2,'Y');
                  insert(&root2,'T');
                    insert(&root2,'M');

    
    printf("\n");
                    isBinarySearchTree(root)?printf(" YES"): printf("NOO");
                    printf("\n");
    LevelOrder(root2);
printf("\n");
    isBinarySearchTree(root2)?printf(" YES"): printf("NOO");
    printf("\n");
    return 0;
}