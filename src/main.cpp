#include <QApplication>
#include <QIcon>

#include "mainwindow.h"

int main(int argc, char *argv[]) {
  QApplication app(argc, argv);
  QApplication::setOrganizationName("ExifToolGUI");
  QApplication::setApplicationName("ExifToolGUI");
  QApplication::setWindowIcon(QIcon(":/icons/packaging/exiftoolgui.svg"));
  MainWindow w;
  w.show();
  return app.exec();
}
