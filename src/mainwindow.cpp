#include "mainwindow.h"

#include <QAction>
#include <QApplication>
#include <QClipboard>
#include <QCloseEvent>
#include <QFileDialog>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QKeySequence>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QSettings>
#include <QSortFilterProxyModel>
#include <QStackedLayout>
#include <QStyle>
#include <QTableView>
#include <QToolButton>
#include <QVBoxLayout>
#include <QWidget>
#include <algorithm>

#include "filetablemodel.h"

namespace {
QString jsonValueText(const QJsonValue &value) {
  if (value.isArray()) {
    QStringList parts;
    for (const QJsonValue &item : value.toArray())
      parts << jsonValueText(item);
    return parts.join("; ");
  }
  if (value.isObject())
    return QString::fromUtf8(QJsonDocument(value.toObject()).toJson(QJsonDocument::Compact));
  if (value.isBool())
    return value.toBool() ? "True" : "False";
  if (value.isDouble())
    return QString::number(value.toDouble(), 'g', 15);
  return value.isNull() || value.isUndefined() ? QString() : value.toString();
}

MetadataEntry metadataEntry(const QString &key, const QJsonValue &value) {
  const int separator = key.indexOf(':');
  return {separator > 0 ? key.left(separator) : "Other", separator > 0 ? key.mid(separator + 1) : key,
          jsonValueText(value)};
}
} // namespace

MainWindow::MainWindow(const QString &initialFilePath) {
  setupUi();
  QSettings settings;
  if (settings.contains("window/geometry"))
    restoreGeometry(settings.value("window/geometry").toByteArray());
  else
    resize(1080, 720);
  if (!initialFilePath.isEmpty()) {
    pathEdit->setText(initialFilePath);
    inspectFile();
  }
}

void MainWindow::closeEvent(QCloseEvent *event) {
  QSettings settings;
  settings.setValue("window/geometry", saveGeometry());
  QMainWindow::closeEvent(event);
}

void MainWindow::setupUi() {
  setWindowTitle("ExifToolGUI — Image Metadata");
  setMinimumSize(720, 480);
  auto *central = new QWidget(this);
  auto *layout = new QVBoxLayout(central);
  layout->setContentsMargins(24, 20, 24, 18);
  layout->setSpacing(14);

  auto *heading = new QLabel("Image metadata", central);
  QFont headingFont = heading->font();
  headingFont.setPointSize(headingFont.pointSize() + 8);
  headingFont.setBold(true);
  heading->setFont(headingFont);
  layout->addWidget(heading);
  auto *subheading = new QLabel("Inspect every tag in a single image using ExifTool.", central);
  subheading->setStyleSheet("color: palette(mid);");
  layout->addWidget(subheading);

  auto *fileRow = new QHBoxLayout;
  pathEdit = new QLineEdit(central);
  pathEdit->setPlaceholderText("Enter an image file path…");
  pathEdit->setClearButtonEnabled(true);
  auto *browseButton = new QToolButton(central);
  browseButton->setText("Browse…");
  inspectButton = new QToolButton(central);
  inspectButton->setText("Inspect metadata");
  inspectButton->setIcon(style()->standardIcon(QStyle::SP_FileDialogContentsView));
  inspectButton->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
  fileRow->addWidget(pathEdit, 1);
  fileRow->addWidget(browseButton);
  fileRow->addWidget(inspectButton);
  layout->addLayout(fileRow);

  auto *filterRow = new QHBoxLayout;
  filterRow->addWidget(new QLabel("Filter tags", central));
  filterEdit = new QLineEdit(central);
  filterEdit->setPlaceholderText("Search group, tag, or value");
  filterEdit->setClearButtonEnabled(true);
  filterRow->addWidget(filterEdit, 1);
  layout->addLayout(filterRow);

  model = new FileTableModel(this);
  proxy = new QSortFilterProxyModel(this);
  proxy->setSourceModel(model);
  proxy->setFilterCaseSensitivity(Qt::CaseInsensitive);
  proxy->setFilterKeyColumn(-1);
  proxy->setDynamicSortFilter(true);
  table = new QTableView(central);
  table->setModel(proxy);
  table->setAlternatingRowColors(true);
  table->setSelectionBehavior(QAbstractItemView::SelectRows);
  table->setSelectionMode(QAbstractItemView::SingleSelection);
  table->setEditTriggers(QAbstractItemView::NoEditTriggers);
  table->setWordWrap(false);
  table->setSortingEnabled(true);
  table->verticalHeader()->setVisible(false);
  table->verticalHeader()->setDefaultSectionSize(30);
  table->horizontalHeader()->setStretchLastSection(true);
  table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
  table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
  table->setColumnWidth(2, 520);

  auto *emptyPage = new QWidget(central);
  auto *emptyLayout = new QVBoxLayout(emptyPage);
  emptyLayout->setAlignment(Qt::AlignCenter);
  emptyTitle = new QLabel(emptyPage);
  QFont emptyFont = emptyTitle->font();
  emptyFont.setPointSize(emptyFont.pointSize() + 3);
  emptyFont.setBold(true);
  emptyTitle->setFont(emptyFont);
  emptyTitle->setAlignment(Qt::AlignCenter);
  emptyDetail = new QLabel(emptyPage);
  emptyDetail->setAlignment(Qt::AlignCenter);
  emptyDetail->setWordWrap(true);
  emptyDetail->setStyleSheet("color: palette(mid);");
  emptyLayout->addWidget(emptyTitle);
  emptyLayout->addWidget(emptyDetail);

  auto *content = new QWidget(central);
  auto *contentLayout = new QStackedLayout(content);
  contentLayout->setContentsMargins({});
  contentLayout->addWidget(emptyPage);
  contentLayout->addWidget(table);
  layout->addWidget(content, 1);
  statusLabel = new QLabel("Choose an image to begin.", central);
  statusLabel->setStyleSheet("color: palette(mid);");
  layout->addWidget(statusLabel);
  setCentralWidget(central);
  showEmptyState("Ready to inspect metadata", "Choose a photo or paste its full file path above.");

  process = new QProcess(this);
  connect(browseButton, &QToolButton::clicked, this, &MainWindow::chooseFile);
  connect(inspectButton, &QToolButton::clicked, this, &MainWindow::inspectFile);
  connect(pathEdit, &QLineEdit::returnPressed, this, &MainWindow::inspectFile);
  connect(filterEdit, &QLineEdit::textChanged, proxy, &QSortFilterProxyModel::setFilterFixedString);
  connect(process, qOverload<int, QProcess::ExitStatus>(&QProcess::finished), this, &MainWindow::processFinished);
  connect(process, &QProcess::errorOccurred, this, &MainWindow::processError);
  connect(table, &QTableView::doubleClicked, this, &MainWindow::copySelectedValue);
  auto *copyAction = new QAction("Copy value", table);
  copyAction->setShortcut(QKeySequence::Copy);
  table->addAction(copyAction);
  connect(copyAction, &QAction::triggered, this, &MainWindow::copySelectedValue);
  connect(model, &QAbstractItemModel::modelReset, this,
          [contentLayout, this] { contentLayout->setCurrentIndex(model->rowCount() == 0 ? 0 : 1); });
}

