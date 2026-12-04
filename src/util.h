#pragma once

#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <vector>
#include <string>
#include <stdexcept>
#include <print>

namespace fs = std::filesystem;

inline fs::path get_path(const std::string& filename) {
    return fs::path(__FILE__).parent_path() / filename;
}

inline std::fstream get_file(const std::string& filename) {
    fs::path path = get_path(filename);
    std::fstream file(path);
    if(!file) {
        throw std::runtime_error("Could not open file: " + path.string());
    }

    return file;
}

inline std::string read_all(const std::string& filename) {
    std::fstream file = get_file(filename);
    std::ostringstream ss;
    ss << file.rdbuf();

    return ss.str();
}

inline std::vector<std::string> read_lines(const std::string& filename) {
    std::fstream file = get_file(filename);
    std::vector<std::string> lines;
    std::string current;

    while(getline(file, current)) {
        lines.push_back(std::move(current));
    }

    return lines;
}
