#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct Queue {
    Node* head;
    Node* tail;
} Queue;

long long Mf = 0;

Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void pushStack(Node** stack, int data) {
    Node* newNode = createNode(data);
    newNode->next = *stack;
    *stack = newNode;
}

void enqueue(Queue* q, Node* node) {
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

void freeList(Node* head) {
    while (head != NULL) {
        Node* tmp = head;
        head = head->next;
        free(tmp);
    }
}

void getStats(Node* head, int* sum, int* seriesCount) {
    *sum = 0;
    *seriesCount = 0;
    if (head == NULL) return;
    *seriesCount = 1;
    *sum += head->data;
    Node* curr = head;
    while (curr->next != NULL) {
        if (curr->next->data < curr->data) {
            (*seriesCount)++;
        }
        curr = curr->next;
        *sum += curr->data;
    }
}

Node* digitalSort(Node* stackHead, int bytes) {
    int passes = bytes;
    Node* currentStack = stackHead;

    for (int pass = 0; pass < passes; pass++) {
        Queue buckets[256];
        for (int i = 0; i < 256; i++) {
            buckets[i].head = NULL;
            buckets[i].tail = NULL;
        }

        Node* curr = currentStack;
        while (curr != NULL) {
            Node* nextNode = curr->next;
            unsigned char byteVal = (curr->data >> (pass * 8)) & 0xFF;
            enqueue(&buckets[byteVal], curr);
            curr = nextNode;
        }

        Node* newStack = NULL;
        for (int i = 255; i >= 0; i--) {
            Node* qCurr = buckets[i].head;
            while (qCurr != NULL) {
                Node* nextQ = qCurr->next;
                qCurr->next = newStack;
                newStack = qCurr;
                qCurr = nextQ;
            }
        }
        currentStack = newStack;
    }
    return currentStack;
}

Node* generateList(int n, int type) {
    Node* stack = NULL;
    if (type == 1) {
        for (int i = 1; i <= n; i++) {
            pushStack(&stack, i);
        }
    } else if (type == 2) {
        for (int i = 0; i < n; i++) {
            pushStack(&stack, rand() % 65000);
        }
    } else {
        for (int i = n; i >= 1; i--) {
            pushStack(&stack, i);
        }
    }
    return stack;
}

int main() {
    srand(time(NULL));

    int n_demo = 25;
    Node* demo_list = generateList(n_demo, 2);

    printf("--- ИСХОДНЫЙ СПИСОК (n = %d) ---\n", n_demo);
    Node* tmp = demo_list;
    while (tmp) { printf("%d ", tmp->data); tmp = tmp->next; }
    printf("\n");

    int sumOrig, seriesOrig;
    getStats(demo_list, &sumOrig, &seriesOrig);
    printf("Контрольная сумма: %d, Кол-во серий: %d\n\n", sumOrig, seriesOrig);

    Mf = 0;
    demo_list = digitalSort(demo_list, 4);

    printf("--- ОТСОРТИРОВАННЫЙ СПИСОК (4 байта) ---\n");
    tmp = demo_list;
    while (tmp) { printf("%d ", tmp->data); tmp = tmp->next; }
    printf("\n");

    int sumSorted, seriesSorted;
    getStats(demo_list, &sumSorted, &seriesSorted);
    printf("Контрольная сумма после сортировки: %d, Кол-во серий: %d\n\n", sumSorted, seriesSorted);
    freeList(demo_list);

    int sizes[] = {100, 200, 300, 400, 500};

    printf("Трудоемкость цифровой сортировки DigitalSort (2 байта)\n");
    printf("-------------------------------------------------------------\n");
    printf("|  N  |  теоретич. |                                      |\n");
    printf("|     |             |   Убыв.   |   Случ.   |   Возр.     |\n");
    printf("-------------------------------------------------------------\n");

    for (int s = 0; s < 5; s++) {
        int n = sizes[s];
        long long theory = 2LL * n;

        Mf = 0;
        Node* l1 = generateList(n, 1);
        l1 = digitalSort(l1, 2);
        long long m_ubyv = Mf;
        freeList(l1);

        Mf = 0;
        Node* l2 = generateList(n, 2);
        l2 = digitalSort(l2, 2);
        long long m_sluch = Mf;
        freeList(l2);

        Mf = 0;
        Node* l3 = generateList(n, 3);
        l3 = digitalSort(l3, 2);
        long long m_vozr = Mf;
        freeList(l3);

        printf("| %3d | %11lld | %9lld | %9lld | %9lld |\n", 
               n, theory, m_ubyv, m_sluch, m_vozr);
    }
    printf("-------------------------------------------------------------\n\n");

    printf("Трудоемкость цифровой сортировки DigitalSort (4 байта)\n");
    printf("-------------------------------------------------------------\n");
    printf("|  N  |  теоретич. |                                      |\n");
    printf("|     |             |   Убыв.   |   Случ.   |   Возр.     |\n");
    printf("-------------------------------------------------------------\n");

    for (int s = 0; s < 5; s++) {
        int n = sizes[s];
        long long theory = 4LL * n;

        Mf = 0;
        Node* l1 = generateList(n, 1);
        l1 = digitalSort(l1, 4);
        long long m_ubyv = Mf;
        freeList(l1);

        Mf = 0;
        Node* l2 = generateList(n, 2);
        l2 = digitalSort(l2, 4);
        long long m_sluch = Mf;
        freeList(l2);

        Mf = 0;
        Node* l3 = generateList(n, 3);
        l3 = digitalSort(l3, 4);
        long long m_vozr = Mf;
        freeList(l3);

        printf("| %3d | %11lld | %9lld | %9lld | %9lld |\n", 
               n, theory, m_ubyv, m_sluch, m_vozr);
    }
    printf("-------------------------------------------------------------\n");

    return 0;
}
