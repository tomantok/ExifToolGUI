#include "filetablemodel.h"

#include <QFont>

FileTableModel::FileTableModel(QObject *parent) : QAbstractTableModel(parent) {}

int FileTableModel::rowCount(const QModelIndex &parent) const {
  return parent.isValid() ? 0 : entries.size();
}

int FileTableModel::columnCount(const QModelIndex &parent) const {
  return parent.isValid() ? 0 : 3;
}

QVariant FileTableModel::data(const QModelIndex &index, int role) const {
  if (!index.isValid() || index.row() >= entries.size())
    return {};
  const MetadataEntry &entry = entries.at(index.row());
  if (role == Qt::DisplayRole || role == Qt::ToolTipRole) {
    if (index.column() == 0)
      return entry.group;
    if (index.column() == 1)
      return entry.tag;
    if (index.column() == 2)
      return entry.value;
  }
  if (role == Qt::FontRole && index.column() < 2) {
    QFont font;
    font.setBold(index.column() == 1);
    return font;
  }
  return {};
}

QVariant FileTableModel::headerData(int section, Qt::Orientation orientation, int role) const {
  if (orientation != Qt::Horizontal || role != Qt::DisplayRole)
    return {};
  if (section == 0)
    return "Group";
  if (section == 1)
    return "Tag";
  if (section == 2)
    return "Value";
  return {};
}

void FileTableModel::setEntries(QVector<MetadataEntry> newEntries) {
  beginResetModel();
  entries = std::move(newEntries);
  endResetModel();
}

void FileTableModel::clear() {
  setEntries({});
}
