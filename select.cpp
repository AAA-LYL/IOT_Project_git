#include "select.h"
#include "ui_select.h"

select::select(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::select)
{
    ui->setupUi(this);
    ui->time_stack->setDate(QDate::currentDate());
    ui->time_quit->setDate(QDate::currentDate());
    connect(ui->false_2,&QPushButton::clicked,this,[=]{this->hide();});
    connect(ui->true_2,&QPushButton::clicked,this,[=]
    {
        emit toSelect(*target,ui->time_stack->dateTime(),ui->time_quit->dateTime());
        this->hide();
    });

}


select::~select()
{
    delete ui;
}
