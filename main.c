#include <stdio.h>
#include <stdlib.h>
#include <time.h>


int * random_data(int size) {
    srand((unsigned int)time(NULL));
    int * res = malloc(sizeof(int) * size);
    if (!res) {
        printf("Memory allocation failed\n");
        return NULL;
    }
    for (int i =0; i < size; i++) {
        res[i] = rand();
    }
    return res;
}

void swap(int first, int second, int* result) {
    int temp = result[second];
    result[second] = result[first];
    result[first] = temp;
}

int tester(int * massive, int size) {
    for (int i = 0; i < size - 1; i++) {
        if (massive[i] > massive[i + 1]) {
            return 0;
        }
    }
    return 1;
}

int * copy_data(int * massive, int size) {
    int * result = malloc(sizeof(int) * size);
    if (!result) {
        printf("Memory allocation failed\n");
        return NULL;
    }
    for (int i = 0; i < size; i++) {
        result[i] = massive[i];
    }
    return result;
}

void insert_sort(int * massive, int len) {
    for (int i = 1; i < len; i++) {
        int key = massive[i];
        int j = i - 1;
        while (j >= 0 && massive[j] > key) {
            massive[j + 1] = massive[j];
            j--;
        }
        massive[j + 1] = key;
    }
}

void insert_sort_counted(int * massive, int len, unsigned long long * swap_count, unsigned long long *compare_count) {
    for (int i = 1; i < len; i++) {
        int key = massive[i];
        int j = i - 1;
        while (j >= 0 && ((*compare_count)++, massive[j] > key)) {
            massive[j + 1] = massive[j];
            (*swap_count)++;
            j--;
        }
        if (j != i - 1) {
            massive[j + 1] = key;
            (*swap_count)++; // убери эту строку, если в вашей методичке считаются только сдвиги внутри цикла
        }
    }
}

void insert_sort_bench(int * massive, int size) {
    int * copy = copy_data(massive, size);
    printf("Insert sort timer: ");
    clock_t begin = clock();
    insert_sort(massive, size);
    clock_t end = clock();
    double time_spent = (double)(end - begin) / CLOCKS_PER_SEC;
    printf("%f\n", time_spent);
    unsigned long long swap_count = 0, compare_count = 0;
    insert_sort_counted(copy, size, &swap_count, &compare_count);
    printf("Count of permutation: %llu\n", swap_count);
    printf("Count of compare: %llu\n", compare_count);
    free(copy);
}

void quick_sort(int * massive, int low, int high) {
    if (low >= high) {return;}
    int p = low + (high - low) / 2;
    int pivot = massive[p];
    int i = low, j = high;
    while (i <= j) {
        while (massive[i] < pivot) {i++;}
        while (massive[j] > pivot) {j--;}
        if (i <= j) {
            swap(i, j, massive);
            i++;
            j--;
        }
    }
    quick_sort(massive, low, j);
    quick_sort(massive, i, high);
}
void quick_sort_counted(int * massive, int low, int high, unsigned long long * swap_count, unsigned long long *compare_count) {
    if (low >= high) {return;}
    int p = low + (high - low) / 2;
    int pivot = massive[p];
    int i = low, j = high;
    while ((*compare_count)++, i <= j) {
        while ((*compare_count)++, massive[i] < pivot) {
            i++;
        }
        while ((*compare_count)++, massive[j] > pivot) {
            j--;
        }
        if ((*compare_count)++, i <= j) {
            swap(i, j, massive);
            (*swap_count)++;
            i++;
            j--;
        }
    }
    quick_sort_counted(massive, low, j, swap_count, compare_count);
    quick_sort_counted(massive, i, high, swap_count, compare_count);
}

void quick_sort_bench(int * massive, int low, int high) {
    int * copy = copy_data(massive, high - low + 1);
    printf("Quick sort timer: ");
    clock_t begin = clock();
    quick_sort(massive, low, high);
    clock_t end = clock();
    double time_spent = (double)(end - begin) / CLOCKS_PER_SEC;
    printf("%f\n", time_spent);
    unsigned long long swap_count = 0, compare_count = 0;
    quick_sort_counted(copy, low, high, &swap_count, &compare_count);
    printf("Count of permutation: %llu\n", swap_count);
    printf("Count of compare: %llu\n", compare_count);
    free(copy);
}

void shaker_sort(int *massive, int size) {
    int left = 0;
    int right = size - 1;
    int swapped = 1;

    while (left < right && swapped) {
        swapped = 0;
        for (int i = left; i < right; i++) {
            if (massive[i] > massive[i + 1]) {
                swap(i, i + 1, massive);
                swapped = 1;
            }
        }
        right--;

        for (int i = right; i > left; i--) {
            if (massive[i - 1] > massive[i]) {
                swap(i - 1, i, massive);
                swapped = 1;
            }
        }
        left++;
    }
}

