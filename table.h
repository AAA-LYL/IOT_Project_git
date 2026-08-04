#ifndef TABLE_H
#define TABLE_H
#include <QSqlError>
#include <QSqlQuery>
#include <QObject>
#include <QtDebug>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <stdio.h>
#include <QDateTime>
#include "mainwindow.h"


class table : public QObject
{
    Q_OBJECT

public:
QString sqlInsert=QString("insert into data(time_utc%1%2%3%4%5%6,Error) values(:time_utc%7%8%9%10%11%12,:Error)");//插入数据
QString sqlphotoInsert=QString("insert into photo(time_utc,srcImage,processedImage,returndata) values(:time_utc,:srcImage,:processedImage,:returndata)");
    explicit  table(QObject *parent = nullptr,int room=0);
 QSqlQuery *getQuery();
 void tableinit();
 void QSqlAdd(data_value DATA);
 void Delete_Dete_Data();
 void Delete_Dete_Image();
 void DeleteDataAll(QString);
 void DeleteImageAll(QString);
 QSqlTableModel *getModel_data();
 void QSqlPhotoAdd(QString time, QString srcphoto,QString processedImage,QString data);//图像表添加
 void DeleteWhere(QString strget,QString filter);//范围删除
 QString select(QDateTime start,QDateTime end);//范围查询
int room;
signals:
   void updata();
   void upimage();





};



#endif // TABLE_H
