#ifndef IMAGE_HTTP_H
#define IMAGE_HTTP_H

#include <QObject>
#include<QNetworkAccessManager>//发送请求
#include<QNetworkReply>//收到回复
#include<QNetworkRequest>//请求的内容
#include<QEventLoop>
#include<QObject>
#include <QSslSocket>
#include <QBuffer>
#include <QtCharts>
#include "ui_controlpanel.h"
const QString baiduTokenUrl = "https://aip.baidubce.com/oauth/2.0/token?grant_type=client_credentials&client_id=%1&client_secret=%2";
const QString client_id="";
const QString secret_id="";
const QString baiduImagurl = "https://aip.baidubce.com/rest/2.0/image-classify/v1/body_tracking?access_token=%1";

class image_http : public QObject{
    Q_OBJECT
signals: void topeopel(int peopel);
    void return_person(int Count);//返回人数

public:

    image_http(Ui::ControlPanel *ui,QObject *parent = nullptr);
    Ui::ControlPanel *room_ui;
    static bool post_sync(QString url,QMap<QString,QString>header ,QByteArray &requestDate,QByteArray &replayDate);
    static QByteArray imageToBase64(QImage img);
    QString post_image(QByteArray img);
    static QImage Base64toImage(QString base64);
    static QString post_token();

};

#endif // IMAGE_HTTP_H
