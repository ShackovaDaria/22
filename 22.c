#include <stdio.h>
#include <math.h>
#include <locale.h>

double z1_Y(double x);
double z1_V(double x);
double z1_S(double x);
void z1_tabulate(double (*f)(double), double xn, double xk, double h);
void z2_action(double (*f)(double), int idx, int op);
int calculate(double (*prtf)(double), double *x, int n, double *result);

int main() {
    setlocale(LC_ALL, "Russian");

    int choice;
    do {
        printf("\n--- МЕНЮ ---\n");
        printf("1. Вычислить значение функции\n");
        printf("2. Табулировать функцию\n");
        printf("3. Операция 1-8\n");
        printf("4. Расчёт по массиву через calculate\n");
        printf("0. Выход\n");
        printf("Выбор: ");
        scanf("%d", &choice);

        if (choice == 0) break;

        int fnum;
        printf("Функция (1 - Y(x), 2 - V(x), 3 - S(x)): ");
        scanf("%d", &fnum);

        double (*f)(double) = z1_S;
        if (fnum == 1) f = z1_Y;
        else if (fnum == 2) f = z1_V;

        if (choice == 1) {
            double x;
            printf("Введите x: ");
            scanf("%lf", &x);
            double y = f(x);
            if (y != y || isinf(y)) {
                printf("Значение не определено\n");
            } else {
                printf("Результат = %.6lf\n", y);
            }
        } else if (choice == 2) {
            double xn, xk, h;
            printf("Введите xn, xk и h (h > 0): ");
            scanf("%lf %lf %lf", &xn, &xk, &h);
            if (h <= 0.0) {
                printf("Ошибка: шаг h должен быть больше 0\n");
            } else if (xn > xk) {
                printf("Ошибка: начальная граница xn не должна превышать конечную xk\n");
            } else {
                z1_tabulate(f, xn, xk, h);
            }
        } else if (choice == 3) {
            int op;
            printf("Операция (1-запись в dat.txt, 2-чтение из dat.txt, 3-график, 4-макс, "
                   "5-описание, 6-точки, 7-двумерный массив, 8-размах): ");
            scanf("%d", &op);
            z2_action(f, fnum, op);
        } else if (choice == 4) {
            int n;
            double x[500];
            double result = 0.0;
            printf("Введите n (1..500): ");
            scanf("%d", &n);
            if (n < 1 || n > 500) {
                printf("Ошибка: n должно быть в диапазоне от 1 до 500\n");
            } else {
                for (int i = 0; i < n; i++) {
                    printf("x[%d] = ", i);
                    scanf("%lf", &x[i]);
                }
                if (calculate(f, x, n, &result) == 1) {
                    printf("Среднее между 1-м и 2-м отрицательными значениями f(x[i]): %.6lf\n", result);
                } else {
                    printf("Невозможно вычислить среднее между 1-м и 2-м отрицательными элементами\n");
                }
            }
        }
    } while (choice != 0);

    return 0;
}

double z1_Y(double x) {
    if (x <= 0.0) return 0.0 / 0.0;
    double val = fabs(sqrt(pow(x, 3.0)));
    if (val <= 0.0) return 0.0 / 0.0;
    return log(val);
}

double z1_V(double x) {
    if (x > 1.0) {
        double arg = x * x - 1.0;
        if (cos(arg) == 0.0) return 0.0 / 0.0;
        double t = tan(arg);
        if (t < 0.0) return 0.0 / 0.0;
        return sqrt(t);
    }
    if (x >= 0.0 && x <= 1.0) return -2.0 * x;
    return exp(cos(x));
}

double z1_S(double x) {
    if (x + 1.0 == 0.0) return 0.0 / 0.0;
    double u = (x - 1.0) / (x + 1.0);
    return u + pow(u, 3) / 3.0 + pow(u, 5) / 5.0 + pow(u, 7) / 7.0;
}

void z1_tabulate(double (*f)(double), double xn, double xk, double h) {
    for (double x = xn; x <= xk + 0.0000001; x += h) {
        double y = f(x);
        if (y != y || isinf(y)) {
            printf("x = %8.3lf | y = N/A\n", x);
        } else {
            printf("x = %8.3lf | y = %10.4lf\n", x, y);
        }
    }
}

