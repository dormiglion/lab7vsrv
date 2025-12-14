# Makefile для лабораторной работы №7 (Указатели на функции)
# Вариант 2: Замена символов в строке с использованием указателей на функции

# Компилятор и флаги
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
LDFLAGS = 

# Имена исполняемых файлов
TASK1 = task1_bubble_sort
TASK2 = task2_array_apply
TASK3 = task3_findpos
TASK4 = task4_replace_chars

# Исходные файлы
SRC1 = task1.c
SRC2 = task2.c
SRC3 = task3.c
SRC4 = task4.c

# Все исполняемые файлы
ALL_TASKS = $(TASK1) $(TASK2) $(TASK3) $(TASK4)

# Цель по умолчанию - сборка всех программ
all: $(ALL_TASKS)

# Сборка отдельных программ
$(TASK1): $(SRC1)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(TASK2): $(SRC2)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(TASK3): $(SRC3)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(TASK4): $(SRC4)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Быстрый запуск программ
run1: $(TASK1)
	./$(TASK1)

run2: $(TASK2)
	./$(TASK2)

run3: $(TASK3)
	./$(TASK3)

run4: $(TASK4)
	./$(TASK4)

# Запуск всех программ последовательно
run_all: $(ALL_TASKS)
	@echo "=== Запуск Task 1: Сортировка строк ==="
	./$(TASK1)
	@echo ""
	@echo "=== Запуск Task 2: Применение операций к массиву ==="
	./$(TASK2)
	@echo ""
	@echo "=== Запуск Task 3: Универсальный поиск ==="
	./$(TASK3)
	@echo ""
	@echo "=== Запуск Task 4: Замена символов с несколькими результатами ==="
	./$(TASK4)

# Отладка с помощью GDB
debug1: $(TASK1)
	gdb ./$(TASK1)

debug2: $(TASK2)
	gdb ./$(TASK2)

debug3: $(TASK3)
	gdb ./$(TASK3)

debug4: $(TASK4)
	gdb ./$(TASK4)

# Валидация кода с помощью cppcheck
check:
	cppcheck --enable=all --suppress=missingIncludeSystem .

# Очистка скомпилированных файлов
clean:
	rm -f $(ALL_TASKS) *.o *~ core

# Полная очистка (включая резервные копии)
distclean: clean
	rm -f *.bak *.tmp

# Создание архива для отправки
archive:
	@tar -czf lab7_variant2.tar.gz *.c *.h Makefile README.md

# Показать справку
help:
	@echo "Доступные команды:"
	@echo "  make all        - собрать все программы"
	@echo "  make task1      - собрать только задание 1"
	@echo "  make task2      - собрать только задание 2"
	@echo "  make task3      - собрать только задание 3"
	@echo "  make task4      - собрать только задание 4"
	@echo "  make run1       - запустить задание 1"
	@echo "  make run2       - запустить задание 2"
	@echo "  make run3       - запустить задание 3"
	@echo "  make run4       - запустить задание 4"
	@echo "  make run_all    - запустить все задания"
	@echo "  make debug1     - отладка задания 1 в gdb"
	@echo "  make debug2     - отладка задания 2 в gdb"
	@echo "  make debug3     - отладка задания 3 в gdb"
	@echo "  make debug4     - отладка задания 4 в gdb"
	@echo "  make check      - проверка кода cppcheck"
	@echo "  make clean      - удалить исполняемые файлы"
	@echo "  make distclean  - полная очистка"
	@echo "  make archive    - создать архив с исходниками"
	@echo "  make help       - показать эту справку"

# Псевдонимы для удобства
task1: $(TASK1)
task2: $(TASK2)
task3: $(TASK3)
task4: $(TASK4)

# Phony targets (не являются файлами)
.PHONY: all run1 run2 run3 run4 run_all debug1 debug2 debug3 debug4 \
        check clean distclean archive help task1 task2 task3 task4
