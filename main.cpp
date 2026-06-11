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

int main(int argc, char* argv[]){
    // Guia para uso
    if(argc = 1 && std::string(argv[1]) == "-help"){
        std::cout << std::endl;
        std::cout << std::endl;
        std::cout << "Uso: " << argv[0] << " <modo> <arquivo.txt>" << std::endl;
        std::cout << std::endl;
        std::cout << "MODOS" << std::endl;
        std::cout << std::endl;
        std::cout << "Arg: '-RB'" << std::endl << "Red Black Tree" << std::endl;
        std::cout << "  Utiliza de um dicionário combinado à arvore RB para ordenação" << std::endl;
        std::cout << std::endl;
        std::cout << std::endl;
        std::cout << "Arg: '-AVL'" << std::endl << "AVL Tree" << std::endl;
        std::cout << "  Utiliza de um dicionário combinado à arvore AVL para ordenação" << std::endl;
        std::cout << std::endl;
        std::cout << std::endl;
        std::cout << "Arg: '-HTCee'" << std::endl << "Tabela Hash" << std::endl;
        std::cout << "  Utiliza de um dicionário combinado a uma Tabela Hash com " << std::endl << "  tratamento de coalisão por encadeamento exterior para ordenação" << std::endl;
        std::cout << std::endl;
        std::cout << std::endl;
        std::cout << "Arg: '-HTCea'" << std::endl << "Tabela Hash com tratamento de coalisão por endereçamento aberto" << std::endl;
        std::cout << "  Utiliza de um dicionário combinado a uma Tabela Hash com " << std::endl << "  tratamento de coalisão por endereçamento aberto para ordenação" << std::endl;
        std::cout << std::endl;
        std::cout << std::endl;
        return 0;
    }

    // Verficacao do numero de argumentos
    if(argc != 3){
        std::cout << "Uso incorreto, tente: " << argv[0] << " <modo> <arquivo.txt>" << std::endl;
        return 1;
    }

    //Conversao dos argumentos para string literal
    std::string modo = argv[1];
    std::string arquivo = argv[2];

    //Inicializacao da execucao do programa a partir do modo escolhido
    if(modo == "-AVL"){
        // Instancia a árvore
        // Reader pra ler arquivo, pegar linhas e depois as palavras de cada linha
        // Preenche a árvore
        // Usa iterador pra escrever o csv com o Writer
    }else if(modo == "-RB"){
        
    }else if(modo == "-HTCee"){
        
    }else if(modo == "-HTCea"){
        
    }else{
        std::cout << "Modo incorreto atribuido" << std::endl;
        return 1;
    }
}