#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "controlpanel.h"
#include "camers.h"
#include "image_http.h"
#include "setdata.h"
#include "local_controlpanel.h"
//数据启动初始化
bool IsDataEnabled[6]={1,1,1,1,1,0};//默认全部启动
double tresholds[6]={1200,95,150000,95,5000,95};//数据高位阈值
double treshoudls_low[6]={10,10,10,10.10,10,-1};//数据低位阈值
int get_dataIs_Index()
{
    static int index=[]
    {
        int h=0;
        for(int i=0;i<6;i++)
         if(IsDataEnabled[i])
         h++;
        return h;
    }();
    return index;
};//数据启用个数
//end//
QList<QCameraInfo> cameras;
QString token;
QString Photo_Dir;
//主线程的构造函数
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    //摄像头初始化和信号连接

    Photo_Dir=QString( QCoreApplication::applicationDirPath())+"/Photo/";
    ui->setupUi(this);
    cameras = QCameraInfo::availableCameras();   //获取所有相机的列表
    if (cameras.count() > 0) {//摄像头数量
        for(const QCameraInfo &cameraInfo:cameras) {//输出所有摄像头
            qDebug() << cameraInfo.description();
        }
    }

    //控制面板初始化和信号连接
    ControlPanel *Control[RoomMax];//创建控制面板
    local_controlpanel *local = new local_controlpanel;
    connect(ui->localroom,&QPushButton::clicked,this,[=]{local->show();});
    for(int i=0;i<RoomMax;i++)
    {
    Control[i]=new ControlPanel(NULL,i);//实例化控制面板
    }
    for(int i=0;i<RoomMax;i++)
    {
        for(int j=0;j<RoomMax;j++)
        {
            if(i!=j){
            connect(Control[i]->camers,&Camers::up,Control[j],[=](int index){

                qDebug()<<"触发信号"<<index<<"我的摄像头"<<Control[j]->camers->cameraid;
                if(index!=0&&index==Control[j]->camers->cameraid){Control[j]->camers->Mutex();}
            });
            }
        }

    }//摄像头切换绑定
    for(int i=0;i<RoomMax;i++)
    {
        connect(Control[i]->camers,&Camers::up,local,[=](int index){
            qDebug()<<"触发信号"<<index<<"我的摄像头"<<local->camers->cameraid;
            if(index!=0&&index==local->camers->cameraid){local->camers->Mutex();}
        });
        connect(local->camers,&Camers::up,Control[i],[=](int index){
            qDebug()<<"触发信号"<<index<<"我的摄像头"<<Control[i]->camers->cameraid;
            if(index!=0&&index==Control[i]->camers->cameraid){Control[i]->camers->Mutex();}
        });
    }
    //本地摄像头切换绑定




    Client = new QMqttClient(this);

    MqttSetInt(mqtt,1883,"ttt","user","pass");//初始连接MQTT服务器设置

    for (int i=0;i<RoomMax;i++)
    {
        //添加房间号和发布房间命令//

        value_Index[i].room=i;
        //qDebug()<<"房间的room="<< Control[i]->value.room;
        ui->roomchose->addItem(QString("房间0%1").arg(i+1));//添加可以选择的房间
        connect(Control[i],&ControlPanel::returnroom,this,[=](int room)
        {
            PublishComand(room);
            Control[room]->value.led=value_Index[room].led;
        });//发布命令
        //end//
        Control[i]->setWindowTitle(QString("房间0%1").arg(i+1));

        //将接收到的消息处理好后发给房间//
        connect(this,&MainWindow::RoomData,Control[i],[=](data_value value)
        {
            //qDebug()<<Control[i]->value.room<<value.room;
            if(Control[i]->value.room==value.room)
            {
            Control[i]->value=value;
            Control[i]->DataUp();
            }else return;
        });
        //end//


    }
    room=ui->roomchose->currentIndex();//设置当前房间
    ui->room->setText(QString("打开房间0%1的控制面板").arg(room+1));//显示当前房间
    connect(ui->roomchose,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[=](int dex){
        room=dex;ui->room->setText(QString("打开房间0%1的控制面板").arg(room+1));});//修改时触发
    connect(ui->room,&QPushButton::clicked,this,[=]{Control[room]->show();});//控制面板打开按钮

    ///////////////////////////自动重连/////////////////////////
    connect(Client,&QMqttClient::stateChanged,this,[=](QMqttClient::ClientState state)
    {
        if(state==QMqttClient::Disconnected)
        {
            MQtt_port.start(5000);
        }
        if(state==QMqttClient::Connected)
        {
            MQtt_Count=0;
            srctotrue();
            MQtt_port.stop();
        }
    });
    MQtt_port.start(5000);
    connect(&MQtt_port,&QTimer::timeout,this,[=]
    {
        qDebug()<<"连接状态"<<Client->state();
        if(Client->state()!=QMqttClient::Connected)
        {
            MQtt_Count++;
            qDebug()<<"MQtt连接失败,第"<<MQtt_Count<<"次重连开始";
            MqttSetInt(mqtt,1883,"tte","user","pass");
        }
    });

    //////////////////////////end/////////////////////////////

    //token=image_http::post_token();
    //onSomeEvent();
    //////////////////////////数据阈值设置///////////////////////
    setdata *SetData=new setdata;
    connect(ui->setdata,&QPushButton::clicked,this,[=]{SetData->show();});
    ///////////////////////////end/////////////////////////////

}
//end//



