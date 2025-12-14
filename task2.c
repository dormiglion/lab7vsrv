#include <stdio.h>
#include <stdlib.h>

// 1. Определяем тип указателя на функцию-оператор
// Функция принимает элемент типа int и возвращает int
typedef int (*OperatorFunc)(int);

// 2. Примеры операторных функций:

// а) Возведение в квадрат
int square(int x) {
    return x * x;
}

// б) Увеличение на 10
int addTen(int x) {
    return x + 10;
}

// в) Умножение на 2
int doubleValue(int x) {
    return x * 2;
}

// 3. Функция arrayApply - применяет оператор ко всем элементам массива
// Принимает:
// - массив (int*)
// - размер массива (int)
// - указатель на функцию-оператор (OperatorFunc)
void arrayApply(int arr[], int size, OperatorFunc op) {
    for (int i = 0; i < size; i++) {
        arr[i] = op(arr[i]);  // применяем оператор к каждому элементу
    }
}

// 4. Вспомогательная функция для печати массива
void printArray(int arr[], int size) {
    printf("[");
    for (int i = 0; i < size; i++) {
        printf("%d", arr[i]);
        if (i < size - 1) printf(", ");
    }
    printf("]\n");
}

int main() {
    // Создаём тестовый массив
    int arr1[] = {1, 2, 3, 4, 5};
    int size1 = sizeof(arr1) / sizeof(arr1[0]);
    
    int arr2[] = {10, 20, 30, 40};
    int size2 = sizeof(arr2) / sizeof(arr2[0]);
    
    int arr3[] = {5, 15, 25, 35, 45};
    int size3 = sizeof(arr3) / sizeof(arr3[0]);
    
    // Объявляем указатели на функции
    OperatorFunc squarePtr = square;
    OperatorFunc addTenPtr = addTen;
    OperatorFunc doublePtr = doubleValue;
    
    printf("=== Демонстрация работы arrayApply ===\n\n");
    
    // Пример 1: Возведение в квадрат
    printf("1. Возведение в квадрат:\n");
    printf("   Исходный массив: ");
    printArray(arr1, size1);
    
    arrayApply(arr1, size1, squarePtr);
    
    printf("   Результат:       ");
    printArray(arr1, size1);
    printf("\n");
    
    // Пример 2: Увеличение на 10
    printf("2. Увеличение каждого элемента на 10:\n");
    printf("   Исходный массив: ");
    printArray(arr2, size2);
    
    arrayApply(arr2, size2, addTenPtr);
    
    printf("   Результат:       ");
    printArray(arr2, size2);
    printf("\n");
    
    // Пример 3: Умножение на 2
    printf("3. Умножение каждого элемента на 2:\n");
    printf("   Исходный массив: ");
    printArray(arr3, size3);
    
    arrayApply(arr3, size3, doublePtr);
    
    printf("   Результат:       ");
    printArray(arr3, size3);
    
    return 0;
}
