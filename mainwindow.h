#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

// Предварительное объявление классов
class QSqlTableModel;
class QSqlQueryModel;
class DbData;
class QAbstractItemModel;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_connectButton_clicked();    // Слот для кнопки "Подключиться"
    void on_getDataButton_clicked();    // Слот для кнопки "Получить данные"
    void on_clearButton_clicked();      // Слот для кнопки "Очистить"
    // Убираем слот для автоматического изменения при выборе в комбобоксе

private:
    Ui::MainWindow *ui;
    DbData *dbData;
    QAbstractItemModel *currentModel;
    bool isConnected;  // Флаг подключения к БД
};

#endif // MAINWINDOW_H
