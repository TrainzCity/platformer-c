#include <stdio.h>
#include "../forms.h"

#define ASSERT(c) \
    if (c) \
        printf("OK\n"); \
    else \
        printf("fail\n");

//проверка создания пустой формы
void test_create_form_empty()
{
    printf("test_create_form_empty\n");
    form_t f = create_form(NULL, 0);
    ASSERT(f.parts == NULL);
    ASSERT(f.count == 0);
    form_free(&f);
}
//проверка работы создание формы с одним прямоугольником, проверка записи данных
void test_create_form_single()
{
    printf("test_create_form_single\n");
    int parts[] = { 5, 10, 20, 30 };
    form_t f = create_form(parts, 1);
    ASSERT(f.parts != NULL);
    ASSERT(f.count == 1);
    ASSERT(f.parts[0].x == 5);
    ASSERT(f.parts[0].y == 10);
    ASSERT(f.parts[0].w == 20);
    ASSERT(f.parts[0].h == 30);
    form_free(&f);
}
//проверка создания формы с несколькими прямоугольниками, проверка записи данных
void test_create_form_multiple()
{
    printf("test_create_form_multiple\n");
    int parts[] = { 0, 0, 10, 10, 20, 10, 50, 40};
    form_t f = create_form(parts, 2);
    ASSERT(f.parts != NULL);
    ASSERT(f.count == 2);
    ASSERT(f.parts[0].x == 0);
    ASSERT(f.parts[0].y == 0);
    ASSERT(f.parts[0].w == 10);
    ASSERT(f.parts[0].h == 10);
    ASSERT(f.parts[1].x == 20);
    ASSERT(f.parts[1].y == 10);
    ASSERT(f.parts[1].w == 50);
    ASSERT(f.parts[1].h == 40);
    form_free(&f);
}
//проверка работы функции пересечения на форме с одним прямоугольником
void test_intersects_rect()
{
    printf("test_intersects_rect\n");
    int parts[] = { 0, 0, 10, 10 };
    form_t f = create_form(parts, 1);
    ASSERT(form_intersects_rect(&f, 100, 200, 105, 205, 5, 5) == 1); // пересекаются первый слева второй справа
    ASSERT(form_intersects_rect(&f, 100, 200, 95, 195, 20, 20) == 1); // пересекаются первый справа второй слева
    ASSERT(form_intersects_rect(&f, 100, 200, 80, 180, 20, 20) == 0); // касаются сверху
    ASSERT(form_intersects_rect(&f, 100, 200, 110, 200, 5, 5) == 0); // касание справа
    ASSERT(form_intersects_rect(&f, 100, 200, 90, 200, 10, 10) == 0); // касание слева
    ASSERT(form_intersects_rect(&f, 100, 200, 100, 200, 10, 10) == 1); // совпадают
    ASSERT(form_intersects_rect(&f, 100, 200, 120, 220, 5, 5) == 0); // не пересекаются
    ASSERT(form_intersects_rect(&f, 100, 200, 110, 210, 5, 5) == 0); // касание в одной точке
    form_free(&f);
}
//проверка работы функции пересечения формы с несколькими прямоугольников с одним прямоугольником
void test_intersects_rect_multi()
{
    printf("test_intersects_rect_multi\n");
    int parts[] = { 0, 0, 10, 10, 20, 10, 50, 40};
    form_t f = create_form(parts, 2);
    ASSERT(form_intersects_rect(&f, 0, 0, 2, 2, 5, 5) == 1); //попадание в первую часть
    ASSERT(form_intersects_rect(&f, 0, 0, 30, 20, 10, 10) == 1); //попадание во вторую часть
    ASSERT(form_intersects_rect(&f, 0, 0, 5, 5, 20, 20) == 1); // перекрывает обе части
    ASSERT(form_intersects_rect(&f, 0, 0, 12, 0, 5, 5) == 0); // между частями
    ASSERT(form_intersects_rect(&f, 0, 0, 150, 150, 5, 5) == 0); // вне формы
    ASSERT(form_intersects_rect(&f, 100, 100, 102, 102, 5, 5) == 1);  // смещение формы и пересечение с первой частью
    form_free(&f);
}
//проверка работы функции пересечения двух форм в каждой по одному прямоугольнику
void test_intersects_form(void)
{
    printf("test_intersects_form\n");
    int parts_a[] = { 0, 0, 20, 20 };
    int parts_b[] = { 0, 0, 10, 10 };
    form_t a = create_form(parts_a, 1);
    form_t b = create_form(parts_b, 1);
    ASSERT(form_intersects_form(&a, &b, 0, 0, 5, 5) == 1); // b внутри a
    ASSERT(form_intersects_form(&a, &b, 0, 0, 20, 0) == 0);// касание справа
    ASSERT(form_intersects_form(&a, &b, 0, 0, 100, 100) == 0); // вне a
    form_free(&a);
    form_free(&b);
}
//проверка работы функции пересечения двух форм в одной несколько прямоугольников в другой один
void test_intersects_form_multi()
{
    printf("test_intersects_form_multi\n");
    int parts_a[] = { 0, 0, 10, 10, 30, 0, 10, 10 };
    int parts_b[] = { 0, 0, 5, 5 };
    form_t a = create_form(parts_a, 2);
    form_t b = create_form(parts_b, 1);
    ASSERT(form_intersects_form(&a, &b, 0, 0, 2, 2) == 1);// b в первой части a
    ASSERT(form_intersects_form(&a, &b, 0, 0, 32, 2) == 1);// b во второй части a
    ASSERT(form_intersects_form(&a, &b, 0, 0, 15, 2) == 0);// b между частями a
    ASSERT(form_intersects_form(&a, &b, 0, 0, 10, 0) == 0);// касание
    ASSERT(form_intersects_form(&a, &b, 0, 0, 100, 100) == 0); // вне a
    form_free(&a);
    form_free(&b);
}
//проверка работы вызова функции с некорректными данными
void test_intersects_null_and_empty(void)
{
    printf("test_null_and_empty\n");
    ASSERT(form_intersects_rect(NULL, 0, 0, 0, 0, 10, 10) == 0);
    form_t empty = { NULL, 0 };
    ASSERT(form_intersects_rect(&empty, 0, 0, 0, 0, 10, 10) == 0);
    int parts[] = { 0, 0, 10, 10 };
    form_t f = create_form(parts, 1);
    ASSERT(form_intersects_form(NULL, &f, 0, 0, 0, 0) == 0);
    ASSERT(form_intersects_form(&f, NULL, 0, 0, 0, 0) == 0);
    form_free(&f);
}

int main()
{
    test_create_form_empty();
    test_create_form_single();
    test_create_form_multiple();
    test_intersects_rect();
    test_intersects_rect_multi();
    test_intersects_form();
    test_intersects_form_multi();
    test_intersects_null_and_empty();
    return 0;
}
