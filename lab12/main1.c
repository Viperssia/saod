#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

typedef struct Node2 {
    short data;
    struct Node2* next;
} Node2;

typedef struct Queue2 {
    Node2* head;
    Node2* tail;
} Queue2;

typedef struct Node4 {
    int data;
    struct Node4* next;
} Node4;

typedef struct Queue4 {
    Node4* head;
    Node4* tail;
} Queue4;

long long Cf = 0;
long long Mf = 0;

Node2* createNode2(short data) {
    Node2* newNode = (Node2*)malloc(sizeof(Node2));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void pushStack2(Node2** head, short data) {
    Node2* newNode = createNode2(data);
    newNode->next = *head;
    *head = newNode;
}

void enqueue2(Queue2* q, Node2* node) {
    node->next = NULL;
    if (q->tail == NULL) {
        q->head = node;
        q->tail = node;
    } else {
        q->tail->next = node;
        q->tail = node;
    }
    Mf++;
}

Node2* mergeRuns2(Node2* a, Node2* b) {
    Queue2 q = {NULL, NULL};
    while (a != NULL && b != NULL) {
        Cf++;
        if (a->data <= b->data) {
            Node2* next = a->next;
            enqueue2(&q, a);
            a = next;
        } else {
            Node2* next = b->next;
            enqueue2(&q, b);
            b = next;
        }
    }
    while (a != NULL) {
        Node2* next = a->next;
        enqueue2(&q, a);
        a = next;
    }
    while (b != NULL) {
        Node2* next = b->next;
        enqueue2(&q, b);
        b = next;
    }
    return q.head;
}

void frontBackSplit2(Node2* source, Node2** frontRef, Node2** backRef) {
    Node2* fast;
    Node2* slow;
    slow = source;
    fast = source->next;
    while (fast != NULL) {
        fast = fast->next;
        if (fast != NULL) {
            slow = slow->next;
            fast = fast->next;
        }
    }
    *frontRef = source;
    *backRef = slow->next;
    slow->next = NULL;
}

void mergeSort2(Node2** headRef) {
    Node2* head = *headRef;
    Node2* a;
    Node2* b;
    if ((head == NULL) || (head->next == NULL)) {
        return;
    }
    frontBackSplit2(head, &a, &b);
    mergeSort2(&a);
    mergeSort2(&b);
    *headRef = mergeRuns2(a, b);
}

Node2* generateList2(int n, int type) {
    Node2* head = NULL;
    if (type == 1) {
        for (int i = 1; i <= n; i++) pushStack2(&head, (short)i);
    } else if (type == 2) {
        for (int i = 0; i < n; i++) pushStack2(&head, (short)(rand() % 32000));
    } else {
        for (int i = n; i >= 1; i--) pushStack2(&head, (short)i);
    }
    return head;
}

void freeList2(Node2* head) {
    while (head != NULL) {
        Node2* tmp = head;
        head = head->next;
        free(tmp);
    }
}

Node4* createNode4(int data) {
    Node4* newNode = (Node4*)malloc(sizeof(Node4));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void pushStack4(Node4** head, int data) {
    Node4* newNode = createNode4(data);
    newNode->next = *head;
    *head = newNode;
}

void enqueue4(Queue4* q, Node4* node) {
    node->next = NULL;
    if (q->tail == NULL) {
        q->head = node;
        q->tail = node;
    } else {
        q->tail->next = node;
        q->tail = node;
    }
    Mf++;
}

Node4* mergeRuns4(Node4* a, Node4* b) {
    Queue4 q = {NULL, NULL};
    while (a != NULL && b != NULL) {
        Cf++;
        if (a->data <= b->data) {
            Node4* next = a->next;
            enqueue4(&q, a);
            a = next;
        } else {
            Node4* next = b->next;
            enqueue4(&q, b);
            b = next;
        }
    }
    while (a != NULL) {
        Node4* next = a->next;
        enqueue4(&q, a);
        a = next;
    }
    while (b != NULL) {
        Node4* next = b->next;
        enqueue4(&q, b);
        b = next;
    }
    return q.head;
}

void frontBackSplit4(Node4* source, Node4** frontRef, Node4** backRef) {
    Node4* fast;
    Node4* slow;
    slow = source;
    fast = source->next;
    while (fast != NULL) {
        fast = fast->next;
        if (fast != NULL) {
            slow = slow->next;
            fast = fast->next;
        }
    }
    *frontRef = source;
    *backRef = slow->next;
    slow->next = NULL;
}

void mergeSort4(Node4** headRef) {
    Node4* head = *headRef;
    Node4* a;
    Node4* b;
    if ((head == NULL) || (head->next == NULL)) {
        return;
    }
    frontBackSplit4(head, &a, &b);
    mergeSort4(&a);
    mergeSort4(&b);
    *headRef = mergeRuns4(a, b);
}

Node4* generateList4(int n, int type) {
    Node4* head = NULL;
    if (type == 1) {
        for (int i = 1; i <= n; i++) pushStack4(&head, i);
    } else if (type == 2) {
        for (int i = 0; i < n; i++) pushStack4(&head, rand() % 100000);
    } else {
        for (int i = n; i >= 1; i--) pushStack4(&head, i);
    }
    return head;
}

void freeList4(Node4* head) {
    while (head != NULL) {
        Node4* tmp = head;
        head = head->next;
        free(tmp);
    }
}

int main() {
    srand(time(NULL));
    int sizes[] = {100, 200, 300, 400, 500};

    printf("Трудоемкость сортировки прямого слияния (Данные 2 байта / short)\n");
    printf("-----------------------------------------------------------------\n");
    printf("|  N  | M+C теоретич. |      Mфакт + Cфакт                      |\n");
    printf("|     |               |   Убыв.   |   Случ.   |   Возр.         |\n");
    printf("-----------------------------------------------------------------\n");

    for (int s = 0; s < 5; s++) {
        int n = sizes[s];
        double log2n = log((double)n) / log(2.0);
        double theory = n * log2n + n * log2n;

        Cf = 0; Mf = 0;
        Node2* l1 = generateList2(n, 1);
        mergeSort2(&l1);
        long long total_ubyv = Cf + Mf;
        freeList2(l1);

        Cf = 0; Mf = 0;
        Node2* l2 = generateList2(n, 2);
        mergeSort2(&l2);
        long long total_sluch = Cf + Mf;
        freeList2(l2);

        Cf = 0; Mf = 0;
        Node2* l3 = generateList2(n, 3);
        mergeSort2(&l3);
        long long total_vozr = Cf + Mf;
        freeList2(l3);

        printf("| %3d | %13.0f | %9lld | %9lld | %9lld |\n", 
               n, theory, total_ubyv, total_sluch, total_vozr);
    }
    printf("-----------------------------------------------------------------\n\n");

    printf("Трудоемкость сортировки прямого слияния (Данные 4 байта / int)\n");
    printf("-----------------------------------------------------------------\n");
    printf("|  N  | M+C теоретич. |      Mфакт + Cфакт                      |\n");
    printf("|     |               |   Убыв.   |   Случ.   |   Возр.         |\n");
    printf("-----------------------------------------------------------------\n");

    for (int s = 0; s < 5; s++) {
        int n = sizes[s];
        double log2n = log((double)n) / log(2.0);
        double theory = n * log2n + n * log2n;

        Cf = 0; Mf = 0;
        Node4* l1 = generateList4(n, 1);
        mergeSort4(&l1);
        long long total_ubyv = Cf + Mf;
        freeList4(l1);

        Cf = 0; Mf = 0;
        Node4* l2 = generateList4(n, 2);
        mergeSort4(&l2);
        long long total_sluch = Cf + Mf;
        freeList4(l2);

        Cf = 0; Mf = 0;
        Node4* l3 = generateList4(n, 3);
        mergeSort4(&l3);
        long long total_vozr = Cf + Mf;
        freeList4(l3);

        printf("| %3d | %13.0f | %9lld | %9lld | %9lld |\n", 
               n, theory, total_ubyv, total_sluch, total_vozr);
    }
    printf("-----------------------------------------------------------------\n");

    return 0;
}
