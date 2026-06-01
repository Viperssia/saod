#include <stdio.h>
#include <math.h>
#include <stdlib.h>

void FillMass(int *A, int n) {
	for (int i = 0; i < n; i++) {
		A[i] = i;
	}
}

int PoiskV1(int *A, int n, int key) {
	int L = 0;
	int R = n;
	int found = 0;
	int C = 0;

	while (L <= R) {
		int m = floor((L+R) / 2);
		C++;
		if (A[m] == key) {
			found = 1;
			// printf("Key: %d, Number: %d\n", A[m], m);
			return C;
		}
		C++;
		if (A[m] < key) {
			L = m + 1;
		} else {
			R = m - 1;
		}
	}
	printf("Not found\n");
	return C;
}

int PoiskV2(int *A, int n, int key) {
	int L = 0;
	int R = n;
	int found = 0;
	int C = 0;
	while (L < R) {
		int m = floor((L + R) / 2);
		C++;
		if (A[m] < key) {
			L = m + 1;
		} else {
			R = m;
		}
	}
	C++;
	if (A[R] == key) {
		found = 1;
		// printf("Key: %d, Number: %d\n", A[R], R);
	} else {
		printf("Not found\n");
	}
	return C;
}

int main(int argc, char *argv[]) {
	int key;
	if (argv[1] == NULL) {
		printf("Set number");
		return 1;
	} else {
		key = atoi(argv[1]);
	}
	int n = 100;
	int *A = malloc(sizeof(int) * n);

	FillMass(A, n);
	PoiskV1(A, n, key);
	PoiskV2(A, n, key);
	printf("    N     |      Cф 1 вер    |     Cф 2 вер      |\n");
	for (int i = 1; i < 11; i++){
		n = 100 * i;
		A = realloc(A, n * sizeof(int));
		FillMass(A, n);
		printf("%-9d | %-16d | %-16d  |\n", n, PoiskV1(A, n, key), PoiskV2(A, n, key));
	}
	
	// printf("");
	return 0;
}
