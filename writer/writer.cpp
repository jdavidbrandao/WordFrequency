/**
 * @file writer.cpp
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Implementação das funções do writer
 * @date 2026.1
 *
 * @copyright Copyright (c) 2026
 */

#include "writer.h"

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

    this->file << t;
}

void Writer::append_pair(std::string key, std::string value) {
    file << key << "," << value << "\n";
}