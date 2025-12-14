#include <stdio.h>
#include <ctype.h>
#include <string.h>

// 1. Объявляем тип указателя на функцию
typedef int (*ReplaceCharFunc)(char*, char, int*, int*);

// 2. Функция, возвращающая несколько результатов:
// - через return: количество замен
// - через указатели: длину строки и позицию первого изменения
int replaceCharWithUpperEx(char *str, char ch, int *outLength, int *outFirstPos) {
    int count = 0;
    int firstPos = -1;
    char upperCh = toupper(ch);
    
    // Вычисляем длину строки
    int length = strlen(str);
    if (outLength) *outLength = length;
    
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == ch) {
            str[i] = upperCh;
            count++;
            
            // Запоминаем позицию первого изменения
            if (firstPos == -1) {
                firstPos = i;
            }
        }
    }
    
    // Возвращаем позицию первого изменения через указатель
    if (outFirstPos) *outFirstPos = firstPos;
    
    // Возвращаем количество замен через return
    return count;
}

// 3. Альтернативная версия функции с большим количеством результатов
void analyzeAndReplace(char *str, char ch, 
                      int *outReplacements,  // количество замен
                      int *outLength,        // длина строки
                      int *outFirstPos,      // позиция первого изменения
                      int *outLastPos) {     // позиция последнего изменения
                      
    int count = 0;
    int firstPos = -1;
    int lastPos = -1;
    char upperCh = toupper(ch);
    
    int length = strlen(str);
    if (outLength) *outLength = length;
    
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == ch) {
            str[i] = upperCh;
            count++;
            
            if (firstPos == -1) {
                firstPos = i;
            }
            lastPos = i;  // обновляем последнюю позицию
        }
    }
    
    if (outReplacements) *outReplacements = count;
    if (outFirstPos) *outFirstPos = firstPos;
    if (outLastPos) *outLastPos = lastPos;
}

// 4. Тип для второй функции
typedef void (*AnalyzeReplaceFunc)(char*, char, int*, int*, int*, int*);

int main() {
    printf("=== Задание 4: Функция с несколькими результатами ===\n\n");
    
    // Объявляем указатели на функции
    ReplaceCharFunc funcPtr1 = replaceCharWithUpperEx;
    AnalyzeReplaceFunc funcPtr2 = analyzeAndReplace;
    
    // Тест 1: Использование первой функции (возврат через return + указатели)
    printf("Тест 1: Функция replaceCharWithUpperEx\n");
    printf("----------------------------------------\n");
    
    char str1[] = "hello world, welcome to programming";
    int length1, firstPos1;
    
    printf("Исходная строка: \"%s\"\n", str1);
    printf("Символ для замены: 'o'\n");
    
    // Вызываем функцию через указатель
    int replacements1 = funcPtr1(str1, 'o', &length1, &firstPos1);
    
    printf("Результат: \"%s\"\n", str1);
    printf("Количество замен (return): %d\n", replacements1);
    printf("Длина строки (через указатель): %d\n", length1);
    printf("Позиция первой замены: %d\n\n", firstPos1);
    
    // Тест 2: Использование второй функции (все через указатели)
    printf("Тест 2: Функция analyzeAndReplace\n");
    printf("-----------------------------------\n");
    
    char str2[] = "banana and apple and orange";
    int replacements2, length2, firstPos2, lastPos2;
    
    printf("Исходная строка: \"%s\"\n", str2);
    printf("Символ для замены: 'a'\n");
    
    // Вызываем функцию через указатель
    funcPtr2(str2, 'a', &replacements2, &length2, &firstPos2, &lastPos2);
    
    printf("Результат: \"%s\"\n", str2);
    printf("Количество замен: %d\n", replacements2);
    printf("Длина строки: %d\n", length2);
    printf("Позиция первой замены: %d\n", firstPos2);
    printf("Позиция последней замены: %d\n\n", lastPos2);
    
    // Тест 3: Случай, когда символ не найден
    printf("Тест 3: Символ не найден\n");
    printf("--------------------------\n");
    
    char str3[] = "test string without letter x";
    int length3, firstPos3;
    
    printf("Исходная строка: \"%s\"\n", str3);
    printf("Символ для замены: 'x'\n");
    
    int replacements3 = funcPtr1(str3, 'x', &length3, &firstPos3);
    
    printf("Результат: \"%s\" (без изменений)\n", str3);
    printf("Количество замен: %d\n", replacements3);
    printf("Позиция первой замены: %d (что означает -1, 'не найдено')\n\n", firstPos3);
    
    // Демонстрация использования с разными функциями через массив указателей
    printf("Тест 4: Массив указателей на функции\n");
    printf("-------------------------------------\n");
    
    // Массив указателей на функции с разной сигнатурой
    void* funcArray[] = {replaceCharWithUpperEx, analyzeAndReplace};
    
    char str4[] = "example text";
    
    printf("Вызов через приведение типа из массива:\n");
    
    // Вызываем первую функцию из массива (нужно привести тип)
    int len4, pos4;
    ReplaceCharFunc tempFunc = (ReplaceCharFunc)funcArray[0];
    int reps4 = tempFunc(str4, 'e', &len4, &pos4);
    
    printf("Замены 'e' в \"example text\": %d\n", reps4);
    printf("Результат: \"%s\"\n", str4);
    
    return 0;
}
