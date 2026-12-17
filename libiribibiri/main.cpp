<<<<<<< HEAD
#include <iostream>
#include <cmath>
#include "MathLib.h"
#include "ArrayLib.h"

int main()
{
    int values[] = {4, -2, 7, 10, 1};

    int size = static_cast<int>(
        sizeof(values) / sizeof(values[0])
    );

    std::cout << "Sum: "
              << array_sum(values, size) << '\n';
    std::cout << "Min: "
              << array_min(values, size) << '\n';
    std::cout << "Max: "
              << array_max(values, size) << '\n';
    std::cout << "Average: "
              << array_average(values, size) << '\n';
    std::cout <<std::endl;
    while (true)
    {
        int command = 0;

        std::cout << "1 Add\n2 Subtract\n" "3 Multiply\n4 Divide\n0 Exit\n";

        if (!(std::cin >> command))
        {
            std::cerr << "Invalid command input\n";
            return 1;
        }

        if (command == 0)
            break;

        if (command < 1 || command > 4)
        {
            std::cout << "Unknown command\n";
            continue;
        }

        if (command >= 1 && command <= 3)
        {
            int a = 0, b = 0;

            if (!(std::cin >> a >> b))
            {
                std::cerr << "Invalid input\n";
                return 1;
            }

            if (a < -1000 || a > 1000 || b < -1000 || b > 1000)
            {
                std::cerr << "Allowed range: [-1000, 1000]\n";
                continue;
            }

            if (command == 1) std::cout << a << " + " << b << " = " << add(a, b) << '\n';
            else if (command == 2) std::cout << a << " - " << b << " = " << subtract(a, b) << '\n';
            else  std::cout << a << " * " << b << " = " << multiply(a, b) << '\n';
        }
        else
        {
            double a = 0.0, b = 0.0;

            if (!(std::cin >> a >> b))
            {
                std::cerr << "Invalid input\n";
                return 1;
            }
            double result = divide(a, b);
            if (std::isnan(result))
                std::cerr << "Division by zero\n";
            else
                std::cout << a << " / " << b << " = " << result << '\n';
        }
    }

    return 0;
=======
#include <fstream>
#include <iostream>
#include <iterator>
#include <ranges>
#include <stdexcept>
#include <string>
#include <vector>
#include <windows.h>
struct Node {
    int value;
    Node* left;
    Node* right;
};

int parseNumber(const std::string& token, std::size_t position) {
    const std::string errorPrefix =
        "Ошибка в элементе #" + std::to_string(position) + ": ";

    if (token.empty()) {
        throw std::runtime_error(errorPrefix + "пустой элемент.");
    }

    std::size_t start = 0;

    if (token[0] == '-' || token[0] == '+') {
        start = 1;
    }

    if (start == token.size()) {
        throw std::runtime_error(
            errorPrefix + "после знака отсутствуют цифры."
        );
    }

    for (std::size_t i = start; i < token.size(); ++i) {
        if (token[i] < '0' || token[i] > '9') {
            throw std::runtime_error(
                errorPrefix + "некорректная запись целого числа."
            );
        }
    }

    try {
        std::size_t processed = 0;
        int value = std::stoi(token, &processed, 10);

        if (processed != token.size()) {
            throw std::runtime_error(
                errorPrefix + "число занимает не весь элемент."
            );
        }

        return value;
    } catch (const std::out_of_range&) {
        throw std::runtime_error(
            errorPrefix + "число выходит за диапазон типа int."
        );
    } catch (const std::invalid_argument&) {
        throw std::runtime_error(
            errorPrefix + "невозможно преобразовать элемент в число."
        );
    }
}

std::vector<int> readNumbers(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);

    if (!file.is_open()) {
        throw std::runtime_error(
            "Не удалось открыть входной файл: " + filename
        );
    }

    file.exceptions(std::ios::badbit);

    std::string data{
        std::istreambuf_iterator<char>(file),
        std::istreambuf_iterator<char>()
    };

    std::vector<int> numbers;

    if (data.empty()) {
        return numbers;
    }

    std::size_t start = 0;
    std::size_t position = 1;

    while (true) {
        std::size_t separator = data.find('|', start);

        std::string token = data.substr(
            start,
            separator == std::string::npos
                ? std::string::npos
                : separator - start
        );

        numbers.push_back(parseNumber(token, position));

        if (separator == std::string::npos) {
            break;
        }

        start = separator + 1;
        ++position;
    }

    return numbers;
}

void insertNode(Node*& root, int value) {
    if (root == nullptr) {
        root = new Node{value, nullptr, nullptr};
        return;
    }

    if (value < root->value) {
        insertNode(root->left, value);
    } else {
        insertNode(root->right, value);
    }
}

void destroyTree(Node* root) {
    if (root == nullptr) {
        return;
    }

    destroyTree(root->left);
    destroyTree(root->right);

    delete root;
}

Node* buildTree(const std::vector<int>& values) {
    Node* root = nullptr;

    try {
        for (int value : values) {
            insertNode(root, value);
        }
    } catch (...) {
        destroyTree(root);
        throw;
    }

    return root;
}

long long sumSubtree(const Node* root) {
    if (root == nullptr) {
        return 0;
    }
    return static_cast<long long>(root->value) + sumSubtree(root->left) + sumSubtree(root->right);
}
void writeResults(const std::string& filename, long long leftSum, long long rightSum) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл: " + filename);
    }
    file << "Сумма левых элементов: " << leftSum << '\n';
    file << "Сумма правых элементов: " << rightSum << '\n';
}

int main() {

    SetConsoleOutputCP(CP_UTF8);
    Node* root = nullptr;
    try {
        const std::vector<int> numbers = readNumbers("input.bin");

        root = buildTree(numbers);

        long long leftSum = 0;
        long long rightSum = 0;

        if (root != nullptr) {
            leftSum = sumSubtree(root->left);
            rightSum = sumSubtree(root->right);
        } else {
            std::cout << "Входной файл пуст. Дерево не построено.\n";
        }

        writeResults("result.txt", leftSum, rightSum);

        std::cout << "left_sum=" << leftSum << '\n';
        std::cout << "right_sum=" << rightSum << '\n';
        std::cout << "Результаты записаны в result.txt\n";
        destroyTree(root);
        root = nullptr;

        return 0;
    } catch (const std::exception& error) {
        destroyTree(root);
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
>>>>>>> bb3cdd546d40bc200383afb26453d38da9a5df2b
}