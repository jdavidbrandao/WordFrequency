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
// Inicializa o locale com Boost.Locale e abre o arquivo no caminho fornecido.
Reader::Reader(const std::string& file_path) {
    boost::locale::generator gen;
    this->loc = gen("");
    this->file_path = file_path;
    this->file.open(file_path);
    if (!this->file.is_open()) {
        throw std::runtime_error("Erro: arquivo nao encontrado: " + file_path);
    }
}
// Verifica se a palavra contém apenas letras válidas (incluindo acentuadas e hifenizadas).
bool is_valid_word(const std::string& word) {
    static const std::regex pattern(
        R"([A-Za-zÀÁÂÃÄÅÆÇÈÉÊËÌÍÎÏÐÑÒÓÔÕÖØÙÚÛÜÝÞßàáâãäåæçèéêëìíîïðñòóôõöøùúûüýþÿ]+(?:-[A-Za-zÀÁÂÃÄÅÆÇÈÉÊËÌÍÎÏÐÑÒÓÔÕÖØÙÚÛÜÝÞßàáâãäåæçèéêëìíîïðñòóôõöøùúûüýþÿ]+)*)"
    );
    return std::regex_match(word, pattern);
}
// Remove pontuação nas bordas, valida e converte a palavra para minúsculas.
std::string Reader::normalize_word(const std::string& word) const {
    std::string buffer = word;

    // Remove aspas tipográficas e similares (não detectadas por ispunct)
    const std::vector<std::string> bordas = {"«", "»", "\u201C", "\u201D", "\u2018", "\u2019"};
    for (const auto& b : bordas) {
        while (buffer.size() >= b.size() && buffer.substr(0, b.size()) == b)
            buffer.erase(0, b.size());
        while (buffer.size() >= b.size() && buffer.substr(buffer.size() - b.size()) == b)
            buffer.erase(buffer.size() - b.size());
    }

    // Remove toda pontuação ASCII do início e fim
    while (!buffer.empty() && std::ispunct(static_cast<unsigned char>(buffer.front())))
        buffer.erase(buffer.begin());
    while (!buffer.empty() && std::ispunct(static_cast<unsigned char>(buffer.back())))
        buffer.pop_back();

    if (!is_valid_word(buffer))
        return "";
    buffer = boost::locale::to_lower(buffer, loc);
    return buffer;
}
// Lê a próxima linha, tokeniza e normaliza as palavras, armazenando as válidas.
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
// Retorna a linha atual como referência.
std::string& Reader::getLine() {
    return current_line;
}
// Retorna o vetor de palavras da linha atual como referência.
std::vector<std::string>& Reader::getWords() {
    return current_words;
}
#endif