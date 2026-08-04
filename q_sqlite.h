#ifndef Q_SQLITE_H
#define Q_SQLITE_H

#include <QWidget>
#include <QSqlError>
#include <QSqlQuery>
#include <QObject>
#include <QtDebug>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include "mainwindow.h"
#include "table.h"
#include <QThread>
#include "customsqltablemodel.h"
namespace Ui {
class Q_SQLite;
}


class Q_SQLite : public QWidget
{
    Q_OBJECT
signals: void quit();

public:

    const QString creattable = QString("create table data("
                                           "time_utc TEXT PRIMARY KEY CHECK("
                                           "time_utc GLOB '????-??-??T??:??:??Z'))");//创建时间主键数据表
    const QString creatphototable = QString("create table photo("
                                            "time_utc TEXT PRIMARY KEY CHECK("
                                            "time_utc GLOB '????-??-??T??:??:??Z'))");
    explicit Q_SQLite(QWidget *parent = nullptr ,int Room=0);
    ~Q_SQLite();
    int room;

    int count=0;//数据查询的记录

    void tableinit();//初始化

    int image_row=0;

    CustomSqlTableModel *getModel_data();//获取data表

    CustomSqlTableModel *getModel_photo();//获取图片识别表

    QSqlQuery *getQuery();//获取数据库

    void DataCreatTable();//根据变量名和启用状态动态创表

    table *Table;

private:
    Ui::Q_SQLite *ui;
};

#endif // Q_SQLITE_H
