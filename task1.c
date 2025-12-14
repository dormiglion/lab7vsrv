#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// 1. Функция сравнения строк по первым символам
int stringcmp(const char *str1, const char *str2) {
    // Сравниваем первые символы строк
    if (*str1 < *str2) return -1;
    if (*str1 > *str2) return 1;
    return 0;  // первые символы равны
}

// 2. Функция обмена строками
void stringswap(char **str1, char **str2) {
    char *temp = *str1;
    *str1 = *str2;
    *str2 = temp;
}

// 3. Объявляем типы указателей на функции
typedef int (*CompareFunc)(const char*, const char*);
typedef void (*SwapFunc)(char**, char**);

// 4. Функция пузырьковой сортировки, использующая указатели на функции
void bubbleSort(char *arr[], int n, CompareFunc cmp, SwapFunc swap) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            // Используем переданную функцию сравнения
            if (cmp(arr[j], arr[j + 1]) > 0) {
                // Используем переданную функцию обмена
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

// 5. Вспомогательная функция для печати массива строк
void printArray(char *arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%s\n", arr[i]);
    }
}

int main() {
    // Создаём массив строк (массив указателей на char)
    char *strings[] = {
        "delta", "alpha", "charlie", "bravo", "echo"
    };
    int n = sizeof(strings) / sizeof(strings[0]);
    
    printf("Исходный массив строк:\n");
    printArray(strings, n);
    
    // Объявляем указатели на функции
    CompareFunc cmpPtr = stringcmp;
    SwapFunc swapPtr = stringswap;
    
    // Сортируем массив с использованием указателей на функции
    bubbleSort(strings, n, cmpPtr, swapPtr);
    
    printf("\nОтсортированный массив (по первому символу):\n");
    printArray(strings, n);
    
    return 0;
}
