#define _CRT_SECURE_NO_DEPRECATE
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

#define N 100

// задание 1
double* full_elements(double* ptr_array, int n)
{
    int i;
    srand((unsigned)time(NULL));
    for (i = 0; i < n; i++)
    {
        ptr_array[i] = -10 + rand() % 41;
    }
    return ptr_array;
}

int put_elements(double* ptr_array, int n)
{
    int i;
    printf("Элементы массива:\n");
    for (i = 0; i < n; i++)
    {
        printf("a[%d] = %.1f\n", i, ptr_array[i]);
    }
    return n;
}

double* calc_elements(double* ptr_array, int n)
{
    int i;
    for (i = 0; i < n; i++)
    {
        ptr_array[i] = ptr_array[i] * 2;
    }
    return ptr_array;
}

// задание 2
double sum_elements(double* ptr_array, int begin, int end)
{
    double sum = 0;
    int i;
    for (i = begin; i <= end; i++)
    {
        sum += ptr_array[i];
    }
    return sum;
}

int find_element(double* ptr_array, int n, double element)
{
    int i;
    for (i = 0; i < n; i++)
    {
        if (ptr_array[i] == element)
        {
            return i;
        }
    }
    return -1;
}

// задание 3
int find_min_index(double* ptr_array, int n)
{
    int i;
    int min_index = 0;
    for (i = 1; i < n; i++)
    {
        if (ptr_array[i] < ptr_array[min_index])
        {
            min_index = i;
        }
    }
    return min_index;
}

// дз 1)
double find_min_in_range(double* ptr_array, int n, double A, double B)
{
    int i;
    double min = 0;
    int found = 0;

    for (i = 0; i < n; i++)
    {
        if (ptr_array[i] >= A && ptr_array[i] <= B)
        {
            if (found == 0)
            {
                min = ptr_array[i];
                found = 1;
            }
            else if (ptr_array[i] < min)
            {
                min = ptr_array[i];
            }
        }
    }

    if (found == 0)
    {
        printf("В интервале [%.1f, %.1f] элементов не найдено!\n", A, B);
        return 0;
    }

    return min;
}

int main()
{
    setlocale(LC_ALL, "rus");
    double array[N];
    int size;
    int begin, end;
    double element;
    double A, B;
    int min_idx;
    double min_in_range;

    printf("Введите размер массива (не больше %d): ", N);
    scanf("%d", &size);

    if (size <= 0 || size > N)
    {
        printf("Неверный размер массива!\n");
        return 1;
    }

    // задание 1
    printf("\nЗадание 1\n");
    full_elements(array, size);
    put_elements(array, size);

    printf("\nПосле обработки (увеличение вдвое):\n");
    calc_elements(array, size);
    put_elements(array, size);

    // задание 2
    printf("\nЗадание 2\n");
    printf("Введите начальный индекс begin: ");
    scanf("%d", &begin);
    printf("Введите конечный индекс end: ");
    scanf("%d", &end);

    if (begin < 0 || end >= size || begin > end)
    {
        printf("Неверный диапазон индексов!\n");
    }
    else
    {
        printf("Сумма элементов от %d до %d = %.1f\n", begin, end, sum_elements(array, begin, end));
    }

    printf("Введите значение для поиска: ");
    scanf("%lf", &element);

    int found_idx = find_element(array, size, element);
    if (found_idx != -1)
    {
        printf("Элемент %.1f найден по индексу %d\n", element, found_idx);
    }
    else
    {
        printf("Элемент %.1f не найден в массиве\n", element);
    }

    // задание 3
    printf("\nЗадание 3. 1)\n");
    min_idx = find_min_index(array, size);
    printf("Индекс минимального элемента: %d\n", min_idx);
    printf("Значение минимального элемента: %.1f\n", array[min_idx]);

    // дз 7)
    printf("\nИндивидуальное задание. 7)\n");
    printf("Введите нижнюю границу интервала A: ");
    scanf("%lf", &A);
    printf("Введите верхнюю границу интервала B: ");
    scanf("%lf", &B);

    min_in_range = find_min_in_range(array, size, A, B);
    int has_in_range = 0;
    int i;
    for (i = 0; i < size; i++)
    {
        if (array[i] >= A && array[i] <= B)
        {
            has_in_range = 1;
            break;
        }
    }

    if (has_in_range)
    {
        printf("Минимальное значение в интервале [%.1f, %.1f] = %.1f\n", A, B, min_in_range);
    }

    return 0;
}