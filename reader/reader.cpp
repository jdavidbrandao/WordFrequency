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
    readlines();
    return this->lines;
}

std::vector<std::string> Reader::get_words_from_line(std::string line) {
    std::istringstream iss(line);

    std::vector<std::string> words;
    std::string word;
    while (iss >> word) {
        std::string normalized_word = normalize_word(word);
        if (!normalized_word.empty()) {
            words.push_back(normalized_word);
        }
    }

    return words;
}

size_t Reader::size() {
    return lines_vec_size;
}

bool is_valid_char(std::string& word, size_t pos) {
    return (
        isalpha(static_cast<unsigned char>(word[pos]))
        ||
        (
            pos > 0 &&
            pos < word.length() - 1 &&
            word[pos] == '-' &&
            isalpha(static_cast<unsigned char>(word[pos - 1])) &&
            isalpha(static_cast<unsigned char>(word[pos + 1]))
        )
    );
}

std::string Reader::normalize_word(std::string word) const {
    std::string buffer;
    for (size_t i = 0; i < word.length(); i++) {
        if (is_valid_char(word, i)) {
            buffer +=  std::tolower(
                static_cast<unsigned char>(word[i])
            );
        }
    }
    return buffer;
}
