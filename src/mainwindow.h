#pragma once

#include <QMainWindow>
#include "collectionprocessor.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow();

private slots:
  void onLoadFile();
  void onClearAll();
  void onTask1();
  void onTask2();

private:
  // Обновление виджета исходной коллекции
  void displaySourceCollection();

  // Обновление виджета результирующей коллекции
  void displayResultCollection(const QList<double> &result);

  Ui::MainWindow *ui;
  CollectionProcessor processor_;
};
