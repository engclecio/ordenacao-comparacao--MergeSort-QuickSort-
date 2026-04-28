#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "mergesort.h"
#include "quicksort.h"

int* read_file(const char* filename, int* size) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Erro ao abrir arquivo: %s\n", filename);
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
    for (int i = 0; i < n; i++) {
        dest[i] = src[i];
    }
}

void print_array_limited(int arr[], int n) {
    if (n <= 50) {
        for (int i = 0; i < n; i++) {
            printf("%d ", arr[i]);
        }
    } else {
        for (int i = 0; i < 20; i++) {
            printf("%d ", arr[i]);
        }
        printf("... ");
        for (int i = n - 5; i < n; i++) {
            printf("%d ", arr[i]);
        }
    }
    printf("\n");
}

int is_sorted(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        if (arr[i - 1] > arr[i]) {
            return 0;
        }
    }
    return 1;
}

int main(int argc, char *argv[]) {
    if (argc != 3 || strcmp(argv[1], "compare") != 0) {
        printf("Uso: %s compare arquivo.txt\n", argv[0]);
        return 1;
    }

    int n;
    int* original = read_file(argv[2], &n);
    int* arr = malloc(n * sizeof(int));

    clock_t start, end;
    double tempo_merge, tempo_quick;

    printf("Quantidade de elementos: %d\n\n", n);

    copy_array(original, arr, n);
    start = clock();
    mergeSort(arr, 0, n - 1);
    end = clock();
    tempo_merge = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("MergeSort ordenado:\n");
    print_array_limited(arr, n);
    printf("Validacao: %s\n", is_sorted(arr, n) ? "OK" : "ERRO");
    printf("Tempo MergeSort: %f segundos\n\n", tempo_merge);

    copy_array(original, arr, n);
    start = clock();
    quickSort(arr, 0, n - 1);
    end = clock();
    tempo_quick = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("QuickSort ordenado:\n");
    print_array_limited(arr, n);
    printf("Validacao: %s\n", is_sorted(arr, n) ? "OK" : "ERRO");
    printf("Tempo QuickSort: %f segundos\n\n", tempo_quick);

    printf("Comparacao:\n");
    if (tempo_merge < tempo_quick) {
        printf("MergeSort foi mais rapido.\n");
    } else if (tempo_quick < tempo_merge) {
        printf("QuickSort foi mais rapido.\n");
    } else {
        printf("Os tempos foram equivalentes.\n");
    }

    free(original);
    free(arr);

    return 0;
}