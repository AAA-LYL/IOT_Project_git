#include "q_sqlite.h"
#include "ui_q_sqlite.h"
#include <QScrollBar>
#include "s_elect.h"

Q_SQLite::Q_SQLite(QWidget *parent,  int Room) :
    QWidget(parent),room(Room),
    ui(new Ui::Q_SQLite)
{
    ui->setupUi(this);

    tableinit();//初始化
    this->setWindowTitle(QString("灯杆0%1的后台数据库").arg(room+1));
    DataCreatTable();
    /////////////////////////表组件设置////////////////////
    CustomSqlTableModel *data_model= getModel_data();
    CustomSqlTableModel *photo_model= getModel_photo();
    photo_model->setHeaderData(0, Qt::Horizontal, "记录时间");
    data_model->setHeaderData(0, Qt::Horizontal, "记录时间");

    ///////////////////////性能优化///////////////////
    //ui->photoview->setStyleSheet("QTableView { background-color: white; }");
    //ui->dataview->setStyleSheet("QTableView { background-color: white; }");
    ui->photoview->setAlternatingRowColors(false);  // 关闭交替行颜色
    ui->photoview->setWordWrap(false);             // 禁止自动换行
    ui->photoview->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    ui->dataview->setAlternatingRowColors(false);  // 关闭交替行颜色
    ui->dataview->setWordWrap(false);             // 禁止自动换行
    ui->dataview->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    ///////////////////////end/////////////////////
    ui->srcphoto->setAlignment(Qt::AlignCenter);  // 设置居中
    ui->processedImage->setAlignment(Qt::AlignCenter);  // 设置居中
    ui->dataview->setModel(data_model);
    ui->photoview->setModel(photo_model);
    int nameindex=0;
    for(int i=0;i<6;i++)
    {
    if(IsDataEnabled[i])
    data_model->setHeaderData((nameindex++)+1, Qt::Horizontal, tabelname[i]); // 自定义表
    }
    data_model->setHeaderData(get_dataIs_Index()+1,Qt::Horizontal,"数据状态");
    // 设置分批获取数据量
    photo_model->setHeaderData(1, Qt::Horizontal, "识别前图片地址");
    photo_model->setHeaderData(2, Qt::Horizontal, "识别后图片地址");
    photo_model->setHeaderData(3, Qt::Horizontal, "识别结果");


    ui->dataview->setColumnWidth(0, 210);
    ui->dataview->setSelectionBehavior(QAbstractItemView::SelectRows);  // 设置选择整行
    ui->dataview->show();
    ui->photoview->setSelectionBehavior(QAbstractItemView::SelectRows);  // 设置选择整行
    ui->photoview->setColumnWidth(0, 210);
    ui->photoview->setColumnWidth(3, 170);
    ui->photoview->show();
    ///////////////////////end//////////////////////////
    connect(ui->quit,&QPushButton::clicked,this,[=]{emit quit();});//返回控制面板


    /////////////////////////后端表操作//////////////////////
    QThread *thread1= new QThread;
    Table=new table(NULL,room);
    Table->moveToThread(thread1);
    thread1->start();
    //connect(Table,&table::init,this,[=]{Table->tableinit();});
    connect(Table,&table::updata,this,[=]{data_model->select();});
    connect(Table,&table::upimage,this,[=]{photo_model->select();});
    connect(ui->delete_data,&QPushButton::clicked,this,[=]{Table->DeleteDataAll(data_model->filter());});//删除数据库
    connect(ui->photo_delete_2,&QPushButton::clicked,this,[=]{Table->DeleteImageAll(photo_model->filter());});//删除图片库
    connect(ui->photoview, &QTableView::clicked, [=](const QModelIndex &index){
         image_row=index.row();
    });//根据选中获取列
    connect(ui->Look_photo,&QPushButton::clicked,this,[=]{
        QModelIndex index1 = photo_model->index(image_row,1);//获取第一列数据
        QModelIndex index2 = photo_model->index(image_row,2);//获取第二列数据
        QString srcimage=photo_model->data(index1).toString();
        QString processedimage=photo_model->data(index2).toString();
        QSize targetSize = ui->srcphoto->size();
        QPixmap  Pix = QPixmap::fromImage(QImage(srcimage)).scaled(
                 targetSize,
                 Qt::KeepAspectRatio,
                 Qt::SmoothTransformation
             );
        ui->srcphoto->setPixmap(Pix);
        targetSize = ui->processedImage->size();
       Pix = QPixmap::fromImage(QImage(processedimage)).scaled(
                 targetSize,
                 Qt::KeepAspectRatio,
                 Qt::SmoothTransformation
             );
        ui->processedImage->setPixmap(Pix);
    });//把选中列的历史图片显示



    /////////////////////////end///////////////////////////

    ////////////////////////////筛选界面///////////////////////
    s_elect *Select=new s_elect;
    connect(ui->data_time_select,&QPushButton::clicked,this,[=]{
        if(ui->data_time_select->text()=="清除查询")
        {
            ui->data_time_select->setText("时间段数据查询");
            data_model->setFilter("");
            data_model->select();
        }else{

        Select->target=new QString("data");
        Select ->show();
        }
    });
    connect(ui->photo_time_select,&QPushButton::clicked,this,[=]{
        if(ui->photo_time_select->text()=="清除查询")
        {
            ui->photo_time_select->setText("时间段识别记录查询");
            photo_model->setFilter("");
            photo_model->select();

        }else{
        Select->target=new QString("image");
        Select ->show();
        }
    });

    connect(Select,&s_elect::toSelect,this,[=](QString target,QDateTime start,QDateTime end)
    {

        if(target=="data"){
            data_model->setFilter(Table->select(start,end));ui->data_time_select->setText("清除查询");data_model->select();
        };
        if(target=="image"){
            photo_model->setFilter(Table->select(start,end));ui->photo_time_select->setText("清除查询");photo_model->select();
        }
    });

    connect(ui->image_wa,&QPushButton::clicked,this,[=]{
        photo_model->setFilter("returndata!=\"识别画面中无人\"");
        ui->photo_time_select->setText("清除查询");photo_model->select();

    });
    connect(ui->data_wa,&QPushButton::clicked,this,[=]{
        data_model->setFilter("Error=\"数据异常\"");
        ui->data_time_select->setText("清除查询");data_model->select();

    });








    /////////////////////////end///////////////////////////
    //释放指针
}



