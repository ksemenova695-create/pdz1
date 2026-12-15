#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <windows.h>

#define PI 3.141592653589793
#define WIDTH 61
#define HEIGHT 21
#define LIMIT 10000

// Прототипы функций
double Y(double x);
double V(double x);
int check_x(double x, int choice);
double calculate(double x, int choice);
void clear_input(void);
void tabulate(double a, double b, double h, int choice);
void graph(double a, double b, int choice);

// Главная функция
int main(void) {
    int choice;
    double a, b, h;

    // Настройка русской кодировки
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    while (1) {
        printf("\n========================================\n");
        printf("ПРОГРАММА ТАБУЛИРОВАНИЯ ФУНКЦИЙ\n");
        printf("Вариант 28. Подзадача 1\n");
        printf("========================================\n");

        // Вывод меню с формулами функций
        printf("1. Y(x) = x^2 - pi*x*cos(pi*x)\n");
        printf("2. V(x) =\n");
        printf("   (1+x+x^2)/(1+x^2), если x < 0\n");
        printf("   sqrt(1+2*x/(1+x^2)), если 0 <= x < 1\n");
        printf("0. Выход\n");
        printf("Выберите функцию: ");

        // Проверка выбора пункта меню
        if (scanf("%d", &choice) != 1) {
            printf("Ошибка ввода!\n");
            clear_input();
            continue;
        }

        clear_input();

        if (choice == 0)
            break;

        if (choice != 1 && choice != 2) {
            printf("Неверный пункт меню!\n");
            continue;
        }

        // Ввод начала интервала
        printf("Введите начало интервала: ");

        if (scanf("%lf", &a) != 1) {
            printf("Ошибка ввода!\n");
            clear_input();
            continue;
        }

        clear_input();

        // Ввод конца интервала
        printf("Введите конец интервала: ");

        if (scanf("%lf", &b) != 1) {
            printf("Ошибка ввода!\n");
            clear_input();
            continue;
        }

        clear_input();

        // Ввод шага табулирования
        printf("Введите шаг: ");

        if (scanf("%lf", &h) != 1) {
            printf("Ошибка ввода!\n");
            clear_input();
            continue;
        }

        clear_input();

        // Проверка параметров табулирования
        if (!(a < b)) {
            printf("Начало должно быть меньше конца!\n");
            continue;
        }

        if (!(a >= -LIMIT && b <= LIMIT)) {
            printf("Допустимый диапазон: [-10000; 10000]\n");
            continue;
        }

        if (!(h > 0 && h <= b - a)) {
            printf("Недопустимый шаг!\n");
            continue;
        }

        if ((b - a) / h > 9999) {
            printf("Слишком маленький шаг!\n");
            continue;
        }

        // Табулирование выбранной функции
        tabulate(a, b, h, choice);

        // Построение графика
        graph(a, b, choice);
    }

    printf("\nРабота программы завершена.\n");

    return 0;
}

// Вычисление функции Y(x)
double Y(double x) {
    return x * x - PI * x * cos(PI * x);
}

// Вычисление кусочной функции V(x)
// Аргумент проверяется перед вызовом функции
double V(double x) {
    if (x < 0)
        return (1 + x + x * x) / (1 + x * x);
    else
        return sqrt(1 + 2 * x / (1 + x * x));
}

// Проверка допустимости аргумента
int check_x(double x, int choice) {
    if (!(x >= -LIMIT && x <= LIMIT))
        return 0;

    // Функция V(x) задана только при x < 1
    if (choice == 2 && x >= 1)
        return 0;

    return 1;
}

// Вычисление выбранной функции
double calculate(double x, int choice) {
    if (choice == 1)
        return Y(x);
    else
        return V(x);
}

// Очистка буфера ввода
void clear_input(void) {
    int c;

    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

// Табулирование функции
void tabulate(double a, double b, double h, int choice) {
    double x, y;
    int i, n;

    n = (int)((b - a) / h + 0.000000001);

    printf("\n--- ТАБЛИЦА ЗНАЧЕНИЙ ---\n");

    if (choice == 1)
        printf("%12s | %12s\n", "x", "Y(x)");
    else
        printf("%12s | %12s\n", "x", "V(x)");

    printf("-------------+-------------\n");

    for (i = 0; i <= n; i++) {
        x = a + i * h;

        if (x > b)
            x = b;

        // Проверка ОДЗ перед вычислением
        if (check_x(x, choice)) {
            y = calculate(x, choice);
            printf("%12.4f | %12.4f\n", x, y);
        }
        else {
            printf("%12.4f | вне ОДЗ\n", x);
        }
    }
}

// Построение графика функции в консоли
void graph(double a, double b, int choice) {
    double x, y, min, max, level, step;
    int i, j, found = 0;

    min = 0;
    max = 0;

    // Поиск минимального и максимального значений
    for (i = 0; i < WIDTH; i++) {
        x = a + (b - a) * i / (WIDTH - 1);

        if (check_x(x, choice)) {
            y = calculate(x, choice);

            if (found == 0) {
                min = y;
                max = y;
                found = 1;
            }

            if (y < min)
                min = y;

            if (y > max)
                max = y;
        }
    }

    // Проверка наличия допустимых точек
    if (found == 0) {
        printf("\nНет допустимых точек для графика.\n");
        return;
    }

    // Если все значения одинаковые
    if (min == max) {
        min = min - 1;
        max = max + 1;
    }

    // Определение масштаба графика
    step = (max - min) / (HEIGHT - 1);

    printf("\n--- ГРАФИК ФУНКЦИИ ---\n");

    for (i = 0; i < HEIGHT; i++) {
        level = max - i * step;

        printf("%12.4f |", level);

        for (j = 0; j < WIDTH; j++) {
            x = a + (b - a) * j / (WIDTH - 1);

            if (check_x(x, choice)) {
                y = calculate(x, choice);

                if (fabs(y - level) <= step / 2)
                    printf("*");
                else
                    printf(" ");
            }
            else {
                printf(" ");
            }
        }

        printf("\n");
    }

    printf("             +");

    for (i = 0; i < WIDTH; i++)
        printf("-");

    printf("\n");
    printf("Начало x: %.4f\n", a);
    printf("Конец x: %.4f\n", b);
}