//主线程的析构函数
MainWindow::~MainWindow()
{
    delete ui;
}
//end//



//MQTT初始化设置,参数分别为连接地址，端口号，用户端ID，用户名，用户密码//
void MainWindow::MqttSetInt(QString MQtt,int ID,QString client,QString User,QString Password)
{
    Client->setHostname(MQtt);
    Client->setPort(ID);
    Client->setUsername(User);
    Client->setPassword(Password);
    Client->setClientId(client);
    Client->connectToHost();
}
//end//



//MQtt连接成功处理并处理订阅，无参数//
void MainWindow::srctotrue()
{
    qDebug()<<"MQTT连接成功"<<endl;
    QMqttTopicFilter Fiter(mqtt_pulish);
    Subscription = Client->subscribe(Fiter,0);
    if(!Subscription){
        qDebug()<<"订阅失败"<<endl;
        return;
    }else{
        qDebug()<<"订阅主题"<<Subscription->topic().filter()<<"成功"<<endl;
    connect(Subscription,&QMqttSubscription::messageReceived,this,&MainWindow::MessageReceived);
    }


}
//end//




//接收格式处理，参数类型QMqttMessage类型//
void MainWindow::MessageReceived(QMqttMessage test)
{
    QJsonObject object= QJsonDocument::fromJson(test.payload()).object();
    qDebug()<<"接收到来自主题"<<Subscription->topic().filter()<<"的消息:"<<test.payload()<<endl;
    //qDebug()<<object;

    int Room =object.value("room").toString().toInt();
    //qDebug()<<Room;
    if(Room>=RoomMax||Room<0){qDebug()<<"上传的房间号错误";return;}
    for(int i=0;i<=5;i++)
    {
        value_Index[Room].Data[i]=object.value(Dataname[i]).toString();
        qDebug()<<"房间"<<Room<<"的"<<Dataname[i]<<"为:"<<value_Index[Room].Data[i].toDouble();

    }

     RoomData(value_Index[Room]);
    qDebug()<<endl;

}
//end//




//启用变量，参数变量的枚举//
void MainWindow::SetDataRun(enum Dataenum Data_enum)
{
   IsDataEnabled[Data_enum]=true;
}
//end




//关闭变量，参数变量的枚举//
void MainWindow::SetDataDis(enum Dataenum Data_enum)
{
   IsDataEnabled[Data_enum]=false;

}
//end


//发给指定房间的命令//
void MainWindow::PublishComand(int Room)
{
     if(Room>=RoomMax||Room<0)
     {
         qDebug()<<"不存在房间请输入正确房间号";
     }else{
         if(value_Index[Room].led)
         {
         PublishMessage("test1",QString("{\"room\":\"%1\",\"led\":\"false\"}").arg(Room).toUtf8());
         qDebug()<<"关闭房间"<<Room<<"灯光";
         value_Index[Room].led=false;

         }else{
             PublishMessage("test1",QString("{\"room\":\"%1\",\"led\":\"true\"}").arg(Room).toUtf8());
         qDebug()<<"开启房间"<<Room<<"灯光";
         value_Index[Room].led=true;
         }
     }
}
//end//

//发送下发消息给指定主题//
void MainWindow::PublishMessage(const QString &topic, const QByteArray &payload)
{
    if (Client->state() == QMqttClient::Connected) {
        Client->publish(topic, payload, 0);
        qDebug() << "已发布消息到主题:" << topic;
    }else
    {
        qDebug()<<"MQTT连接失败发送失败";
    }
}
//end//
////////////////////////////////////////////警告窗口//////////////////////////////////////////
