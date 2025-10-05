#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QSqlTableModel>
#include <QSqlQueryModel>
#include <QTableView>
#include <QDebug>
#include <QMessageBox>
#include <QAbstractItemModel>

#include "dbdata.h"
#include "database.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , dbData(new DbData(this))
    , currentModel(nullptr)
    , isConnected(false)
{
    ui->setupUi(this);

    // РУЧНОЕ СОЕДИНЕНИЕ СИГНАЛОВ И СЛОТОВ
    connect(ui->connectButton, &QPushButton::clicked, this, &MainWindow::on_connectButton_clicked);
    connect(ui->getDataButton, &QPushButton::clicked, this, &MainWindow::on_getDataButton_clicked);
    connect(ui->clearButton, &QPushButton::clicked, this, &MainWindow::on_clearButton_clicked);

    // Настраиваем таблицу
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setAlternatingRowColors(true);

    // Изначально отключаем кнопку "Получить данные" пока нет подключения
    ui->getDataButton->setEnabled(false);

    qDebug() << "Приложение запущено. Таблица пустая. Нажмите 'Подключиться' для соединения с БД.";
}

MainWindow::~MainWindow()
{
    if (currentModel) {
        delete currentModel;
    }
    delete ui;
}

void MainWindow::on_connectButton_clicked()
{
    qDebug() << "Нажата кнопка 'Подключиться'";

    // Если уже подключены, просто выходим БЕЗ СООБЩЕНИЯ
    if (isConnected) {
        qDebug() << "Соединение с БД уже установлено - игнорируем повторное нажатие";
        return;
    }

    // Пытаемся подключиться к БД
    DataBase db;
    if (db.connectToDataBase()) {
        isConnected = true;
        QMessageBox::information(this, "Успех",
                               "Подключение к базе данных Netology установлено!\n\n"
                               "Теперь вы можете загружать данные о фильмах.");
        qDebug() << "Подключение к БД Netology успешно установлено";

        // Активируем кнопку "Получить данные"
        ui->getDataButton->setEnabled(true);

        // Меняем текст кнопки "Подключиться" на "Подключено"
        ui->connectButton->setText("Подключено");
        ui->connectButton->setEnabled(false); // Делаем кнопку неактивной

    } else {
        isConnected = false;
        ui->getDataButton->setEnabled(false);
        qDebug() << "Не удалось подключиться к БД Netology";
    }
}

void MainWindow::on_getDataButton_clicked()
{
    qDebug() << "Нажата кнопка 'Получить данные'";

    if (!isConnected) {
        QMessageBox::warning(this, "Предупреждение",
                           "Сначала подключитесь к базе данных!");
        return;
    }

    // Получаем выбранный фильтр из комбобокса
    int selectedFilter = ui->filterComboBox->currentIndex();
    QString filterName = ui->filterComboBox->currentText();
    qDebug() << "Выбран фильтр:" << filterName;

    // Удаляем предыдущую модель
    if (currentModel) {
        delete currentModel;
        currentModel = nullptr;
    }

    // Загружаем данные в зависимости от выбранного фильтра
    switch (selectedFilter) {
    case 0: // Все - возвращает QSqlTableModel*
        currentModel = dbData->getAllFilms();
        break;
    case 1: // Комедии - возвращает QSqlQueryModel*
        currentModel = dbData->getComedyFilms();
        break;
    case 2: // Ужасы - возвращает QSqlQueryModel*
        currentModel = dbData->getHorrorFilms();
        break;
    default:
        currentModel = dbData->getAllFilms();
        break;
    }

    // Устанавливаем модель в таблицу
    if (currentModel) {
        ui->tableView->setModel(currentModel);

        // Обработка столбцов в зависимости от типа модели и фильтра
        if (selectedFilter == 0) {
            // Для режима "Все" (QSqlTableModel) - скрываем лишние столбцы
            QSqlTableModel* tableModel = qobject_cast<QSqlTableModel*>(currentModel);
            if (tableModel) {
                qDebug() << "Обработка QSqlTableModel. Всего столбцов:" << tableModel->columnCount();

                // Показываем только столбцы 1 (title) и 2 (description)
                // Скрываем все остальные столбцы таблицы film
                for (int i = 0; i < tableModel->columnCount(); ++i) {
                    bool shouldHide = (i != 1 && i != 2); // Показываем только 1 и 2
                    ui->tableView->setColumnHidden(i, shouldHide);
                }
            }
        } else {
            // Для режимов "Комедии" и "Ужасы" (QSqlQueryModel) - показываем все столбцы
            // В QSqlQueryModel всего 2 столбца: 0-title, 1-description
            for (int i = 0; i < currentModel->columnCount(); ++i) {
                ui->tableView->setColumnHidden(i, false); // Показываем все столбцы
            }
        }

        // Настраиваем размер столбцов по содержимому
        ui->tableView->resizeColumnsToContents();

        qDebug() << "Данные успешно загружены. Записей:" << currentModel->rowCount();

    } else {
        QMessageBox::warning(this, "Ошибка", "Не удалось загрузить данные из БД");
        qDebug() << "Ошибка загрузки данных из БД";
    }
}

void MainWindow::on_clearButton_clicked()
{
    qDebug() << "Нажата кнопка 'Очистить'";

    // Очищаем таблицу
    ui->tableView->setModel(nullptr);

    if (currentModel) {
        delete currentModel;
        currentModel = nullptr;
    }

    qDebug() << "Таблица очищена";
}
