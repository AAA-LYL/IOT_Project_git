#ifndef SETDATA_H
#define SETDATA_H

#include <QWidget>

namespace Ui {
class setdata;
}

class setdata : public QWidget
{
    Q_OBJECT

public:
    explicit setdata(QWidget *parent = nullptr);
    void data_hide(QLayout *item);
    ~setdata();

private:
    Ui::setdata *ui;
};

#endif // SETDATA_H
