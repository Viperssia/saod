#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Структура для подсчета операций
typedef struct {
    int comparisons;
    int swaps;
} Stats;

// Пузырьковая сортировка с подсчетом сравнений и пересылок
void bubbleSort(int *arr, int n, Stats *stats) {
    stats->comparisons = 0;
    stats->swaps = 0;

    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            stats->comparisons++;
            if (arr[j] > arr[j + 1]) {
                // Меняем местами
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                stats->swaps++;
                swapped = 1;
            }
        }
        if (!swapped) break; // Массив уже отсортирован
    }
}

// Шейкерная сортировка с подсчетом сравнений и пересылок
void shakerSort(int *arr, int n, Stats *stats) {
    stats->comparisons = 0;
    stats->swaps = 0;

    int start = 0;
    int end = n - 1;
    int swapped = 1;

    while (swapped) {
        swapped = 0;

        // проход слева направо
        for (int i = start; i < end; i++) {
            stats->comparisons++;
            if (arr[i] > arr[i + 1]) {
                int temp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = temp;
                stats->swaps++;
                swapped = 1;
            }
        }

        if (!swapped) break;

        end--;

        // проход справа налево
        for (int i = end; i > start; i--) {
            stats->comparisons++;
            if (arr[i - 1] > arr[i]) {
                int temp = arr[i];
                arr[i] = arr[i - 1];
                arr[i - 1] = temp;
                stats->swaps++;
                swapped = 1;
            }
        }

        start++;
    }
}

int main() {
    const int N = 100; // Можно изменить размер массива
    int array[N], arrCopy[N];

    srand(time(NULL));

    // Заполняем массив случайными числами
    printf("Исходный массив:\n");
    for (int i = 0; i < N; i++) {
        array[i] = rand() % 100;
        printf("%d ", array[i]);
        arrCopy[i] = array[i]; // копируем для разных сортировок
    }
    printf("\n\n");

    Stats stats_bubble, stats_shaker;

    // Пузырьковая сортировка
    bubbleSort(arrCopy, N, &stats_bubble);
    printf("Пузырьковая сортировка:\n");
    printf("Отсортированный массив:\n");
    for (int i = 0; i < N; i++) printf("%d ", arrCopy[i]);
    printf("\nСравнений: %d\nПересылок: %d\n\n", stats_bubble.comparisons, stats_bubble.swaps);

    // Восстановим массив для второй сортировки
    for (int i = 0; i < N; i++) arrCopy[i] = array[i];

    // Шейкерная сортировка
    shakerSort(arrCopy, N, &stats_shaker);
    printf("Шейкерная сортировка:\n");
    printf("Отсортированный массив:\n");
    for (int i = 0; i < N; i++) printf("%d ", arrCopy[i]);
    printf("\nСравнений: %d\nПересылок: %d\n", stats_shaker.comparisons, stats_shaker.swaps);

    return 0;
}