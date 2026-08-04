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
    void Mutex();//互斥处理函数

    Ui::ControlPanel *room_ui;

    QCamera *camera;                   //相机
    QCameraViewfinder *viewfinder;     //取景器
    QCameraImageCapture *imageCapture; //图像捕获
    QList<QSize> mResSize = {};        //分辨率列表
    int cameraid=0;//id互斥判断
signals:
    void up(int id);

};

#endif // CAMERS_H
