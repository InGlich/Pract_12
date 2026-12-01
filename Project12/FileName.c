#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stddef.h>
#include <wchar.h>
#include <stdbool.h>
#include <stdint.h>
#include <locale.h>
#include <windows.h>

#define N 10

void Task1(void) {
    char* pc = NULL;
    int* pi = NULL;
    double* pd = NULL;
    printf("\n=== Задание 1. Размеры указателей ===\n");
    printf("char*:   %zu байт\n", sizeof(pc));
    printf("int*:    %zu байт\n", sizeof(pi));
    printf("double*: %zu байт\n", sizeof(pd));
}

void Task2(void) {
    float PI = 3.14159f;
    float* p1, * p2;
    p1 = p2 = &PI;
    printf("\n=== Задание 2. Два указателя на одну переменную ===\n");
    printf("p1 = %p, *p1 = %g\n", (void*)p1, *p1);
    printf("p2 = %p, *p2 = %g\n", (void*)p2, *p2);
    printf("Оба указателя хранят один и тот же адрес.\n");
}

/* Используем массивы, чтобы p++ и p-- не выходили за допустимые границы. */
#define SHOW_SHIFT(type, label, first_value, second_value) do { \
    type values[2] = {(first_value), (second_value)}; \
    type *p = &values[0]; \
    printf("%-20s начало %p", (label), (void *)p); \
    p++; \
    printf(" -> p++ %p", (void *)p); \
    p--; \
    printf(" -> p-- %p ; шаг = %zu байт\n", (void *)p, sizeof(values[0])); \
} while (0)

void Task3(void) {
    printf("\n=== Задание 3. Арифметика указателей ===\n");
    SHOW_SHIFT(int, "int", 5, 6);
    SHOW_SHIFT(double, "double", 5.0, 6.0);
    SHOW_SHIFT(char, "char", 'A', 'B');
    SHOW_SHIFT(long double, "long double", 5.0L, 6.0L);
    SHOW_SHIFT(unsigned short int, "unsigned short int", 5, 6);
    SHOW_SHIFT(_Bool, "_Bool", 0, 1);
    printf("При изменении указателя меняется адрес, а не значение переменной.\n");
}

void Task4(void) {
    float array[N] = { 1.1f, 2.2f, 3.3f, 4.4f, 5.5f,
                      6.6f, 7.7f, 8.8f, 9.9f, 10.1f };
    float* ptr_a = array;
    printf("\n=== Задание 4. Перемещение по массиву ===\n");
    printf("array      = %p\n", (void*)array);
    printf("&array[0]  = %p\n", (void*)&array[0]);
    printf("&array     = %p\n", (void*)&array);
    printf("Адреса совпадают, но тип указателя &array отличается.\n");

    printf("начало:  %p -> %.2f\n", (void*)ptr_a, *ptr_a);
    ptr_a++;
    printf("p++:    %p -> %.2f\n", (void*)ptr_a, *ptr_a);
    ptr_a = ptr_a + 4;
    printf("p=p+4:  %p -> %.2f\n", (void*)ptr_a, *ptr_a);
    ptr_a = ptr_a - 2;
    printf("p=p-2:  %p -> %.2f\n", (void*)ptr_a, *ptr_a);

    printf("Вперёд, шаг 2:\n");
    for (ptr_a = array; ptr_a < array + N; ptr_a += 2)
        printf("%p -> %.2f\n", (void*)ptr_a, *ptr_a);

    printf("Назад, шаг 1:\n");
    for (ptr_a = array + N; ptr_a != array;) {
        --ptr_a;
        printf("%p -> %.2f\n", (void*)ptr_a, *ptr_a);
    }
}

void PrintBytes(const void* value, size_t byte_count) {
    const unsigned char* p = (const unsigned char*)value;
    for (size_t i = 0; i < byte_count; ++i)
        printf("%02X ", (unsigned int)p[i]);
    printf("\n");
}

void Task5(void) {
    unsigned int endian_test = 1u;
    const unsigned char* first_byte = (const unsigned char*)&endian_test;
    int a = 12345;
    float b = 12345.0f;
    double c = 12345.0;

    printf("\n ===\n");
    if (*first_byte == 1u)
        printf("Порядок байтов: )\n");
    else
        printf("Порядок байтов: \n");

    printf("int    12345:   ");
    PrintBytes(&a, sizeof(a));
    printf("float  12345.0: ");
    PrintBytes(&b, sizeof(b));
    printf("double 12345.0: ");
    PrintBytes(&c, sizeof(c));
}

#define PRINT_TYPE_SIZE(type, name) do { \
    type values[2] = {0}; \
    uintptr_t first = (uintptr_t)(void *)&values[0]; \
    uintptr_t second = (uintptr_t)(void *)&values[1]; \
    printf("%-22s %zu байт\n", (name), (size_t)(second - first)); \
} while (0)

void Homework(void) {
    printf("\n=== Домашнее задание. Размеры типов без sizeof ===\n");
    PRINT_TYPE_SIZE(char, "char");
    PRINT_TYPE_SIZE(short int, "short int");
    PRINT_TYPE_SIZE(unsigned short int, "unsigned short int");
    PRINT_TYPE_SIZE(int, "int");