Q_SQLite::~Q_SQLite()
{
    delete ui;
    //delete photo_model;
    //delete data_model;
}




 ///////////////////////获取数据库//////////////////////////
QSqlQuery *Q_SQLite::getQuery()
{
    const QString connectionname= QString("main_conn_room%1").arg(room);//数据库唯一连接标识
    qDebug()<<"当前room"<<room;
     QSqlQuery *model =[=]{
        auto* m = new QSqlQuery(nullptr, QSqlDatabase::database(connectionname));
        return m;
    }();
    return model;
}//获取数据库
 ///////////////////////end//////////////////////////





 ///////////////////////表初始化//////////////////////////
void Q_SQLite::tableinit()
{
    qDebug()<<room;
    const QString connectionname= QString("main_conn_room%1").arg(room);//数据库唯一连接标识
    QSqlDatabase db=QSqlDatabase::addDatabase("QSQLITE",connectionname);//告诉系统，连接的数据库是sqlite3数据
    db.setDatabaseName(QString("room%1.db").arg(room));//数据库文件后缀为.db//如果想进一步操作数据库，那么就必须进行数据库打开操作
    if(!db.open())
    {
        qDebug()<<"Error falied to open"<<db.lastError();
    }
}//初始化
 ///////////////////////end//////////////////////////





 ///////////////////////获取数据表//////////////////////////
 CustomSqlTableModel* Q_SQLite::getModel_data()
{
    const QString connectionname= QString("main_conn_room%1").arg(room);//数据库唯一连接标识
    qDebug()<<connectionname;
      CustomSqlTableModel*model =[=]{
        auto* m = new  CustomSqlTableModel(nullptr, QSqlDatabase::database(connectionname));
        m->setTable("data");
        m->setEditStrategy(QSqlTableModel::OnManualSubmit);
        m->select();
        return m;
    }();
    return model;
}//获取data表
 ///////////////////////end//////////////////////////







 ///////////////////////获取图片表//////////////////////////
 CustomSqlTableModel* Q_SQLite::getModel_photo()
{
const QString connectionname= QString("main_conn_room%1").arg(room);//数据库唯一连接标识
      CustomSqlTableModel *model =[=]{
        auto* m = new CustomSqlTableModel(nullptr, QSqlDatabase::database(connectionname));
        m->setTable("photo");
        m->setEditStrategy(QSqlTableModel::OnManualSubmit);
        m->select();
        return m;
    }();
    return model;
}//获取识别表
 ///////////////////////end//////////////////////////


/////////////////////动态创表///////////////////////
void Q_SQLite::DataCreatTable()
{
    QSqlQuery *query=getQuery();
    query->exec(creattable);
        for (int i=0;i<6;i++)
        {
            if(IsDataEnabled[i])
            query->exec(QString("ALTER TABLE data ADD COLUMN %1 TEXT").arg(Dataname[i]));
        }
        query->exec("ALTER TABLE data ADD COLUMN Error TEXT");

    query->exec(creatphototable);
        query->exec(QString("ALTER TABLE photo ADD COLUMN %1 TEXT").arg("srcImage"));//添加识别前图片地址
        query->exec(QString("ALTER TABLE photo ADD COLUMN %1 TEXT").arg("processedImage"));//添加识别图片地址
        query->exec(QString("ALTER TABLE photo ADD COLUMN %1 TEXT").arg("returndata"));//添加识别结果

}
////////////////////endl///////////////////////////

