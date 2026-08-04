#include "customsqltablemodel.h"
#include <QBrush>
#include <QColor>
#include "mainwindow.h"
CustomSqlTableModel::CustomSqlTableModel(QObject *parent, QSqlDatabase db)
    : QSqlTableModel(parent, db) {}

// 核心：重写data()方法，根据角色返回不同数据
QVariant CustomSqlTableModel::data(const QModelIndex &index, int role) const {
    // 先获取父类的默认数据（如显示文本、原始值等）
    QVariant originalData = QSqlTableModel::data(index, role);

    // 1. 处理背景色角色（异常行标红）
    if (role == Qt::BackgroundRole) {
        // 获取当前行第0列的数据（假设第0列是数值列，用于判断异常）
        QModelIndex valueIndex = this->index(index.row(), get_dataIs_Index()+1); // 第0列索引
        QString value = QSqlTableModel::data(valueIndex).toString(); // 数值列的值
        QModelIndex valueIndex_1=this->index(index.row(),3);
        QString value_1=QSqlTableModel::data(valueIndex_1).toString();

        // 异常判断：数值>100时，背景设为浅红色
        if (value == "数据异常"||(value_1!="识别画面中无人"&&value_1.toDouble()==0)) {
            return QBrush(QColor(255, 200, 200)); // 浅红色
        } else
        {
            return QBrush(QColor(255, 255, 255)); // 正常白色
        }

    }



    // 2. 处理文本色角色（状态列异常时标红）
    if (role == Qt::ForegroundRole) {
        // 假设第1列是“状态”列（字符串，如“正常”/“异常”）
        for(int i=0;i<6;i++){
        if (index.column() == i+1)
        {

            double status = QSqlTableModel::data(index).toDouble();
            if (status>=tresholds[i] || status<=treshoudls_low[i]) {
                if(status!=0)
                return QBrush(Qt::red); // 红色文本
            }
        }
        }
    }

    // 3. 处理对齐角色（数值列右对齐，其他居中）
    if (role == Qt::TextAlignmentRole) {
        if (index.column() == 0) { // 第0列是数值列
            return QVariant(Qt::AlignRight | Qt::AlignVCenter); // 右对齐
        } else {
            return QVariant(Qt::AlignCenter); // 其他列居中
        }
    }

    // 其他角色返回默认数据（如显示文本、编辑值等）
    return originalData;
}
