#pragma once
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>
using Bytes = std::vector<unsigned char>;
std::vector<std::uint64_t> findAll(const Bytes& data, const std::string& sig);
std::vector<std::uint64_t> findInFile(const std::filesystem::path& file,
    const std::string& sig, std::size_t blockSize = 64 * 1024);