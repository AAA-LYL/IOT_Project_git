#ifndef LOCAL_CONTROLPANEL_H
#define LOCAL_CONTROLPANEL_H

#include <QObject>
#include <QWidget>
#include <QThread>
#include <QString>
#include <QDebug>
#include "controlpanel.h"
#include "i2c_val.h"
class local_controlpanel : public ControlPanel
{
    Q_OBJECT
public:
    explicit local_controlpanel(QWidget *parent = nullptr);

    i2c_val *data;//本地操作

    QThread *thread;//多线程处理本地数据

    void on_led() override;

    void local_data_up(data_value Data);//本地数据更新指令
signals:

};

#endif // LOCAL_CONTROLPANEL_H
