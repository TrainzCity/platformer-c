#include "mainwindow.h"
#include "SpriteCanvas.h"
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QMessageBox>
#include <QStringList>
#include <QUiLoader>
#include <QWidget>
#include <QVBoxLayout>
#include <QFileDialog>
#include <QListWidget>
#include <QPushButton>
#include <QPlainTextEdit>

namespace {
    // Имя файла разметки интерфейса по умолчанию
    const char* const kUiFileName = "mainwindow.ui";

    /**
     * @brief Ищет mainwindow.ui в текущей рабочей папке, папке приложения и на уровень выше.
     */
    QString findUiFile()
    {
        const QString appDir = QCoreApplication::applicationDirPath();
        const QStringList dirs = { QDir::currentPath(), appDir, appDir + "/.." };
        for (const QString& dir : dirs) {
            const QString path = QDir(dir).filePath(kUiFileName);
            if (QFile::exists(path)) {
                return path; // Возвращаем первый найденный путь
            }
        }
        return QString(); // Файл не найден
    }

    // Список обязательных objectName, которые ожидаются в загруженном .ui файле
    const char* const kRequiredObjects[] = {
        "btnSpriteAdd",
        "btnGenerate",
        "listRects",
        "txtGeneratedCode",
        "graphicsView"
    };
}

/**
 * @brief Конструктор MainWindow.
 * Находит и динамически загружает mainwindow.ui через QUiLoader, проверяет элементы
 * и связывает холст, кнопку загрузки спрайта, список координат и генератор кода.
 */
MainWindow::MainWindow()
{
    // Поиск файла интерфейса на диске
    QString path = findUiFile();
    if (path.isEmpty()) {
        QMessageBox::critical(nullptr, "Editor Error",
            "UI file not found. Please check that mainwindow.ui exists near the executable.");
        return;
    }

    // Открытие файла разметки для чтения
    QFile file(path);
    if (!file.open(QFile::ReadOnly)) {
        QMessageBox::critical(nullptr, "Editor Error",
            QString("Cannot open file:\n%1").arg(file.errorString()));
        return;
    }

    // Динамическая загрузка интерфейса на этапе выполнения (runtime)
    QUiLoader loader;
    m_ui = loader.load(&file, nullptr);
    file.close();

    // Проверка успешного создания дерева виджетов
    if (!m_ui) {
        QMessageBox::critical(nullptr, "Editor Error",
            QString("Failed to load UI from file:\n%1").arg(loader.errorString()));
        return;
    }

    // Проверяем наличие всех обязательных виджетов по их objectName
    checkWidgets();

    // Получаем указатели на нужные элементы интерфейса
    QWidget* viewPlaceholder = m_ui->findChild<QWidget*>("graphicsView");
    m_listRects = m_ui->findChild<QListWidget*>("listRects");
    m_txtGeneratedCode = m_ui->findChild<QPlainTextEdit*>("txtGeneratedCode");
    QPushButton* btnSpriteAdd = m_ui->findChild<QPushButton*>("btnSpriteAdd");
    QPushButton* btnGenerate = m_ui->findChild<QPushButton*>("btnGenerate");

    // Встраиваем SpriteCanvas внутрь контейнера graphicsView и подключаем сигнал создания прямоугольника
    if (viewPlaceholder) {
        QVBoxLayout* layout = new QVBoxLayout(viewPlaceholder);
        layout->setContentsMargins(0, 0, 0, 0); // Без лишних отступов по краям
        m_canvas = new SpriteCanvas(viewPlaceholder);
        layout->addWidget(m_canvas);

        // При получении сигнала rectCreated сохраняем прямоугольник и добавляем строку в listRects
        QObject::connect(m_canvas, &SpriteCanvas::rectCreated, [this](const QRect& rect) {
            m_rects.append(rect); // Запоминаем координаты для генерации кода

            if (m_listRects) {
                QString text = QString("Rect [X:%1, Y:%2, W:%3, H:%4]")
                    .arg(rect.x()).arg(rect.y())
                    .arg(rect.width()).arg(rect.height());
                m_listRects->addItem(text);
            }
            });
    }

    // Загрузка спрайта по нажатию кнопки «Загрузить спрайт»
    if (btnSpriteAdd && m_canvas) {
        QObject::connect(btnSpriteAdd, &QPushButton::clicked, [this]() {
            QString fileName = QFileDialog::getOpenFileName(m_ui, "Select Sprite", "", "Images (*.png *.jpg *.bmp)");
            if (!fileName.isEmpty()) {
                QPixmap pix(fileName);
                m_canvas->setSprite(pix); // Загружаем картинку на холст и очищаем старые элементы сцены
                m_rects.clear();          // Сбрасываем прямоугольники предыдущего спрайта
                if (m_listRects) {
                    m_listRects->clear(); // Очищаем старый список координат
                }
                if (m_txtGeneratedCode) {
                    m_txtGeneratedCode->clear(); // Очищаем старый сгенерированный код
                }
            }
            });
    }

    // Генерация кода вызова create_form по нажатию кнопки «Сгенерировать»
    if (btnGenerate) {
        QObject::connect(btnGenerate, &QPushButton::clicked, [this]() {
            if (m_txtGeneratedCode) {
                m_txtGeneratedCode->setPlainText(generateFormCode());
            }
            });
    }
}

/**
 * @brief Деструктор MainWindow.
 * Удаляет корневой виджет m_ui; дочерние объекты и layout освобождаются автоматически по дереву Qt.
 */
MainWindow::~MainWindow()
{
    delete m_ui;
}

/**
 * @brief Отображает главное окно приложения.
 */
void MainWindow::show()
{
    if (m_ui) {
        m_ui->show();
    }
}

/**
 * @brief Проверяет наличие всех виджетов из kRequiredObjects в загруженном интерфейсе.
 */
void MainWindow::checkWidgets() const
{
    for (const char* name : kRequiredObjects) {
        if (!m_ui->findChild<QObject*>(name)) {
            qWarning("Warning: object '%s' not found in .ui file", name);
        }
    }
}

/**
 * @brief Формирует фрагмент кода вызова create_form по всем прямоугольникам спрайта.
 */
QString MainWindow::generateFormCode() const
{
    // Отступ выравнивает строки следующих прямоугольников под началом первой четвёрки чисел
    const QString indent = QString(27, QChar(' '));
    QStringList rows;

    for (const QRect& rect : m_rects) {
        rows.append(QString("%1, %2, %3, %4")
            .arg(rect.x())
            .arg(rect.y())
            .arg(rect.width())
            .arg(rect.height()));
    }

    const QString body = rows.join(",\n" + indent);
    return QString("create_form([]{%1}, %2);")
        .arg(body)
        .arg(m_rects.size());
}