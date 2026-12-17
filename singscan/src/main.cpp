#include "search.hpp"
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Error: directory path or signature is not specified.\n";
        std::cerr << "Usage: sigscan <directory> <signature>\n";
        return 2;
    }

    try {
        fs::path root = argv[1];
        std::string sig = argv[2];

        if (!fs::exists(root)) {
            std::cerr << "Error: path does not exist: " << root << '\n';
            return 2;
        }
        if (!fs::is_directory(root)) {
            std::cerr << "Not a directory: " << root << '\n';
            return 2;
        }

        std::size_t count = 0;
        std::uintmax_t total = 0;

        for (const auto& entry : fs::recursive_directory_iterator(
                 root, fs::directory_options::skip_permission_denied)) {
            if (!entry.is_regular_file()) continue;

            fs::path relPath = fs::relative(entry.path(), root);

            try {
                std::uintmax_t fileSize = fs::file_size(entry.path());
                count++;
                total += fileSize;

                std::vector<std::uint64_t> offsets = findInFile(entry.path(), sig);

                if (!offsets.empty()) {
                    std::cout << relPath.string() << ':';
                    for (std::size_t i = 0; i < offsets.size(); ++i) {
                        if (i > 0) std::cout << ',';
                        std::cout << offsets[i];
                    }
                    std::cout << '\n';
                }
            }
            catch (const std::exception& e) {
                // Перехватывает и runtime_error (ошибка открытия файла),
                // и filesystem_error (проблемы с file_size/relative).
                // Сканирование остальных файлов продолжается.
                std::cerr << "Warning: cannot process " << relPath.string()
                          << ": " << e.what() << '\n';
            }
        }

        std::cout << "Files: " << count << ", bytes: " << total << '\n';
    }
    catch (const fs::filesystem_error& e) {
        std::cerr << "Filesystem error: " << e.what() << '\n';
        return 1;
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}