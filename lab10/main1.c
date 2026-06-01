#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    long long C;
    long long M;
    int max_depth;
} Stats;

void quickSortV1(int* arr, int L, int R, Stats* s, int depth) {
    if (depth > s->max_depth) s->max_depth = depth;
    int i = L, j = R;
    int x = arr[L]; 

    while (i <= j) {
        while (arr[i] < x) { s->C++; i++; }
        //s->C++;
        while (arr[j] > x) { s->C++; j--; }
        //s->C++;
        if (i <= j) {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            s->M += 3;
            i++; j--;
        }
    }
    if (L < j) quickSortV1(arr, L, j, s, depth + 1);
    if (i < R) quickSortV1(arr, i, R, s, depth + 1);
}

int* fill(int n, int mode) {
    int* a = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        if (mode == 0) a[i] = n - i;
        else if (mode == 1) a[i] = i + 1;
        else a[i] = rand() % n;
    }
    return a;
}

int main() {
    srand(time(NULL));
    int sizes[] = {100, 200, 300, 400, 500};

    printf("N     | Ubyv.      | Vozr.      | Sluch.\n");
    printf("------------------------------------------\n");
    for (int k = 0; k < 5; k++) {
        int n = sizes[k];
        Stats s[3] = {0};
        for (int m = 0; m < 3; m++) {
            int* a = fill(n, m);
            quickSortV1(a, 0, n - 1, &s[m], 1);
            free(a);
        }
        printf("%-5d | %-10lld | %-10lld | %-10lld\n", n, s[0].C + s[0].M, s[1].C + s[1].M, s[2].C + s[2].M);
    }

    return 0;
}