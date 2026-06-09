/**
 * @file reader.tpp
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Implementação das funções do leitor .txt
 * @date 2026.1
 *
 * @copyright Copyright (c) 2026
 */

#ifndef READER_TPP
#define READER_TPP

#include "reader.h"

Reader::Reader(const std::string& file_path) {
    boost::locale::generator gen;
    this->loc = gen("");
    this->file_path = file_path;
    this->file.open(file_path);
}

bool is_valid_word(const std::string& word) {

    static const std::regex pattern(R"([A-Za-zÀ-ÖØ-öø-ÿ]+(?:-[A-Za-zÀ-ÖØ-öø-ÿ]+)*)"); 
    //static const std::regex pattern(R"(\b[a-zA-Z]+(?:-[a-zA-Z]+)*\b)");
    
    return std::regex_match(word, pattern);
}

std::string Reader::normalize_word(const std::string& word) const {
    std::string buffer = word;
    
    if (!buffer.empty() && std::ispunct(static_cast<unsigned char>(buffer.front())))
        buffer.erase(buffer.begin());

    if (!buffer.empty() && std::ispunct(static_cast<unsigned char>(buffer.back())))
        buffer.pop_back();
    
    if (!is_valid_word(buffer)) 
        return "";

    buffer = boost::locale::to_lower(buffer, loc);

    return buffer;
}

bool Reader::nextLine() {
    current_words.clear();

    if (static_cast<bool>(std::getline(file, current_line))) {
        std::string palavra;
        std::stringstream ss(current_line);

        while (ss >> palavra) {
            palavra = normalize_word(palavra);

            if (!palavra.empty())
                current_words.push_back(palavra);
        }

        return true;
    }

    return false;
}

std::string& Reader::getLine() {
    return current_line;
}

std::vector<std::string>& Reader::getWords() {
    return current_words;
}

#endif
