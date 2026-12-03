#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <string>
#include <numeric>
#include <algorithm>

std::vector<int> readNumbersFromFile(const std::string& filename) {
    std::ifstream inFile(filename);
    std::vector<int> numbers;

    if (!inFile.is_open()) {
        std::cerr << "Error: Could not open file '" << filename << "'\n";
        return numbers;
    }

    std::string line;
    while (std::getline(inFile, line)) {
        std::replace(line.begin(), line.end(), ',', ' ');
        std::istringstream iss(line);
        int value = 0;
        while (iss >> value) {
            numbers.push_back(value);
        }
    }

    return numbers;
}

int main() {
    std::vector<int> firstVec = readNumbersFromFile("data1.txt.txt");
    std::vector<int> secondVec = readNumbersFromFile("data2.txt.txt");

    if (firstVec.empty() || secondVec.empty()) {
        std::cerr << "One or both input files are empty or missing.\n";
        return 1;
    }

    if (firstVec.size() < secondVec.size()) {
        std::swap(firstVec, secondVec);
    }

    // 1. Бинарная операция: прибавлять чётные и отнимать нечётные числа
    auto evenAddOddSub = [](int acc, int val) {
        return (val % 2 == 0) ? (acc + val) : (acc - val);
        };

    int resFirst = std::accumulate(firstVec.begin(), firstVec.end(), 0, evenAddOddSub);
    int resSecond = std::accumulate(secondVec.begin(), secondVec.end(), 0, evenAddOddSub);

    std::cout << "1. std::accumulate (add even, subtract odd)\n";
    std::cout << "First vector result:  " << resFirst << "\n";
    std::cout << "Second vector result: " << resSecond << "\n\n";

    // Подсчёт частот всех элементов в обоих векторах
    std::map<int, int> countFirst;
    for (int x : firstVec) {
        countFirst[x]++;
    }

    std::map<int, int> countSecond;
    for (int x : secondVec) {
        countSecond[x]++;
    }

    // 2. Отбор элементов по условиям
    // >=2
    std::map<int, int> dupInSecond;
    for (const auto& pair : countSecond) {
        if (pair.second >= 2) {
            dupInSecond[pair.first] = pair.second;
        }
    }

    // >3
    std::map<int, int> moreThan3InFirst;
    for (const auto& pair : countFirst) {
        if (pair.second > 3) {
            moreThan3InFirst[pair.first] = pair.second;
        }
    }

    std::cout << "2. Frequent elements\n";
    std::cout << "In second vector (>= 2 times): ";
    for (const auto& pair : dupInSecond) {
        std::cout << pair.first << " (x" << pair.second << ") ";
    }
    std::cout << "\n";

    std::cout << "In first vector (> 3 times):   ";
    for (const auto& pair : moreThan3InFirst) {
        std::cout << pair.first << " (x" << pair.second << ") ";
    }
    std::cout << "\n\n";

    // 3a. Дублирующиеся числа из второго вектора, встречающиеся > 3 раз в первом
    std::cout << "3a. Intersection via range-based for\n";
    for (const auto& pair : dupInSecond) {
        int num = pair.first;
        auto it = moreThan3InFirst.find(num);
        if (it != moreThan3InFirst.end()) {
            std::cout << "Value " << num
                << ": in first = " << it->second
                << ", in second = " << pair.second << "\n";
        }
    }
    std::cout << "\n";

    // 3b. То же самое через алгоритм из <algorithm> (std::for_each) + лямбда-функция
    std::cout << "3b. Intersection via std::for_each + lambda\n";
    std::for_each(dupInSecond.begin(), dupInSecond.end(),
        [&moreThan3InFirst](const std::pair<const int, int>& pair) {
            int num = pair.first;
            auto it = moreThan3InFirst.find(num);
            if (it != moreThan3InFirst.end()) {
                std::cout << "Value " << num
                    << ": in first = " << it->second
                    << ", in second = " << pair.second << "\n";
            }
        }
    );

    return 0;
}
