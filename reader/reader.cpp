/**
 * @file dictRB.h
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Implementação das funções do leitor .txt
 * @date 2026.1
 *
 * @copyright Copyright (c) 2026
 */

#include <fstream>
#include <sstream>
#include "reader.h"

void Reader::readlines(void) {
    std::ifstream file(this->file_path);

    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            this->lines.push_back(line);
        }

        file.close();
    }
    this->lines_vec_size = this->lines.size();
    this->pos = 0;
}

std::vector<std::string> Reader::get_lines() {
    return this->lines;
}

std::vector<std::string> Reader::get_words_from_line(std::string line) {
    std::istringstream iss(line);

    std::vector<std::string> words;
    std::string word;
    while (iss >> word) {
        words.push_back(normalize_word(word));
    }

    return words;
}

size_t Reader::size() {
    return lines_vec_size;
}

std::string Reader::normalize_word(std::string word) const {
    std::string buffer;
    for (char c : word) {
        if (std::isalnum(c)) {
            buffer += c;
        }
    }
    return buffer;
}
