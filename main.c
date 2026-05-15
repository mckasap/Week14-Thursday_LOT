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

/* ── BST Insert ── */
void insert(Node** root, char data) {
    if (*root == NULL) {
        *root = (Node*)malloc(sizeof(Node));
        (*root)->data  = data;
        (*root)->left  = NULL;
        (*root)->right = NULL;
    } else if (data < (*root)->data) {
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

    return 0;
}