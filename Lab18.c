#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include <locale.h>



typedef struct point {
    float x;
    float y;
    char name;
} Point;



void put_point(Point z) {
    printf("point %c (%.1f, %.1f)", z.name, z.x, z.y);
}

float dist(Point z, Point w) {
    return sqrtf((w.x - z.x) * (w.x - z.x) + (w.y - z.y) * (w.y - z.y));
}

Point mid_point(Point z, Point w) {
    Point m;
    m.name = 'M';
    m.x = (z.x + w.x) / 2.0f;
    m.y = (z.y + w.y) / 2.0f;
    return m;
}

int get_quarter(Point z) {
    if (z.x > 0 && z.y > 0) return 1;
    if (z.x < 0 && z.y > 0) return 2;
    if (z.x < 0 && z.y < 0) return 3;
    if (z.x > 0 && z.y < 0) return 4;
    return 0;
}



void print_time_window(void) {
    struct tm* mytime;
    time_t t = time(NULL);
    mytime = localtime(&t);

    char time_str[100];
    char task6_str[100];

    sprintf(time_str, "Текущее время: %02d:%02d:%02d",
        mytime->tm_hour, mytime->tm_min, mytime->tm_sec);




    int now_minutes = mytime->tm_hour * 60 + mytime->tm_min;
    int pair1_start = 8 * 60 + 30;

    if (now_minutes >= pair1_start) {
        int diff = now_minutes - pair1_start;
        sprintf(task6_str, "С первой пары (08:30) прошло %d ч. %d мин.", diff / 60, diff % 60);
    }

    else {
        int diff = pair1_start - now_minutes;
        sprintf(task6_str, "До первой пары (08:30) осталось %d ч. %d мин.", diff / 60, diff % 60);
    }

    int width = 80;
    int height = 10;

    printf("\n");
    for (int row = 0; row < height; row++) {
        if (row == 0 || row == height - 1) {
            for (int col = 0; col < width; col++) putchar('*');
            putchar('\n');
        }
        else if (row == 4 || row == 5) {
            const char* text = (row == 4) ? time_str : task6_str;
            int len = (int)strlen(text);
            int left_stars = (width - len - 2) / 2;
            int right_stars = width - len - 2 - left_stars;

            for (int c = 0; c < left_stars; c++) putchar('*');
            printf(" %s ", text);
            for (int c = 0; c < right_stars; c++) putchar('*');
            putchar('\n');
        }
        else {
            putchar('*');
            for (int c = 1; c < width - 1; c++) putchar(' ');
            putchar('*');
            putchar('\n');

        }
    }
}


typedef struct date {
    int day;
    int month;
    int year;
} Date;

typedef struct employee {
    char surname[40];
    char name[40];
    char patronymic[40];
    char position[50];
    double salary;
    Date birth;
} Employee;


void input_employee(Employee* e) {
    printf("Введите фамилию: ");
    scanf("%39s", e->surname);
    printf("Введите имя: ");
    scanf("%39s", e->name);
    printf("Введите отчество: ");
    scanf("%39s", e->patronymic);
    printf("Введите должность: ");
    scanf("%49s", e->position);
    printf("Введите зарплату (руб.): ");
    scanf("%lf", &e->salary);
    printf("Введите дату рождения (день месяц год через пробел): ");
    scanf("%d %d %d", &e->birth.day, &e->birth.month, &e->birth.year);
}

void print_employee(Employee e) {
    printf("ФИО: %s %s %s | Должность: %s | Зарплата: %.2lf руб. | Дата рождения: %02d.%02d.%04d\n",
        e.surname, e.name, e.patronymic, e.position, e.salary,
        e.birth.day, e.birth.month, e.birth.year);
}

int main(void) {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    printf("ЗАДАНИЕ 1: Точки на плоскости\n");
    Point a, b;
    a.name = 'A';
    b.name = 'B';

    printf("Введите координаты точки A (x y): ");
    scanf("%f %f", &a.x, &a.y);

    printf("Введите координаты точки B (x y): ");
    scanf("%f %f", &b.x, &b.y);

    printf("Введены точки: ");
    put_point(a);
    printf(" и ");
    put_point(b);
    printf("\n");
    printf("Расстояние между точками A и B: %.2f\n", dist(a, b));

    Point m = mid_point(a, b);
    printf("Середина отрезка AB: ");
    put_point(m);
    printf("\n");

    int q = get_quarter(m);
    if (q != 0) {
        printf("Точка середины M находится в %d-й координатной четверти.\n", q);
    }
    else {
        printf("Точка середины M лежит на координатной оси.\n");
    }


    printf("\nЗАДАНИЕ 2: Системное время и расчет по варианту 6\n");
    print_time_window();

    printf("\nЗАДАНИЕ 3 (Вариант 6): Запись 'Сотрудник'\n");
    Employee emp;
    input_employee(&emp);


    printf("\nВведенные данные:\n");
    print_employee(emp);

    printf("\nПроверка условия (сотрудники, рожденные в мае):\n");
    if (emp.birth.month == 5) {
        print_employee(emp);
    }
    else {
        printf("Сотрудник %s %s %s родился не в мае (месяц рождения: %d).\n",
            emp.surname, emp.name, emp.patronymic, emp.birth.month);
    }


    return 0;
}
