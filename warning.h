#ifndef WARNING_H
#define WARNING_H
#include "mainwindow.h"
#include <QWidget>
#include <QPoint>


enum warning_type {
    error,
    Warning
};//警告枚举类型
struct WarningInfo {
    QTime time;
    QString data;
    QString name;
};
namespace Ui {
class warning;
}

class warning : public QWidget
{
    Q_OBJECT

public:


    explicit warning(QWidget *parent = nullptr);
    ~warning();

   void setpos(int x,int y);//设置窗口位置

   void setmessage(WarningInfo winfo);//设置文本信息

   void Delaytinme(WarningInfo winfo);//延迟定时时间

   void topos();//根据顺序到指定位置

   QWidget *grend;//父窗口

   QPoint pos;//当前自己坐标（左上角位置）

   int Width=60;//窗口宽度

   const int length=300;//窗口长度

   QString name;//当前警告数据的名字

   QTime *Time;//当前消息的发生时间

   QTimer *Timer;//当前消息消失的定时器

   int  id;//当前的排列顺序

signals:
   void setclose(int id);
private:
    Ui::warning *ui;



};

#endif // WARNING_H
