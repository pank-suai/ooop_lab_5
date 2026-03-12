#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFileDialog>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
  ui->setupUi(this);

  // Подключение сигналов кнопок к слотам
  connect(ui->btnLoad,   &QPushButton::clicked, this, &MainWindow::onLoadFile);
  connect(ui->btnClear,  &QPushButton::clicked, this, &MainWindow::onClearAll);
  connect(ui->btnTask1,  &QPushButton::clicked, this, &MainWindow::onTask1);
  connect(ui->btnTask2,  &QPushButton::clicked, this, &MainWindow::onTask2);
}

MainWindow::~MainWindow() {
  delete ui;
}

// Загрузка данных из файла
void MainWindow::onLoadFile() {
  QString path = QFileDialog::getOpenFileName(
      this, "Выберите файл с данными", QString(), "Текстовые файлы (*.txt);;Все файлы (*)");

  if (path.isEmpty())
    return;

  if (!processor_.loadFromFile(path)) {
    QMessageBox::warning(this, "Ошибка",
                         "Не удалось загрузить данные из файла.\n"
                         "Проверьте формат: числа через пробелы или переводы строк.");
    return;
  }

  displaySourceCollection();
  ui->tableResult->setRowCount(0);
  ui->lblResult->setText("Результат: —");
}

// Очистка всех данных и виджетов
void MainWindow::onClearAll() {
  processor_.clear();
  ui->tableSource->setRowCount(0);
  ui->tableResult->setRowCount(0);
  ui->lblResult->setText("Результат: —");
}

// Задание 1: сортировка по чётным/нечётным индексам
void MainWindow::onTask1() {
  if (processor_.isEmpty()) {
    QMessageBox::information(this, "Внимание", "Сначала загрузите данные из файла.");
    return;
  }

  QList<double> result = processor_.taskEvenOddReorder();
  displayResultCollection(result);
  ui->lblResult->setText("Задание 1 выполнено: элементы с чётными индексами, затем с нечётными.");
}

// Задание 2: произведение между max и min по модулю
void MainWindow::onTask2() {
  if (processor_.isEmpty()) {
    QMessageBox::information(this, "Внимание", "Сначала загрузите данные из файла.");
    return;
  }

  auto result = processor_.taskProductBetweenMaxMinAbs();

  if (!result.has_value()) {
    ui->lblResult->setText(
        "Задание 2: между max и min по модулю нет элементов (или данных недостаточно).");
    ui->tableResult->setRowCount(0);
    return;
  }

  ui->lblResult->setText(
      QString("Задание 2: произведение элементов между max|x| и min|x| = %1")
          .arg(result.value(), 0, 'g', 10));

  // Показываем исходную коллекцию в результирующей таблице для наглядности
  displayResultCollection(processor_.data());
}

// Отображение исходной коллекции в таблице
void MainWindow::displaySourceCollection() {
  const auto &data = processor_.data();
  ui->tableSource->setRowCount(data.size());

  for (int i = 0; i < data.size(); ++i) {
    auto *item_idx = new QTableWidgetItem(QString::number(i));
    item_idx->setFlags(item_idx->flags() & ~Qt::ItemIsEditable);
    item_idx->setTextAlignment(Qt::AlignCenter);

    auto *item_val = new QTableWidgetItem(QString::number(data.at(i), 'g', 10));
    item_val->setFlags(item_val->flags() & ~Qt::ItemIsEditable);
    item_val->setTextAlignment(Qt::AlignCenter);

    ui->tableSource->setItem(i, 0, item_idx);
    ui->tableSource->setItem(i, 1, item_val);
  }
}

// Отображение результирующей коллекции в таблице
void MainWindow::displayResultCollection(const QList<double> &result) {
  ui->tableResult->setRowCount(result.size());

  for (int i = 0; i < result.size(); ++i) {
    auto *item_idx = new QTableWidgetItem(QString::number(i));
    item_idx->setFlags(item_idx->flags() & ~Qt::ItemIsEditable);
    item_idx->setTextAlignment(Qt::AlignCenter);

    auto *item_val = new QTableWidgetItem(QString::number(result.at(i), 'g', 10));
    item_val->setFlags(item_val->flags() & ~Qt::ItemIsEditable);
    item_val->setTextAlignment(Qt::AlignCenter);

    ui->tableResult->setItem(i, 0, item_idx);
    ui->tableResult->setItem(i, 1, item_val);
  }
}
