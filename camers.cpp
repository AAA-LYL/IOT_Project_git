#include "camers.h"
#include "mainwindow.h"

Camers::Camers(Ui::ControlPanel* ui,QObject *parent) : QObject(parent),room_ui(ui)
{

    SetLayout(ui->widget);    //布局绑定取景器

    CameraSetSize = new QTimer;

    room_ui->label_widget->setLayout(new QVBoxLayout);//为截取图片其准备布局

    CameraInit();//初始化

    SlotFuns();//信号槽的连接


}

QImage Camers::GetCameraImage()
{
    if (viewfinder) {
        return viewfinder->grab().toImage();
    }
    return QImage();
}//截图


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



void Camers::SetLayout(QWidget *Wgt)
{
    viewfinder = new QCameraViewfinder(Wgt);//绑定取景器
    if(!Wgt->layout()) {
        Wgt->setLayout(new QVBoxLayout);
    }//创建布局
    Wgt->layout()->addWidget(viewfinder);//绑定布局
}//设置布局绑定取景器



void Camers::CameraInit()
{

    room_ui->cameras->addItem("关闭摄像头");
    for(const QCameraInfo &cameraInfo:cameras) {
        room_ui->cameras->addItem(cameraInfo.description());//添加摄像头列表
    }
    room_ui->cameras->setCurrentIndex(0);//初始为关闭摄像头
}



void Camers::CameraStart()
{

    camera->setCaptureMode(QCamera::QCamera::CaptureViewfinder);  //设定捕获模式
    camera->setViewfinder(viewfinder);                   //设置取景器
    camera->load();//加载摄像头
    CameraSetSize->start(500);

}



void Camers::CameraStop()
{

    if(camera!=NULL){
        camera->stop();
        QCamera *c=camera;
        camera=nullptr;
        delete c;
    }
}//摄像头绑定前初始化



void Camers::SwitchCameraSlot(int index)
{
        qDebug()<<"index:"<<index;//输出当前摄像头index
        ClearResSizeList();//清除分辨率表
        if(index!=0){
            qDebug()<<"此时不为空";
            viewfinder->show();
            CameraStart();//开启摄像头
            emit up(index);
            cameraid=index;
            qDebug()<<"发送"<<index;
        }else{
            CameraStop();     //释放摄像头资源，准备切换摄像头
            viewfinder->hide();
            cameraid=0;
        }
}//切换摄像头的槽函数



void Camers::ClearResSizeList()
{
    mResSize.clear();//清除分辨率
    room_ui->CamerasSize->clear();//清除图表的分辨率
}



void Camers::SlotFuns()
{

    connect(room_ui->CamerasSize, QOverload<int>::of(&QComboBox::activated),this, [=](int index){
        //重新设置摄像头参数
        if(!mResSize.isEmpty()){
            camera->stop();
            QCameraViewfinderSettings reset;
            reset.setPixelFormat(QVideoFrame::Format_YUYV);
            reset.setResolution(mResSize[index]);
            camera->setViewfinderSettings(reset);
            camera->start();
        }
    });//设置分辨率
    connect(CameraSetSize,&QTimer::timeout,this,[=]{
        /*添加初始化相机的分辨率选项*/
        mResSize = camera->supportedViewfinderResolutions();
        for(const QSize &msize:mResSize) {
            qDebug() << msize; //摄像头支持分辨率打印
            room_ui->CamerasSize->addItem(QString::number(msize.width(), 10) + "*" + QString::number(msize.height(), 10));
        }
        if(mResSize.isEmpty()){
        room_ui->CamerasSize->addItem(QString::number(640,10) + "*" + QString::number(480, 10));
        mResSize.append(QSize(640,480));
        }
        room_ui->CamerasSize->setCurrentIndex(0);//初始分辨率
        /*设置默认摄像头参数*/
        QCameraViewfinderSettings set;
        set.setResolution(mResSize[room_ui->CamerasSize->currentIndex()]);                 //设置显示分辨率
        set.setMaximumFrameRate(30);                 //设置帧率
        set.setPixelFormat(QVideoFrame::Format_YUYV);
        camera->setViewfinderSettings(set);//使用模式设置
        /*摄像头启动*/
        camera->start();//开始
        CameraSetSize->stop();;

    });
}


Camers::~Camers()
{
    if(camera) {
    camera->stop();  // 停止摄像头工作
    QCamera *c = camera;
    camera = nullptr;   // 释放摄像头对象
    delete c;

    }

}
