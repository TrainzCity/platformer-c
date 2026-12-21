#include "SpriteCanvas.h"
#include <QMouseEvent>
#include <QPen>
#include <QBrush>

/**
 * @brief Конструктор SpriteCanvas.
 * Создаёт сцену QGraphicsScene, привязывает её к QGraphicsView и настраивает отображение холста.
 */
SpriteCanvas::SpriteCanvas(QWidget* parent)
    : QGraphicsView(parent)
{
    // Создаём сцену с родителем this — она удалится автоматически вместе с виджетом
    m_scene = new QGraphicsScene(this);
    setScene(m_scene); // Привязываем сцену к виджету отображения

    // Настраиваем внешний вид холста
    setBackgroundBrush(QBrush(QColor(30, 30, 30))); // Тёмно-серый фон вокруг спрайта
    setRenderHint(QPainter::Antialiasing, false);   // Отключаем сглаживание — чёткие границы для пиксель-арта
    setAlignment(Qt::AlignTop | Qt::AlignLeft);     // Выравниваем по левому верхнему краю, чтобы (0, 0) была сверху слева
}

/**
 * @brief Загружает спрайт на сцену и сбрасывает предыдущие элементы.
 */
void SpriteCanvas::setSprite(const QPixmap& pixmap)
{
    m_scene->clear();            // Удаляем старые элементы со сцены и освобождаем их память
    m_currentRectItem = nullptr; // Сбрасываем указатель на временный прямоугольник, так как clear() его уже удалил

    // Добавляем картинку на сцену и сохраняем указатель на неё
    m_spriteItem = m_scene->addPixmap(pixmap);
    m_spriteItem->setPos(0, 0);              // Ставим левый верхний угол картинки в начало координат (0, 0)
    m_scene->setSceneRect(pixmap.rect());    // Задаём размер сцены равным размеру загруженного спрайта
}

/**
 * @brief Удаляет со сцены все нарисованные прямоугольники, оставляя сам спрайт.
 */
void SpriteCanvas::clearRects()
{
    // Проходим по всем элементам сцены
    for (QGraphicsItem* item : m_scene->items()) {
        // Удаляем всё, кроме самого спрайта (m_spriteItem)
        if (item != m_spriteItem) {
            m_scene->removeItem(item); // Убираем элемент со сцены
            delete item;               // Освобождаем память
        }
    }
}

/**
 * @brief Обрабатывает нажатие кнопки мыши — начинает выделение прямоугольника.
 */
void SpriteCanvas::mousePressEvent(QMouseEvent* event)
{
    // Реагируем только на левую кнопку мыши и только если на сцену загружен спрайт
    if (event->button() == Qt::LeftButton && m_spriteItem) {
        // Переводим координаты клика из координат виджета в координаты сцены
        QPointF scenePos = mapToScene(event->pos());

        // Проверяем, что клик пришёлся внутрь границ картинки; иначе ничего не начинаем
        if (!m_spriteItem->boundingRect().contains(scenePos)) {
            return;
        }

        m_isDrawing = true;     // Включаем флаг активного рисования
        m_startPoint = scenePos; // Запоминаем стартовую точку прямоугольника

        // Создаём временный пунктирный красный прямоугольник для предпросмотра при протяжке
        QPen pen(Qt::red, 1, Qt::DashLine);
        QBrush brush(QColor(255, 0, 0, 40));
        m_currentRectItem = m_scene->addRect(QRectF(m_startPoint, m_startPoint), pen, brush);
    }

    // Передаём событие базовому классу QGraphicsView
    QGraphicsView::mousePressEvent(event);
}

/**
 * @brief Обрабатывает движение мыши — обновляет размер текущего прямоугольника.
 */
void SpriteCanvas::mouseMoveEvent(QMouseEvent* event)
{
    // Обновляем прямоугольник только во время протяжки при существующих сцене и спрайте
    if (m_isDrawing && m_currentRectItem && m_spriteItem) {
        QPointF currentPos = mapToScene(event->pos());
        QRectF bounds = m_spriteItem->boundingRect(); // Границы спрайта

        // Ограничиваем координаты границами спрайта, чтобы не уходить за края картинки
        qreal clampedX = qBound(0.0, currentPos.x(), bounds.width());
        qreal clampedY = qBound(0.0, currentPos.y(), bounds.height());
        QPointF clampedPos(clampedX, clampedY);

        // .normalized() корректно строит прямоугольник при движении в любую сторону (в том числе вверх или влево)
        QRectF newRect = QRectF(m_startPoint, clampedPos).normalized();
        m_currentRectItem->setRect(newRect); // Обновляем форму временного прямоугольника на сцене
    }

    // Передаём событие базовому классу QGraphicsView
    QGraphicsView::mouseMoveEvent(event);
}

/**
 * @brief Обрабатывает отпускание кнопки мыши — фиксирует прямоугольник и отправляет сигнал.
 */
void SpriteCanvas::mouseReleaseEvent(QMouseEvent* event)
{
    // Завершаем выделение при отпускании левой кнопки мыши, если прямоугольник рисовался
    if (event->button() == Qt::LeftButton && m_isDrawing && m_currentRectItem) {
        m_isDrawing = false; // Выключаем флаг рисования

        // Переводим итоговые координаты в целочисленный QRect (пиксели спрайта)
        QRect finalRect = m_currentRectItem->rect().toRect();

        // Удаляем временный пунктирный прямоугольник со сцены и освобождаем память
        m_scene->removeItem(m_currentRectItem);
        delete m_currentRectItem;
        m_currentRectItem = nullptr;

        // Игнорируем случайные микро-клики меньше 2x2 пикселей
        if (finalRect.width() >= 2 && finalRect.height() >= 2) {
            // Рисуем постоянный зелёный прямоугольник
            QPen pen(Qt::green, 1);
            QBrush brush(QColor(0, 255, 0, 40));
            m_scene->addRect(finalRect, pen, brush);

            // Отправляем готовые координаты прямоугольника в MainWindow через сигнал
            emit rectCreated(finalRect);
        }
    }

    // Передаём событие базовому классу QGraphicsView
    QGraphicsView::mouseReleaseEvent(event);
}