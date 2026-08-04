#include "local_controlpanel.h"

local_controlpanel::local_controlpanel(QWidget *parent) : ControlPanel(parent,RoomMax+1)
{
    thread = new QThread;
    data = new i2c_val;
    data->moveToThread(thread);
    thread->start();
    connect(data,&i2c_val::up,this,&local_controlpanel::local_data_up);
}

void local_controlpanel::on_led()
{
    if(!value.led)
    {
        data->Write_Led(true);
        value.led = true;
        ui->LedStatus->setText(QString("当前状态:开启"));
        qDebug()<<"开灯";
    }else{
        data->Write_Led(false);
        value.led = false;
        ui->LedStatus->setText(QString("当前状态:关闭"));
        qDebug()<<"关灯";
    }

}

void local_controlpanel::local_data_up(data_value Data)
{
    for (int i=0;i<get_dataIs_Index();i++)
    this->value.Data[i] = Data.Data[i];
    DataUp();
}
