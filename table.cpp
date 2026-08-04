#include "table.h"
#include <QDir>
table::table(QObject *parent,int room) : QObject(parent) ,room(room)
{
    tableinit();

    //const QString sqlCreate = QString("create table staff(id integer primary key autoincrement ,name varchar(20))");//创建表

    //const QString sqlInsert("insert into staff values(21,`name`);");//插入数据

    //const QString sqlalter("alter table `staff` 	add gpa decimal(3,2);");//插入列

    //const QString sqlselect("select * from staff ");//查询列表

    //const QString sqldelete("delete from staff where id =20");//删除id==20的行

    //const QString sqlUpDate("update staff set name = \"李四\" where id = 21;");//更新数据



}
void table::tableinit()
{

    const QString connectionname = QString("Work_coon_room%1").arg(room);
    QSqlDatabase db=QSqlDatabase::addDatabase("QSQLITE",connectionname);//告诉系统，连接的数据库是sqlite3数据

    db.setDatabaseName(QString("room%1.db").arg(room));//数据库文件后缀为.db//如果想进一步操作数据库，那么就必须进行数据库打开操作
    if(!db.open())
    {
        qDebug()<<"Error falied to open"<<db.lastError();
    }
    //访问数据库的主要操作：创建表，向数据库表插入数据，删除数据，更新数据，查询数据//QSqlQuery query();//系统会自动完成数据库的关联（隐式关联）
    QSqlQuery query(db);//也可以显式关联数据库
    /////////////////////////////将插入的字符串根据数据启用来插入/////////////////////////////////
    QString value[12];
    for(int i=0;i<6;i++)
    {
        if(IsDataEnabled[i])
        {
            value[i]=QString(",%1").arg(Dataname[i]);
            value[i+6]=QString(",:%1").arg(Dataname[i]);
        }else
        {
            value[i]=nullptr;
            value[i+6]=nullptr;
        }
    }
    sqlInsert=sqlInsert.arg(value[0]).arg(value[1]).arg(value[2]).arg(value[3]).arg(value[4]).arg(value[5]).arg(value[6]).arg(value[7]).arg(value[8]).arg(value[9]).arg(value[10]).arg(value[11]);
    qDebug()<<sqlInsert;
    //////////////////////////////////////////////end////////////////////////////////////////


}
QSqlQuery *table::getQuery()
{
    const QString connectionname = QString("Work_coon_room%1").arg(room);
    QSqlQuery *model =[=]{
        auto* m = new QSqlQuery(nullptr, QSqlDatabase::database(connectionname));
        return m;
    }();
    return model;
}
///////////////////////获取数据表//////////////////////////
QSqlTableModel *table::getModel_data()
{
   const QString connectionname= QString("Work_conn_room%1").arg(room);//数据库唯一连接标识
   qDebug()<<connectionname;
    QSqlTableModel *model =[=]{
       auto* m = new QSqlTableModel(nullptr, QSqlDatabase::database(connectionname));
       m->setTable("data");
       m->setEditStrategy(QSqlTableModel::OnManualSubmit);
       m->select();
       return m;
   }();
   return model;

}//获取data表
///////////////////////end//////////////////////////


/////////////////////数据表添加//////////////////////
void table::QSqlAdd(data_value DATA)
{
    QSqlQuery *query = getQuery();
    query->exec("SELECT COUNT(*) FROM data");
    if(query->next()) {
        int rowCount = query->value(0).toInt();
        if(rowCount>=255){
        if(!query->exec("DELETE FROM data WHERE rowid = (SELECT rowid FROM data LIMIT 1);"))
            qDebug()<<"最后的错误"<<query->lastError();else qDebug()<<"正常";
         emit updata();
        }
    }


    query->prepare(sqlInsert);
    query->bindValue(":time_utc",QDateTime::currentDateTime().toString("yyyy-MM-ddTHH:mm:ssZ"));
    bool IsError=false;
    for(int i=0;i<6;i++)
    {
        if(IsDataEnabled[i])
        {
        QString str=QString(":%1").arg(Dataname[i]);
        query->bindValue(str,DATA.Data[i]);
        if(DATA.Data[i].toDouble() >= tresholds[i] || DATA.Data[i].toDouble()<= treshoudls_low[i])
        {
            qDebug()<<i;
            IsError=true;
        }
        }
    }

    QString staut;
    if(IsError)staut="数据异常";else staut="数据正常";
    query->bindValue(":Error",staut);

    qDebug()<<staut;

    if(!query->exec())
    {
        qDebug()<<"插入失败"<<query->lastError();
    }

    emit updata();
    delete query;
}
//////////////////end////////////////////////////





//////////////////图像表添加/////////////////////
void table::QSqlPhotoAdd(QString time, QString srcphoto,QString processedImage,QString data)
{
    QSqlQuery *query = getQuery();
   qDebug()<<time<<"___"<<srcphoto<<"___"<<processedImage<<"___"<<data;
   query->prepare(sqlphotoInsert);
   query->bindValue(":time_utc",time);
   query->bindValue(":srcImage",srcphoto);
   query->bindValue(":processedImage",processedImage);
   query->bindValue(":returndata",data);

   if(!query->exec())
   {
       qDebug()<<"插入失败"<<query->lastError();
       qDebug() << "绑定值：" << query->boundValues();
   }
   emit upimage();
   delete query;
}

/// //////////////end//////////////////////////




/*
void table::Delete(int id)
{
    QSqlQuery *query = getQuery();
    query->prepare("delete from student where id = :data");
    query->bindValue(":data",id);
    if(!query->exec())
    {
        qDebug()<<"删除失败"<<query->lastError();
    }
    emit updata();

}
*/

QString secToSqliteIso(qint64 timestamp) {
    return QDateTime::fromSecsSinceEpoch(timestamp).toString("yyyy-MM-dd HH:mm:ss");
}
///////////////////返回范围/////////////////////
QString table::select(QDateTime start,QDateTime end)
{
    end.setTime(end.time().addSecs(59));
    QString s=start.toString("yyyy-MM-dd HH:mm:ss");
    QString n=end.toString("yyyy-MM-dd HH:mm:ss");
    QString timefilter=QString("datetime(substr(time_utc,1,10) || ' ' || substr(time_utc,12,8)) BETWEEN datetime('%1') AND datetime('%2')").arg(s).arg(n);
    qDebug()<<timefilter;
    return timefilter;
}
///////////////////end//////////////////////

///////////////删除数据表//////////////////
void table::DeleteDataAll(QString filter)
{
    QSqlQuery *query = getQuery();
    if(filter=="")
    {
        query->exec("delete from data");
        emit updata();
        return;
    }
    qDebug()<<filter;

    if(!query->exec(QString("DELETE FROM data WHERE %1").arg(filter)))
    {
        qDebug()<<query->lastError();
    };
    emit updata();
    delete query;
}
////////////删除图片表/////////////////
void table::DeleteImageAll(QString filter)
{
    QSqlQuery *query = getQuery();
    if(filter=="")
    {
        query->exec("delete from photo");
        emit upimage();
        return;
    }
    qDebug()<<filter;

    if(!query->exec(QString("DELETE FROM photo WHERE %1").arg(filter)))
    {
        qDebug()<<query->lastError();
    };
    QDir dir(QString(Photo_Dir+"/room%1").arg(room));
    dir.removeRecursively();//递归删除整个文件夹
    emit upimage();
    delete query;
}
