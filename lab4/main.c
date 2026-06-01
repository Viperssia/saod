#include <stdio.h>
#include <time.h>
#include <stdlib.h>

int N = 100;


int mc = 0;
void FillInc(int *A, int n) {
	for (int i = 0; i < n; i++) {
		A[i] = i;
	}
}

void FillDec(int *A, int n) {
	for (int i = 0; i < n; i++) {
		A[i] = n-i-1;
	}
}

void FillRand(int *A, int n) {
	srand(time(NULL));

	for (int i = 0; i < n; i++) {
		A[i] = rand() % 1000000;
	}
}

void CheckSum(int *A, int n) {
	long long sum = 0;
	for (int i = 0; i < n; i++) {
		sum += A[i];
	}
	printf("sum: %lld\n", sum);
}

void PrintMas(int *A, int n) {
	for (int i = 0; i < n; i++) {
		printf("%d ", A[i]);
	}
	printf("\n");
}

void RunNumber(int *A, int n) {
	int counter = 1;
	for (int i = 0; i < n - 1; i++) {
		if (A[i] > A[i + 1]) {
			counter++;
		}
	}
	printf("RunNumber: %d\n", counter);\
}

void SelectSort(int *A, int n, int *mc) {
	int M = 0;
	int C = 0;
	for (int i = 0; i < n - 1; i++) {
		
		int k = i;
		for (int j = i + 1; j < n; j++) {
			C++;
			if (A[j] < A[k]) {
				
				k = j;
			}
		}
		
		
		
		M += 1;
		int temp = A[i];
		A[i] = A[k];
		A[k] = temp;
	}
	*mc = M + C;
}

void EditedSelectSort(int *A, int n, int *mc) {
	int M = 0;
	int C = 0;
	for (int i = 0; i < n - 2; i++) {
		
		int k = i;
		for (int j = i + 1; j < n -1; j++) {
			C++;
			if (A[j] < A[k]) {
				
				k = j;
			}
		}
		if (k == i) {
			continue;
		}
		M += 3;
		int temp = A[i];
		A[i] = A[k];
		A[k] = temp;
	}
	*mc = M + C;
}

void BubleSort(int *A, int n, int *mc) {
	int M = 0;
	int C = 0;
	for (int i = 0; i < n-1; i++) {
		for (int j = n - 1; j > i; j--) {
			C++;
			if (A[j] < A[j -1]) {
				M+=3;
				int temp = A[j];
				A[j] = A[j-1];
				A[j-1] = temp;
			}
		}
	}
	
	*mc = M + C;
}

void ShakerSort(int* A, int n, int *mc) {
	int L = 0;
	int R = n-1;
	int k = n-1;
	int M = 0;
	int C = 0;
	do
	{
		
		for (int j = R; j > L; j--) {
			C++;
			if (A[j] < A[j-1]) {
				M+=3;
				int temp = A[j];
				A[j] = A[j-1];
				A[j-1] = temp;
				k = j;
			}
		}
		L = k;
		for (int j = L; j < R; j++) {
			C++;
			if (A[j] > A[j+1]) {
				M+=3;
				int temp = A[j];
				A[j] = A[j+1];
				A[j+1] = temp;
				k = j;
			}
		}
		R = k;
	} while (L < R);
	
	
	*mc = M + C;
}

void InsertSort(int *A, int n, int *mc) {
    int M = 0;  
    int C = 0;  
    int t = 0;
    int j = 0;
    
    for (int i = 1; i < n; i++) {
        t = A[i];      
        M++;
        
        j = i - 1;
        
        
        while (j >= 0) {
            C++;  
            
            if (t < A[j]) {
                A[j + 1] = A[j];  
                M++;
                j--;
            } else {
                break;  
            }
        }
        
    	A[j + 1] = t;  
    	M++;
	}
	*mc = M + C;
}

void copyArrayManual(int *src, int *dest, int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = src[i];
    }
}

