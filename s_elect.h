#ifndef SELECT_H
#define SELECT_H

#include <QWidget>
#include <QDateTime>

namespace Ui {
class s_elect;
}

class s_elect : public QWidget
{
    Q_OBJECT

signals:
    void toSelect(QString target, QDateTime stack, QDateTime end);

public:
    explicit s_elect(QWidget *parent = nullptr);
    ~s_elect();

    QString *target = nullptr;

private:
    Ui::s_elect *ui;
};

#endif // SELECT_H
