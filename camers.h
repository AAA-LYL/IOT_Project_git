#ifndef CAMERS_H
#define CAMERS_H

#include <QtCharts>
#include <QObject>
#include <QCamera>
#include <QCameraViewfinder>
#include <QCameraImageCapture>
#include <QCameraInfo>
#include <QCameraViewfinderSettings>
#include "ui_controlpanel.h"
class Camers : public QObject
{
    Q_OBJECT
public:

    explicit Camers(Ui::ControlPanel *ui,QObject *parent = nullptr);
    ~Camers();
    void Mutex();                       //互斥处理函数

    Ui::ControlPanel *room_ui;          //房间
    QImage GetCameraImage();            //截图
    QTimer *CameraSetSize;              //摄像头设置定时器
    QCamera *camera = nullptr;          //相机
    QCameraViewfinder *viewfinder;      //取景器
    QList<QSize> mResSize = {};         //分辨率列表
    int cameraid=0;                     //id互斥判断
    void SetLayout(QWidget *Wgt);       //取景器绑定
    void CameraInit();                  //摄像头绑定前初始化
    void CameraStart();                 //开启相机
    void CameraStop();                  //切换摄像头时卸载，方便别的指针使用
    void SlotFuns();                    //所有信号槽连接
    void SwitchCameraSlot(int index);   //切换摄像头选项的槽函数
    void ClearResSizeList();            //清除分辨率


signals:
    void up(int id);

};

#endif // CAMERS_H
