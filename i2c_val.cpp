#include "i2c_val.h"

i2c_val::i2c_val(QObject *parent) : QObject(parent)
{
     fd = open("/dev/gy39", O_RDWR);
     t = new QTimer(this);
     t->start(2000);
     if(fd<0)
     {
         qDebug()<<"i2c字符设备打开失败";
         t->stop();
     }
     connect(t,&QTimer::timeout,this,&i2c_val::Data_Up);//数据更新
     fd1 = open("/dev/dtsled",O_RDWR);
     if(fd1<0) qDebug()<<"灯光字符设备打开失败";


}

data_value i2c_val::Get_I2c_Val()
{
    data_value val;
    val.Data[0] = QString::number(light / 100.0);
    val.Data[1] = QString::number(temp / 100.0);
    val.Data[2] = QString::number(air / 100.0);
    val.Data[3] = QString::number(hr / 100.0);
    val.Data[4] = QString::number(alt / 100.0);
    val.room = RoomMax+1;
    return val;
}

void i2c_val::Data_Up()
{
    read(fd, data, 14);
    light =  (data[0]<<24)|(data[1]<<16)|(data[2]<<8)|data[3];
    temp = (data[4]<<8)|data[5];
    air = (data[6]<<24)|(data[7]<<16)|(data[8]<<8)|data[9];
    hr = (data[10]<<8)|data[11];
    alt = (data[12]<<8)|data[13];
    emit up(Get_I2c_Val());
}

void i2c_val::Write_Led(bool state)
{
    if(fd1>=0)
    {
        uint8_t s;//灯光状态
        if(state)
        {
            s = 1;
        }else{
            s = 0;
        }
        if(write(fd1,&s,1)<0)
        qDebug()<<"写入失败";
    }else{
        qDebug()<<"找不到字符led设备,无法控制led";
    }
}

i2c_val::~i2c_val()
{
    delete t;
}
