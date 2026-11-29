#define _CRT_SECURE_NO_WARNINGS
#define STR_LEN 100
#define LINE_LEN 256
#include <stdio.h>
#include <string.h>
#include <locale.h>

void task1_avg(void);
void make_out_name(char in_name[], char out_name[]);
void task2_transform(void);
void task3_winter(void);

int main(void)
{
    setlocale(LC_ALL, ".UTF-8");

    printf("--- ЗАДАНИЕ 1 ---\n");
    task1_avg();

    printf("\n--- ЗАДАНИЕ 2 (Вариант 9) ---\n");
    task2_transform();

    printf("\n--- ЗАДАНИЕ 3 (Вариант 27) ---\n");
    task3_winter();

    return 0;
}

void task1_avg(void)
{
    FILE* in;
    double a;
    double sum = 0.0;
    int n = 0;

    in = fopen("temp.txt", "rt");
    if (in == NULL)
    {
        printf("ошибка: файл temp.txt не найден в текущей папке!\n");
        return;
    }

    while (!feof(in))
    {
        if (fscanf(in, "%lf", &a) == 1)
        {
            sum += a;
            n++;
        }
        else
        {
            fgetc(in);
        }
    }

    fclose(in);

    if (n > 0)
    {
        printf("Считано чисел: %d, среднее арифметическое = %.4lf\n", n, sum / n);
    }
    else
    {
        printf("В файле temp.txt не найдено чисел.\n");
    }
}

void make_out_name(char in_name[], char out_name[])
{
    char* dot = strrchr(in_name, '.');
    if (dot != NULL)
    {
        int base_len = (int)(dot - in_name);
        strncpy(out_name, in_name, base_len);
        out_name[base_len] = '\0';
        strcat(out_name, "parity9");
        strcat(out_name, dot);
    }
    else
    {
        strcpy(out_name, in_name);
        strcat(out_name, "parity9");
    }
}

void task2_transform(void)
{
    char in_name[STR_LEN];
    char out_name[STR_LEN];
    FILE* in;
    FILE* out;
    double val;
    int count = 0;

    printf("Введите имя входного файла (например input.dat): ");
    scanf("%99s", in_name);

    in = fopen(in_name, "rt");
    if (in == NULL)
    {
        printf("Ошибка: не удалось открыть файл %s!\n", in_name);
        return;
    }

    make_out_name(in_name, out_name);
    out = fopen(out_name, "wt");
    if (out == NULL)
    {
        printf("Ошибка: не удалось создать файл %s!\n", out_name);
        fclose(in);
        return;
    }

    while (fscanf(in, "%lf", &val) == 1)
    {
        count++;
        if (count % 4 == 0)
        {
            val = val / 2.0;
        }
        fprintf(out, "%.4lf\n", val);
    }

    fclose(in);
    fclose(out);
    printf("Обработано чисел: %d. Результат записан в %s\n", count, out_name);
}

void task3_winter(void)
{
    char out_name[STR_LEN];
    char line[LINE_LEN];
    FILE* in;
    FILE* out;

    in = fopen("winter.txt", "rt");
    if (in == NULL)
    {
        printf("ошибка: файл winter.txt не найден в текущей папке!\n");
        return;
    }

    printf("введите имя выходного файла для Задания 3 (например winter_out.txt): ");
    scanf("%99s", out_name);

    out = fopen(out_name, "wt");
    if (out == NULL)
    {
        printf("Ошибка: не удалось создать файл %s!\n", out_name);
        fclose(in);
        return;
    }

    while (fgets(line, LINE_LEN, in) != NULL)
    {
        int len = (int)strlen(line);
        if (len > 0 && line[len - 1] == '\n')
        {
            len--;
        }

        if (len >= 2)
        {
            char tmp = line[0];
            line[0] = line[1];
            line[1] = tmp;
        }

        fputs(line, out);
    }

    fclose(in);
    fclose(out);
    printf("Текст из winter.txt преобразован и записан в %s\n", out_name);
}
