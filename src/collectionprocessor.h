#pragma once

#include <QList>
#include <QString>
#include <optional>

// Класс для работы с коллекцией действительных чисел (QList<double>)
class CollectionProcessor {
public:
  CollectionProcessor() = default;

  // Загрузка данных из файла (числа через пробелы или переводы строк)
  bool loadFromFile(const QString &file_path);

  // Задание 1: сначала элементы с чётными индексами, затем с нечётными
  QList<double> taskEvenOddReorder() const;

  // Задание 2: произведение элементов между max и min по модулю (итераторы)
  std::optional<double> taskProductBetweenMaxMinAbs() const;

  // Доступ к исходной коллекции
  const QList<double> &data() const;

  // Очистка коллекции
  void clear();

  // Проверка на пустоту
  bool isEmpty() const;

  // Размер коллекции
  int size() const;

private:
  QList<double> data_;
};
