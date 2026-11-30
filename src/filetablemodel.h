#pragma once

#include <QAbstractTableModel>
#include <QVector>

struct MetadataEntry {
  QString group;
  QString tag;
  QString value;
};

class FileTableModel : public QAbstractTableModel {
  Q_OBJECT

 public:
  explicit FileTableModel(QObject *parent = nullptr);
  int rowCount(const QModelIndex &parent = {}) const override;
  int columnCount(const QModelIndex &parent = {}) const override;
  QVariant data(const QModelIndex &index, int role) const override;
  QVariant headerData(int section, Qt::Orientation orientation, int role) const override;
  void setEntries(QVector<MetadataEntry> entries);
  void clear();

 private:
  QVector<MetadataEntry> entries;
};