void MainWindow::chooseFile() {
  const QString path = QFileDialog::getOpenFileName(this, "Choose an image", pathEdit->text());
  if (!path.isEmpty()) {
    pathEdit->setText(path);
    inspectFile();
  }
}

void MainWindow::inspectFile() {
  const QFileInfo file(pathEdit->text().trimmed());
  if (!file.exists() || !file.isFile()) {
    QMessageBox::warning(this, "Image not found", "Enter the path to an existing image file.");
    return;
  }
  model->clear();
  showEmptyState("Reading metadata…", file.fileName());
  statusLabel->setText("Running ExifTool for “" + file.fileName() + "”…");
  setBusy(true);
  process->start("exiftool", {"-G1", "-s", "-a", "-json", file.absoluteFilePath()});
}

void MainWindow::processFinished(int exitCode, QProcess::ExitStatus exitStatus) {
  setBusy(false);
  const QString error = QString::fromUtf8(process->readAllStandardError()).trimmed();
  if (exitStatus != QProcess::NormalExit || exitCode != 0) {
    showEmptyState("Couldn’t read metadata", error.isEmpty() ? "ExifTool did not complete successfully." : error);
    statusLabel->setText("Inspection failed.");
    return;
  }
  QJsonParseError parseError;
  const QJsonDocument document = QJsonDocument::fromJson(process->readAllStandardOutput(), &parseError);
  if (parseError.error != QJsonParseError::NoError || !document.isArray() || document.array().isEmpty()) {
    showEmptyState("Couldn’t read metadata", "ExifTool returned an unexpected response.");
    statusLabel->setText("Inspection failed.");
    return;
  }
  QVector<MetadataEntry> entries;
  const QJsonObject object = document.array().first().toObject();
  for (auto it = object.constBegin(); it != object.constEnd(); ++it)
    if (it.key() != "SourceFile")
      entries.append(metadataEntry(it.key(), it.value()));
  std::sort(entries.begin(), entries.end(), [](const MetadataEntry &left, const MetadataEntry &right) {
    return left.group == right.group ? left.tag.localeAwareCompare(right.tag) < 0
                                     : left.group.localeAwareCompare(right.group) < 0;
  });
  model->setEntries(entries);
  statusLabel->setText(
      QString("%1 metadata tags found in %2.").arg(entries.size()).arg(QFileInfo(pathEdit->text()).fileName()));
}

void MainWindow::processError(QProcess::ProcessError error) {
  if (error != QProcess::FailedToStart)
    return;
  setBusy(false);
  showEmptyState("ExifTool isn’t available", "Install ExifTool and make sure the “exiftool” command is on your PATH.");
  statusLabel->setText("ExifTool could not be started.");
}

void MainWindow::copySelectedValue() {
  const QModelIndex current = table->currentIndex();
  if (current.isValid())
    QApplication::clipboard()->setText(proxy->data(proxy->index(current.row(), 2), Qt::DisplayRole).toString());
}

void MainWindow::setBusy(bool busy) {
  pathEdit->setEnabled(!busy);
  inspectButton->setEnabled(!busy);
  inspectButton->setText(busy ? "Inspecting…" : "Inspect metadata");
}

void MainWindow::showEmptyState(const QString &title, const QString &detail) {
  emptyTitle->setText(title);
  emptyDetail->setText(detail);
}
