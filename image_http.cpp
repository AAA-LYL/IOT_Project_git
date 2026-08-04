#include "image_http.h"
#include "mainwindow.h"
#include <qtextcodec.h>
image_http::image_http(Ui::ControlPanel* ui,QObject *parent)
{

}
/*
QString image_http::post_image(QByteArray img)
{
    QByteArray replyData;//回复的信息
    QMap<QString,QString>header;//文件头的格式
    header.insert(QString("Content-Type"),QString("application/x-www-form-urlencoded"));//封装的头部信息
    QByteArray imgdata="dynamic=False&image="+img+"&show=True";
    QString url=baiduImagurl.arg(token);
    QString image;
    int person_num=0;
    if(post_sync(url,header,imgdata,replyData))
    {
        QJsonObject obj = QJsonDocument::fromJson(replyData).object();//将接收到的QByteArray的类转换成QJson类方便接下来处理
        qDebug()<<obj;
        image = obj.value("image").toString();

        person_num = obj.value("person_num").toInt();
        qDebug()<<"视频中有"<<person_num<<"人";
        emit topeopel(person_num);
   }else qDebug("图片返回失败");
    return image;


}
*/
QString image_http::post_image(QByteArray img)
{

    QByteArray replyData;//回复的信息
    QMap<QString,QString>header;//文件头的格式
    header.insert(QString("Content-Type"),QString("application/json"));//封装的头部信息
    QByteArray imgdata="{\"image\":\"data:image/png;base64,"+img+"\"}";
    //QString url="http://127.0.0.1:5000/infer";
    QString image;

    if(post_sync(http_url,header,imgdata,replyData))
    {
        QJsonObject obj = QJsonDocument::fromJson(replyData).object();//将接收到的QByteArray的类转换成QJson类方便接下来处理
        image = obj.value("processed_image").toString();
        QJsonArray dataArray = obj["inference_results"].toArray();//获取名为inference_results的数组
        int Count=0;//记录人数
        for(const QJsonValue &value : dataArray)
        {
            QJsonObject item = value.toObject();
            qDebug()<<"class:"<<item["class"]<<"置信度"<<item["confidence"]<<"类别名"<<item["label"];
            if(item["label"]=="person" && item["confidence"].toDouble()>0.40)Count++;
        }
        qDebug()<<"画面中有"<<Count<<"个人";


        emit return_person(Count);

   }
    return image;


}

QImage image_http::Base64toImage(QString base64)
{
    QImage mag;
    base64 = base64.section(',', 1);//取索引为1的片段：分割后字符串会分成两部分 —— 索引 0（data:image/png;base64）、索引 1（xxxxxx，即有效 Base64 编码数据）
    QByteArray imageData = QByteArray::fromBase64(base64.toUtf8());
    mag.loadFromData(imageData);
    return mag;

}

QString image_http::post_token()
{
    QMap<QString,QString>header;//文件头的格式
    header.insert(QString("Content-Type"),QString("application/x-www-form-urlencoded"));//封装的头部信息
    QString url = QString(baiduTokenUrl).arg(client_id).arg(secret_id);//百度token申请的url格式
    QByteArray replyData;//回复的信息
    QByteArray image;
    if(post_sync(url,header,image,replyData))
    {
        qDebug()<<replyData;
        QJsonObject obj = QJsonDocument::fromJson(replyData).object();//将接收到的QByteArray的类转换成QJson类方便接下来处理
        QString accessToken = obj.value("access_token").toString();
        return accessToken;
    }else qDebug()<<"失败";
    return "失败";
}
QByteArray image_http::imageToBase64(QImage img){

    QByteArray ba;//文件转换
    QBuffer buf(&ba);//用QByteArray构造QBuffer
    buf.open(QIODevice::WriteOnly);
    img.save(&buf,"JPG");//把img写入QBuffer
    QByteArray base64 = ba.toBase64(); //将图片处理为base64编码

    return base64;

    //返回base64编码

}
/*
QByteArray image_http::imageToBase64(QImage img){

    QByteArray ba;//文件转换
    QBuffer buf(&ba);//用QByteArray构造QBuffer
    buf.open(QIODevice::WriteOnly);
    img.save(&buf,"JPG");//把img写入QBuffer
    QByteArray base64 = ba.toBase64(); //将图片处理为base64编码
    QTextCodec *codec = QTextCodec::codecForName("UTF-8");//设置编码格式
    QByteArray imgData = codec->fromUnicode(base64).toPercentEncoding();//urlencode后
    return imgData;

    //返回base64编码

}
*/
bool image_http::post_sync(QString url,QMap<QString,QString>header ,QByteArray &requestDate,QByteArray &replayData){
  QNetworkAccessManager manager;//请求

  QNetworkRequest request;//请求内容包含url和头

  request.setUrl(url);
  QMapIterator<QString,QString> it(header);
  while(it.hasNext()){
      it.next();
      request.setRawHeader(it.key().toLatin1(),it.value().toLatin1());
  }
  QNetworkReply *replay =  manager.post(request,requestDate);//发送包
  //以上将url和header整合到request中
  QEventLoop l;//事件循环的开始
  connect(replay,&QNetworkReply::finished,&l,&QEventLoop::quit);//当接收到完成信号时，发送信号给事件循环类，使其退出

  l.exec();//事件循环的结束

  if(replay !=nullptr && replay->error() == QNetworkReply::NoError)
  {

      replayData = replay->readAll();
      return true;
  }//如果发送成功的话就返回true
  else
  {
      qDebug()<<"发送失败";
      qDebug()<<replay->error();
      return false;
  }//如果发送失败就返回false

}

