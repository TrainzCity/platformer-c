#pragma once

// Подключаем классы Qt для работы с графическим представлением, сценой, элементами и геометрией
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QGraphicsRectItem>
#include <QPointF>
#include <QRect>

/**
 * @brief Интерактивный виджет-холст для отображения спрайта и разметки прямоугольников.
 */
class SpriteCanvas : public QGraphicsView
{
    Q_OBJECT // Обязательный макрос Qt для поддержки сигналов и мета-объектной системы

public:
    // Конструктор холста
    explicit SpriteCanvas(QWidget* parent = nullptr);

    // Загружает изображение спрайта на сцену и сбрасывает предыдущие элементы
    void setSprite(const QPixmap& pixmap);

    // Удаляет со сцены все нарисованные прямоугольники, оставляя сам спрайт
    void clearRects();

signals:
    // Сигнал с координатами готового прямоугольника в пикселях спрайта
    void rectCreated(const QRect& spriteRect);

protected:
    // Обработчики событий мыши для выделения прямоугольников
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    QGraphicsScene* m_scene = nullptr;              // Графическая сцена
    QGraphicsPixmapItem* m_spriteItem = nullptr;    // Элемент сцены с картинкой спрайта

    QGraphicsRectItem* m_currentRectItem = nullptr; // Временный прямоугольник во время протяжки
    QPointF m_startPoint;                           // Начальная точка клика в координатах сцены
    bool m_isDrawing = false;                       // Флаг процесса рисования
};