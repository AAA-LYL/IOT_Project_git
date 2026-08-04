#include "s_elect.h"
#include "ui_s_elect.h"

s_elect::s_elect(QWidget *parent) :  // 修改构造函数名
    QWidget(parent),
    ui(new Ui::s_elect)  // 修改为 s_elect
{
    ui->setupUi(this);
    ui->time_stack->setDate(QDate::currentDate());
    ui->time_quit->setDate(QDate::currentDate());

    connect(ui->false_2, &QPushButton::clicked, this, [=] {
        this->hide();
    });

    connect(ui->true_2, &QPushButton::clicked, this, [=] {
        emit toSelect(*target, ui->time_stack->dateTime(), ui->time_quit->dateTime());
        this->hide();
    });
}

s_elect::~s_elect()  // 修改析构函数名
{
    delete ui;
}
