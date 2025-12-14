#include <stdio.h>
#include <stdlib.h>

// 1. Определяем тип указателя на функцию-предикат (условие поиска)
// Функция принимает элемент массива (в виде void*) и возвращает int (1/0)
typedef int (*PredicateFunc)(void*);

// 2. Вспомогательная структура для демонстрации с разными типами данных
typedef struct {
    int id;
    char name[20];
    double salary;
} Employee;

// 3. Примеры функций-предикатов для разных типов данных:

// Для массива int: ищем четные числа
int isEven(void* element) {
    int* num = (int*)element;
    return (*num % 2 == 0);
}

// Для массива int: ищем числа больше 50
int isGreaterThanFifty(void* element) {
    int* num = (int*)element;
    return (*num > 50);
}

// Для массива double: ищем отрицательные числа
int isNegative(void* element) {
    double* num = (double*)element;
    return (*num < 0);
}

// Для массива строк (char*): ищем строки, начинающиеся с 'A'
int startsWithA(void* element) {
    char** str = (char**)element;  // массив указателей на char
    return (**str == 'A' || **str == 'a');
}

// Для массива структур Employee: ищем сотрудников с зарплатой > 1000
int highSalary(void* element) {
    Employee* emp = (Employee*)element;
    return (emp->salary > 1000.0);
}

// 4. Универсальная функция поиска позиции
// mass - указатель на начало массива
// n - количество элементов
// elementSize - размер одного элемента в байтах
// predicate - функция-условие поиска
int findpos(void* mass, int n, int elementSize, PredicateFunc predicate) {
    // Приводим к char* для побайтовой арифметики
    char* array = (char*)mass;
    
    for (int i = 0; i < n; i++) {
        // Вычисляем адрес текущего элемента
        void* currentElement = (void*)(array + i * elementSize);
        
        // Вызываем функцию-предикат через указатель
        if (predicate(currentElement)) {
            return i;  // нашли - возвращаем позицию
        }
    }
    
    return -1;  // не нашли
}

// 5. Альтернативная версия для типизированных массивов
// (возможно, это имелось в виду в задании)
int findposTyped(int arr[], int n, int (*predicate)(int)) {
    for (int i = 0; i < n; i++) {
        if (predicate(&arr[i])) {
            return i;
        }
    }
    return -1;
}

// 6. Вспомогательные функции для демонстрации
void printIntArray(int arr[], int n) {
    printf("[");
    for (int i = 0; i < n; i++) {
        printf("%d", arr[i]);
        if (i < n - 1) printf(", ");
    }
    printf("]\n");
}

int main() {
    printf("=== Демонстрация универсальной функции findpos ===\n\n");
    
    // Пример 1: Поиск в массиве int
    printf("1. Поиск в массиве целых чисел:\n");
    int intArray[] = {15, 23, 42, 17, 56, 89, 34};
    int intSize = sizeof(intArray) / sizeof(intArray[0]);
    
    printf("   Массив: ");
    printIntArray(intArray, intSize);
    
    // Поиск первого четного числа
    int pos1 = findpos(intArray, intSize, sizeof(int), isEven);
    if (pos1 != -1) {
        printf("   Первое четное число: %d (позиция %d)\n", intArray[pos1], pos1);
    } else {
        printf("   Четные числа не найдены\n");
    }
    
    // Поиск первого числа > 50
    int pos2 = findpos(intArray, intSize, sizeof(int), isGreaterThanFifty);
    if (pos2 != -1) {
        printf("   Первое число > 50: %d (позиция %d)\n", intArray[pos2], pos2);
    } else {
        printf("   Числа > 50 не найдены\n");
    }
    
    // Пример 2: Поиск в массиве double
    printf("\n2. Поиск в массиве вещественных чисел:\n");
    double doubleArray[] = {12.5, -3.7, 45.2, 0.0, -10.8, 7.3};
    int doubleSize = sizeof(doubleArray) / sizeof(doubleArray[0]);
    
    printf("   Массив: [");
    for (int i = 0; i < doubleSize; i++) {
        printf("%.1f", doubleArray[i]);
        if (i < doubleSize - 1) printf(", ");
    }
    printf("]\n");
    
    // Поиск первого отрицательного числа
    int pos3 = findpos(doubleArray, doubleSize, sizeof(double), isNegative);
    if (pos3 != -1) {
        printf("   Первое отрицательное число: %.1f (позиция %d)\n", doubleArray[pos3], pos3);
    } else {
        printf("   Отрицательные числа не найдены\n");
    }
    
    // Пример 3: Поиск в массиве строк
    printf("\n3. Поиск в массиве строк:\n");
    char* stringArray[] = {"apple", "Banana", "Orange", "apricot", "Grape"};
    int stringSize = sizeof(stringArray) / sizeof(stringArray[0]);
    
    printf("   Массив: [");
    for (int i = 0; i < stringSize; i++) {
        printf("\"%s\"", stringArray[i]);
        if (i < stringSize - 1) printf(", ");
    }
    printf("]\n");
    
    // Поиск первой строки, начинающейся с 'A' или 'a'
    int pos4 = findpos(stringArray, stringSize, sizeof(char*), startsWithA);
    if (pos4 != -1) {
        printf("   Первая строка на 'A/a': \"%s\" (позиция %d)\n", stringArray[pos4], pos4);
    } else {
        printf("   Строки на 'A/a' не найдены\n");
    }
    
    // Пример 4: Поиск в массиве структур
    printf("\n4. Поиск в массиве структур (Employee):\n");
    Employee employees[] = {
        {101, "Alice", 1200.50},
        {102, "Bob", 850.75},
        {103, "Charlie", 1500.00},
        {104, "David", 950.25}
    };
    int empSize = sizeof(employees) / sizeof(employees[0]);
    
    printf("   Сотрудники:\n");
    for (int i = 0; i < empSize; i++) {
        printf("   %d: %s (зарплата: %.2f)\n", 
               employees[i].id, employees[i].name, employees[i].salary);
    }
    
    // Поиск первого сотрудника с зарплатой > 1000
    int pos5 = findpos(employees, empSize, sizeof(Employee), highSalary);
    if (pos5 != -1) {
        printf("   Первый сотрудник с зарплатой > 1000: %s (позиция %d)\n", 
               employees[pos5].name, pos5);
    } else {
        printf("   Сотрудники с зарплатой > 1000 не найдены\n");
    }
    
    return 0;
}
