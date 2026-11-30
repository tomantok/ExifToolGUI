#pragma once

#include <QMainWindow>
#include <QProcess>

class FileTableModel;
class QLabel;
class QLineEdit;
class QSortFilterProxyModel;
class QTableView;
class QToolButton;

class MainWindow : public QMainWindow {
  Q_OBJECT

 public:
  explicit MainWindow(const QString &initialFilePath = {});

 protected:
  void closeEvent(QCloseEvent *event) override;

 private slots:
  void chooseFile();
  void inspectFile();
  void processFinished(int exitCode, QProcess::ExitStatus exitStatus);
  void processError(QProcess::ProcessError error);
  void copySelectedValue();

 private:
  void setupUi();
  void setBusy(bool busy);
  void showEmptyState(const QString &title, const QString &detail = {});

  FileTableModel *model;
  QSortFilterProxyModel *proxy;
  QTableView *table;
  QLineEdit *pathEdit;
  QLineEdit *filterEdit;
  QToolButton *inspectButton;
  QLabel *statusLabel;
  QLabel *emptyTitle;
  QLabel *emptyDetail;
  QProcess *process;
};
