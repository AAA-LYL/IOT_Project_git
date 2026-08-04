#ifndef I2C_VAL_H
#define I2C_VAL_H

#include <QObject>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <QTimer>
#include "mainwindow.h"
class i2c_val : public QObject
{
    Q_OBJECT
public:
    explicit i2c_val(QObject *parent = nullptr);
    ~i2c_val();
    int fd;
    int fd1;
    uint8_t data[15];
    uint32_t light,air;
    uint16_t temp,hr,alt;
    QTimer *t;

    data_value Get_I2c_Val();

    void Data_Up();

    void Write_Led(bool state);



signals:
    void up(data_value);//更新数据出去

};

#endif // I2C_VAL_H
