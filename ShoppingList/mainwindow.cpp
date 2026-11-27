#include "mainwindow.h"
#include "purchase_delegate.h"

#include <QDebug>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListView>
#include <QPushButton>
#include <QStringListModel>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget* parent)
    : QWidget(parent)
    , m_model(nullptr)
    , m_view(nullptr)
    , m_input(nullptr)
    , m_status(nullptr)
    , m_addBtn(nullptr)
    , m_removeBtn(nullptr)
    , m_clearBtn(nullptr)
    , m_rootLayout(nullptr)
    , m_inputRow(nullptr)
    , m_btnRow(nullptr)
{
    setupUi();
    refreshStatus();
    qDebug() << "[INIT] окно создано; данные живут в модели, view их только показывает";
}

MainWindow::~MainWindow()
{
    qDebug() << "[DESTROY] MainWindow (модель и view удалятся автоматически, ЛР2)";
}

void MainWindow::setupUi()
{
    setWindowTitle(QStringLiteral("Менеджер списка покупок — Model-View"));
    resize(520, 560);

    m_rootLayout = new QVBoxLayout(this);
    m_rootLayout->setContentsMargins(16, 16, 16, 16);
    m_rootLayout->setSpacing(10);

    auto* title = new QLabel(QStringLiteral("<b>Список покупок</b>"), this);
    m_rootLayout->addWidget(title);

    // МОДЕЛЬ: создаём и наполняем стартовыми данными.
    m_model = new QStringListModel(this); // родитель = this (ЛР2)
    m_model->setStringList({ "Молоко", "Хлеб", "Яблоки" });

    // VIEW: привязываем к модели. Дальше view сам слушает её сигналы.
    m_view = new QListView(this);
    m_view->setModel(m_model);
    m_view->setSelectionMode(QAbstractItemView::SingleSelection);
    // Редактирование ТОЛЬКО по двойному клику (чистота демонстрации ТЗ).
    m_view->setEditTriggers(QAbstractItemView::DoubleClicked);
    // Кастомный делегат: рисует оверлей и даёт QLineEdit для правки.
    m_view->setItemDelegate(new PurchaseDelegate(m_view)); // родитель = view
    m_rootLayout->addWidget(m_view, /*stretch=*/1); // view тянется (ЛР4)

    // Строка ввода нового элемента + кнопка «Добавить».
    m_inputRow = new QHBoxLayout();
    m_input = new QLineEdit(this);
    m_input->setPlaceholderText(QStringLiteral("Новый товар..."));
    m_addBtn = new QPushButton(QStringLiteral("Добавить"), this);
    m_inputRow->addWidget(m_input, 1); // поле тянется
    m_inputRow->addWidget(m_addBtn);   // кнопка фиксирована
    m_rootLayout->addLayout(m_inputRow);

    // Панель CRUD-кнопок, прижатая влево пружиной справа (ЛР4: addStretch).
    m_btnRow = new QHBoxLayout();
    m_removeBtn = new QPushButton(QStringLiteral("Удалить выделенное"), this);
    m_clearBtn = new QPushButton(QStringLiteral("Очистить"), this);
    m_btnRow->addWidget(m_removeBtn);
    m_btnRow->addWidget(m_clearBtn);
    m_btnRow->addStretch();
    m_rootLayout->addLayout(m_btnRow);

    // Счётчик элементов.
    m_status = new QLabel(this);
    m_rootLayout->addWidget(m_status);

    // Современный синтаксис connect: указатели на методы + контекст this.
    connect(m_addBtn, &QPushButton::clicked, this, &MainWindow::addItem);
    connect(m_removeBtn, &QPushButton::clicked, this, &MainWindow::removeSelected);
    connect(m_clearBtn, &QPushButton::clicked, this, &MainWindow::clearAll);
    // Enter в поле ввода = «Добавить» (удобство).
    connect(m_input, &QLineEdit::returnPressed, this, &MainWindow::addItem);
}

void MainWindow::addItem()
{
    const QString text = m_input->text().trimmed();
    if (text.isEmpty()) {
        qDebug() << "[CRUD] addItem: пустой ввод — пропущено";
        return;
    }

    // CRUD через МОДЕЛЬ: вставляем строку в конец и пишем в неё текст.
    const int row = m_model->rowCount();
    m_model->insertRow(row);
    m_model->setData(m_model->index(row, 0), text, Qt::EditRole);

    qDebug() << "[CRUD] addItem: добавлено в модель:" << text << "row=" << row;
    m_input->clear();
    m_input->setFocus();
    refreshStatus();
}

void MainWindow::removeSelected()
{
    // Берём текущий индекс из VIEW (какую строку пользователь выделил),
    // но удаляем через МОДЕЛЬ — view обновится по сигналу rowsRemoved.
    const QModelIndex idx = m_view->currentIndex();
    if (!idx.isValid()) {
        qDebug() << "[CRUD] removeSelected: ничего не выделено — пропущено";
        return;
    }

    const QString removed = idx.data(Qt::DisplayRole).toString();
    m_model->removeRow(idx.row());
    qDebug() << "[CRUD] removeSelected: удалено из модели:" << removed;
    refreshStatus();
}

void MainWindow::clearAll()
{
    if (m_model->rowCount() == 0) {
        qDebug() << "[CRUD] clearAll: список уже пуст";
        return;
    }

    // setStringList(пустой) = сброс всей модели (сигнал modelReset).
    m_model->setStringList({});
    qDebug() << "[CRUD] clearAll: модель очищена";
    refreshStatus();
}

void MainWindow::refreshStatus()
{
    // Счётчик берём из МОДЕЛИ, а не из view — данных в view нет.
    const int n = m_model->rowCount();
    m_status->setText(QStringLiteral("Элементов: %1").arg(n));
    qDebug() << "[STATUS] элементов:" << n;
}