void z2_action(double (*f)(double), int idx, int op) {
    if (op == 1) {
        double x;
        printf("Введите x: ");
        scanf("%lf", &x);
        FILE *fp = fopen("dat.txt", "a");
        if (fp == NULL) {
            printf("Ошибка открытия файла dat.txt\n");
            return;
        }
        double y = f(x);
        if (y != y || isinf(y)) {
            fprintf(fp, "%d, %.6lf, N/A\n", idx, x);
            printf("Записано в dat.txt: %d, %.6lf, N/A\n", idx, x);
        } else {
            fprintf(fp, "%d, %.6lf, %.6lf\n", idx, x, y);
            printf("Записано в dat.txt: %d, %.6lf, %.6lf\n", idx, x, y);
        }
        fclose(fp);
    } else if (op == 2) {
        FILE *fp = fopen("dat.txt", "r");
        if (fp == NULL) {
            printf("Файл dat.txt не найден\n");
            return;
        }
        double x;
        int found = 0;
        while (fscanf(fp, "%lf", &x) == 1) {
            double y = f(x);
            if (y != y || isinf(y)) {
                printf("x = %10.4lf -> N/A\n", x);
            } else {
                printf("x = %10.4lf -> %.6lf\n", x, y);
            }
            found = 1;
        }
        if (found == 0) {
            printf("В dat.txt нет чисел для расчёта\n");
        }
        fclose(fp);
    } else if (op == 3) {
        int w = 60;
        int h = 20;
        char screen[60][20];
        double x0, x1;
        printf("Введите границы x0 и x1 (x0 < x1): ");
        scanf("%lf %lf", &x0, &x1);
        if (x0 >= x1) {
            printf("Ошибка: должно быть x0 < x1\n");
            return;
        }

        double y[60];
        int ok[60];
        double ymin = 0.0, ymax = 0.0;
        int has_val = 0;
        double hx = (x1 - x0) / (w - 1);

        for (int i = 0; i < w; i++) {
            double xv = x0 + i * hx;
            double yv = f(xv);
            if (isinf(yv) == 0 && yv == yv && fabs(yv) < 1000000.0) {
                y[i] = yv;
                ok[i] = 1;
                if (has_val == 0) {
                    ymin = yv;
                    ymax = yv;
                    has_val = 1;
                } else {
                    if (yv < ymin) ymin = yv;
                    if (yv > ymax) ymax = yv;
                }
            } else {
                y[i] = 0.0;
                ok[i] = 0;
            }
        }

        if (has_val == 0) {
            printf("На заданном интервале нет конечных значений функции\n");
            return;
        }

        if (fabs(ymax - ymin) < 0.0000001) {
            ymin = ymin - 1.0;
            ymax = ymax + 1.0;
        }

        double hy = (ymax - ymin) / (h - 1);
        double ry = (ymax - 0.0) / hy;
        double rx = (0.0 - x0) / hx;

        int yz;
        if (ry >= 0.0) yz = (int)(ry + 0.5);
        else yz = (int)(ry - 0.5);

        int xz;
        if (rx >= 0.0) xz = (int)(rx + 0.5);
        else xz = (int)(rx - 0.5);

        for (int j = 0; j < h; j++) {
            for (int i = 0; i < w; i++) {
                if (j == yz && i == xz && yz >= 0 && yz < h && xz >= 0 && xz < w) {
                    screen[i][j] = '+';
                } else if (j == yz && yz >= 0 && yz < h) {
                    screen[i][j] = '-';
                } else if (i == xz && xz >= 0 && xz < w) {
                    screen[i][j] = '|';
                } else {
                    screen[i][j] = ' ';
                }
            }
        }

        for (int i = 0; i < w; i++) {
            if (ok[i] == 1) {
                double rj = (ymax - y[i]) / hy;
                int j;
                if (rj >= 0.0) j = (int)(rj + 0.5);
                else j = (int)(rj - 0.5);
                if (j >= 0 && j < h) {
                    screen[i][j] = '*';
                }
            }
        }

        printf("\nГрафик на [%.2lf; %.2lf] (y от %.2lf до %.2lf):\n", x0, x1, ymin, ymax);
        for (int j = 0; j < h; j++) {
            for (int i = 0; i < w; i++) {
                putchar(screen[i][j]);
            }
            putchar('\n');
        }
    } else if (op == 4) {
        double a, b, eps;
        printf("Введите a, b, eps (eps > 0): ");
        scanf("%lf %lf %lf", &a, &b, &eps);
        if (eps <= 0.0) {
            printf("Ошибка: точность eps должна быть больше 0\n");
            return;
        }
        double phi = (1.0 + sqrt(5.0)) / 2.0;
        while (fabs(b - a) > eps) {
            double x1 = b - (b - a) / phi;
            double x2 = a + (b - a) / phi;
            if (f(x1) < f(x2)) a = x1;
            else b = x2;
        }
        double xm = (a + b) / 2.0;
        double ym = f(xm);
        if (ym != ym || isinf(ym)) printf("Максимум не найден (значение не определено)\n");
        else printf("Максимум при x = %.6lf: y = %.6lf\n", xm, ym);
    } else if (op == 5) {
        double a, b;
        printf("Введите a и b: ");
        scanf("%lf %lf", &a, &b);
        double y1 = f(a), y2 = f(b);
        if (y1 != y1 || y2 != y2 || isinf(y1) || isinf(y2)) {
            printf("На границах интервала функция не определена\n");
            return;
        }
        if (y1 < y2) printf("Возрастает на отрезке\n");
        else if (y1 > y2) printf("Убывает на отрезке\n");
        else printf("Значения на концах равны\n");
        if ((y1 < 0 && y2 > 0) || (y1 > 0 && y2 < 0)) printf("Знакопеременная\n");
        double ya = f(a), yma = f(-a);
        if (ya == ya && yma == yma && isinf(ya) == 0 && isinf(yma) == 0 && fabs(ya - yma) < 0.00001) {
            printf("Симметрична (чётная)\n");
        }
    } else if (op == 6) {
        double a, b, h;
        printf("Введите a, b, h (h > 0): ");
        scanf("%lf %lf %lf", &a, &b, &h);
        if (h <= 0.0 || a > b) {
            printf("Ошибка параметров интервала или шага\n");
            return;
        }
        for (double x = a; x <= b + 0.0000001; x += h) {
            double y = f(x);
            if (y != y || isinf(y)) printf("(%.3lf; N/A)\n", x);
            else printf("(%.3lf; %.4lf)\n", x, y);
        }
    } else if (op == 7) {
        double a, b, h, arr[500][2];
        int n = 0;
        printf("Введите a, b, h (h > 0): ");
        scanf("%lf %lf %lf", &a, &b, &h);
        if (h <= 0.0 || a > b) {
            printf("Ошибка параметров интервала или шага\n");
            return;
        }
        for (double x = a; x <= b + 0.0000001 && n < 500; x += h) {
            double y = f(x);
            arr[n][0] = x;
            arr[n][1] = y;
            if (y != y || isinf(y)) printf("[%d] x = %8.3lf | y = N/A\n", n, arr[n][0]);
            else printf("[%d] x = %8.3lf | y = %10.4lf\n", n, arr[n][0], arr[n][1]);
            n++;
        }
    } else if (op == 8) {
        double a, b;
        printf("Введите a и b (a <= b): ");
        scanf("%lf %lf", &a, &b);
        if (a > b) {
            printf("Ошибка: a должно быть <= b\n");
            return;
        }
        double ymin = 0.0, ymax = 0.0;
        int has_val = 0;
        for (int i = 0; i <= 100; i++) {
            double y = f(a + i * (b - a) / 100.0);
            if (isinf(y) == 0 && y == y) {
                if (has_val == 0) {
                    ymin = y;
                    ymax = y;
                    has_val = 1;
                } else {
                    if (y < ymin) ymin = y;
                    if (y > ymax) ymax = y;
                }
            }
        }
        if (has_val == 0) printf("Размах по x: %.4lf, по y: N/A\n", b - a);
        else printf("Размах по x: %.4lf, по y: %.4lf\n", b - a, ymax - ymin);
    }
}

int calculate(double (*prtf)(double), double *x, int n, double *result) {
    if (prtf == NULL || x == NULL || n <= 0 || result == NULL) {
        *result = 0.0 / 0.0;
        return 0;
    }

    int first_neg = -1;
    int second_neg = -1;

    for (int i = 0; i < n; i++) {
        double val = prtf(x[i]);
        if (val < 0.0) {
            if (first_neg == -1) {
                first_neg = i;
            } else {
                second_neg = i;
                break;
            }
        }
    }

    if (first_neg == -1 || second_neg == -1 || second_neg - first_neg <= 1) {
        *result = 0.0 / 0.0;
        return 0;
    }

    double sum = 0.0;
    int count = 0;
    for (int i = first_neg + 1; i < second_neg; i++) {
        double val = prtf(x[i]);
        if (val == val && isinf(val) == 0) {
            sum += val;
            count++;
        }
    }

    if (count == 0) {
        *result = 0.0 / 0.0;
        return 0;
    }

    *result = sum / count;
    return 1;
}
