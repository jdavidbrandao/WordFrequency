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
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <boost/locale.hpp>
// Classe responsável pela leitura e processamento de arquivos .txt,
// extraindo e normalizando palavras linha por linha usando Boost.Locale.
class Reader {
private:
        std::ifstream file;
        std::string file_path;
        std::string current_line;
        std::vector<std::string> current_words;
        std::locale loc;
        std::string normalize_word(const std::string& word) const;
public:
Reader(const std::string& file_path);
bool nextLine();
        std::string& getLine();
        std::vector<std::string>& getWords();
        const std::locale& getLocale() const { return loc; }
};
#include "reader.tpp"
#endif