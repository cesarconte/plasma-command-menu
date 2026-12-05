#pragma once

#include <QAbstractListModel>
#include <QString>
#include <QVector>

namespace CommandMenu {

struct DisplayRow {
    QString id;
    QString label;
    QString icon;
    QString iconName;
    QString kind;
    QString description;
    QString pathHint;
    bool checked = false;
    bool disabled = false;
    bool hasChildren = false;
    QString action;
    QString target;
};

class MenuListModel : public QAbstractListModel
{
    Q_OBJECT

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        LabelRole,
        IconRole,
        IconNameRole,
        KindRole,
        DescriptionRole,
        PathHintRole,
        CheckedRole,
        DisabledRole,
        HasChildrenRole,
        ActionRole,
        TargetRole
    };

    explicit MenuListModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    void setRows(QVector<DisplayRow> rows);
    const DisplayRow *rowAt(int index) const;
    int count() const { return m_rows.size(); }

private:
    QVector<DisplayRow> m_rows;
};

} // namespace CommandMenu
