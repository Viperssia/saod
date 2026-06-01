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
		// M++;
		int k = i;
		for (int j = i + 1; j < n; j++) {
			C++;
			if (A[j] < A[k]) {
				
				k = j;
			}
		}
		// if (k == i) {
		// 	continue;
		// }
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
		// M++;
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
	int swap = 0;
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
	// printf("C: %d\n", C);
	// printf("M: %d\n", M);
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
	FillDec(A, N);
	CheckSum(A, N);
	ShakerSort(A, N, &mc);
	CheckSum(A, N);
	RunNumber(A, N);
	
	printf("|   N   |     М+С пузырьковой    |     М+С шейкерной      |\n");
	printf("|       | Убыв. | Случ. |Возраст | Убыв. | Случ. |Возраст |\n");
	printf("|  100  |");

	
	FillDec(A, N);
	BubleSort(A, N, &mc);
	printf("%-6d |", mc);
// ------------------------------
	FillRand(A, N);
	copyArrayManual(A, B, N);
	BubleSort(A, N, &mc);
	printf("%-6d |", mc);
// ---------------------------------
	FillInc(A, N);
	BubleSort(A, N, &mc);
	printf("%-7d |", mc);
// ---------------------------------------
// ---------------------------------------
	FillDec(A, N);
	ShakerSort(A, N, &mc);
	printf("%-6d |", mc);
// ------------------------------
	copyArrayManual(B, A, N);
	ShakerSort(A, N, &mc);
	printf("%-6d |", mc);
// ---------------------------------
	FillInc(A, N);
	ShakerSort(A, N, &mc);
	printf("%-7d |", mc);
	// free(A);

	printf("\n|  200  |");

	N = 200;
	A = realloc(A, sizeof(int) * N);
	B = realloc(B, sizeof(int) * N);
	FillDec(A, N);
	BubleSort(A, N, &mc);
	printf("%-6d |", mc);
// ------------------------------
	FillRand(A, N);
	BubleSort(A, N, &mc);
	printf("%-6d |", mc);
// ---------------------------------
	FillInc(A, N);
	BubleSort(A, N, &mc);
	printf("%-7d |", mc);
// ---------------------------------------
// ---------------------------------------
	FillDec(A, N);
	ShakerSort(A, N, &mc);
	printf("%-6d |", mc);
// ------------------------------
	copyArrayManual(B, A, N);
	ShakerSort(A, N, &mc);
	printf("%-6d |", mc);
// ---------------------------------
	FillInc(A, N);
	ShakerSort(A, N, &mc);
	printf("%-7d |", mc);
	printf("\n|  300  |");

	N = 300;
	A = realloc(A, sizeof(int) * N);
	B = realloc(B, sizeof(int) * N);
	FillDec(A, N);
	BubleSort(A, N, &mc);
	printf("%-6d |", mc);
// ------------------------------
	FillRand(A, N);
	BubleSort(A, N, &mc);
	printf("%-6d |", mc);
// ---------------------------------
	FillInc(A, N);
	BubleSort(A, N, &mc);
	printf("%-7d |", mc);
// ---------------------------------------
// ---------------------------------------
	FillDec(A, N);
	ShakerSort(A, N, &mc);
	printf("%-6d |", mc);
// ------------------------------
	copyArrayManual(B, A, N);
	ShakerSort(A, N, &mc);
	printf("%-6d |", mc);
// ---------------------------------
	FillInc(A, N);
	ShakerSort(A, N, &mc);
	printf("%-7d |", mc);
	printf("\n|  400  |");

	N = 400;
	A = realloc(A, sizeof(int) * N);
	B = realloc(B, sizeof(int) * N);
	FillDec(A, N);
	BubleSort(A, N, &mc);
	printf("%-6d |", mc);
// ------------------------------
	FillRand(A, N);
	BubleSort(A, N, &mc);
	printf("%-6d |", mc);
// ---------------------------------
	FillInc(A, N);
	BubleSort(A, N, &mc);
	printf("%-7d |", mc);
// ---------------------------------------
// ---------------------------------------
	FillDec(A, N);
	ShakerSort(A, N, &mc);
	printf("%-6d |", mc);
// ------------------------------
	copyArrayManual(B, A, N);
	ShakerSort(A, N, &mc);
	printf("%-6d |", mc);
// ---------------------------------
	FillInc(A, N);
	ShakerSort(A, N, &mc);
	printf("%-7d |", mc);

	printf("\n|  500  |");

	N = 500;
	A = realloc(A, sizeof(int) * N);
	B = realloc(B, sizeof(int) * N);
	FillDec(A, N);
	BubleSort(A, N, &mc);
	printf("%-6d |", mc);
// ------------------------------
	FillRand(A, N);
	BubleSort(A, N, &mc);
	printf("%-6d |", mc);
// ---------------------------------
	FillInc(A, N);
	BubleSort(A, N, &mc);
	printf("%-7d |", mc);
// ---------------------------------------
// ---------------------------------------
	FillDec(A, N);
	ShakerSort(A, N, &mc);
	printf("%-6d |", mc);
// ------------------------------
	copyArrayManual(B, A, N);
	ShakerSort(A, N, &mc);
	printf("%-6d |", mc);
// ---------------------------------
	FillInc(A, N);
	ShakerSort(A, N, &mc);
	printf("%-7d |\n", mc);
	free(A);
	free(B);
	return 0;
}