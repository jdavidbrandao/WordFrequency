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
#include <vector>
#include <fstream>

class Writer {
    private:
        std::string file_name;
        std::vector<std::string> titles;
        std::ofstream file;

    public:
        Writer(std::string file_name) : file_name(file_name), file(file_name, std::ios::app) {};
        ~Writer() {file.close();};

        void set_columns_title(std::vector<std::string> titles = {"word", "count"});
        void append_pair(std::string key, std::string value);
};

#endif