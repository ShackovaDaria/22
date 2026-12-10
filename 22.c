#include <stdio.h>
#include <math.h>
#include <locale.h>

double z1_Y(double x);
double z1_V(double x);
double z1_S(double x);
void z1_tabulate(double (*f)(double), double xn, double xk, double h);
void z2_action(double (*f)(double), int idx, int op);
void calculate(double (*prtf)(double), double *x, int n);

int main() {
    setlocale(LC_ALL, "Russian");

    int choice;
    do {
        printf("\n--- МЕНЮ ---\n");
        printf("1. Вычислить значение функции\n");
        printf("2. Табулировать функцию (Задание 1)\n");
        printf("3. Операция 1-8 (Задание 2)\n");
        printf("4. Расчёт по массиву через calculate (Задание 3)\n");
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
            if (y != y || isinf(y)) printf("Не определена\n");
            else printf("Результат = %.6lf\n", y);
        } else if (choice == 2) {
            double xn, xk, h;
            printf("Введите xn, xk, h: ");
            scanf("%lf %lf %lf", &xn, &xk, &h);
            z1_tabulate(f, xn, xk, h);
        } else if (choice == 3) {
            int op;
            printf("Операция (1-запись значения, 2-расчёт по списку чисел, 3-график, 4-макс, "
                   "5-описание, 6-точки, 7-двумерный массив, 8-размах): ");
            scanf("%d", &op);
            z2_action(f, fnum, op);
        } else if (choice == 4) {
            int n;
            double x[500];
            printf("Введите n (1..500): ");
            scanf("%d", &n);
            for (int i = 0; i < n; i++) {
                printf("x[%d] = ", i);
                scanf("%lf", &x[i]);
            }
            calculate(f, x, n);
        }
    } while (choice != 0);

    return 0;
}

double z1_Y(double x) {
    if (x <= 0.0) return 0.0;
    double val = fabs(sqrt(pow(x, 3.0)));
    if (val <= 0.0) return 0.0;
    return log(val);
}

double z1_V(double x) {
    if (x > 1.0) {
        double arg = x * x - 1.0;
        if (fabs(cos(arg)) < 1e-12) return 0.0;
        double t = tan(arg);
        if (t < 0.0) return 0.0;
        return sqrt(t);
    }
    if (x >= 0.0 && x <= 1.0) return -2.0 * x;
    return exp(cos(x));
}

double z1_S(double x) {
    if (fabs(x + 1.0) < 1e-12) return 0.0;
    double u = (x - 1.0) / (x + 1.0);
    return u + pow(u, 3) / 3.0 + pow(u, 5) / 5.0 + pow(u, 7) / 7.0;
}

void z1_tabulate(double (*f)(double), double xn, double xk, double h) {
    for (double x = xn; x <= xk + 1e-9; x += h) {
        double y = f(x);
        if (y != y || isinf(y)) printf("x = %8.3lf | y = N/A\n", x);
        else printf("x = %8.3lf | y = %10.4lf\n", x, y);
    }
}

void z2_action(double (*f)(double), int idx, int op) {
    if (op == 1) {
        double x;
        printf("Введите x: ");
        scanf("%lf", &x);
        printf("Функция %d, x = %.4lf, y = %.4lf\n", idx, x, f(x));
    } else if (op == 2) {
        int k;
        double x;
        printf("Сколько значений x ввести: ");
        scanf("%d", &k);
        for (int i = 0; i < k; i++) {
            printf("x[%d] = ", i);
            scanf("%lf", &x);
            printf("x = %.4lf -> %.4lf\n", x, f(x));
        }
    } else if (op == 3) {
        double x0, x1;
        printf("Введите x0 и x1: ");
        scanf("%lf %lf", &x0, &x1);
        double hx = (x1 - x0) / 39.0;
        for (int i = 0; i < 40; i++) {
            double x = x0 + i * hx;
            printf("x=%6.2lf | %10.3lf\n", x, f(x));
        }
    } else if (op == 4) {
        double a, b, eps;
        printf("Введите a, b, eps: ");
        scanf("%lf %lf %lf", &a, &b, &eps);
        double phi = (1.0 + sqrt(5.0)) / 2.0;
        while (fabs(b - a) > eps) {
            double x1 = b - (b - a) / phi;
            double x2 = a + (b - a) / phi;
            if (f(x1) < f(x2)) a = x1;
            else b = x2;
        }
        double xm = (a + b) / 2.0;
        printf("Максимум при x = %.6lf: y = %.6lf\n", xm, f(xm));
    } else if (op == 5) {
        double a, b;
        printf("Введите a и b: ");
        scanf("%lf %lf", &a, &b);
        double y1 = f(a), y2 = f(b);
        if (y1 < y2) printf("Возрастает на отрезке\n");
        else if (y1 > y2) printf("Убывает на отрезке\n");
        else printf("Значения на концах равны\n");
        if ((y1 < 0 && y2 > 0) || (y1 > 0 && y2 < 0)) printf("Знакопеременная\n");
        if (fabs(f(a) - f(-a)) < 1e-5) printf("Симметрична (чётная)\n");
    } else if (op == 6) {
        double a, b, h;
        printf("Введите a, b, h: ");
        scanf("%lf %lf %lf", &a, &b, &h);
        for (double x = a; x <= b + 1e-9; x += h) {
            printf("(%.3lf; %.4lf)\n", x, f(x));
        }
    } else if (op == 7) {
        double a, b, h, arr[500][2];
        int n = 0;
        printf("Введите a, b, h: ");
        scanf("%lf %lf %lf", &a, &b, &h);
        for (double x = a; x <= b + 1e-9 && n < 500; x += h) {
            arr[n][0] = x;
            arr[n][1] = f(x);
            printf("[%d] x = %8.3lf | y = %10.4lf\n", n, arr[n][0], arr[n][1]);
            n++;
        }
    } else if (op == 8) {
        double a, b;
        printf("Введите a и b: ");
        scanf("%lf %lf", &a, &b);
        double ymin = f(a), ymax = f(a);
        for (int i = 1; i <= 100; i++) {
            double y = f(a + i * (b - a) / 100.0);
            if (!isinf(y)) {
                if (y < ymin) ymin = y;
                if (y > ymax) ymax = y;
            }
        }
        printf("Размах по x: %.4lf, по y: %.4lf\n", b - a, ymax - ymin);
    }
}

void calculate(double (*prtf)(double), int idx, double *x, int n) {
    for (int i = 0; i < n; i++) {
        printf("x[%d] = %.4lf -> %.6lf\n", i, x[i], prtf(x[i]));
    }
}