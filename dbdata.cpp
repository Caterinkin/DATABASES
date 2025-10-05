#include "dbdata.h"
#include "database.h"

#include <QSqlTableModel>
#include <QSqlQueryModel>
#include <QDebug>
#include <QMessageBox>

DbData::DbData(QObject *parent) : QObject(parent)
{
    database = new DataBase(this);
}

DbData::~DbData()
{
    // Автоматическое удаление через родительскую иерархию Qt
}

QSqlTableModel* DbData::getAllFilms()
{
    if (!database->connectToDataBase()) {
        return nullptr;
    }

    QSqlTableModel *model = new QSqlTableModel();
    model->setTable("film");

    // Устанавливаем заголовки для нужных столбцов
    // В таблице film: 0-film_id, 1-title, 2-description, 3-release_year и т.д.
    model->setHeaderData(1, Qt::Horizontal, "Название фильма");
    model->setHeaderData(2, Qt::Horizontal, "Описание фильма");

    if (!model->select()) {
        qDebug() << "Ошибка загрузки фильмов:" << model->lastError().text();
        delete model;
        return nullptr;
    }

    qDebug() << "Загружено всех фильмов:" << model->rowCount();
    return model;
}

QSqlQueryModel* DbData::getComedyFilms()
{
    if (!database->connectToDataBase()) {
        return nullptr;
    }

    QSqlQueryModel *model = new QSqlQueryModel();
    QString query =
        "SELECT f.title, f.description "
        "FROM film f "
        "JOIN film_category fc ON f.film_id = fc.film_id "
        "JOIN category c ON c.category_id = fc.category_id "
        "WHERE c.name = 'Comedy' "
        "ORDER BY f.title";

    model->setQuery(query);

    // В QSqlQueryModel столбцы: 0-title, 1-description
    model->setHeaderData(0, Qt::Horizontal, "Название фильма");
    model->setHeaderData(1, Qt::Horizontal, "Описание фильма");

    if (model->lastError().isValid()) {
        qDebug() << "Ошибка загрузки комедий:" << model->lastError().text();
        delete model;
        return nullptr;
    }

    qDebug() << "Загружено комедий:" << model->rowCount();
    return model;
}

QSqlQueryModel* DbData::getHorrorFilms()
{
    if (!database->connectToDataBase()) {
        return nullptr;
    }

    QSqlQueryModel *model = new QSqlQueryModel();
    QString query =
        "SELECT f.title, f.description "
        "FROM film f "
        "JOIN film_category fc ON f.film_id = fc.film_id "
        "JOIN category c ON c.category_id = fc.category_id "
        "WHERE c.name = 'Horror' "
        "ORDER BY f.title";

    model->setQuery(query);

    // В QSqlQueryModel столбцы: 0-title, 1-description
    model->setHeaderData(0, Qt::Horizontal, "Название фильма");
    model->setHeaderData(1, Qt::Horizontal, "Описание фильма");

    if (model->lastError().isValid()) {
        qDebug() << "Ошибка загрузки ужасов:" << model->lastError().text();
        delete model;
        return nullptr;
    }

    qDebug() << "Загружено ужасов:" << model->rowCount();
    return model;
}
