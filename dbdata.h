#ifndef DBDATA_H
#define DBDATA_H

#include <QObject>

class QSqlTableModel;
class QSqlQueryModel;
class DataBase;

class DbData : public QObject
{
    Q_OBJECT

public:
    explicit DbData(QObject *parent = nullptr);
    ~DbData();

    QSqlTableModel* getAllFilms();
    QSqlQueryModel* getComedyFilms();
    QSqlQueryModel* getHorrorFilms();

private:
    DataBase *database;
};

#endif // DBDATA_H
