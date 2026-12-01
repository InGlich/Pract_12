
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <wchar.h>
#include <stdbool.h>
#include <stddef.h>
#include <windows.h>

#define N 10

void Task1() {
    char* pc;
    int* pi;
    double* pd;

    printf("\nЗадание 1\n");
    printf("char: %zu байт\n", sizeof(pc));
    printf("int: %zu байт\n", sizeof(pi));
    printf("double: %zu байт\n", sizeof(pd));
}

void Task2() {
    float PI = 3.14159f;
    float* p1, * p2;

    p1 = &PI;
    p2 = &PI;

    printf("\nЗадание 2\n");
    printf("p1 = %p, значение = %g\n", (void*)p1, *p1);
    printf("p2 = %p, значение = %g\n", (void*)p2, *p2);
}

void Task3() {
    int a[2] = { 5, 6 };
    int* p = a;

    printf("\nЗадание 3\n");

    printf("int:\n");
    printf("До: %p\n", (void*)p);
    p++;
    printf("После ++: %p\n", (void*)p);
    p--;
    printf("После --: %p\n", (void*)p);

    double b[2] = { 5.0, 6.0 };
    double* pd = b;

    printf("\ndouble:\n");
    printf("До: %p\n", (void*)pd);
    pd++;
    printf("После ++: %p\n", (void*)pd);
    pd--;
    printf("После --: %p\n", (void*)pd);

    char c[2] = { 'A', 'B' };
    char* pc = c;

    printf("\nchar:\n");
    printf("До: %p\n", (void*)pc);
    pc++;
    printf("После ++: %p\n", (void*)pc);
    pc--;
    printf("После --: %p\n", (void*)pc);

    long double d[2] = { 5.0L, 6.0L };
    long double* pl = d;

    printf("\nlong double:\n");
    printf("До: %p\n", (void*)pl);
    pl++;
    printf("После ++: %p\n", (void*)pl);
    pl--;
    printf("После --: %p\n", (void*)pl);

    unsigned short int e[2] = { 5, 6 };
    unsigned short int* ps = e;

    printf("\nunsigned short:\n");
    printf("До: %p\n", (void*)ps);
    ps++;
    printf("После ++: %p\n", (void*)ps);
    ps--;
    printf("После --: %p\n", (void*)ps);

    bool f[2] = { false, true };
    bool* pb = f;

    printf("\nbool:\n");
    printf("До: %p\n", (void*)pb);
    pb++;
    printf("После ++: %p\n", (void*)pb);
    pb--;
    printf("После --: %p\n", (void*)pb);
}

void Task4() {
    float a[N] = {
        1.1f, 2.2f, 3.3f, 4.4f, 5.5f,
        6.6f, 7.7f, 8.8f, 9.9f, 10.1f
    };

    float* p = a;

    printf("\nЗадание 4\n");

    printf("Адрес массива: %p\n", (void*)a);
    printf("Первый элемент: %p\n", (void*)&a[0]);
    printf("Адрес всего массива: %p\n", (void*)&a);

    printf("\nНачало: %p = %.2f\n", (void*)p, *p);

    p++;
    printf("После ++: %p = %.2f\n", (void*)p, *p);

    p = p + 4;
    printf("После +4: %p = %.2f\n", (void*)p, *p);

    p = p - 2;
    printf("После -2: %p = %.2f\n", (void*)p, *p);

    printf("\nМассив через один элемент:\n");

    for (p = a; p < a + N; p += 2) {
        printf("%.2f ", *p);
    }

    printf("\n\nМассив в обратном порядке:\n");

    for (p = a + N; p > a;) {
        p--;
        printf("%.2f ", *p);
    }

    printf("\n");
}

void PrintBytes(const void* value, size_t count) {
    const unsigned char* p = (const unsigned char*)value;

    for (size_t i = 0; i < count; i++) {
        printf("%02X ", p[i]);
    }

    printf("\n");
}

void Task5() {
    int a = 12345;
    float b = 12345.0f;
    double c = 12345.0;

    unsigned int number = 1;
    unsigned char* p = (unsigned char*)&number;

    printf("\nЗадание 5\n");

    if (*p == 1) {
        printf("Порядок байтов: little-endian\n");
    }
    else {
        printf("Порядок байтов: big-endian или другой\n");
    }

    printf("int: ");
    PrintBytes(&a, sizeof(a));

    printf("float: ");
    PrintBytes(&b, sizeof(b));

    printf("double: ");
    PrintBytes(&c, sizeof(c));
}

// Вычисление размера по адресам соседних элементов
void PrintSize(const char* name, const void* first, const void* second) {
    const unsigned char* p1 = (const unsigned char*)first;
    const unsigned char* p2 = (const unsigned char*)second;

    printf("%s: %td байт\n", name, p2 - p1);
}

void Homework() {
    char a[2];
    short int b[2];
    unsigned short int c[2];
    int d[2];
    unsigned char e[2];
    wchar_t f[2];
    long long int g[2];
    size_t h[2];
    float j[2];
    double k[2];
    signed int m[2];

    printf("\nДомашнее задание\n");

    PrintSize("char", &a[0], &a[1]);
    PrintSize("short int", &b[0], &b[1]);
    PrintSize("unsigned short int", &c[0], &c[1]);
    PrintSize("int", &d[0], &d[1]);
    PrintSize("unsigned char", &e[0], &e[1]);
    PrintSize("wchar_t", &f[0], &f[1]);
    PrintSize("long long int", &g[0], &g[1]);
    PrintSize("size_t", &h[0], &h[1]);
    PrintSize("float", &j[0], &j[1]);
    PrintSize("double", &k[0], &k[1]);
    PrintSize("signed int", &m[0], &m[1]);
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    setlocale(LC_ALL, "RUS");

    Task1();
    Task2();
    Task3();
    Task4();
    Task5();
    Homework();

    return 0;
}
