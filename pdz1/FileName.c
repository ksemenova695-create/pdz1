#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <windows.h>

#define PI 3.141592653589793
#define LIMIT 10000.0
#define WIDTH 61
#define HEIGHT 21

// Вычисление функции Y(x)
double calculate_Y(double x) {
    // Проверка допустимого диапазона
    if (!isfinite(x) || fabs(x) > LIMIT)
        return NAN;

    return x * x - PI * x * cos(PI * x);
}

// Вычисление кусочной функции V(x)
double calculate_V(double x) {
    double d, r;

    // Проверка допустимости аргумента
    if (!isfinite(x) || fabs(x) > LIMIT)
        return NAN;

    d = 1 + x * x;

    // Проверка знаменателя
    if (d == 0)
        return NAN;

    if (x < 0) {
        return (1 + x + x * x) / d;
    }
    else if (x < 1) {
        r = 1 + 2 * x / d;

        // Проверка подкоренного выражения
        if (r < 0)
            return NAN;

        return sqrt(r);
    }
    else {
        return NAN;
    }
}

// Выбор математической функции
double calculate(int choice, double x) {
    if (choice == 1)
        return calculate_Y(x);
    else
        return calculate_V(x);
}

// Ввод числа с проверкой корректности
double read_number(void) {
    double x;
    char line[128], extra;
    int i, c;

    while (1) {
        if (fgets(line, sizeof(line), stdin) == NULL)
            exit(0);

        // Проверка длины строки
        for (i = 0; line[i] != '\0' && line[i] != '\n'; i++) {
        }

        if (line[i] != '\n' && !feof(stdin)) {
            while ((c = getchar()) != '\n' && c != EOF) {
            }

            printf("Ошибка! Слишком длинная строка. Повторите ввод: ");
            continue;
        }

        if (sscanf(line, "%lf %c", &x, &extra) == 1 &&
            isfinite(x)) {
            return x;
        }

        printf("Ошибка! Введите число: ");
    }
}

// Табулирование выбранной функции
void tabulate(int choice, double a, double b, double h) {
    double x, y;
    int i, n;

    // Определение количества шагов
    n = (int)floor((b - a) / h + 1e-10);

    printf("\n--- ТАБЛИЦА ЗНАЧЕНИЙ ---\n");

    if (choice == 1)
        printf("%12s | %15s\n", "x", "Y(x)");
    else
        printf("%12s | %15s\n", "x", "V(x)");

    printf("-------------+----------------\n");

    // Вычисление значений функции с заданным шагом
    for (i = 0; i <= n; i++) {
        x = a + i * h;

        if (x > b)
            x = b;

        y = calculate(choice, x);

        // Проверка результата вычисления
        if (isfinite(y))
            printf("%12.4f | %15.4f\n", x, y);
        else
            printf("%12.4f | нет значения\n", x);
    }
}

// Построение графика функции
void print_graph(int choice, double a, double b) {
    double y[WIDTH];
    double x, min = 0, max = 0;
    int i, j, row;
    int count = 0;

    // Вычисление значений для построения графика
    for (i = 0; i < WIDTH; i++) {
        x = a + (b - a) * i / (WIDTH - 1);

        if (i == WIDTH - 1)
            x = b;

        y[i] = calculate(choice, x);

        if (!isfinite(y[i]))
            continue;

        // Поиск минимального и максимального значений
        if (count == 0 || y[i] < min)
            min = y[i];

        if (count == 0 || y[i] > max)
            max = y[i];

        count++;
    }

    // Проверка наличия допустимых точек
    if (count == 0) {
        printf("\nНет допустимых точек для графика.\n");
        return;
    }

    // Защита от деления на ноль
    if (max == min) {
        max += 1;
        min -= 1;
    }

    printf("\n--- ГРАФИК ФУНКЦИИ ---\n\n");

    // Построение графика с автоматическим масштабом
    for (i = 0; i < HEIGHT; i++) {
        printf("%10.4f |",
            max - (max - min) * i / (HEIGHT - 1));

        for (j = 0; j < WIDTH; j++) {
            if (!isfinite(y[j])) {
                printf(" ");
                continue;
            }

            row = (int)((max - y[j]) / (max - min)
                * (HEIGHT - 1) + 0.5);

            if (row == i)
                printf("*");
            else
                printf(" ");
        }

        printf("\n");
    }

    printf("           +");

    for (i = 0; i < WIDTH; i++)
        printf("-");

    printf("\n");
    printf("Начало x: %.4f, конец x: %.4f\n", a, b);
    printf("Пропущено точек: %d\n", WIDTH - count);
}

// Главная функция программы
int main(void) {
    int choice;
    double input, a, b, h;

    // Настройка русской кодировки
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    // Главное меню программы
    while (1) {
        printf("\n====================================\n");
        printf("   ПРОГРАММА ТАБУЛИРОВАНИЯ ФУНКЦИЙ\n");
        printf("           Вариант № 28\n");
        printf("====================================\n");
        printf("1. Табулировать функцию Y(x)\n");
        printf("2. Табулировать функцию V(x)\n");
        printf("0. Выход\n");
        printf("Выберите функцию: ");

        input = read_number();

        // Проверка правильности выбора
        if (input != 0 && input != 1 && input != 2) {
            printf("Ошибка! Неверный пункт меню.\n");
            continue;
        }

        choice = (int)input;

        // Завершение работы программы
        if (choice == 0)
            break;

        // Ввод параметров табуляции
        printf("Введите начало интервала: ");
        a = read_number();

        printf("Введите конец интервала: ");
        b = read_number();

        printf("Введите шаг: ");
        h = read_number();

        // Проверка границ интервала
        if (a >= b) {
            printf("Ошибка! Начало должно быть меньше конца.\n");
            continue;
        }

        if (fabs(a) > LIMIT || fabs(b) > LIMIT) {
            printf("Ошибка! Границы должны быть от -10000 до 10000.\n");
            continue;
        }

        // Проверка положительности шага
        if (h <= 0) {
            printf("Ошибка! Шаг должен быть больше нуля.\n");
            continue;
        }

        // Ограничение количества вычислений
        if ((b - a) / h > 9999 ||
            a + h <= a || b - h >= b) {
            printf("Ошибка! Слишком маленький шаг.\n");
            continue;
        }

        // Вывод таблицы значений
        tabulate(choice, a, b, h);

        // Построение графика выбранной функции
        print_graph(choice, a, b);
    }

    printf("\nРабота программы завершена.\n");

    return 0;
}