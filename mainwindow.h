#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtMqtt/qmqttclient.h>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonValue>
#include <QJsonObject>
#include <QCamera>
#include <QCameraViewfinder>
#include <QCameraImageCapture>
#include <QCameraInfo>
#include <QCameraViewfinderSettings>
#include <QStatusBar>
#include <QTimer>

namespace  data{


enum Dataenum{
    SmokeLevel,
    temp,
    waterLevel,
    vcc,
    data1,
    data2
};//枚举数据变量
struct data_value
{
    QString Data[6];//变量内容
    int room;
    bool led=false;
};
const int RoomMax=3;//可启用房间数
const QString Dataname[6]={"Lux","Temp","Hum","Shuntv","Vol","data2"};//变量名
const QString tabelname[6]={"光照强度","温度","湿度","电流","电压","数据2"};//变量中文名
const QString units[6]={"(lux)","(°C)","(%)","(mA)","(Vcc)","(u2)"};//变量单位
}
extern double tresholds[6];//数据高位阈值
extern double treshoudls_low[6];//数据低位阈值
const QString mqtt = "127.0.0.1";//mqtt服务器地址
const QString mqtt_pulish="test1data";//订阅主题
const QString mqtt_topic = "test1";//发布主题
const QString http_url = "http://127.0.0.1:5000/infer";//http yolo识别api接口
const QString Photo_Dir="D:/Pictures/photo/";//图片存储地址
extern int get_dataIs_Index();//当前启动的数据数量

extern bool IsDataEnabled[6];//对应为1时启用

extern QCamera *Cameras[];//相机实例

extern QList<QCameraInfo> cameras;        //相机列表
extern QString token;
using namespace data;
QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
signals:
    void RoomData(data_value value);
public:
    MainWindow(QWidget *parent = nullptr);

    ~MainWindow();

    void SetDataRun(enum Dataenum Data_enum);//设置变量启动

    void SetDataDis(enum Dataenum Data_enum);//设置变量关闭

    void MqttSetInt(QString MQtt,int ID,QString Client,QString User,QString Password);//MQtt设置函数

    QTimer MQtt_port;//MQtt重连

    void MessageReceived(QMqttMessage test);//接收消息处理函数

    void PublishComand(int Room);//发送给指定房间命令

    void PublishMessage(const QString &topic, const QByteArray &payload);//下发指定消息给指定主题

    void srctotrue();//MQTT连接成功处理

    int room;//数据传回的房间

    QMqttClient * Client;//MQTT客户端变量

    QMqttSubscription *Subscription;//MQTT订阅变量

    data_value value_Index[3];//三个数据变量

    int MQtt_Count=0;//MQTT重连次数




private:
    Ui::MainWindow *ui;


};
#endif // MAINWINDOW_H
