#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <windows.h>
#include <string.h>

#define PI 3.141592653589793
#define WIDTH 61
#define HEIGHT 21
#define LIMIT 10000
#define EPS 0.000000001

// Прототипы функций
double Y(double x);
double V(double x);
int check_x(double x);
int read_number(double* x);

void tabulate(double a, double b, double h,
    int type, double (*func)(double));

void graph(double a, double b,
    int type, double (*func)(double));

// Главная функция
int main(void) {
    int choice, mode, type;
    double a, b, h, x, y, input;

    // Указатель на математическую функцию
    double (*func)(double);

    // Настройка русской кодировки
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    while (1) {
        printf("\n========================================\n");
        printf("ПРОГРАММА АНАЛИЗА ФУНКЦИЙ\n");
        printf("Семёнова К.С. бИД-261\n");
        printf("Вариант 28. Подзадача 1\n");
        printf("========================================\n");

        printf("1. Y(x) = x^2 - pi*x*cos(pi*x)\n");
        printf("2. V(x) =\n");
        printf("   (1+x+x^2)/(1+x^2), если x < 0\n");
        printf("   sqrt(1+2*x/(1+x^2)), если 0 <= x < 1\n");
        printf("   2*|0.5+sin(x)|, если x >= 1\n");
        printf("0. Выход\n");

        printf("Выберите функцию: ");

        if (!read_number(&input))
            break;

        if (input != 0 && input != 1 && input != 2) {
            printf("Неверный пункт меню!\n");
            continue;
        }

        choice = (int)input;

        if (choice == 0)
            break;

        // Присваивание указателю адреса функции
        if (choice == 1)
            func = Y;
        else
            func = V;

        // Выбор режима работы
        printf("\n1. Вычисление функции в точке\n");
        printf("2. Таблица значений и график\n");
        printf("0. Возврат в главное меню\n");
        printf("Выберите режим: ");

        if (!read_number(&input))
            break;

        if (input != 0 && input != 1 && input != 2) {
            printf("Неверный режим!\n");
            continue;
        }

        mode = (int)input;

        if (mode == 0)
            continue;

        // Вычисление функции в конкретной точке
        if (mode == 1) {
            printf("Введите x: ");

            if (!read_number(&x))
                break;

            if (check_x(x)) {
                y = func(x);

                if (choice == 1)
                    printf("Y(%.4f) = %.4f\n", x, y);
                else
                    printf("V(%.4f) = %.4f\n", x, y);
            }
            else {
                printf("Аргумент вне допустимого диапазона!\n");
            }

            continue;
        }

        // Ввод начала интервала
        printf("Введите начало интервала: ");

        if (!read_number(&a))
            break;

        // Ввод конца интервала
        printf("Введите конец интервала: ");

        if (!read_number(&b))
            break;

        // Проверка границ интервала
        if (a >= b) {
            printf("Начало должно быть меньше конца!\n");
            continue;
        }

        if (!check_x(a) || !check_x(b)) {
            printf("Допустимый диапазон: [-10000; 10000]\n");
            continue;
        }

        // Выбор вида промежутка
        printf("\nВыберите вид промежутка:\n");
        printf("1. (a, b)\n");
        printf("2. [a, b)\n");
        printf("3. (a, b]\n");
        printf("4. [a, b]\n");
        printf("Ваш выбор: ");

        if (!read_number(&input))
            break;

        if (input != 1 && input != 2 &&
            input != 3 && input != 4) {
            printf("Неверный вид промежутка!\n");
            continue;
        }

        type = (int)input;

        // Ввод шага табулирования
        printf("Введите шаг: ");

        if (!read_number(&h))
            break;

        // Проверка шага
        if (h <= 0 || h > b - a) {
            printf("Недопустимый шаг!\n");
            continue;
        }

        // Проверка количества точек и точности
        if ((b - a) / h > 9999 ||
            a + h <= a || b - h >= b) {
            printf("Слишком маленький шаг!\n");
            continue;
        }

        // Табулирование выбранной функции
        tabulate(a, b, h, type, func);

        // Построение графика
        graph(a, b, type, func);
    }

    printf("\nРабота программы завершена.\n");

    return 0;
}

// Вычисление функции Y(x)
double Y(double x) {
    if (!check_x(x))
        return NAN;

    return x * x - PI * x * cos(PI * x);
}

