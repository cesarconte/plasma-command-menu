#include "menulistmodel.h"

namespace CommandMenu {

MenuListModel::MenuListModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int MenuListModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return m_rows.size();
}

QVariant MenuListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_rows.size()) {
        return {};
    }

    const DisplayRow &row = m_rows.at(index.row());
    switch (role) {
    case IdRole:
        return row.id;
    case LabelRole:
        return row.label;
    case IconRole:
        return row.icon;
    case IconNameRole:
        return row.iconName;
    case KindRole:
        return row.kind;
    case DescriptionRole:
        return row.description;
    case PathHintRole:
        return row.pathHint;
    case CheckedRole:
        return row.checked;
    case DisabledRole:
        return row.disabled;
    case HasChildrenRole:
        return row.hasChildren;
    case ActionRole:
        return row.action;
    case TargetRole:
        return row.target;
    default:
        return {};
    }
}

QHash<int, QByteArray> MenuListModel::roleNames() const
{
    return {
        {IdRole, "id"},
        {LabelRole, "label"},
        {IconRole, "icon"},
        {IconNameRole, "iconName"},
        {KindRole, "kind"},
        {DescriptionRole, "description"},
        {PathHintRole, "pathHint"},
        {CheckedRole, "checked"},
        {DisabledRole, "disabled"},
        {HasChildrenRole, "hasChildren"},
        {ActionRole, "action"},
        {TargetRole, "target"},
    };
}

void MenuListModel::setRows(QVector<DisplayRow> rows)
{
    beginResetModel();
    m_rows = std::move(rows);
    endResetModel();
}

const DisplayRow *MenuListModel::rowAt(int index) const
{
    if (index < 0 || index >= m_rows.size()) {
        return nullptr;
    }
    return &m_rows.at(index);
}

} // namespace CommandMenu
