#include <stdio.h>
#include <stdlib.h>
#include <time.h>


typedef struct Node {
    int data;
    struct Node *next;
} Node;




void push(Node **top, int value) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = *top;
    *top = newNode;
}


Node* createStackAscending(int n) {
    Node *top = NULL;
    
    for (int i = n; i >= 1; i--) {
        push(&top, i);
    }

    return top;
}


Node* createStackDescending(int n) {
    Node *top = NULL;
    
    for (int i = 1; i <= n; i++) {
        push(&top, i);
    }
    return top;
}


Node* createStackRandom(int n) {
    Node *top = NULL;
    for (int i = 0; i < n; i++) {
        push(&top, rand() % 100);
    }
    return top;
}




void enqueue(Node **head, Node **tail, int value) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = NULL;
    if (*tail == NULL) {
        *head = newNode;
        *tail = newNode;
    } else {
        (*tail)->next = newNode;
        *tail = newNode;
    }
}


Node* createQueueAscending(int n) {
    Node *head = NULL, *tail = NULL;
    for (int i = 1; i <= n; i++) {
        enqueue(&head, &tail, i);
    }
    return head;
}


Node* createQueueDescending(int n) {
    Node *head = NULL, *tail = NULL;
    for (int i = n; i >= 1; i--) {
        enqueue(&head, &tail, i);
    }
    return head;
}


Node* createQueueRandom(int n) {
    Node *head = NULL, *tail = NULL;
    for (int i = 0; i < n; i++) {
        enqueue(&head, &tail, rand() % 100);
    }
    return head;
}




void printList(Node *head) {
    Node *current = head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}


long long getCheckSum(Node *head) {
    long long sum = 0;
    Node *current = head;
    while (current != NULL) {
        sum += current->data;
        current = current->next;
    }
    return sum;
}


int getSeriesCount(Node *head) {
    if (head == NULL) return 0;
    int series = 1;
    Node *current = head;
    while (current->next != NULL) {
        
        if (current->next->data < current->data) {
            series++;
        }
        current = current->next;
    }
    return series;
}


void freeList(Node *head) {
    Node *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}


int main() {
    srand(time(NULL));
    int n = 5; 

    printf("=== РАБОТА СО СТЕКОМ ===\n");
    Node *stack1 = createStackAscending(n);
    printf("Возрастающий стек: "); printList(stack1);
    printf("Контрольная сумма: %lld\n", getCheckSum(stack1));
    printf("Количество серий:  %d\n\n", getSeriesCount(stack1));
    
    Node *stack2 = createStackDescending(n);
    printf("Убывающий стек:    "); printList(stack2);
    printf("Контрольная сумма: %lld\n", getCheckSum(stack2));
    printf("Количество серий:  %d\n\n", getSeriesCount(stack2));
    Node *stack3 = createStackRandom(n);
    printf("Случайный стек:    "); printList(stack3);
    printf("Контрольная сумма: %lld\n", getCheckSum(stack3));
    printf("Количество серий:  %d\n\n", getSeriesCount(stack3));

    printf("=== РАБОТА С ОЧЕРЕДЬЮ ===\n");
    Node *queue1 = createQueueAscending(n);
    printf("Возрастающая очер.: "); printList(queue1);
    printf("Контрольная сумма: %lld\n", getCheckSum(queue1));
    printf("Количество серий:  %d\n\n", getSeriesCount(queue1));

    Node *queue2 = createQueueDescending(n);
    printf("Убывающая очередь:  "); printList(queue2);
    printf("Контрольная сумма: %lld\n", getCheckSum(queue2));
    printf("Количество серий:  %d\n\n", getSeriesCount(queue2));


    Node *queue3 = createQueueRandom(n);
    printf("Случайная очередь:  "); printList(queue3);
    printf("Контрольная сумма: %lld\n", getCheckSum(queue3));
    printf("Количество серий:  %d\n", getSeriesCount(queue3));

    
    freeList(stack1); freeList(stack2); freeList(stack3);
    freeList(queue1); freeList(queue2); freeList(queue3);

    return 0;
}
