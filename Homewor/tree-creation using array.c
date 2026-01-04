#include <stdio.h>

#define MAX 100

typedef struct {
    int a[MAX];
    int n;          // number of nodes used
    int emptyValue; // sentinel for empty (optional)
} ArrayTree;

void init(ArrayTree *t, int emptyValue) {
    t->n = 0;
    t->emptyValue = emptyValue;
    for (int i = 0; i < MAX; i++) t->a[i] = emptyValue;
}

// Insert at next available position (level-order)
int insertLevelOrder(ArrayTree *t, int x) {
    if (t->n >= MAX) return 0;
    t->a[t->n] = x;
    t->n++;
    return 1;
}

void preorder(const ArrayTree *t, int i) {
    if (i >= MAX) return;
    if (t->a[i] == t->emptyValue) return;

    printf("%d ", t->a[i]);
    preorder(t, 2*i + 1);
    preorder(t, 2*i + 2);
}

void inorder(const ArrayTree *t, int i) {
    if (i >= MAX) return;
    if (t->a[i] == t->emptyValue) return;

    inorder(t, 2*i + 1);
    printf("%d ", t->a[i]);
    inorder(t, 2*i + 2);
}

void postorder(const ArrayTree *t, int i) {
    if (i >= MAX) return;
    if (t->a[i] == t->emptyValue) return;

    postorder(t, 2*i + 1);
    postorder(t, 2*i + 2);
    printf("%d ", t->a[i]);
}

int main() {
    ArrayTree t;
    init(&t, -1);

    // Create a tree by inserting level-order:
    // indices: 0 1 2 3 4 5 6 ...
    // values : 10 5 20 3 7 15 30
    int values[] = {10, 5, 20, 3, 7, 15, 30};
    int n = sizeof(values)/sizeof(values[0]);

    for (int i = 0; i < n; i++) insertLevelOrder(&t, values[i]);

    printf("Preorder:  "); preorder(&t, 0);  printf("\n");
    printf("Inorder:   "); inorder(&t, 0);   printf("\n");
    printf("Postorder: "); postorder(&t, 0); printf("\n");

    return 0;
}