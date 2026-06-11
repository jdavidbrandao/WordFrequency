/**
 * @file writer.h
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Cabeçalho do escritor no arquivo csv
 * @date 2026.1
 *
 * @copyright Copyright (c) 2026
 */

#ifndef WRITER_H
#define WRITER_H

#include <iostream>
#include <string>
#include <cstring>
#include <vector>
#include <fstream>

// Classe responsável por criar e escrever pares chave-valor em arquivos CSV.
class Writer {
    private:
        std::string file_path;
        std::vector<std::string> titles;
        std::ofstream output_file;
        bool overwrite;

        void file_exists();
        void set_columns_title(std::vector<std::string> titles);
    public:
        Writer(std::string file_path, std::vector<std::string> columns_titles = {"word", "count"});
        ~Writer() {output_file.close();};

        void append_pair(std::string key, std::string value);
};

#include "writer.tpp"

#endif