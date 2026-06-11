/**
 * @file writer.cpp
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Implementação das funções do writer
 * @date 2026.1
 *
 * @copyright Copyright (c) 2026
 */

#include "writer.h"

Writer::Writer(std::string file_path, std::vector<std::string> columns_titles) {
    this->file_path = file_path;
    file_exists();
    if (this->overwrite) {
        output_file.open(file_path);
        set_columns_title(columns_titles);
    } else {
        output_file.open(file_path, std::ios::app);
    }
}


void Writer::set_columns_title(std::vector<std::string> titles) {
    for (std::string title : titles) {
        this->titles.push_back(title);
    }

    std::string t;
    for (size_t i = 0; i < titles.size(); i++) {
        if (i == titles.size() - 1) {
            t += titles[i] + "\n";
            break;
        }
        t += titles[i] + ",";
    }

    this->output_file << t;
}

void Writer::append_pair(std::string key, std::string value) {
    output_file << key << "," << value << "\n";
}

void Writer::file_exists() {
    std::ifstream file(this->file_path);
    if (file.good()) {
        char option;
        std::cout << "File already exists. Do you want to overwrite? [y/N]: ";
        std::cin >> option;
        if (tolower(option) == 'y') {
            std::cout << "Overwriting file...\n";
            overwrite = true;
            return;
        } else {
            std::cout << "Appending mode selected\n";
            overwrite = false;
        }
    } else {
        std::cout << "File doesn't exists, creating file...\n";
        overwrite = true;
        return;
    }
}