#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <set>
#include <string>
#include <algorithm>
#include <numeric>

// Чтение целых чисел из файла с поддержкой смешанных разделителей (запятых, пробелов, переносов строк)
std::vector<int> readNumbersFromFile(const std::string& filename) {
    std::ifstream inFile(filename);
    std::vector<int> numbers;

    if (!inFile.is_open()) {
        std::cerr << "Error: Could not open file '" << filename << "'\n";
        return numbers;
    }

    std::string line;
    while (std::getline(inFile, line)) {
        std::replace(line.begin(), line.end(), ',', ' '); // Запятые -> пробелы
        std::istringstream iss(line);
        int value = 0;
        while (iss >> value) {
            numbers.push_back(value);
        }
    }

    return numbers;
}

// Подсчёт и вывод частот элементов одного вектора двумя способами (3a и 3b)
void printFrequencies(const std::vector<int>& vec, const std::string& vecName) {
    std::cout << "Frequencies for" << vecName << "\n";

    // Способ 3a: с использованием range-based цикла for
    std::map<int, int> freqMapFor;
    for (int num : vec) {
        freqMapFor[num]++;
    }

    std::cout << "[3a] Via range-based for:\n";
    for (const auto& pair : freqMapFor) {
        std::cout << "  " << pair.first << " -> " << pair.second << " times\n";
    }

    // Способ 3b: с использованием std::count из <algorithm>
    std::set<int> uniqueNums(vec.begin(), vec.end());
    std::cout << "[3b] Via std::count (<algorithm>):\n";
    for (int num : uniqueNums) {
        auto cnt = std::count(vec.begin(), vec.end(), num);
        std::cout << "  " << num << " -> " << cnt << " times\n";
    }
    std::cout << "\n";
}

int main() {
    // 1. Чтение двух наборов значений из файлов (проверь, что файлы лежат в папке проекта Part1)
    std::vector<int> firstVec = readNumbersFromFile("data1.txt.txt");
    std::vector<int> secondVec = readNumbersFromFile("data2.txt.txt");

    if (firstVec.empty() || secondVec.empty()) {
        std::cerr << "One or both input files are empty or missing.\n";
        return 1;
    }

    // Больший вектор назначаем первым, меньший — вторым
    if (firstVec.size() < secondVec.size()) {
        std::swap(firstVec, secondVec);
    }

    // 2. Количество чисел в каждом файле (векторе)
    std::cout << "2. Vector sizes\n";
    std::cout << "First (larger) vector size:  " << firstVec.size() << "\n";
    std::cout << "Second (smaller) vector size: " << secondVec.size() << "\n\n";

    // 3. Частота каждого числа в каждом векторе двумя способами
    std::cout << "3. Element frequencies\n";
    printFrequencies(firstVec, "First vector");
    printFrequencies(secondVec, "Second vector");

    // 4. Сумма всех значений в каждом векторе двумя вариантами из <numeric>
    long long sumFirstAcc = std::accumulate(firstVec.begin(), firstVec.end(), 0LL);
    long long sumSecondAcc = std::accumulate(secondVec.begin(), secondVec.end(), 0LL);

    long long sumFirstRed = std::reduce(firstVec.begin(), firstVec.end(), 0LL);
    long long sumSecondRed = std::reduce(secondVec.begin(), secondVec.end(), 0LL);

    std::cout << "4. Total sum of elements\n";
    std::cout << "Variant 1 (std::accumulate): First = " << sumFirstAcc
        << ", Second = " << sumSecondAcc << "\n";
    std::cout << "Variant 2 (std::reduce):     First = " << sumFirstRed
        << ", Second = " << sumSecondRed << "\n\n";

    // 5. Сумма первых 10 элементов каждого вектора без использования циклов
    std::size_t countFirst = std::min<std::size_t>(10, firstVec.size());
    std::size_t countSecond = std::min<std::size_t>(10, secondVec.size());

    long long sumFirst10 = std::accumulate(firstVec.begin(), firstVec.begin() + countFirst, 0LL);
    long long sumSecond10 = std::accumulate(secondVec.begin(), secondVec.begin() + countSecond, 0LL);

    std::cout << "5. Sum of first 10 elements (no loops)\n";
    std::cout << "First vector (first " << countFirst << " elements):   " << sumFirst10 << "\n";
    std::cout << "Second vector (first " << countSecond << " elements): " << sumSecond10 << "\n";

    return 0;
}
