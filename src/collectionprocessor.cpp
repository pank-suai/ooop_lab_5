#include "collectionprocessor.h"

#include <QFile>
#include <QRegularExpression>
#include <QTextStream>
#include <cmath>

bool CollectionProcessor::loadFromFile(const QString &file_path) {
  QFile file(file_path);
  if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    return false;

  QTextStream in(&file);
  QList<double> temp;

  while (!in.atEnd()) {
    QString line = in.readLine().trimmed();
    if (line.isEmpty())
      continue;

    // Разбиваем строку по пробелам, табуляциям и т.д.
    QStringList tokens = line.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
    for (const QString &token : tokens) {
      bool ok = false;
      double val = token.toDouble(&ok);
      if (ok) {
        temp.append(val);
      }
    }
  }

  file.close();

  if (temp.isEmpty())
    return false;

  data_ = temp;
  return true;
}

// Задание 1 (вариант 4):
// Новая последовательность: сначала элементы с чётными индексами (0,2,4,...),
// затем с нечётными (1,3,5,...), с сохранением относительного порядка.
QList<double> CollectionProcessor::taskEvenOddReorder() const {
  if (data_.isEmpty())
    return {};

  QList<double> result;
  result.reserve(data_.size());

  // Сначала чётные индексы
  for (int i = 0; i < data_.size(); i += 2) {
    result.append(data_.at(i));
  }

  // Затем нечётные индексы
  for (int i = 1; i < data_.size(); i += 2) {
    result.append(data_.at(i));
  }

  return result;
}

// Задание 2 (вариант 4):
// Произведение элементов между max по модулю и min по модулю.
// Используем итераторы в стиле STL.
std::optional<double> CollectionProcessor::taskProductBetweenMaxMinAbs() const {
  if (data_.size() < 2)
    return std::nullopt;

  // Поиск итераторов на max и min по модулю
  auto it_max = data_.constBegin();
  auto it_min = data_.constBegin();

  for (auto it = data_.constBegin(); it != data_.constEnd(); ++it) {
    if (std::abs(*it) > std::abs(*it_max))
      it_max = it;
    if (std::abs(*it) < std::abs(*it_min))
      it_min = it;
  }

  // Определяем, кто раньше в последовательности
  auto first = (it_max < it_min) ? it_max : it_min;
  auto last  = (it_max < it_min) ? it_min : it_max;

  // Если max и min — соседи или совпадают, между ними нет элементов
  if (last - first <= 1)
    return std::nullopt;

  // Вычисляем произведение элементов строго между first и last
  double product = 1.0;
  for (auto it = first + 1; it != last; ++it) {
    product *= *it;
  }

  return product;
}

const QList<double> &CollectionProcessor::data() const {
  return data_;
}

void CollectionProcessor::clear() {
  data_.clear();
}

bool CollectionProcessor::isEmpty() const {
  return data_.isEmpty();
}

int CollectionProcessor::size() const {
  return data_.size();
}
