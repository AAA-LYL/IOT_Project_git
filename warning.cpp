#include "warning.h"
#include "ui_warning.h"
warning::warning(QWidget *parent) :
    QWidget(parent),grend(parent),
    ui(new Ui::warning)
{
    ui->setupUi(this);
       Timer = new QTimer;
       this->setObjectName("warning");  // 设置对象名用于样式表选择
       Timer->setSingleShot(true);      // 设置定时器为单次触发
       Time = new QTime;
       setWindowOpacity(0);             // 初始透明度为0，实现淡入效果
       setAttribute(Qt::WA_StyledBackground); // 启用样式表背景绘制

       // 设置警告窗口样式
       QString styleSheet =
           "QWidget#warning {"
           "   background: qlineargradient(x1: 0, y1: 0, x2: 0, y2: 1,"
           "               stop: 0 #FFEBEE, stop: 1 #FFCDD2);" // 渐变背景
           "   border: 1px solid #F44336;"                     // 边框颜色
           "   border-radius: 8px;"                           // 圆角边框
           "}"
           "QLabel {"
           "   color: #D32F2F;"                               // 文字颜色
           "}";

       this->setStyleSheet(styleSheet);

       // 设置时间标签样式
       ui->time->setStyleSheet(
           "QLabel {"
           "   color: #666666;"
           "   font-size: 13px;"
           "   font-weight: bold;"
           "   background: transparent;"
           "}"
       );

       // 设置消息标签样式
       ui->message->setStyleSheet(
           "QLabel {"
           "   color: #333333;"
           "   font-size: 15px;"
           "   background: transparent;"
           "   padding: 2px;"
           "}"
       );


    //setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);//垂直方向
    setMinimumSize(length,Width);
    this->show();
    this->move(0,0);
    connect(Timer,&QTimer::timeout,this,[=]{emit setclose(this->id);});

}

warning::~warning()
{
    delete ui;
    delete Timer;
}
void warning::setpos(int x,int y)
{
    this->move(x,y);
    pos=QPoint(x,y);
}
void warning::setmessage(WarningInfo winfo)
{


    //qDebug()<<"执行前警告数";
    ui->time->setText(winfo.time.toString("AP hh:mm"));
    *Time=winfo.time;
    bool datais=0;
    for(int i=0;i<6;i++)
    if(IsDataEnabled[i]&&Dataname[i]==winfo.name)
    {
    name =winfo.name;//把name赋值
    QString out;
    if(winfo.data.toDouble()>tresholds[i])
    {
    out="当前%1为%2以超出设置高位阈值%3";
    ui->message->setText(QString(out).arg(tabelname[i]).arg(winfo.data).arg(tresholds[i]));//设置警报消息
    }
    if(winfo.data.toDouble()<treshoudls_low[i])
    {
    out="当前%1为%2以低于设置低位阈值%3";
    ui->message->setText(QString(out).arg(tabelname[i]).arg(winfo.data).arg(treshoudls_low[i]));//设置警报消息
    }
    //qDebug()<<"定时开始";
    Timer->start(5000);
    datais=1;
    return;
    }
    name =winfo.name;//把name赋值
    ui->message->setText(winfo.data);//设置警报消息
    Timer->start(5000);
}
void warning::Delaytinme(WarningInfo winfo)
{
    ui->time->setText(winfo.time.toString("AP hh:mm"));
    bool datais=0;
    for(int i=0;i<6;i++)
    if(IsDataEnabled[i]&&Dataname[i]==winfo.name)
    {
        QString out;
        if(winfo.data.toDouble()>tresholds[i])
        {
        out="当前%1为%2以超出设置高位阈值%3";
        ui->message->setText(QString(out).arg(tabelname[i]).arg(winfo.data).arg(tresholds[i]));//设置警报消息
        }
        if(winfo.data.toDouble()<treshoudls_low[i])
        {
        out="当前%1为%2以低于设置低位阈值%3";
        ui->message->setText(QString(out).arg(tabelname[i]).arg(winfo.data).arg(treshoudls_low[i]));//设置警报消息
        }
    datais=1;
    }
    if(!datais)
    {
        ui->message->setText(winfo.data);
    }
    Timer->stop();
    Timer->start(5000);
}//刷新数据时间并延长定时时间


void warning::topos()
{
    int x=grend->width()-this->width();
    int y=this->height()*id;
    move(x,y);
    //qDebug()<<x<<"______"<<y;
}
//////////////////////////样式设置//////////////////////////////////////

