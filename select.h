#ifndef SELECT_H
#define SELECT_H

#include <QWidget>
#include <QDateTime>
namespace Ui {
class select;
}

class select : public QWidget
{
    Q_OBJECT
signals:
    void toSelect(QString target,QDateTime stack,QDateTime end);
public:
    explicit select(QWidget *parent = nullptr);
    ~select();
    QString *target=nullptr;

private:
    Ui::select *ui;
};

#endif // SELECT_H
