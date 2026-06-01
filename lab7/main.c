#include <stdio.h>
#include <string.h>


typedef struct {
    char lastname[30];
    char firstname[30];
    char phone[15];
    int age;
} Contact;



int Func(Contact a, Contact b, int reverse) {
    
    int res = strcmp(a.lastname, b.lastname);
    
    
    if (res == 0) {
        res = strcmp(a.firstname, b.firstname);
    }

    
    return reverse ? -res : res;
}


void insertionSort(Contact arr[], int n, int reverse) {
    for (int i = 1; i < n; i++) {
        Contact key = arr[i];
        int j = i - 1;

        
        while (j >= 0 && Func(arr[j], key, reverse) > 0) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

void ShakerSort(Contact A[], int n, int rev) {
	int L = 0;
	int R = n-1;
	int k = n-1;
	int M = 0;
	int C = 0;
	do
	{
		
		for (int j = R; j > L; j--) {
			C++;
			if (Func(A[j], A[j - 1], -rev)) {
				M+=3;
				Contact temp = A[j];
				A[j] = A[j-1];
				A[j-1] = temp;
				k = j;
			}
		}
		L = k;
		for (int j = L; j < R; j++) {
			C++;
			if (Func(A[j], A[j + 1], rev)) {
				M+=3;
				Contact temp = A[j];
				A[j] = A[j+1];
				A[j+1] = temp;
				k = j;
			}
		}
		R = k;
	} while (L < R);
	
	
	// *mc = M + C;
}


void printDirectory(Contact arr[], int n) {
    printf("%-15s | %-15s | %-15s | %-5s\n", "Фамилия", "Имя", "Телефон", "Возраст");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-15s | %-15s | %-15s | %-5d\n", 
               arr[i].lastname, arr[i].firstname, arr[i].phone, arr[i].age);
    }
    printf("\n");
}

int main() {
    
    Contact directory[] = {
        {"Иванов", "Петр", "89001112233", 30},
        {"Петров", "Алексей", "89004445566", 25},
        {"Иванов", "Александр", "89007778899", 22},
        {"Сидоров", "Дмитрий", "89000000000", 40},
        {"Антонов", "Борис", "89112223344", 19}
    };
    int n = sizeof(directory) / sizeof(directory[0]);

    printf("--- Исходный справочник ---\n");
    printDirectory(directory, n);

    
    printf("--- Отсортировано по Фамилии и Имени (возрастание) ---\n");
    ShakerSort(directory, n, 0);
    printDirectory(directory, n);

    
    printf("--- Отсортировано по Фамилии и Имени (убывание) ---\n");
    ShakerSort(directory, n, 1);
    printDirectory(directory, n);

    return 0;
}
