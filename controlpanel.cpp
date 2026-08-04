#include <qboxlayout.h>
#include "q_sqlite.h"
#include <QThread>
#include <QDateTime>
#include <QTime>
#include <QDir>
#include <error.h>
#include <QColor>
#include <QtCharts>
#include "controlpanel.h"
#include "ui_controlpanel.h"

using namespace QtCharts;
const bool IsData[6]={1,1,1,1,1,0};
const QColor DataColor[6]={"Red",  // 烟雾浓度 - 红色系
                            QColor(100, 200, 255),  // 温度 - 蓝色系
                            QColor(100, 255, 150),  // 水位 - 绿色系
                            QColor(255, 200, 100),  // 电压 - 橙色系
                            QColor(200, 100, 255),  // 数据1 - 紫色系
                            QColor(100, 255, 255)   // 数据2 - 青色系
};

//构造函数//
ControlPanel::ControlPanel(QWidget *parent, int room) :
    QWidget(parent),room(room),
    ui(new Ui::ControlPanel)
{
    /////////////////////////////////////固定组件ui设置/////////////////////////////////////////////

    ui->setupUi(this);
    value.room=room;

    ///////////////图片居中设置///////////////
    IMAGE = new image_http(ui,this);
        ui->label_widget->setAlignment(Qt::AlignCenter);  // 设置居中
        //ui->label_widget->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
       ui->label_widget->setScaledContents(false);  // 禁用自动填充
    /////////////////endl/////////////////


    connect(ui->Led,&QPushButton::clicked,this,[=]
    {
        emit returnroom(value.room);
        if(value.led)ui->LedStatus->setText(QString("当前状态:开启"));
       else ui->LedStatus->setText(QString("当前状态:关闭"));
    });//点击后发送给主框架让它发送指令给硬件c
    connect(ui->quit,&QPushButton::clicked,this,[=]{this->hide();});//点击后隐藏
    camers = new Camers(ui,this);//创建初始视频捕捉
    ///////////////////////设置初始标签/////////////////////
    if(IsDataEnabled[0]==true)
    ui->data1->setText(QString("%1:  %2").arg(tabelname[0]).arg(units[0]));
    else ui->data1->close();
    if(IsDataEnabled[1]==true)
    ui->data2->setText(QString("%1:  %2").arg(tabelname[1]).arg(units[1]));
    else ui->data2->close();
    if(IsDataEnabled[2]==true)
    ui->data3->setText(QString("%1:  %2").arg(tabelname[2]).arg(units[2]));
    else ui->data3->close();
    if(IsDataEnabled[3]==true)
    ui->data4->setText(QString("%1:  %2").arg(tabelname[3]).arg(units[3]));
    else ui->data4->close();
    if(IsDataEnabled[4]==true)
    ui->data5->setText(QString("%1:  %2").arg(tabelname[4]).arg(units[4]));
    else ui->data5->close();
    if(IsDataEnabled[5]==true)
    ui->data6->setText(QString("%1:  %2").arg(tabelname[5]).arg(units[5]));
    else ui->data6->close();
    ////////////////////end//////////////////////////////



    //////////////////////////////////////end/////////////////////////////////////////////////////////
     /////////////////////////////////////////////视频再捕捉//////////////////////////////////////////////////
    prober = new videoprober;
    //if(!prober->attachToSource(NULL));

    connect(IMAGE,&image_http::topeopel,this,[=](int peopel){ui->people->setText(QString("当前画面人数%1").arg(peopel));});
    connect(prober, &videoprober::frameProcessed,
     [&](const QImage &img) {
            imge=new QImage (img);
    });//帧处理

    ///////////////////////////////////截图处理///////////////////////////////////
    connect(ui->photo,&QPushButton::released,this,[=]
    {
       if(ui->cameras->currentIndex()!=0)
       {
       ///////////////////////图片处理////////////////////
       QPixmap Pix;
       QImage image=imge->copy();
       time = QDateTime::currentDateTime().toString("yyyy-MM-ddTHH:mm:ssZ");//当前时间
       QString str=time;
       QString safeTime = str.replace(":", "-");
       D=QString(Photo_Dir+"room%1/%2").arg(room).arg(safeTime);//路径名
       QDir dir;
       if(!dir.mkpath(D)) {
           qDebug() << "目录创建失败：" << D;
           qDebug() << "错误信息：" << strerror(errno);
       } else {
           qDebug() << "目录创建成功：" << QDir::toNativeSeparators(D);
       }
       QImage returnimage =  image_http::Base64toImage( IMAGE->post_image( image_http::imageToBase64(*imge)));//获取识别图
       //connect()
       if(!returnimage.isNull()){
           QSize targetSize = ui->label_widget->size();
             Pix = QPixmap::fromImage(returnimage).scaled(
                    targetSize,
                    Qt::KeepAspectRatio,
                    Qt::SmoothTransformation
                );
             ui->label_widget->setPixmap(Pix);
             image.save(QString("%1/%2").arg(D).arg("SrcImage.jpg"));
             returnimage.save(QString("%1/%2").arg(D).arg("processedImage.jpg"));
             qDebug()<<time<<D;

        }else return ;


        }else
       {
           qDebug()<<"请打开摄像头资源";
       }
        ////////////////////////end/////////////////////////

    });//发送图像并处理

    ///////////////////////////end///////////////////////////////

    connect(IMAGE,&image_http::return_person,this,[=](int persons){
        /////////////////////////入库数据处理/////////////////
            QString data;
            if(persons>0) {
                data=QString("识别画面中人数为:%1").arg(persons);
                //QMessageBox::warning(this,"监控警告", "路灯监控检测有未知人员！");
                WarningInfo info;
                info.time=QTime::currentTime();
                info.data=QString("路灯监控检测有%1人!").arg(persons);
                info.name="room";
                queue->AddDatawarning(info);
            }
            else data=QString("识别画面中无人");
            ui->people->setText(data);
            sql->Table->QSqlPhotoAdd(time,QString("%1/%2").arg(D).arg("SrcImage.jpg"),QString("%1/%2").arg(D).arg("processedImage.jpg"),data);

            ///////////////////////end////////////////////////////////

    });



   connect(ui->cameras,QOverload<int>::of(&QComboBox::currentIndexChanged),prober,[=](int index){
        prober->attachToSource(NULL);
       imge=new QImage;
       ui->label_widget->clear();
       if(index!=0){
           prober->attachToSource(Cameras[index-1]);
       }else
       {
           prober->attachToSource(NULL);
           ui->people->setText("   无识别");
       }
   });
    ////////////////////////////////////////////end/////////////////////////////////////

   /////////////////////////////////////数据库//////////////////////////////////
   qDebug()<<"执行前room="<<value.room;
   sql=new Q_SQLite(NULL,value.room);
   connect(ui->sqlite,&QPushButton::clicked,this,[=]{this->hide();sql->show();});//切换到数据库页面

   connect(sql,&Q_SQLite::quit,this,[=]{this->show();sql->hide();});//返回主控面板

   ///////////////////////////////////end/////////////////////////////////////

   //////////////////////////////////数据折线图//////////////////////////////

    ///////////////////////////////折线图chart类操作////////////////////////
      QChart * chart = new QChart();
      //ui->chartView->setRenderHint(QPainter::Antialiasing);
      //////////////////////////折线图表头设置///////////////////////////////
      QString datatitle[6];
      for(int i=0;i<6;i++)
      {
          if(i==0)datatitle[i]=QString("%1%2").arg(tabelname[i]).arg(units[i]);
          if(IsData[i]==1&&IsDataEnabled[i])
          datatitle[i]=QString("/%1%2").arg(tabelname[i]).arg(units[i]);
          else datatitle[i]="";
      }

      chart->setTitle(QString("%1%2%3%4%5%6").arg(datatitle[0]).arg(datatitle[1]).arg(datatitle[2]).arg(datatitle[3]).arg(datatitle[4]).arg(datatitle[5]));/*设置图例标题*/
      ui->chartView->setChart(chart);
      ui->chartView->setRenderHint(QPainter::Antialiasing, true);/*抗锯齿*/
      chart->legend()->setVisible(true);
      chart->setTitleBrush(QBrush(QColor(220, 220, 255))); // 淡紫色标题
      QFont titleFont;
      titleFont.setPointSize(7);
      titleFont.setBold(true);
      titleFont.setFamily("Segoe UI"); // 使用现代字体
      chart->setTitleFont(titleFont);
      //chart->legend()->setAlignment(Qt::AlignBottom);
      //chart->legend()->setBackgroundVisible(true);
      QLinearGradient chartBackground(0, 0, 0, 1);
      chartBackground.setColorAt(0.0, QColor(15, 20, 35));    // 顶部: 深蓝黑
      chartBackground.setColorAt(0.3, QColor(25, 35, 60));    // 上中部: 蓝紫
      chartBackground.setColorAt(0.7, QColor(20, 30, 50));    // 下中部: 深蓝紫
      chartBackground.setColorAt(1.0, QColor(10, 15, 30));    // 底部: 更深蓝黑
      chartBackground.setCoordinateMode(QGradient::ObjectBoundingMode);
      chart->setBackgroundBrush(QBrush(chartBackground));

      // 创建绘图区域的高级渐变背景
      QLinearGradient plotAreaBackground(0, 0, 1, 1);
      plotAreaBackground.setColorAt(0.0, QColor(25, 35, 60, 220));  // 左上: 蓝紫
      plotAreaBackground.setColorAt(0.5, QColor(20, 30, 50, 220));  // 中心: 深蓝紫
      plotAreaBackground.setColorAt(1.0, QColor(15, 25, 45, 220));  // 右下: 更深蓝紫
      plotAreaBackground.setCoordinateMode(QGradient::ObjectBoundingMode);
      chart->setPlotAreaBackgroundBrush(QBrush(plotAreaBackground));
      chart->setPlotAreaBackgroundVisible(true);



      ///////////////////////////////end/////////////////////////////////

      ////////////////////////////设置x时间轴/////////////////////////////
      ax = new QDateTimeAxis();
      ax->setTickCount(6);//设置x轴间隔
      ax->setLineVisible(true);//显示坐标轴线
      ax->setGridLineVisible(true);//启动与时间对齐的网格线方便对齐
      ax->setFormat("hh:mm:ss");//设置时间格式
      ax->setRange(QDateTime::currentDateTime(), QDateTime::currentDateTime().addSecs(30));//初始为现在的时间，末尾为30秒后的时间
      QFont font = ax->labelsFont();
      font.setPointSize(10);  // 你可以改成更小或更大
      ax->setLabelsFont(font);
      ax->setTitleBrush(QBrush(QColor(200, 200, 255))); // 淡紫色标题
      ax->setLabelsBrush(QBrush(QColor(180, 180, 220))); // 浅蓝色坐标轴标签
      ax->setGridLineVisible(true);
      ax->setGridLineColor(QColor(70, 80, 110, 150)); // 半透明网格线
      ax->setLinePen(QPen(QColor(120, 130, 170), 1.5)); // 坐标轴线颜色和粗细

      //////////////////////////////end/////////////////////////////////////
      //////////////////////////设置y轴数据轴////////////////////////////////
      QValueAxis *ay = new QValueAxis();//数据轴
      QString ytitle[6];

      for(int i=0;i<6;i++)
      {
      if(i==0)ytitle[i]=QString("%1").arg(tabelname[i]);
      if(IsData[i]==1&&IsDataEnabled[i])
      ytitle[i]=QString("/%1").arg(tabelname[i]);
      else ytitle[i]="";
      }

      ay->setTitleText(QString("%1%2%3%4%5%6").arg(ytitle[0]).arg(ytitle[1]).arg(ytitle[2]).arg(ytitle[3]).arg(ytitle[4]).arg(ytitle[5]));
      ay->setTickCount(10);
      ay->setLabelFormat("%d");//让y轴显示出小数部分
      ay->setRange(0, 100);//设置上下限
      ay->setLineVisible(true);//显示y轴

      //ay->setGridLineVisible(true);//启动与数据对齐的网格
      //设置y轴字体大小
      QFont fontY = ay->labelsFont();
      fontY.setPointSize(7);
      ay->setLabelsFont(fontY);
      ay->setTitleBrush(QBrush(QColor(200, 200, 255))); // 淡紫色标题
      ay->setLabelsBrush(QBrush(QColor(180, 180, 220))); // 浅蓝色坐标轴标签
      ay->setGridLineVisible(true);
      ay->setGridLineColor(QColor(70, 80, 110, 150)); // 半透明网格线
      ay->setGridLinePen(QPen(QBrush(QColor(70, 80, 110)), 1, Qt::DotLine));
      ay->setLinePen(QPen(QColor(120, 130, 170), 1.5)); // 坐标轴线颜色和粗细
     ////////////////////////////////end/////////////////////////////////
    ///////////////////////////设置数据折线///////////////////////////////





      QDateTime t= QDateTime::currentDateTime();
      LowLine = new QLineSeries;
      LowLine->setColor("wident");
      LowLine->append(t.toMSecsSinceEpoch(),0);
      int h=0;
      for(int i =0;i<6;i++)
    {
        if(IsData[i]&&IsDataEnabled[i])
        {
            //h+=20;
            /////////////折线颜色和填充设置///////////////
            QColor fillColor = DataColor[i];
            QPen pen(DataColor[i]);
            pen.setWidth(3);  // 增加线条宽度使其更明显
            pen.setStyle(Qt::SolidLine);

            dataline[i] = new QLineSeries;
            dataline[i]->append(t.toMSecsSinceEpoch(), 0);
            value.Data[i] = QString::number(h);
            dataline[i]->setName(Dataname[i]);

            // 使用更明显的线条样式
            dataline[i]->setPen(pen);

            valueline[i] = new QAreaSeries(dataline[i], LowLine);
            valueline[i]->setName(Dataname[i]);
            QLinearGradient gradient(0, 0, 0, 1);

               // 获取数据颜色
               QColor topColor = DataColor[i];
               topColor.setAlpha(80); // 顶部稍微透明

               QColor midColor = DataColor[i];
               midColor.setAlpha(30); // 中间更透明

               QColor bottomColor = DataColor[i];
               bottomColor.setAlpha(0); // 底部完全透明

               // 设置多个颜色停点
               gradient.setColorAt(0.0, topColor);    // 顶部
               gradient.setColorAt(0.5, midColor);    // 中间
               gradient.setColorAt(1.0, bottomColor); // 底部

               gradient.setCoordinateMode(QGradient::ObjectBoundingMode);
            // 使用更明显的边界线
            QPen areaPen(DataColor[i]);
            areaPen.setWidth(2); // 边界线稍微细一点，避免与数据线冲突
            areaPen.setStyle(Qt::SolidLine);
            valueline[i]->setPen(areaPen);

            valueline[i]->setBrush(QBrush(gradient));

            chart->addSeries(valueline[i]);
            chart->setAxisX(ax, valueline[i]);
            chart->setAxisY(ay, valueline[i]);
        //////////////////end/////////////////////


        }
    }
      for (QLegendMarker* marker : chart->legend()->markers()) {
            for(int i=0;i<6;i++)
            {
             if(IsData[i]&&IsDataEnabled[i]){
             if(marker->series()->name()==Dataname[i])
              {
              marker->setBrush(QBrush(DataColor[i]));
              marker->setPen(QPen(DataColor[i]));
             }
             }
             }
       }

    //ui->chartView->setRenderHint(QPainter::Antialiasing);
    //chart->setBackgroundBrush(QBrush("blue")); // 深灰背景
      // 添加背景网格纹理效果（通过自定义绘制）
      // 设置更明显的图例
      chart->legend()->setVisible(true);
      chart->legend()->setAlignment(Qt::AlignTop); // 将图例放在顶部更显眼位置
      //chart->legend()->setBackgroundVisible(true);
      //chart->legend()->setBrush(QBrush(QColor(40, 45, 70, 230))); // 半透明背景
      //chart->legend()->setPen(QPen(QColor(100, 110, 150), 1.5)); // 更明显的边框
      chart->legend()->setPen(QPen(QColor(80, 90, 130), 1)); // 边框
      chart->legend()->setLabelBrush(QBrush(QColor(220, 220, 255))); // 淡紫色文字
      chart->legend()->setFont(QFont("Segoe UI", 9)); // 现代字体

      // 自定义图例标记（使用更大的标记）
      chart->legend()->setMarkerShape(QLegend::MarkerShapeRectangle);
      chart->legend()->setBorderColor(QColor(100, 110, 150));

      // 增加图例项间距
      chart->legend()->setContentsMargins(10, 10, 10, 10);


    ////////////////////////////////end//////////////////////////////////


    /////////////////////////////////end///////////////////////////////////

     //chartView->chart()->setBackgroundBrush(QBrush(Qt::blue));

    QTimer *timer = new QTimer(this);
    timer->start(2000);
    connect(timer,&QTimer::timeout,this,[=]{this->DataChartUp();});//两秒刷新一次数据

   //////////////////////////////////end///////////////////////////////////
    //////////////////////////警告调用////////////////////////////////

    queue=new warning_queue(this);
    /*
    QTimer *ti=new QTimer;
    ti->start(1000);
    cs=0;
    connect(ti,&QTimer::timeout,this,[=]{
        if(cs>2){
            ti->stop();
        }
        WarningInfo info;
        info.data="这是一个究极测试";
        info.name="room";
        info.time=QTime::currentTime();queue->AddDatawarning(info);


        info.data="30";
        info.name=Dataname[0];
        info.time=QTime::currentTime();
        queue->AddDatawarning(info);
        qDebug()<<"执行";
        cs++;
    });
    */




}
//end//
ControlPanel::~ControlPanel()
{
    delete ui;
}


