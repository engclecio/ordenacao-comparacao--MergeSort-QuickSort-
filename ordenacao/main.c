#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "mergesort.h"
#include "quicksort.h"

int* read_file(const char* filename, int* size) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Erro ao abrir arquivo!\n");
        exit(1);
    }

    int capacity = 10000;
    int* arr = malloc(capacity * sizeof(int));
    int n = 0;

    while (fscanf(file, "%d", &arr[n]) == 1) {
        n++;
        if (n >= capacity) {
            capacity *= 2;
            arr = realloc(arr, capacity * sizeof(int));
        }
    }

    fclose(file);
    *size = n;
    return arr;
}

void copy_array(int src[], int dest[], int n) {
    for(int i = 0; i < n; i++) {
        dest[i] = src[i];
    }
}

int main(int argc, char *argv[]) {

    if(argc < 3) {
        printf("Uso: %s compare arquivo.txt\n", argv[0]);
        return 1;
    }

    int n;
    int* original = read_file(argv[2], &n);
    int* arr = malloc(n * sizeof(int));

    clock_t start, end;
    double tempo;
    // =============ATIVIDADE 02 - PROF GILBERTO================
	// ALUNO: CLECIO NASCIMENTO - 27/04/2026
    // MODO COMPARAÇÃO ENTRE OS DOIS METODOS 
    // =========================================================
    // MERGESORT → mais previsível (não degrada)
    copy_array(original, arr, n);
    start = clock();
    mergeSort(arr, 0, n - 1);
    end = clock();
    tempo = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("MergeSort: %f segundos\n", tempo);

    // QUICKSORT → normalmente mais rápido (menos overhead)
    copy_array(original, arr, n);
    start = clock();
    quickSort(arr, 0, n - 1);
    end = clock();
    tempo = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("QuickSort: %f segundos\n", tempo);

    free(original);
    free(arr);

    return 0;
}