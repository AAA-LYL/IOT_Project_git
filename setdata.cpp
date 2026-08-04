#include "setdata.h"
#include "ui_setdata.h"
#include "mainwindow.h"
setdata::setdata(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::setdata)
{
    ui->setupUi(this);
    setWindowTitle("数据阈值");
    //临时修改
    ui->data3_low->setMaximum(150000);//设置气压最高值
    ui->data5_low->setMaximum(10000);//设置海拔最高值
    //
    ui->data_low->setText(QString("%1的阈值上限%2").arg(tabelname[0]).arg(tresholds[0]));
    ui->data_height->setText(QString("%1的阈值下限%2").arg(tabelname[0]).arg(treshoudls_low[0]));
    ui->data_low_3->setText(QString("%1的阈值上限%2").arg(tabelname[1]).arg(tresholds[1]));
    ui->data_height_3->setText(QString("%1的阈值下限%2").arg(tabelname[1]).arg(treshoudls_low[1]));
    ui->data_low_4->setText(QString("%1的阈值上限%2").arg(tabelname[2]).arg(tresholds[2]));
    ui->data_height_4->setText(QString("%1的阈值下限%2").arg(tabelname[2]).arg(treshoudls_low[2]));
    ui->data_low_5->setText(QString("%1的阈值上限%2").arg(tabelname[3]).arg(tresholds[3]));
    ui->data_height_5->setText(QString("%1的阈值下限%2").arg(tabelname[3]).arg(treshoudls_low[3]));
    ui->data_low_6->setText(QString("%1的阈值上限%2").arg(tabelname[4]).arg(tresholds[4]));
    ui->data_height_6->setText(QString("%1的阈值下限%2").arg(tabelname[4]).arg(treshoudls_low[4]));
    ui->data_low_7->setText(QString("%1的阈值上限%2").arg(tabelname[5]).arg(tresholds[5]));
    ui->data_height_7->setText(QString("%1的阈值下限%2").arg(tabelname[5]).arg(treshoudls_low[5]));
    ui->data1_low->setText( QString("%1").arg(tresholds[0]));
    ui->data1_height->setText( QString("%1").arg(treshoudls_low[0]));
    ui->data2_low->setValue(tresholds[1]);
    ui->data2_height->setValue(treshoudls_low[1]);
    ui->data3_low->setValue(tresholds[2]);
    ui->data3_height->setValue(treshoudls_low[2]);
    ui->data4_low->setValue(tresholds[3]);
    ui->data4_height->setValue(treshoudls_low[3]);
    ui->data5_low->setValue(tresholds[4]);
    ui->data5_height->setValue(treshoudls_low[4]);
    ui->data6_low_->setValue(tresholds[5]);
    ui->data6_height->setValue(treshoudls_low[5]);
    if(!IsDataEnabled[0])
    data_hide(ui->horizontalLayout);
    if(!IsDataEnabled[1])
    data_hide(ui->horizontalLayout_3);
    if(!IsDataEnabled[2])
    data_hide(ui->horizontalLayout_4);
    if(!IsDataEnabled[3])
    data_hide(ui->horizontalLayout_6);
    if(!IsDataEnabled[4])
    data_hide(ui->horizontalLayout_8);
    if(!IsDataEnabled[5])
    data_hide(ui->horizontalLayout_9);
    connect(ui->true_t,&QPushButton::clicked,this,[=]{

    tresholds[0]=ui->data1_low->text().toDouble();
    treshoudls_low[0]=ui->data1_height->text().toDouble();
    tresholds[1]=ui->data2_low->value();
    treshoudls_low[1]=ui->data2_height->value();
    tresholds[2]=ui->data3_low->value();
    treshoudls_low[2]=ui->data3_height->value();
    tresholds[3]=ui->data4_low->value();
    treshoudls_low[3]=ui->data4_height->value();
    tresholds[4]=ui->data5_low->value();
    treshoudls_low[4]=ui->data5_height->value();
    tresholds[5]=ui->data5_low->value();
    treshoudls_low[5]=ui->data5_height->value();
    ui->data_low->setText(QString("%1的阈值上限%2").arg(tabelname[0]).arg(tresholds[0]));
    ui->data_height->setText(QString("%1的阈值下限%2").arg(tabelname[0]).arg(treshoudls_low[0]));
    ui->data_low_3->setText(QString("%1的阈值上限%2").arg(tabelname[1]).arg(tresholds[1]));
    ui->data_height_3->setText(QString("%1的阈值下限%2").arg(tabelname[1]).arg(treshoudls_low[1]));
    ui->data_low_4->setText(QString("%1的阈值上限%2").arg(tabelname[2]).arg(tresholds[2]));
    ui->data_height_4->setText(QString("%1的阈值下限%2").arg(tabelname[2]).arg(treshoudls_low[2]));
    ui->data_low_5->setText(QString("%1的阈值上限%2").arg(tabelname[3]).arg(tresholds[3]));
    ui->data_height_5->setText(QString("%1的阈值下限%2").arg(tabelname[3]).arg(treshoudls_low[3]));
    ui->data_low_6->setText(QString("%1的阈值上限%2").arg(tabelname[4]).arg(tresholds[4]));
    ui->data_height_6->setText(QString("%1的阈值下限%2").arg(tabelname[4]).arg(treshoudls_low[4]));
    ui->data_low_7->setText(QString("%1的阈值上限%2").arg(tabelname[5]).arg(tresholds[5]));
    ui->data_height_7->setText(QString("%1的阈值下限%2").arg(tabelname[5]).arg(treshoudls_low[5]));
     this->hide();
    });

    connect(ui->false_f,&QPushButton::clicked,this,[=]{this->hide();});
}
/////////////////////////隐藏对应的修改显示/////////////////////
void setdata::data_hide(QLayout *item)
{
    for (int i=0;i<item->count();i++) {
        QLayoutItem * it=item->itemAt(i);
        if(it->widget())
        {
            it->widget()->setVisible(false);
        }//清理组件
        if(it->layout())
        {
            data_hide(it->layout());
        }//清理布局
    }
}

setdata::~setdata()
{
    delete ui;
}
