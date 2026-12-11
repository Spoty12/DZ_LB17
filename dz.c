
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

// Заполнение массива случайными числами
void fillArray(int* arr, int size)
{
    for (int i = 0; i < size; i++)
    {
        arr[i] = rand() % 10000;
    }
}

// Копирование массива
void copyArray(int* source, int* target, int size)
{
    for (int i = 0; i < size; i++)
    {
        target[i] = source[i];
    }
}

// Сортировка выбором
void selectionSort(int* arr, int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        int minIndex = i;

        for (int j = i + 1; j < size; j++)
        {
            if (arr[j] < arr[minIndex])
            {
                minIndex = j;
            }
        }

        int temp = arr[i];
        arr[i] = arr[minIndex];
        arr[minIndex] = temp;
    }
}

// Пузырьковая сортировка
void bubbleSort(int* arr, int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Коктейльная сортировка
void cocktailSort(int* arr, int size)
{
    int left = 0;
    int right = size - 1;
    int swapped = 1;

    while (left < right&& swapped)
    {
        swapped = 0;

        for (int i = left; i < right; i++)
        {
            if (arr[i] > arr[i + 1])
            {
                int temp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = temp;
                swapped = 1;
            }
        }

        right--;

        for (int i = right; i > left; i--)
        {
            if (arr[i] < arr[i - 1])
            {
                int temp = arr[i];
                arr[i] = arr[i - 1];
                arr[i - 1] = temp;
                swapped = 1;
            }
        }

        left++;
    }
}

// Сортировка вставками
void insertionSort(int* arr, int size)
{
    for (int i = 1; i < size; i++)
    {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}

// Измерение времени сортировки
double measureTime(void (*sortFunction)(int*, int),
    int* arr, int size)
{
    clock_t start = clock();

    sortFunction(arr, size);

    clock_t end = clock();

    return (double)(end - start) / CLOCKS_PER_SEC;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    srand((unsigned int)time(NULL));

    int sizes[] = { 100, 1000, 10000 };
    int countSizes = 3;

    for (int k = 0; k < countSizes; k++)
    {
        int size = sizes[k];

        int* original = (int*)malloc(size * sizeof(int));
        int* arr = (int*)malloc(size * sizeof(int));

        if (original == NULL || arr == NULL)
        {
            printf("Ошибка выделения памяти!\n");

            free(original);
            free(arr);

            return 1;
        }

        fillArray(original, size);

        printf("\n====================================\n");
        printf("Размер массива: %d\n", size);
        printf("====================================\n");

        copyArray(original, arr, size);
        printf("Сортировка выбором:     %.6f сек.\n",
            measureTime(selectionSort, arr, size));

        copyArray(original, arr, size);
        printf("Пузырьковая сортировка: %.6f сек.\n",
            measureTime(bubbleSort, arr, size));

        copyArray(original, arr, size);
        printf("Коктейльная сортировка: %.6f сек.\n",
            measureTime(cocktailSort, arr, size));

        copyArray(original, arr, size);
        printf("Сортировка вставками:   %.6f сек.\n",
            measureTime(insertionSort, arr, size));

        free(original);
        free(arr);
    }

    return 0;
}
