/* ДЗ к лаб. 19, задание 3: запись в файл полей структуры «Киносеанс» (задание 3 лаб. 18) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MIN_N    5
#define MAX_N    10
#define N_GENRES 5

typedef struct {
    char filmname[64];   /* название фильма (без пробелов) */
    char genre[32];      /* жанр */
    int day, month, year;
    int hour, minute;
    int budg;            /* бюджет */
} kinoseans;

static const char *genres[N_GENRES] = {"боевик", "триллер", "комедия", "драма", "мелодрама"};

/* Готовые данные (пример из задания) */
static const kinoseans demo[10] = {
    {"Свидание", "боевик", 11, 11, 2018, 22, 40, 19169},
    {"Домик_в_лесу", "триллер", 4, 6, 2018, 6, 22, 24464},
    {"Западня", "комедия", 5, 5, 2018, 1, 27, 9961},
    {"Сердечный_друг", "драма", 11, 7, 2018, 14, 27, 5436},
    {"Мгла", "мелодрама", 21, 10, 2018, 14, 33, 292},
    {"Башня", "боевик", 22, 9, 2018, 20, 38, 19895},
    {"Любовь", "триллер", 17, 6, 2018, 11, 18, 1869},
    {"Цветы_для_тебя", "комедия", 22, 11, 2018, 19, 55, 9894},
    {"Голубые_глаза", "драма", 23, 3, 2018, 2, 33, 17673},
    {"7_сестер", "мелодрама", 14, 9, 2018, 7, 53, 6868}
};

/* Ввод оборван: завершаем программу */
static void fatal_input(void)
{
    printf("\nВвод прерван\n");
    exit(1);
}

static void read_line(const char *prompt, char *buf, int size)
{
    printf("%s", prompt);
    if (!fgets(buf, size, stdin)) fatal_input();
    buf[strcspn(buf, "\r\n")] = '\0';
}

static int read_int(const char *prompt, int min, int max)
{
    char line[64];
    int v;
    for (;;) {
        read_line(prompt, line, sizeof line);
        if (sscanf(line, "%d", &v) == 1 && v >= min && v <= max) return v;
        printf("  Ошибка: введите число от %d до %d\n", min, max);
    }
}

/* Заполнение полей одной записи с клавиатуры */
static void read_kinoseans(kinoseans *k)
{
    char line[128];

    for (;;) {
        read_line("  Название фильма: ", line, sizeof line);
        if (line[0] != '\0') break;
        printf("  Ошибка: название не может быть пустым\n");
    }
    strncpy(k->filmname, line, sizeof k->filmname - 1);
    k->filmname[sizeof k->filmname - 1] = '\0';
    for (char *p = k->filmname; *p; p++)      /* в файле строка не должна содержать пробелов */
        if (*p == ' ') *p = '_';

    printf("  Жанр:");
    for (int i = 0; i < N_GENRES; i++) printf(" %d - %s;", i + 1, genres[i]);
    printf("\n");
    strcpy(k->genre, genres[read_int("  Номер жанра: ", 1, N_GENRES) - 1]);

    for (;;) {
        read_line("  Дата сеанса (ДД.ММ.ГГГГ): ", line, sizeof line);
        if (sscanf(line, "%d.%d.%d", &k->day, &k->month, &k->year) == 3 &&
            k->day >= 1 && k->day <= 31 && k->month >= 1 && k->month <= 12 &&
            k->year >= 1900 && k->year <= 2100)
            break;
        printf("  Ошибка: формат ДД.ММ.ГГГГ\n");
    }
    for (;;) {
        read_line("  Время сеанса (ЧЧ:ММ): ", line, sizeof line);
        if (sscanf(line, "%d:%d", &k->hour, &k->minute) == 2 &&
            k->hour >= 0 && k->hour <= 23 && k->minute >= 0 && k->minute <= 59)
            break;
        printf("  Ошибка: формат ЧЧ:ММ\n");
    }
    k->budg = read_int("  Бюджет: ", 0, 2000000000);
}

/* Число символов UTF-8 строки (для выравнивания) */
static int utf8_len(const char *s)
{
    int n = 0;
    for (; *s; s++)
        if (((unsigned char)*s & 0xC0) != 0x80) n++;
    return n;
}

/* Запись массива структур в файл: 0 - ошибка, 1 - успех */
int writefile(char *fname, kinoseans *kino, int size)
{
    FILE *out;
    if ((out = fopen(fname, "wt")) == NULL) {      /* режим записи */
        printf("Ошибка открытия файла для записи");
        return 0;                                   /* выход с ошибкой */
    }
    for (int i = 0; i < size; i++)                  /* цикл по всем записям */
        fprintf(out, " Имя:%*s ; Жанр:%*s ; Дата:%2d:%2d:%4d; Время:%2d:%2d; Бюджет:%d\n",
                20 + (int)strlen(kino[i].filmname) - utf8_len(kino[i].filmname), kino[i].filmname,
                20 + (int)strlen(kino[i].genre) - utf8_len(kino[i].genre), kino[i].genre,
                kino[i].day, kino[i].month, kino[i].year,
                kino[i].hour, kino[i].minute, kino[i].budg);
    fclose(out);
    return 1;                                       /* успешный выход */
}

int main(void)
{
    kinoseans kino[MAX_N];
    char fname[20] = "kino.txt";
    int mode, n, ok;

    mode = read_int("1 - ввести записи с клавиатуры, 2 - использовать готовые данные: ", 1, 2);
    if (mode == 1) {
        n = read_int("Сколько записей ввести (5-10): ", MIN_N, MAX_N);
        for (int i = 0; i < n; i++) {
            printf("Запись %d:\n", i + 1);
            read_kinoseans(&kino[i]);
        }
    } else {
        n = 10;
        memcpy(kino, demo, sizeof demo);
    }

    ok = writefile(fname, kino, n);
    if (ok == 1)
        printf("Записи сохранены в файл %s\n", fname);
    else
        printf("\nЗапись в файл не выполнена\n");
    return ok == 1 ? 0 : 1;
}
