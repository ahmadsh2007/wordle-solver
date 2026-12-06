#include "loadWords.hpp"

#include <iterator>
#include <fstream>

std::vector<std::string> loadWords(const std::string& path) {
    std::ifstream in(path);
    return {std::istream_iterator<std::string>(in), std::istream_iterator<std::string>()};
}