typedef struct {
    int x; // координата левого верхнего угла по оси X
    int y; // координата левого верхнего угла по оси Y
    int w; // ширина прямоугольника
    int h; // высота прямоугольника
} rect_t;

typedef struct {
    rect_t *parts; // Массив прямоугольников
    int count; // Количество прямоугольников в форме
} form_t;

form_t create_form(int *parts, int count);
void form_free(form_t *form);
int rects_intersects(int ax, int ay, int aw, int ah, int bx, int by, int bw, int bh);
int form_intersects_rect(form_t *form, int ox, int oy, int x, int y, int w, int h);
int form_intersects_form(form_t *form1, form_t *form2, int ox1, int oy1, int ox2, int oy2);
