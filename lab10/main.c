#include <stdio.h>
#include <stdlib.h>
#include <time.h>


long long C_f = 0; 
long long M_f = 0; 


void quickSort(int *A, int L, int R) {
    int i = L;
    int j = R;
    int x = A[L]; 

    while (i <= j) { 
        
        while (A[i] < x) { 
            C_f++; 
            i++; 
        }
        C_f++; 

        
        while (A[j] > x) { 
            C_f++; 
            j--; 
        }
        C_f++; 

        C_f++; 
        if (i <= j) {
            
            int temp = A[i];
            A[i] = A[j];
            A[j] = temp;
            M_f += 3; 

            
            i++;
            j--;
        }
    } 

    
    if (L < j) quickSort(A, L, j);
    
    
    if (i < R) quickSort(A, i, R);
}


long long getCheckSum(int *A, int n) {
    long long sum = 0;
    for (int i = 0; i < n; i++) sum += A[i];
    return sum;
}


int getSeriesCount(int *A, int n) {
    if (n <= 0) return 0;
    int series = 1;
    for (int i = 1; i < n; i++) {
        if (A[i] < A[i - 1]) {
            series++;
        }
    }
    return series;
}


void fillArray(int *A, int n, int type) {
    if (type == 1) { 
        for (int i = 0; i < n; i++) A[i] = n - i;
    } else if (type == 2) { 
        for (int i = 0; i < n; i++) A[i] = i + 1;
    } else { 
        for (int i = 0; i < n; i++) A[i] = rand() % 10000;
    }
}

int main() {
    srand(time(NULL));
    int sizes[] = {100, 200, 300, 400, 500};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);

    
    long long res_decreas[5];
    long long res_increas[5];
    long long res_random[5];

    
    for (int i = 0; i < num_sizes; i++) {
        int n = sizes[i];
        int *A = (int*)malloc(n * sizeof(int));

        
        fillArray(A, n, 1);
        C_f = 0; M_f = 0;
        quickSort(A, 0, n - 1);
        res_decreas[i] = C_f + M_f;

        
        fillArray(A, n, 2);
        C_f = 0; M_f = 0;
        quickSort(A, 0, n - 1);
        res_increas[i] = C_f + M_f;

        
        fillArray(A, n, 3);
        C_f = 0; M_f = 0;
        quickSort(A, 0, n - 1);
        res_random[i] = C_f + M_f;

        free(A);
    }

    
    // printf("Трудоемкость метода Хоара (Опорный: первый элемент)\n");
    printf("---------------------------------------------\n");
    printf("|   N   |        QuickSort (Mf + Cf)        |\n");
    printf("|       |   Убыв.   |   Возр.   |   Случ.   |\n");
    printf("---------------------------------------------\n");
    for (int i = 0; i < num_sizes; i++) {
        printf("|  %3d  |  %7lld  |  %7lld  |  %7lld  |\n", 
               sizes[i], res_decreas[i], res_increas[i], res_random[i]);
    }
    printf("---------------------------------------------\n");

    return 0;
}