//数据处理函数//
void ControlPanel::DataUp()
{
////////////////////////////Label标签刷新//////////////////////////////////
    qDebug()<<"执行了";
QTime T=QTime::currentTime();
WarningInfo Info;
if(IsDataEnabled[0]==true)
{
if(value.Data[0].toDouble()>tresholds[0]||value.Data[0].toDouble()<treshoudls_low[0])
{
    if(value.Data[0]!=nullptr)
    Info.data=value.Data[0].toDouble();
    else
    Info.data="0";

    Info.name=Dataname[0];Info.time=T;
    queue->AddDatawarning(Info);
}
ui->data1->setText(QString("%1:%2 %3").arg(tabelname[0]).arg(value.Data[0]).arg(units[0]));
}
else ui->data1->close();
if(IsDataEnabled[1]==true){
    if(value.Data[1].toDouble()>tresholds[1]||value.Data[1].toDouble()<treshoudls_low[1])
    {
        if(value.Data[1]!=nullptr)
        Info.data=value.Data[1];
        else
        Info.data="0";
        Info.name=Dataname[1];Info.time=T;
        queue->AddDatawarning(Info);
    }
ui->data2->setText(QString("%1:%2 %3").arg(tabelname[1]).arg(value.Data[1]).arg(units[1]));
}
else ui->data2->close();
if(IsDataEnabled[2]==true){
    if(value.Data[2].toDouble()>tresholds[2]||value.Data[2].toDouble()<treshoudls_low[2])
    {
        if(value.Data[2]!=nullptr)
        Info.data=value.Data[2];
        else
        Info.data="0";
        Info.name=Dataname[2];Info.time=T;
        queue->AddDatawarning(Info);
    }
ui->data3->setText(QString("%1:%2 %3").arg(tabelname[2]).arg(value.Data[2]).arg(units[2]));
}
else ui->data3->close();
if(IsDataEnabled[3]==true){
    if(value.Data[3].toDouble()>tresholds[3]||value.Data[3].toDouble()<treshoudls_low[3])
    {
        if(value.Data[3]!=nullptr)
        Info.data=value.Data[3];
        else
        Info.data="0";
        Info.name=Dataname[3];Info.time=T;
        queue->AddDatawarning(Info);
    }
ui->data4->setText(QString("%1:%2 %3").arg(tabelname[3]).arg(value.Data[3]).arg(units[3]));
}
else ui->data4->close();
if(IsDataEnabled[4]==true){
    if(value.Data[4].toDouble()>tresholds[4]||value.Data[4].toDouble()<treshoudls_low[4])
    {
        if(value.Data[4]!=nullptr)
        Info.data=value.Data[4];
        else
        Info.data="0";
        Info.name=Dataname[4];Info.time=T;
        queue->AddDatawarning(Info);
    }
ui->data5->setText(QString("%1:%2 %3").arg(tabelname[4]).arg(value.Data[4]).arg(units[4]));
}
else ui->data5->close();
if(IsDataEnabled[5]==true){
    if(value.Data[5].toDouble()>tresholds[5]||value.Data[5].toDouble()<treshoudls_low[5])
    {
        if(value.Data[5]!=nullptr)
        Info.data=value.Data[5];
        else
        Info.data="0";
        Info.name=Dataname[5];Info.time=T;
        queue->AddDatawarning(Info);
    }
ui->data6->setText(QString("%1:%2 %3").arg(tabelname[5]).arg(value.Data[5]).arg(units[5]));
}
else ui->data6->close();
/////////////////////////////////////end//////////////////////////////////
///////////////////////////数据库刷新////////////////////////////////
sql->Table->QSqlAdd(value);
//////////////////////////////end//////////////////////////////////
//////////////////////////警告调用/////////////////////////////////



//////////////////////////end///////////////////////////////////
}
//
void ControlPanel::DataChartUp()
{
    ////////////////////////////数据图刷新////////////////////////
    qint64 Time=QDateTime::currentDateTime().toMSecsSinceEpoch();
    LowLine->append(Time,0);
    for(int i=0;i<6;i++)
    {
        if(IsDataEnabled[i]==1&&IsData[i]==1)
        {
         dataline[i]->append(Time,value.Data[i].toDouble());
        }
    }
    if( LowLine->count() > 16)
      {
        LowLine->removePoints(0,1);
                /*移除第一个点*/
        for(int i=0;i<6;i++)
        if(IsDataEnabled[i]==1&&IsData[i]==1)
        dataline[i]->removePoints(0, 1);
     }
    if (LowLine->count() > 15)
    {
        ax->setRange(QDateTime::fromMSecsSinceEpoch(LowLine->at(0).x()),
        QDateTime::fromMSecsSinceEpoch(LowLine->at(LowLine->count()-1).x()));
    }//更改x轴
    //////////////////////////////end//////////////////////////
}
//////////////////////////////////警报类///////////////////////////////////////////
