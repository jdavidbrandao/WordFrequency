/**
 * @file reader.h
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Cabeçalho das funções do leitor de .txt
 * @date 2026.1
 *
 * @copyright Copyright (c) 2026
 */

#ifndef READER_H
#define READER_H

#include <vector>
#include <string>
#include <iostream>
#include <regex>

class Reader {
    private:
        std::string file_path;
        std::vector<std::string> lines;
        size_t lines_vec_size;
        size_t pos;

        std::string normalize_word(std::string word) const;
        void readlines(void);

    public:
        Reader(std::string file_path) : file_path(file_path) {};
        std::vector<std::string> get_lines();
        std::vector<std::string> get_words_from_line(std::string line);
        size_t size();
};

#endif