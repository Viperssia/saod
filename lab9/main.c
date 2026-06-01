#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <math.h>

void FillInc(int *A, int n) {
    for (int i = 0; i < n; i++) {
        A[i] = i;
    }
}

void FillDec(int *A, int n) {
    for (int i = 0; i < n; i++) {
        A[i] = n - i - 1;
    }
}

void FillRand(int *A, int n) {
    for (int i = 0; i < n; i++) {
        A[i] = rand() % 1000000;
    }
}

void build_heap(int a[], int L, int R, int *mc) {
    int x = a[L];
    (*mc)++; 
    int i = L;
    int j;

    while (1) {
        j = 2 * i + 1;
        
        if (j > R) break;
        
        if (j < R) {
            (*mc)++; 
            if (a[j + 1] < a[j]) {
                j = j + 1;
            }
        }
        
        (*mc)++; 
        if (x <= a[j]) break;
        
        a[i] = a[j];
        (*mc)++; 
        i = j;
    }
    a[i] = x;
    (*mc)++; 
}

int get_build_theory(int n) {
    int total = 0;
    // Классическая оценка построения пирамиды: O(n)
    // Точная формула для операций сравнения: 
    // C(n) = 2n - 2 * (2^h - 1) / (2^h) * h - ..., где h = floor(log2(n))
    
    int h = (int)(log2(n)); // высота пирамиды
    int nodes_on_level = 1;
    
    for (int level = h; level >= 0; level--) {
        int nodes_at_level = (level == h) ? n - (1 << h) + 1 : 1 << level;
        // Каждый узел на уровне level требует примерно 2*(h-level)+1 операций
        total += nodes_at_level * (2 * (h - level) + 2);
    }
    
    return total;
}

int heap_sort(int a[], int n) {
    int mc = 0;
    
    
    for (int L = n / 2 - 1; L >= 0; L--) {
        build_heap(a, L, n - 1, &mc);
    }
    
    
    int R = n - 1;
    while (R > 0) {
        
        int temp = a[0];
        a[0] = a[R];
        a[R] = temp;
        mc += 3; 
        R--;
        build_heap(a, 0, R, &mc);
    }
    return mc;
}

int main() {
    srand(time(NULL));
    
    printf("|    N    | M+C теор. |          M+C факт (только построение)       |\n");
    printf("|         |           |  Убыв.     | Случ.    | Возраст. |\n");
    
    for (int i = 1; i <= 5; i++) {
        int N = 100 * i;
        int *A = (int*)malloc(sizeof(int) * N);
        
        printf("| %-7d | %-9d |", N, get_build_theory(N));
        
        
        int mc = 0;
        FillDec(A, N);
        for (int L = N / 2 - 1; L >= 0; L--) {
            build_heap(A, L, N - 1, &mc);
        }
        printf(" %-10d |", mc);
        
        
        mc = 0;
        FillRand(A, N);
        for (int L = N / 2 - 1; L >= 0; L--) {
            build_heap(A, L, N - 1, &mc);
        }
        printf(" %-8d |", mc);
        
        
        mc = 0;
        FillInc(A, N);
        for (int L = N / 2 - 1; L >= 0; L--) {
            build_heap(A, L, N - 1, &mc);
        }
        printf(" %-8d |\n", mc);
        
        free(A);
    }
    
    printf("\n|    N    |          M+C факт (полная сортировка)           |\n");
    printf("|         |  Убыв.     | Случ.    | Возраст. |\n");

    for (int i = 1; i <= 5; i++) {
        int N = 100 * i;
        int *A = (int*)malloc(sizeof(int) * N);
        
        printf("| %-7d |", N);
        
        
        int mc = 0;
        FillDec(A, N);
        mc = heap_sort(A, N);
        printf(" %-10d |", mc);
        
        
        mc = 0;
        FillRand(A, N);
        mc = heap_sort(A, N);
        printf(" %-8d |", mc);
        
        
        mc = 0;
        FillInc(A, N);
        mc = heap_sort(A, N);
        printf(" %-8d |\n", mc);
        
        free(A);
    }

    return 0;
}