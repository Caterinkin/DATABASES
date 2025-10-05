#include "database.h"
#include <QDebug>
#include <QMessageBox>

DataBase::DataBase(QObject *parent) : QObject(parent)
{
}

bool DataBase::connectToDataBase()
{
    // Проверяем доступные драйверы
    QStringList drivers = QSqlDatabase::drivers();
    qDebug() << "Доступные драйверы БД:" << drivers;

    if (!drivers.contains("QPSQL")) {
        QMessageBox::critical(nullptr, "Ошибка",
                            "Драйвер QPSQL не найден!\n"
                            "Установите PostgreSQL и добавьте пути к библиотекам.");
        return false;
    }

    // Создаем подключение к БД Netology
    db = QSqlDatabase::addDatabase("QPSQL");
    db.setHostName("981757-ca08998.tmweb.ru");
    db.setDatabaseName("netology_cpp");
    db.setPort(5432);
    db.setUserName("netology_usr_cpp");
    db.setPassword("CppNeto3");

    if (!db.open()) {
        QMessageBox::critical(nullptr, "Ошибка подключения",
                            "Не удалось подключиться к БД:\n" + db.lastError().text());
        return false;
    }

    qDebug() << "Успешное подключение к БД Netology!";
    return true;
}
