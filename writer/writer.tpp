/**
 * @file writer.cpp
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Implementação das funções do writer
 * @date 2026.1
 *
 * @copyright Copyright (c) 2026
 */

#ifndef WRITER_TPP
#define WRITER_TPP

#include "writer.h"

// Abre o arquivo para escrita ou append, dependendo da escolha do usuário.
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

// Escreve os títulos das colunas na primeira linha do CSV.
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

// Escreve um par chave-valor como uma nova linha no CSV.
void Writer::append_pair(std::string key, std::string value) {
    output_file << key << "," << value << "\n";
}

// Verifica se o arquivo já existe e pergunta ao usuário se deseja sobrescrever ou fazer append.
void Writer::file_exists() {
    std::ifstream file(this->file_path);
    if (file.good()) {
        while (1) {
            std::string option;
            std::cout << "File already exists. Do you want to overwrite? [y/N]: ";
            std::getline(std::cin, option);
            if (tolower(option[0]) == 'y') {
                std::cout << "Overwriting file...\n";
                overwrite = true;
                return;
            } 
            
            else if (option.empty() || tolower(option[0]) == 'n') {
                std::cout << "Appending result to the output file...\n";
                overwrite = false;
                return;
            }
            
            else {
                std::cout << "Invalid option.\n";
                continue;
            }

        }
    } else {
        std::cout << "File doesn't exists, creating file...\n";
        overwrite = true;
        return;
    }
}

#endif