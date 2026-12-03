#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
#include <array>
#include <list>
#include <deque>
#include <set>
#include <random>
#include "mod_utility.h"

// Вспомогательная функция для генерации M уникальных случайных чисел типа T1 в [-N, N]
template <typename T>
std::vector<T> generateUniqueRandoms(std::size_t count, double minVal, double maxVal, std::mt19937& gen) {
    std::uniform_real_distribution<double> dist(minVal, maxVal);
    std::set<double> uniqueSet;
    std::vector<T> result;
    result.reserve(count);

    while (result.size() < count) {
        double raw = std::round(dist(gen) * 100.0) / 100.0;
        if (uniqueSet.insert(raw).second) {
            result.push_back(static_cast<T>(raw));
        }
    }
    return result;
}

int main() {
    constexpr std::size_t M = 10;
    constexpr double N = 200.0;
    using T1 = double;
    using T2 = int;

    std::mt19937 gen(std::random_device{}());

    // 1. Создание контейнеров (array, vector, list, deque) длины M с различными случайными значениями T1
    auto initArr = generateUniqueRandoms<T1>(M, -N, N, gen);
    auto initVec = generateUniqueRandoms<T1>(M, -N, N, gen);
    auto initLst = generateUniqueRandoms<T1>(M, -N, N, gen);
    auto initDeq = generateUniqueRandoms<T1>(M, -N, N, gen);

    std::array<T1, M> srcArray{};
    for (std::size_t i = 0; i < M; ++i) {
        srcArray[i] = initArr[i];
    }
    std::vector<T1> srcVector(initVec.begin(), initVec.end());
    std::list<T1> srcList(initLst.begin(), initLst.end());
    std::deque<T1> srcDeque(initDeq.begin(), initDeq.end());

    // Генерация постоянного второго аргумента из [-N, N] один раз для всех контейнеров
    std::uniform_real_distribution<double> dist(-N, N);
    T1 secondArg = std::round(dist(gen) * 100.0) / 100.0;

    // 2. Перебор тремя формами цикла for и сохранение результатов (T2 = int) в контейнеры другого типа
    std::vector<T2> resVector;         // из std::array -> в std::vector
    std::list<T2> resList;             // из std::vector -> в std::list
    std::deque<T2> resDeque;           // из std::list -> в std::deque
    std::array<T2, M> resArray{};      // из std::deque -> в std::array

    // Форма 1: классический цикл for (по индексам)
    for (std::size_t i = 0; i < srcArray.size(); ++i) {
        resVector.push_back(mod::add<T2>(srcArray[i], secondArg));
    }

    // Форма 2: цикл for с использованием итераторов
    for (auto it = srcVector.begin(); it != srcVector.end(); ++it) {
        resList.push_back(mod::add<T2>(*it, secondArg));
    }

    // Форма 3: range-based for
    for (const auto& val : srcList) {
        resDeque.push_back(mod::add<T2>(val, secondArg));
    }

    // Дополнительный range-based for для четвёртого контейнера
    std::size_t arrIdx = 0;
    for (const auto& val : srcDeque) {
        resArray[arrIdx++] = mod::add<T2>(val, secondArg);
    }

    // 3. Формирование набора строк таблицы в одном цикле for с разделителем |
    std::vector<std::string> tableRows;
    tableRows.reserve(M);

    auto itSrcList = srcList.begin();
    auto itResList = resList.begin();

    for (std::size_t i = 0; i < M; ++i, ++itSrcList, ++itResList) {
        std::ostringstream row;
        row << std::fixed << std::setprecision(2);
        row << "| " << i + 1
            << " | " << srcArray[i]
            << " | " << resVector[i]
            << " | " << srcVector[i]
            << " | " << *itResList
            << " | " << *itSrcList
            << " | " << resDeque[i]
            << " | " << srcDeque[i]
            << " | " << resArray[i]
            << " |";
        tableRows.push_back(row.str());
    }

    // 4. Составление валидной Markdown-таблицы и запись в файл
    const std::string filename = "results_table.md";
    std::ofstream outFile(filename);

    if (!outFile.is_open()) {
        std::cerr << "Error: Failed to open file " << filename << " for writing.\n";
        return 1;
    }

    std::string header = "| # | Array (double) | -> Vector (int) | Vector (double) | -> List (int) | List (double) | -> Deque (int) | Deque (double) | -> Array (int) |";
    std::string separator = "| :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |";

    outFile << "# Task 3.IV Results\n\n";
    outFile << "- **Parameters:** `M = " << M << "`, `N = " << static_cast<int>(N) << "`, `T1 = double`, `T2 = int`\n";
    outFile << "- **Constant second argument:** `" << std::fixed << std::setprecision(2) << secondArg << "`\n\n";
    outFile << header << "\n";
    outFile << separator << "\n";

    for (const auto& row : tableRows) {
        outFile << row << "\n";
    }
    outFile.close();

    // Дублируем вывод в консоль для проверки
    std::cout << "Markdown table successfully saved to " << filename << "\n\n";
    std::cout << header << "\n" << separator << "\n";
    for (const auto& row : tableRows) {
        std::cout << row << "\n";
    }

    return 0;
}
