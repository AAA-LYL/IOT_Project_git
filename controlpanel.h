#ifndef CONTROLPANEL_H
#define CONTROLPANEL_H
#include <QWidget>
#include "mainwindow.h"
#include "camers.h"
#include "videoprober.h"
#include "image_http.h"
#include "q_sqlite.h"
#include "warning.h"
#include "warning_queue.h"
namespace Ui {
class ControlPanel;
}

class ControlPanel : public QWidget
{
    Q_OBJECT
signals:
    void returnroom(int ROOM);//下发指令的房间


public:
    explicit ControlPanel(QWidget *parent = nullptr,int room=0);
    ~ControlPanel();
    void DataUp();          //数据处理函数
    void toimage(QImage);   //图片发送云平台再接收
    virtual void on_led();  //灯光开关
    data_value value;
    image_http *IMAGE;      //http类
    Q_SQLite *sql;          //数据库类
    Camers *camers;         //摄像头类
    int room;               //房间号
    QString time;           //时间
    QString D;              //存储地址
    qreal last=0;

    /////////////////////////视图内容///////////////////
    //QChartView* chartView;    //视图类
    QLineSeries *dataline[6];   //数据线类
    QAreaSeries *valueline[6];  //填充类
    QLineSeries *LowLine;
    QDateTimeAxis *ax;          //x轴
    void DataChartUp();
    ////////////////////////end///////////////////////
    //////////////////警告/////////////////////
    int cs;
    warning_queue *queue;
protected:
    Ui::ControlPanel *ui;
private:

};

#endif // CONTROLPANEL_H
