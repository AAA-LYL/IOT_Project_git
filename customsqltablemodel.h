#ifndef CUSTOMSQLTABLEMODEL_H
#define CUSTOMSQLTABLEMODEL_H

#include <QSqlTableModel>
#include <QVariant>

class CustomSqlTableModel : public QSqlTableModel {
    Q_OBJECT
public:
    // 构造函数：接收父对象和数据库连接
    explicit CustomSqlTableModel(QObject *parent = nullptr, QSqlDatabase db = QSqlDatabase());

    // 重写data()方法，控制不同角色的数据
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
};

#endif // CUSTOMSQLTABLEMODEL_H
