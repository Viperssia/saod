#include <stdio.h>
#include <string.h>


typedef struct {
    char name[50];
    char phone[15];
    char city[30];
    int rank; 
} Contact;


void printIndexed(Contact arr[], Contact* indexMap, int n, const char* title) {
    printf("--- %s ---\n", title);
    printf("%-15s | %-15s | %-12s | %-5s\n", "Имя", "Телефон", "Город", "Ранг");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        // int idx = indexMap[i]; 
        printf("%-15s | %-15s | %-12s | %-5d\n", 
               indexMap[i].name, indexMap[i].phone, indexMap[i].city, indexMap[i].rank);
    }
    printf("\n");
}



void sortIndex(Contact arr[], Contact* indexMap, int n, int fieldType) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            int needSwap = 0;
            if (fieldType == 0) { 
                if (strcmp(indexMap[j].name, indexMap[min_idx].name) < 0)
                    needSwap = 1;
            } else { 
                if (indexMap[j].rank < indexMap[min_idx].rank)
                    needSwap = 1;
            }

            if (needSwap) min_idx = j;
        }
        
        Contact temp = indexMap[min_idx];
        indexMap[min_idx] = indexMap[i];
        indexMap[i] = temp;
    }
}

int main() {
    
    Contact directory[] = {
        {"Анна", "8900111", "Москва", 5},
        {"Борис", "8900222", "Томск", 2},
        {"Виктор", "8900333", "Омск", 4},
        {"Дарья", "8900444", "Сочи", 1},
        {"Глеб", "8900555", "Киров", 3}
    };
    int n = 5;

    
    Contact* idxByName[5];
    Contact* idxByRank[5];

    
    for (int i = 0; i < n; i++) {
        idxByName[i] = &directory[i];
        idxByRank[i] = &directory[i];
    }

    
    sortIndex(directory, idxByName, n, 0); 
    sortIndex(directory, idxByRank, n, 1); 

    
    printIndexed(directory, idxByName, n, "Сортировка по ИМЕНИ (индекс 1)");
    printIndexed(directory, idxByRank, n, "Сортировка по РАНГУ (индекс 2)");

    return 0;
}
