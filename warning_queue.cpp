#include "warning_queue.h"
#include <QApplication>
warning_queue::warning_queue(QWidget *prent) :QWidget(prent) ,grend(prent)
{
    for(int i=0;i<4;i++)
        list[i]=nullptr;
}
void warning_queue::AddDatawarning(WarningInfo winfo)
{
    // 首先检查是否有相同名称的警告
    for (int j = 0; j < 4; j++) {
        if (list[j] != nullptr && list[j]->name == winfo.name) {
            list[j]->Delaytinme(winfo);

            // 将更新的警告移动到最前面
            warning* updatedWarning = list[j];
            for (int i = j; i > 0; i--) {
                list[i] = list[i-1];
                if (list[i] != nullptr) {
                    list[i]->id = i;
                    list[i]->topos();
                }
            }
            list[0] = updatedWarning;
            list[0]->id = 0;
            list[0]->topos();
            QApplication::beep();
            return;
        }
    }

    // 如果没有找到相同名称的警告，添加新警告
    int emptySlot = findEmptySlot();
    if (emptySlot != -1) {
        // 将所有警告向后移动，为新警告腾出位置
        for (int i = 3; i > 0; i--) {
            if (i <= emptySlot) {
                list[i] = list[i-1];
                if (list[i] != nullptr) {
                    list[i]->id = i;
                    list[i]->topos();
                }
            }
        }

        // 创建新警告
        list[0] = new warning(grend);
        list[0]->setmessage(winfo);
        list[0]->id = 0;
        list[0]->topos();
         qDebug()<<"列表插入数据"<<winfo.name;
        // 连接关闭信号
        connect(list[0], &warning::setclose, this, &warning_queue::rearrange);
    } else {
        // 队列已满，加入等待队列
        queue.append(winfo);
        qDebug()<< "队列进入"<<winfo.name;
    }
}
void warning_queue::rearrange(int id)
{
    if (list[id] != nullptr) {
        delete list[id];
        list[id] = nullptr;
    }

    // 将所有后续警告向前移动
    for (int i = id; i < 3; i++) {
        list[i] = list[i+1];
        if (list[i] != nullptr) {
            list[i]->id = i;
            list[i]->topos();
        }
    }

    // 确保最后一个位置为nullptr
    list[3] = nullptr;

    // 处理队列中的等待警告
    if (!queue.isEmpty()&&getWarningCount()<4){
            WarningInfo info = queue.dequeue();

        }

}

warning_queue::~warning_queue()
{
    // 清理所有存在的警告窗口
    for(int i = 0; i < 4; i++)
    {
        if(list[i] != nullptr)
        {
            delete list[i];
            list[i] = nullptr;
        }
    }
    // 清空队列
    queue.clear();
}

int warning_queue::findEmptySlot()
{
    for (int i = 0; i < 4; i++) {
        if (list[i] == nullptr) {
            return i; // 返回第一个空位的索引
        }
    }
    return -1; // 没有空位
}
// 在warning_queue.h中添加

int warning_queue::getWarningCount() const
{
    int count = 0;
    for (int i = 0; i < 4; i++) {
        if (list[i] != nullptr) {
            count++;
        }
    }
    return count;
}
