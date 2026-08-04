#ifndef WARNING_QUEUE_H
#define WARNING_QUEUE_H

#include <QObject>
#include "warning.h"
#include <QQueue>
class warning_queue : public QWidget
{
    Q_OBJECT
public:
    explicit warning_queue(QWidget *parent = nullptr);

    warning *list[4];//警告类指针数组,最多同时显示4个，多的进入警告队列

    QQueue<WarningInfo> queue;//超出队列

    QWidget *grend;

    int list_size=0;//当前已经堆积的警告数量

    void AddDatawarning(WarningInfo winfo);//添加数据警告

    void Adderrorwarning();//添加错误警告

    void rearrange(int id);//删除后重新排列

    int findEmptySlot();

    int getWarningCount() const;


    ~warning_queue();

signals:
    void dataclose();

};

#endif // WARNING_QUEUE_H
