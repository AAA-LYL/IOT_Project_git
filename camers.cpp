#include "camers.h"
#include "mainwindow.h"

Camers::Camers(Ui::ControlPanel* ui,QObject *parent) : QObject(parent),room_ui(ui)
{


    camera = Cameras[0];     //初始化实例化第一监测到的相机对象
    viewfinder = new QCameraViewfinder(room_ui->widget);//绑定取景器
    if(! room_ui->widget->layout()) {
         room_ui->widget->setLayout(new QVBoxLayout);
        }//创建布局
    room_ui->label_widget->setLayout(new QVBoxLayout);

    room_ui->widget->layout()->addWidget(viewfinder);//绑定布局

    imageCapture = new QCameraImageCapture(camera);//图像捕捉绑定摄像头

    //设置默认摄像头参数
    QCameraViewfinderSettings set;

    camera->setViewfinderSettings(set);
                              //开启相机
    room_ui->cameras->addItem("关闭摄像头");
    for(const QCameraInfo &cameraInfo:cameras) {
        qDebug() << "CameraInfo:" << cameraInfo;
        room_ui->cameras->addItem(cameraInfo.description());//查找到的摄像头名字
    }
    room_ui->cameras->setCurrentIndex(0);//初始为摄像头0

    camera->setCaptureMode(QCamera::CaptureStillImage);  //设定捕获模式
    camera->setViewfinder(viewfinder);                   //设置取景器
    viewfinder->hide();//初始隐藏取景器
    set.setResolution(1280, 720);                 //设置显示分辨率
    set.setMaximumFrameRate(25);                 //设置帧率
    //camera->start();

    //添加初始化相机的分辨率选项
    mResSize = camera->supportedViewfinderResolutions();
    for (const QSize &msize:mResSize) {
           qDebug() << msize; //摄像头支持分辨率打印
           room_ui->CamerasSize->addItem(QString::number(msize.width(), 10) + "*" + QString::number(msize.height(), 10));
    }
    room_ui->CamerasSize->setCurrentIndex(0);//设置初始分辨率



    connect(room_ui->cameras, QOverload<int>::of(&QComboBox::activated), [=](int index){
        //删除前相机的所有分辨率内容
        qDebug()<<"index:"<<index;
        for (int i = 0; i < mResSize.size(); i++) {
               room_ui->CamerasSize->removeItem(0);
        }
        if(index==0)
        {
            viewfinder->hide();
            for (int i = 0; i < mResSize.size(); i++) {
                   room_ui->CamerasSize->removeItem(0);
            }
             room_ui->cameras->setCurrentIndex(0);//指向关闭
             cameraid=0;
        }else{
        viewfinder->show();
        camera = Cameras[index-1];           //camera指向指定的摄像头
        cameraid=index;        camera->setCaptureMode(QCamera::CaptureStillImage);  //设定捕获模式
        camera->setViewfinder(viewfinder);                   //设置取景器
        camera->load();
        camera->start();
        //添加新相机的所有分辨率
        mResSize.clear();
        mResSize = camera->supportedViewfinderResolutions();
        for (const QSize &msize:mResSize) {
               qDebug() << msize; //摄像头支持分辨率打印
               room_ui->CamerasSize->addItem(QString::number(msize.width(), 10) + "*" + QString::number(msize.height(), 10));
            }
         emit up(index);

        room_ui->CamerasSize->setCurrentIndex(0);//让分辨率指向第一个
        qDebug()<<"发送"<<index;
        }

    });//切换摄像头时

    connect(room_ui->CamerasSize, QOverload<int>::of(&QComboBox::activated), [=](int index){

        //重新设置摄像头参数
        QCameraViewfinderSettings reset;
        reset.setResolution(mResSize[index]);
        camera->setViewfinderSettings(reset);
    });//设置分辨率

}
void Camers::Mutex()
{

    viewfinder->hide();
     for (int i = 0; i < mResSize.size(); i++) {
            room_ui->CamerasSize->removeItem(0);
     }
      cameraid=0;
      room_ui->cameras->setCurrentIndex(0);
      qDebug()<<"触发后"<<cameraid;
}
Camers::~Camers()
{
    if(camera) {
            camera->stop();  // 停止摄像头工作
            delete camera;   // 释放摄像头对象
        }
        // viewfinder由父部件管理，无需手动删除
        if(imageCapture) {
            delete imageCapture;  // 释放图像捕获对象
        }
}
