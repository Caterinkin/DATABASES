#ifndef DATABASE_H
#define DATABASE_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlError>

class DataBase : public QObject
{
    Q_OBJECT

public:
    explicit DataBase(QObject *parent = nullptr);
    bool connectToDataBase();
    bool isConnected() const { return db.isOpen(); }
    QSqlDatabase getDatabase() const { return db; }

private:
    QSqlDatabase db;
};

#endif // DATABASE_H