void shaker_sort_counted(int *massive, int size, unsigned long long *swap_count, unsigned long long *compare_count) {
    int left = 0;
    int right = size - 1;
    int swapped = 1;

    while (left < right && swapped) {
        swapped = 0;
        for (int i = left; i < right; i++) {
            (*compare_count)++;
            if (massive[i] > massive[i + 1]) {
                swap(i, i + 1, massive);
                (*swap_count)++;
                swapped = 1;
            }
        }
        right--;

        for (int i = right; i > left; i--) {
            (*compare_count)++;
            if (massive[i - 1] > massive[i]) {
                swap(i - 1, i, massive);
                (*swap_count)++;
                swapped = 1;
            }
        }
        left++;
    }
}

void shaker_sort_bench(int *massive, int size) {
    int *copy = copy_data(massive, size);
    printf("Shaker sort timer: ");
    clock_t begin = clock();
    shaker_sort(massive, size);
    clock_t end = clock();
    double time_spent = (double)(end - begin) / CLOCKS_PER_SEC;
    printf("%f\n", time_spent);

    unsigned long long swap_count = 0, compare_count = 0;
    shaker_sort_counted(copy, size, &swap_count, &compare_count);
    printf("Count of permutation: %llu\n", swap_count);
    printf("Count of compare: %llu\n", compare_count);
    free(copy);
}

void heapify(int *massive, int size, int root) {
    int largest = root;
    int left = 2 * root + 1;
    int right = 2 * root + 2;

    if (left < size && massive[left] > massive[largest]) {
        largest = left;
    }
    if (right < size && massive[right] > massive[largest]) {
        largest = right;
    }

    if (largest != root) {
        swap(root, largest, massive);
        heapify(massive, size, largest);
    }
}

void heap_sort(int *massive, int size) {
    // Строим максимальную кучу
    for (int i = size / 2 - 1; i >= 0; i--) {
        heapify(massive, size, i);
    }
    // По одному извлекаем элементы из кучи
    for (int i = size - 1; i > 0; i--) {
        swap(0, i, massive);
        heapify(massive, i, 0);
    }
}

void heapify_counted(int *massive, int size, int root, unsigned long long *swap_count, unsigned long long *compare_count) {
    int largest = root;
    int left = 2 * root + 1;
    int right = 2 * root + 2;

    if (left < size && ((*compare_count)++, massive[left] > massive[largest])) {
        largest = left;
    }
    if (right < size && ((*compare_count)++, massive[right] > massive[largest])) {
        largest = right;
    }

    if (largest != root) {
        swap(root, largest, massive);
        (*swap_count)++;
        heapify_counted(massive, size, largest, swap_count, compare_count);
    }
}

void heap_sort_counted(int *massive, int size, unsigned long long *swap_count, unsigned long long *compare_count) {
    for (int i = size / 2 - 1; i >= 0; i--) {
        heapify_counted(massive, size, i, swap_count, compare_count);
    }
    for (int i = size - 1; i > 0; i--) {
        swap(0, i, massive);
        (*swap_count)++;
        heapify_counted(massive, i, 0, swap_count, compare_count);
    }
}

void heap_sort_bench(int *massive, int size) {
    int *copy = copy_data(massive, size);
    printf("Heap sort timer: ");
    clock_t begin = clock();
    heap_sort(massive, size);
    clock_t end = clock();
    double time_spent = (double)(end - begin) / CLOCKS_PER_SEC;
    printf("%f\n", time_spent);

    unsigned long long swap_count = 0, compare_count = 0;
    heap_sort_counted(copy, size, &swap_count, &compare_count);
    printf("Count of permutation: %llu\n", swap_count);
    printf("Count of compare: %llu\n", compare_count);
    free(copy);
}

int *file_open(char *filename, int *size) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("Error opening file");
        return NULL;
    }

    int count = 0;
    int temp;
    while (fscanf(fp, "%d", &temp) == 1) {
        count++;
    }

    if (count == 0) {
        printf("File is empty!\n");
        fclose(fp);
        return NULL;
    }

    int * arr = malloc(count * sizeof(int));
    if (!arr) {
        printf("Memory allocation failed!\n");
        fclose(fp);
        return NULL;
    }
    * size = count;
    rewind(fp);

    for (size_t i = 0; i < count; i++) {
        fscanf(fp, "%d", &arr[i]);
    }
    fclose(fp);
    return arr;
}

int main() {
    int choice = 0;
    printf("Choise work mode.\n1-Data from file.\n2-Random data.\n");
    scanf("%d", &choice);
    if (choice != 1 && choice != 2) {
        printf("This option is not define!\n");
        return 0;
    }
    int * arr = NULL;
    int size = 0;
    if (choice == 1) {
        char filename[100] = {0};
        printf("Enter file name: ");
        scanf("%s", filename);
        arr = file_open(filename, &size);
    }
    else {
        printf("Enter the size of the array: ");
        scanf("%d", &size);
        arr = random_data(size);
    }
    if (!arr) {
        return 1;
    }
    int * arr_copy = copy_data(arr, size);
    quick_sort_bench(arr, 0, size - 1);
    free(arr);
    arr = copy_data(arr_copy, size);
    insert_sort_bench(arr, size);
    free(arr);
    arr = copy_data(arr_copy, size);
    heap_sort_bench(arr, size);
    free(arr);
    arr = copy_data(arr_copy, size);
    shaker_sort_bench(arr, size);
    free(arr);
    free(arr_copy);
}