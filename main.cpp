/**
 * @file main.cpp
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Arquivo principal para execução do projeto
 * @date 2026.1
 *
 * @copyright Copyright (c) 2026
 */

#include <iostream>
#include <string>
#include <chrono>
#include <algorithm>

#include "reader/reader.h"
#include "writer/writer.h"
#include "structure/dictionary.h"
#include "structure/trees/dictAVL.h"
#include "structure/trees/dictRB.h"
#include "structure/hashtables/dictHTC.h"
#include "structure/hashtables/dictHTO.h"

// Comparador de strings usando o collator do Boost.Locale
// garante ordenação correta de palavras com acentos e caracteres especiais
struct LocaleComparator {
    std::locale loc;
    LocaleComparator(const std::locale& l) : loc(l) {}
    int operator()(const std::string& a, const std::string& b) const {
        auto& col = std::use_facet<boost::locale::collator<char>>(loc);
        return col.compare(boost::locale::collate_level::primary, a, b);
    }
};

int main(int argc, char* argv[]){
    // Guia para uso
    if(argc == 2 && std::string(argv[1]) == "-help"){
        std::cout << std::endl;
        std::cout << std::endl;
        std::cout << "Tente: " << argv[0] << " <modo> <arquivo.txt>" << std::endl;
        std::cout << std::endl;
        std::cout << "====================================" << std::endl;
        std::cout << "               MODOS" << std::endl;
        std::cout << "====================================";
        std::cout << std::endl;
        std::cout << std::endl;
        std::cout << std::endl;
        std::cout << "Arg: '-RB'" << std::endl << "Red Black Tree" << std::endl;
        std::cout << "  Utiliza de um dicionario combinado a arvore RB para ordenacao" << std::endl;
        std::cout << std::endl;
        std::cout << std::endl;
        std::cout << "Arg: '-AVL'" << std::endl << "AVL Tree" << std::endl;
        std::cout << "  Utiliza de um dicionario combinado a arvore AVL para ordenacao" << std::endl;
        std::cout << std::endl;
        std::cout << std::endl;
        std::cout << "Arg: '-HTC'" << std::endl << "Tabela Hash encadeamento exterior" << std::endl;
        std::cout << "  Utiliza de um dicionario combinado a uma Tabela Hash com " << std::endl << "  tratamento de coalisao por encadeamento exterior para ordenacao" << std::endl;
        std::cout << std::endl;
        std::cout << std::endl;
        std::cout << "Arg: '-HTO'" << std::endl << "Tabela Hash enderecamento aberto" << std::endl;
        std::cout << "  Utiliza de um dicionario combinado a uma Tabela Hash com " << std::endl << "  tratamento de coalisao por enderecamento aberto para ordenacao" << std::endl;
        std::cout << std::endl;
        std::cout << std::endl;
        return 0;
    }

    // Verficacao do numero de argumentos
    if(argc != 3){
        std::cout << "Uso incorreto, tente: " << argv[0] << " <-help>" << std::endl;
        return 1;
    }

    //Conversao dos argumentos para string literal
    std::string modo = argv[1];
    std::string arquivo = argv[2];

    std::string nome_base = arquivo.substr(arquivo.find_last_of("/\\") + 1);
    nome_base = nome_base.substr(0, nome_base.find_last_of('.'));

    try {
        Reader reader(arquivo);
        LocaleComparator cmp(reader.getLocale());

        //Inicializacao da execucao do programa a partir do modo escolhido
        if(modo == "-AVL"){
            dictAVL<std::string, int, LocaleComparator> dict(cmp);

            auto inicio = std::chrono::high_resolution_clock::now();
            
            // Lê todas as linhas do arquivo e agrupa palavra por palavra,
            // incrementando a frequência no dicionário ou inserindo com valor 1
            while(reader.nextLine()) {
                for(const std::string& palavra : reader.getWords()) {
                        if(palavra.empty()) continue;
                        if(dict.contains(palavra))
                            dict.update(palavra, dict.get(palavra) + 1);
                        else
                            dict.insert(palavra, 1);
                }
            }
            
            auto fim = std::chrono::high_resolution_clock::now();
            auto duracao = std::chrono::duration_cast<std::chrono::milliseconds>(fim - inicio);

            std::cout << "Rotacoes AVL: " << dict.getRotacoes() << std::endl;
            std::cout << "Tempo AVL: " << duracao.count() << " ms" << std::endl;

            Writer writer(nome_base + "_avl.csv", {"palavra", "frequencia"});
            
            // Percorre o dicionário em ordem alfabética
            // e escreve cada par palavra-frequência no CSV de saída
            int comparacoes = 0;
            for(auto it = dict.begin(); it != dict.end(); ++it) {
                auto& par = *it;
                comparacoes += par.second - 1; // recorrencias -1 por que na primeira inserção não precisamos comparar
                writer.append_pair(par.first, std::to_string(par.second));
            }
            std::cout << "Numero de comparacoes: " << comparacoes << std::endl;

        }else if(modo == "-RB"){
            dictRB<std::string, int, LocaleComparator> dict(cmp);

            auto inicio = std::chrono::high_resolution_clock::now();

            // Lê todas as linhas do arquivo e agrupa palavra por palavra,
            // incrementando a frequência no dicionário ou inserindo com valor 1
            while(reader.nextLine()) {
                for(const std::string& palavra : reader.getWords()) {
                        if(palavra.empty()) continue;
                        if(dict.contains(palavra))
                            dict.update(palavra, dict.get(palavra) + 1);
                        else
                            dict.insert(palavra, 1);
                }
            }

            auto fim = std::chrono::high_resolution_clock::now();
            auto duracao = std::chrono::duration_cast<std::chrono::milliseconds>(fim - inicio);

            std::cout << "Rotacoes RB: " << dict.getRotacoes() << std::endl;
            std::cout << "Tempo RB: " << duracao.count() << " ms" << std::endl;

            Writer writer(nome_base + "_rb.csv", {"palavra", "frequencia"});
            
            // Percorre o dicionário em ordem alfabética
            // e escreve cada par palavra-frequência no CSV de saída
            int comparacoes = 0;
            for(auto it = dict.begin(); it != dict.end(); ++it) {
                auto& par = *it;
                comparacoes += par.second - 1;
                writer.append_pair(par.first, std::to_string(par.second));
            }
            std::cout << "Numero de comparacoes: " << comparacoes << std::endl;

        }else if(modo == "-HTC"){
            DictHTC<std::string, int> hash_table;

            auto inicio = std::chrono::high_resolution_clock::now();

            while(reader.nextLine()) {
                for (std::string& word : reader.getWords()) {
                    hash_table[word]++;
                }
            }

            auto fim = std::chrono::high_resolution_clock::now();
            auto duracao = std::chrono::duration_cast<std::chrono::milliseconds>(fim - inicio);

            std::cout << "Numero de rehashes: " << hash_table.get_rehashes_counter() << std::endl;
            std::cout << "Numero de comparacoes: " << hash_table.get_collision_counter() << std::endl;

            std::cout << "Tempo HTC: " << duracao.count() << " ms" << std::endl;

            Writer writer(nome_base + "_htc.csv", {"palavra", "frequencia"});

            std::vector<std::pair<std::string, int>> copia;
            for (auto &k : hash_table) {
                copia.push_back(k);
            }
            hash_table.clear();
            
            // Ordena usando collator do Boost para respeitar acentuação
            std::sort(copia.begin(), copia.end(), [&](const auto& a, const auto& b) {
                return cmp(a.first, b.first) < 0;
            });
            for (auto &k : copia) {
                writer.append_pair(k.first, std::to_string(k.second));
            }

        }else if(modo == "-HTO"){
            DictHTO<std::string, int> hash_table;

            auto inicio = std::chrono::high_resolution_clock::now();
            while(reader.nextLine()) {
                for (std::string& word : reader.getWords()) {
                    hash_table[word]++;
                }
            }

            auto fim = std::chrono::high_resolution_clock::now();
            auto duracao = std::chrono::duration_cast<std::chrono::milliseconds>(fim - inicio);

            std::cout << "Numero de rehashes: " << hash_table.get_rehashing_counter() << std::endl;
            std::cout << "Numero de comparacoes: " << hash_table.get_collision_counter() << std::endl;
            
            std::cout << "Tempo HTO: " << duracao.count() << " ms" << std::endl;

            Writer writer(nome_base + "_hto.csv", {"palavra", "frequencia"});

            std::vector<Bucket<std::string, int>> copia;
            for (auto &k : hash_table) {
                copia.push_back(k);
            }
            hash_table.clear();
            
            // Ordena usando collator do Boost para respeitar acentuação
            std::sort(copia.begin(), copia.end(), [&](const auto& a, const auto& b) {
                return cmp(a.key, b.key) < 0;
            });
            for (auto &k : copia) {
                writer.append_pair(k.key, std::to_string(k.value));
            }

        }else{
            std::cout << "Modo incorreto atribuido" << std::endl;
            return 1;
        }

    } catch (const std::runtime_error& e) {
        std::cout << e.what() << std::endl;
        return 1;
    }
}