#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define N 5

int A[N];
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
		M += 3;
		int temp = A[i];
		A[i] = A[k];
		A[k] = temp;
	}
	*mc = M + C;
}

void EditedSelectSort(int *A, int n, int *mc) {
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

int main() {


	FillRand(A, N);
	PrintMas(A, N);
	RunNumber(A, N);
	CheckSum(A, N);

	SelectSort(A, N, &mc);
	
	PrintMas(A, N);
	RunNumber(A, N);
	CheckSum(A, N);
	
	printf("|   N   | M+C теоретич. | Исходный Мфакт+Сфакт   | Улучшенный Мфакт+Сфакт |\n");
	printf("|       |               | Убыв. | Случ. |Возраст | Убыв. | Случ. |Возраст |\n");
	printf("|   10  |      72       |");

	
	FillDec(A, 10);
	SelectSort(A, 10, &mc);
	printf("%-6d |", mc);
// ------------------------------
	FillRand(A, 10);
	SelectSort(A, 10, &mc);
	printf("%-6d |", mc);
// ---------------------------------
	FillInc(A, 10);
	SelectSort(A, 10, &mc);
	printf("%-7d |", mc);
// ----------------------------------
	FillDec(A, 10);
	EditedSelectSort(A, 10, &mc);
	printf("%-6d |", mc);
// ------------------------------
	FillRand(A, 10);
	EditedSelectSort(A, 10, &mc);
	printf("%-6d |", mc);
// ---------------------------------
	FillInc(A, 10);
	EditedSelectSort(A, 10, &mc);
	printf("%-7d |", mc);

	printf("\n|   100 |     5247      |");
	int B[100];
	FillDec(B, 100);
	SelectSort(B, 100, &mc);
	printf("%-6d |", mc);
// ------------------------------
	FillRand(B, 100);
	SelectSort(B, 100, &mc);
	printf("%-6d |", mc);
// ---------------------------------
	FillInc(B, 100);
	SelectSort(B, 100, &mc);
	printf("%-7d |", mc);
// ---------------------------------
	FillDec(B, 100);
	EditedSelectSort(B, 100, &mc);
	printf("%-6d |", mc);
// ------------------------------
	FillRand(B, 100);
	EditedSelectSort(B, 100, &mc);
	printf("%-6d |", mc);
// ---------------------------------
	FillInc(B, 100);
	EditedSelectSort(B, 100, &mc);
	printf("%-7d |\n", mc);
	return 0;
}