#include <stdio.h>
#include <stdlib.h>
#include <math.h>

long long Cf, Mf;

void sift(int* a, int left, int right) {
    int i = left;
    int j = 2 * i + 1;
    int x = a[i];
    Mf++; 

    while (j <= right) {
        if (j < right) {
            Cf++;
            if (a[j + 1] > a[j]) j++;
        }
        Cf++;
        if (x >= a[j]) break;
        
        a[i] = a[j];
        Mf++;
        i = j;
        j = 2 * i + 1;
    }
    a[i] = x;
    Mf++;
}

void buildHeap(int* a, int n) {
    int i;
    for (i = n / 2 - 1; i >= 0; i--) {
        sift(a, i, n - 1);
    }
}

void heapSort(int* a, int n) {
    int i, temp;
    buildHeap(a, n);
    for (i = n - 1; i > 0; i--) {
        temp = a[0];
        a[0] = a[i];
        a[i] = temp;
        Mf += 3;
        sift(a, 0, i - 1);
    }
}

void fillArray(int* a, int n, int type) {
    int i;
    for (i = 0; i < n; i++) {
        if (type == 1) a[i] = n - i;
        else if (type == 2) a[i] = rand() % 1000;
        else a[i] = i;
    }
}

int main() {
    int sizes[] = {100, 200, 300, 400, 500};
    int a[500];
    int i, type;
    long long res[3];

    printf("1. Трудоемкость построения пирамиды (BuildHeap)\n");
    printf("N\tТеоретич.\tУбыв.\tСлуч.\tВозр.\n");
    printf("--------------------------------------------------\n");
    for (i = 0; i < 5; i++) {
        int n = sizes[i];
        double logN = log((double)n) / log(2.0);
        long theory_build = (long)(2.5 * n + n * logN / 4.0);

        for (type = 1; type <= 3; type++) {
            Cf = 0; Mf = 0;
            fillArray(a, n, type);
            buildHeap(a, n);
            res[type - 1] = Cf + Mf;
        }
        printf("%d\t%ld\t\t%lld\t%lld\t%lld\n", n, theory_build, res[0], res[1], res[2]);
    }

    printf("\n2. Трудоемкость полной сортировки (HeapSort)\n");
    printf("N\tТеоретич.\tУбыв.\tСлуч.\tВозр.\n");
    printf("--------------------------------------------------\n");
    for (i = 0; i < 5; i++) {
        int n = sizes[i];
        double logN = log((double)n) / log(2.0);
        long theory_full = (long)(4.1 * n * logN);

        for (type = 1; type <= 3; type++) {
            Cf = 0; Mf = 0;
            fillArray(a, n, type);
            heapSort(a, n);
            res[type - 1] = Cf + Mf;
        }
        printf("%d\t%ld\t\t%lld\t%lld\t%lld\n", n, theory_full, res[0], res[1], res[2]);
    }

    return 0;
}