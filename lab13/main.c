#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Структура узла списка
typedef struct Node {
    int data;
    struct Node *next;
} Node;

// Структура очереди для карманов
typedef struct Queue {
    Node *head;
    Node *tail;
} Queue;

// Глобальный счетчик фактических перемещений
long long M_f = 0; 

// Извлечение j-го байта (разряда) из числа
int getDigit(int value, int j) {
    return (value >> ((j - 1) * 8)) & 0xFF;
}

// === ПОДПРОГРАММА ЦИФРОВОЙ СОРТИРОВКИ (СТРОГО ПО ВАШЕЙ СХЕМЕ) ===
void digitalSort(Node **S, int L) {
    Queue Q[256];

    for (int j = L; j >= 1; j--) {
        for (int i = 0; i <= 255; i++) {
            Q[i].head = NULL;
            Q[i].tail = (Node*)&Q[i].head; 
        }

        Node *p = *S;
        while (p != NULL) {
            int d = getDigit(p->data, j);
            Q[d].tail->next = p;
            Q[d].tail = p;
            p = p->next;
            M_f++; // Фиксируем перемещение в очередь-карман
        }

        Node *head_placeholder = NULL;
        p = (Node*)&head_placeholder;
        
        for (int i = 0; i <= 255; i++) {
            if (Q[i].tail != (Node*)&Q[i].head) {
                p->next = Q[i].head;
                p = Q[i].tail;
            }
        }
        p->next = NULL;
        *S = head_placeholder;
    }
}

// === ФУНКЦИИ КОНТРОЛЯ И ПРОВЕРКИ ===
long long getCheckSum(Node *head) {
    long long sum = 0;
    while (head != NULL) { sum += head->data; head = head->next; }
    return sum;
}

int getSeriesCount(Node *head) {
    if (head == NULL) return 0;
    int series = 1;
    while (head->next != NULL) {
        if (head->next->data < head->data) series++;
        head = head->next;
    }
    return series;
}

void enqueue_init(Node **head, Node **tail, int value) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = NULL;
    if (*tail == NULL) { *head = newNode; *tail = newNode; }
    else { (*tail)->next = newNode; *tail = newNode; }
}

Node* createList(int n, int type, int max_val) {
    Node *head = NULL, *tail = NULL;
    if (type == 1) { for (int i = 0; i < n; i++) enqueue_init(&head, &tail, n - i); }
    else if (type == 2) { for (int i = 0; i < n; i++) enqueue_init(&head, &tail, i + 1); }
    else { for (int i = 0; i < n; i++) enqueue_init(&head, &tail, rand() % max_val); }
    return head;
}

void freeList(Node *head) {
    while (head != NULL) { Node *t = head; head = head->next; free(t); }
}

// === ПЕЧАТЬ ТАБЛИЦЫ ТРУДОЕМКОСТИ ===
void runExperiment(int L, int max_val, const char* title) {
    int sizes[] = {100, 200, 300, 400, 500};
    int num_sizes = 5;

    printf("\n--- %s ---\n", title);
    printf("-----------------------------------------------------------------\n");
    printf("|  N  |   M   |               Мфакт (Фактическое)                |\n");
    printf("|     | теор. |       Убыв.       |   Случ.    |     Возр.      |\n");
    printf("-----------------------------------------------------------------\n");

    for (int i = 0; i < num_sizes; i++) {
        int n = sizes[i];
        long long m_teor = (long long)L * n;
        long long r_dec, r_rand, r_inc;
        Node *list;

        list = createList(n, 1, max_val); M_f = 0; digitalSort(&list, L); r_dec = M_f; freeList(list);
        list = createList(n, 3, max_val); M_f = 0; digitalSort(&list, L); r_rand = M_f; freeList(list);
        list = createList(n, 2, max_val); M_f = 0; digitalSort(&list, L); r_inc = M_f; freeList(list);

        printf("| %3d | %5lld | %17lld | %10lld | %14lld |\n", 
               n, m_teor, r_dec, r_rand, r_inc);
    }
    printf("-----------------------------------------------------------------\n");
}

int main() {
    srand(time(NULL));

    // Проверка корректности (Пункт 2)
    printf("=== ПРОВЕРКА КОРРЕКТНОСТИ (N=20, L=2, Случайный) ===\n");
    Node *test = createList(20, 3, 1000);
    long long cs_before = getCheckSum(test);
    int ser_before = getSeriesCount(test);

    digitalSort(&test, 2);

    long long cs_after = getCheckSum(test);
    int ser_after = getSeriesCount(test);

    printf("Контрольная сумма: До = %lld, После = %lld (%s)\n", 
           cs_before, cs_after, (cs_before == cs_after) ? "СОВПАДАЕТ" : "ОШИБКА");
    printf("Количество серий: До = %d, После = %d (%s)\n", 
           ser_before, ser_after, (ser_after == 1) ? "УСПЕХ (1 серия)" : "ОШИБКА");
    freeList(test);

    // Задание 3 и 4: Тесты для 2-байтовых и 4-байтовых чисел
    runExperiment(2, 65535, "ДВУХБАЙТОВЫЕ ЧИСЛА (L=2)");
    runExperiment(4, 2000000000, "ЧЕТЫРЕХБАЙТОВЫЕ ЧИСЛА (L=4)");

    return 0;
}
