#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>


typedef struct Node {
    int data;
    struct Node *next;
} Node;


typedef struct Queue {
    Node *head;
    Node *tail;
} Queue;


long long C_f = 0; 
long long M_f = 0; 


void moveNodeToQueue(Node **sourceHead, Queue *destQueue) {
    if (*sourceHead == NULL) return;

    Node *temp = *sourceHead;
    *sourceHead = (*sourceHead)->next; 
    temp->next = NULL;

    if (destQueue->tail == NULL) {
        destQueue->head = temp;
        destQueue->tail = temp;
    } else {
        destQueue->tail->next = temp;
        destQueue->tail = temp;
    }
    M_f++; 
}


void split(Node *S, Node **a, Node **b, int *n) {
    if (S == NULL) {
        *a = NULL; *b = NULL; *n = 0;
        return;
    }
    Node *k, *p;
    *a = S;
    *b = S->next;
    *n = 1;
    k = *a;
    p = *b;

    while (p != NULL) {
        *n = *n + 1;
        k->next = p->next;
        k = p;
        p = p->next;
    }
}


void merge(Node **a, int q, Node **b, int r, Queue *c) {
    while (q != 0 && r != 0) {
        C_f++; 
        if ((*a)->data <= (*b)->data) {
            moveNodeToQueue(a, c);
            q = q - 1;
        } else {
            moveNodeToQueue(b, c);
            r = r - 1;
        }
    }
    while (q > 0) {
        moveNodeToQueue(a, c);
        q = q - 1;
    }
    while (r > 0) {
        moveNodeToQueue(b, c);
        r = r - 1;
    }
}


Node* mergeSort(Node *S) {
    if (S == NULL || S->next == NULL) return S;

    Node *a = NULL;
    Node *b = NULL;
    int n = 0;

    
    split(S, &a, &b, &n);

    
    int p = 1;

    
    while (p < n) {
        
        Queue c[2];
        c[0].head = NULL; c[0].tail = NULL;
        c[1].head = NULL; c[1].tail = NULL;

        
        int i = 0;
        int m = n;

        
        while (m > 0) {
            int q, r;

            
            if (m >= p) q = p; else q = m;
            
            m = m - q;

            
            if (m >= p) r = p; else r = m;
            
            m = m - r;

            
            merge(&a, q, &b, r, &c[i]);

            
            i = 1 - i;
        } 

        
        a = c[0].head;
        b = c[1].head;

        
        if (c[0].tail != NULL) c[0].tail->next = NULL;
        if (c[1].tail != NULL) c[1].tail->next = NULL;

        
        p = 2 * p;
    } 

    
    return a; 
}


void enqueue_init(Node **head, Node **tail, int value) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = NULL;
    if (*tail == NULL) { *head = newNode; *tail = newNode; }
    else { (*tail)->next = newNode; *tail = newNode; }
}

Node* createList(int n, int type) {
    Node *head = NULL, *tail = NULL;
    if (type == 1) { for (int i = 0; i < n; i++) enqueue_init(&head, &tail, n - i); }
    else if (type == 2) { for (int i = 0; i < n; i++) enqueue_init(&head, &tail, i + 1); }
    else { for (int i = 0; i < n; i++) enqueue_init(&head, &tail, rand() % 10000); }
    return head;
}

void freeList(Node *head) {
    while (head != NULL) { Node *t = head; head = head->next; free(t); }
}

int main() {
    srand(time(NULL));
    
    
    int sizes[] = {100, 200, 300, 400, 500};
    int num_sizes = 5;

    long long res_decreas[5];
    long long res_random[5];
    long long res_increas[5];
    double theoretical[5];

    for (int i = 0; i < num_sizes; i++) {
    int n = sizes[i];
    Node *list;

    
    
    
    theoretical[i] = 2 * n * ceil(log2(n)) + n;

    
    list = createList(n, 1); C_f = 0; M_f = 0;
    list = mergeSort(list); res_decreas[i] = C_f + M_f; freeList(list);

    
    list = createList(n, 3); C_f = 0; M_f = 0;
    list = mergeSort(list); res_random[i] = C_f + M_f; freeList(list);

    
    list = createList(n, 2); C_f = 0; M_f = 0;
    list = mergeSort(list); res_increas[i] = C_f + M_f; freeList(list);
}


    
    printf("Трудоемкость сортировки прямого слияния\n");
    printf("-------------------------------------------------------------\n");
    printf("|  N  | M+C теорет. |         Мфакт + Сфакт                 |\n");
    printf("|     |             |   Убыв.    |   Случ.    |   Возр.     |\n");
    printf("-------------------------------------------------------------\n");
    for (int i = 0; i < num_sizes; i++) {
        printf("| %3d | %11.1f | %10lld | %10lld | %11lld |\n", 
               sizes[i], theoretical[i], res_decreas[i], res_random[i], res_increas[i]);
    }
    printf("-------------------------------------------------------------\n");

    return 0;
}
