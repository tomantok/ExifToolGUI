#include <QApplication>
#include <QIcon>

#include "mainwindow.h"

int main(int argc, char *argv[]) {
  QApplication app(argc, argv);
  QApplication::setOrganizationName("ExifToolGUI");
  QApplication::setApplicationName("ExifToolGUI");
  QApplication::setWindowIcon(QIcon(":/icons/packaging/exiftoolgui.svg"));
  const QString initialFilePath = argc > 1 ? QString::fromLocal8Bit(argv[1]) : QString();
  MainWindow w(initialFilePath);
  w.show();
  return app.exec();
}