int main() {

	int *A = malloc(sizeof(int) * N);
	int *B = malloc(sizeof(int) * N);

	FillRand(A, N);
	PrintMas(A, N);
	RunNumber(A, N);
	CheckSum(A, N);
	
	InsertSort(A, N, &mc);
	
	PrintMas(A, N);
	RunNumber(A, N);
	CheckSum(A, N);
	
	printf("|   N   | M+C теоретич. |         Мфакт+Сфакт    |\n");
	printf("|       |               | Убыв. | Случ. |Возраст |\n");
	printf("|  100  |    10098      |");

	
	FillDec(A, N);
	InsertSort(A, N, &mc);
	printf("%-6d |", mc);

	FillRand(A, N);
	InsertSort(A, N, &mc);
	printf("%-6d |", mc);

	FillInc(A, N);
	InsertSort(A, N, &mc);
	printf("%-7d |", mc);
	

	printf("\n|  200  |    40198      |");

	N = 200;
	A = realloc(A, sizeof(int) * N);
	FillDec(A, N);
	InsertSort(A, N, &mc);
	printf("%-6d |", mc);

	FillRand(A, N);
	InsertSort(A, N, &mc);
	printf("%-6d |", mc);

	FillInc(A, N);
	InsertSort(A, N, &mc);
	printf("%-7d |", mc);

	printf("\n|  300  |    90298      |");

	N = 300;
	A = realloc(A, sizeof(int) * N);
	FillDec(A, N);
	InsertSort(A, N, &mc);
	printf("%-6d |", mc);

	FillRand(A, N);
	InsertSort(A, N, &mc);
	printf("%-6d |", mc);

	FillInc(A, N);
	InsertSort(A, N, &mc);
	printf("%-7d |", mc);
	
	printf("\n|  400  |    160398     |");

	N = 400;
	A = realloc(A, sizeof(int) * N);
	FillDec(A, N);
	InsertSort(A, N, &mc);
	printf("%-6d |", mc);

	FillRand(A, N);
	InsertSort(A, N, &mc);
	printf("%-6d |", mc);

	FillInc(A, N);
	InsertSort(A, N, &mc);
	printf("%-7d |", mc);
	
	printf("\n|  500  |    250498     |");

	N = 500;
	A = realloc(A, sizeof(int) * N);
	FillDec(A, N);
	InsertSort(A, N, &mc);
	printf("%-6d |", mc);

	FillRand(A, N);
	InsertSort(A, N, &mc);
	printf("%-6d |", mc);

	FillInc(A, N);
	InsertSort(A, N, &mc);
	printf("%-7d |\n\n", mc);

	printf("|   N   |             Мфакт+Сфакт           |\n");
	printf("|       | Select | Buble  | Shaker | Insert |\n");

	N = 100;
	A = realloc(A, sizeof(int) * N);
	FillRand(A, N);
	B = realloc(B, sizeof(int) * N);
	copyArrayManual(A, B, N);

	SelectSort(A, N, &mc);
	printf("| 100   | %-6d |", mc);
	copyArrayManual(B, A, N);
	BubleSort(A, N, &mc);
	printf(" %-6d |", mc);
	copyArrayManual(B, A, N);
	ShakerSort(A, N, &mc);
	printf(" %-6d |", mc);
	copyArrayManual(B, A, N);
	InsertSort(A, N, &mc);
	printf(" %-6d |\n", mc);
	
	N = 200;
	A = realloc(A, sizeof(int) * N);
	FillRand(A, N);
	B = realloc(B, sizeof(int) * N);
	copyArrayManual(A, B, N);

	SelectSort(A, N, &mc);
	printf("| 200   | %-6d |", mc);
	copyArrayManual(B, A, N);
	BubleSort(A, N, &mc);
	printf(" %-6d |", mc);
	copyArrayManual(B, A, N);
	ShakerSort(A, N, &mc);
	printf(" %-6d |", mc);
	copyArrayManual(B, A, N);
	InsertSort(A, N, &mc);
	printf(" %-6d |\n", mc);

	N = 300;
	A = realloc(A, sizeof(int) * N);
	FillRand(A, N);
	B = realloc(B, sizeof(int) * N);
	copyArrayManual(A, B, N);

	SelectSort(A, N, &mc);
	printf("| 300   | %-6d |", mc);
	copyArrayManual(B, A, N);
	BubleSort(A, N, &mc);
	printf(" %-6d |", mc);
	copyArrayManual(B, A, N);
	ShakerSort(A, N, &mc);
	printf(" %-6d |", mc);
	copyArrayManual(B, A, N);
	InsertSort(A, N, &mc);
	printf(" %-6d |\n", mc);

	N = 400;
	A = realloc(A, sizeof(int) * N);
	FillRand(A, N);
	B = realloc(B, sizeof(int) * N);
	copyArrayManual(A, B, N);

	SelectSort(A, N, &mc);
	printf("| 400   | %-6d |", mc);
	copyArrayManual(B, A, N);
	BubleSort(A, N, &mc);
	printf(" %-6d |", mc);
	copyArrayManual(B, A, N);
	ShakerSort(A, N, &mc);
	printf(" %-6d |", mc);
	copyArrayManual(B, A, N);
	InsertSort(A, N, &mc);
	printf(" %-6d |\n", mc);

	N = 500;
	A = realloc(A, sizeof(int) * N);
	FillRand(A, N);
	B = realloc(B, sizeof(int) * N);
	copyArrayManual(A, B, N);

	SelectSort(A, N, &mc);
	printf("| 500   | %-6d |", mc);
	copyArrayManual(B, A, N);
	BubleSort(A, N, &mc);
	printf(" %-6d |", mc);
	copyArrayManual(B, A, N);
	ShakerSort(A, N, &mc);
	printf(" %-6d |", mc);
	copyArrayManual(B, A, N);
	InsertSort(A, N, &mc);
	printf(" %-6d |\n", mc);

	free(A);
	return 0;
}