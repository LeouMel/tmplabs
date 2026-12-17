#include "search.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <functional>
std::vector<std::uint64_t> findAll(const Bytes& data, const std::string& sig)
{
std::vector<std::uint64_t> result;
    if (sig.empty() || data.size() < sig.size()) return result;
    std::boyer_moore_horspool_searcher searcher(sig.begin(), sig.end());
    auto it = data.begin();
    while (it != data.end()) {
        it = std::search(it, data.end(), searcher);

        if (it == data.end()) break;

        result.push_back(static_cast<std::uint64_t>(it - data.begin()));
        it++;
    }
    return result;
}
std::vector<std::uint64_t> findInFile(const std::filesystem::path& file,
    const std::string& sig, std::size_t blockSize)
{
    std::vector<std::uint64_t> result;

    std::ifstream in(file, std::ios::binary);
    if (!in.is_open()) throw std::runtime_error("Failed to open file: " + file.string());

    Bytes buf;
    std::uint64_t bufBegin = 0;
    std::size_t overlap = sig.size() - 1;

    std::vector<char> chunk(blockSize);
    while (in.read(chunk.data(), static_cast<std::streamsize>(blockSize)) || in.gcount() > 0) {
        std::size_t bytesRead = static_cast<std::size_t>(in.gcount());
        buf.insert(buf.end(), chunk.begin(), chunk.begin() + bytesRead);

        auto matches = findAll(buf, sig);
        for (std::uint64_t offset : matches) {
            result.push_back(bufBegin + offset);
        }
        if (buf.size() > overlap) {
            std::size_t toErase = buf.size() - overlap;
            buf.erase(buf.begin(), buf.begin() + toErase);
            bufBegin += toErase;
        }
    }
    return result;
}