// Вычисление кусочной функции V(x)
double V(double x) {
    double d, r;

    if (!check_x(x))
        return NAN;

    d = 1 + x * x;

    if (d == 0)
        return NAN;

    if (x < 0) {
        return (1 + x + x * x) / d;
    }
    else if (x < 1) {
        r = 1 + 2 * x / d;

        if (r < 0)
            return NAN;

        return sqrt(r);
    }
    else {
        return 2 * fabs(0.5 + sin(x));
    }
}

// Проверка допустимости аргумента
int check_x(double x) {
    if (!isfinite(x))
        return 0;

    if (x < -LIMIT || x > LIMIT)
        return 0;

    return 1;
}

// Ввод и проверка числа
int read_number(double* x) {
    char line[128], extra;
    int result;

    while (1) {
        if (fgets(line, sizeof(line), stdin) == NULL)
            return 0;

        // Проверка длины строки
        if (strchr(line, '\n') == NULL) {

            // Удаление оставшейся части строки
            do {
                if (fgets(line, sizeof(line), stdin) == NULL)
                    return 0;

            } while (strchr(line, '\n') == NULL);

            printf("Слишком длинная строка. Повторите ввод: ");
            continue;
        }

        // Считывание выполняется отдельно от условия
        result = sscanf(line, "%lf %c", x, &extra);

        if (result == 1 && isfinite(*x))
            return 1;

        printf("Ошибка ввода! Повторите ввод: ");
    }
}

// Табулирование функции
void tabulate(double a, double b, double h,
    int type, double (*func)(double)) {

    double x, y, ratio;
    int i, n, start, count = 0;

    ratio = (b - a) / h;
    n = (int)floor(ratio + EPS);

    // Определение первой точки
    if (type == 1 || type == 3)
        start = 1;
    else
        start = 0;

    printf("\n--- ТАБЛИЦА ЗНАЧЕНИЙ ---\n");

    if (func == Y)
        printf("%12s | %12s\n", "x", "Y(x)");
    else
        printf("%12s | %12s\n", "x", "V(x)");

    printf("-------------+-------------\n");

    for (i = start; i <= n; i++) {
        x = a + i * h;

        // Учёт погрешности вычислений
        if (fabs(ratio - i) <= EPS)
            x = b;

        // Проверка правой границы
        if (x > b)
            break;

        if ((type == 1 || type == 2) && x >= b)
            break;

        // Вычисление через указатель на функцию
        if (check_x(x)) {
            y = func(x);
            printf("%12.4f | %12.4f\n", x, y);
        }
        else {
            printf("%12.4f | нет значения\n", x);
        }

        count++;
    }

    if (count == 0)
        printf("На данном промежутке нет точек таблицы.\n");

    printf("Количество точек: %d\n", count);
}

// Построение графика функции
void graph(double a, double b,
    int type, double (*func)(double)) {

    double x, y, min, max, level, step;
    double values[WIDTH];
    int i, j, found = 0;
    int left, right;

    // Учёт вида промежутка
    left = (type == 1 || type == 3);
    right = (type == 1 || type == 2);

    min = 0;
    max = 0;

    // Вычисление значений и поиск минимума и максимума
    for (i = 0; i < WIDTH; i++) {

        x = a + (b - a) * (i + left) /
            (WIDTH - 1 + left + right);

        values[i] = NAN;

        if (check_x(x)) {
            y = func(x);

            if (!isfinite(y))
                continue;

            values[i] = y;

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

    // Защита от деления на ноль
    if (min == max) {
        min = min - 1;
        max = max + 1;
    }

    // Определение масштаба
    step = (max - min) / (HEIGHT - 1);

    printf("\n--- ГРАФИК ФУНКЦИИ ---\n");

    for (i = 0; i < HEIGHT; i++) {

        level = max - i * step;

        printf("%12.4f |", level);

        for (j = 0; j < WIDTH; j++) {

            if (isfinite(values[j]) &&
                fabs(values[j] - level) <= step / 2)
                printf("*");
            else
                printf(" ");
        }

        printf("\n");
    }

    printf("             +");

    for (i = 0; i < WIDTH; i++)
        printf("-");

    printf("\n");
    printf("Начало интервала: %.4f\n", a);
    printf("Конец интервала: %.4f\n", b);
}