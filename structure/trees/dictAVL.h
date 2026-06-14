/**
 * @file dictAVL.h
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Definição dos cabeçalhos dos métodos a implementar da árvore AVL
 * @date 2026.1
 *
 * @copyright Copyright (c) 2026
 */

#ifndef DICTAVL_H
#define DICTAVL_H
#include <vector>
#include <utility>
#include <stack>
#include <stdexcept>


#include "../dictionary.h"
#include "comparator.h"



// Criação do nó base da arvóre AVL
// formatado para ser elemento de um dicionário chave-valor
template <typename K, typename V>
struct NodeAVL {
    std::pair<K, V> data;
    int height;
    NodeAVL* left;
    NodeAVL* right;

    NodeAVL(K k, V v) : data{k, v}, height(0), left(nullptr), right(nullptr) {}
};

// Dicionário chave-valor construído com base em uma árvore AVL
// o balanceamento é feito após cada inserção ou remoção
// com todas os métodos básicos da AVL iterativos e com complexidade O(log n)
template <typename K, typename V, typename Comparator = DefaultComparator<K>>
class dictAVL: public dictionary<K, V> {
    public:
        // Cria uma versão vazia de dictAVL
        dictionary<K, V>* create() override;
        
        // Devolve o valor ligado à chave informada
        V& get(const K& key) override;

        // Retorna número de rotações necessárias para formar a árvore
        size_t getRotacoes();

        // Devolve o número de elementos presentes na árvore
        size_t length() override;
        
        // Atualiza o valor ligado a K key com V new value
        bool update(const K& key, const V& newValue) override;

        // Verifica a existência de K key na árvore
        bool contains(const K& key) override;

        // Insere um par chave-valor na estrutura e verifica
        // o fator de balanceamento
        void insert(const K& key, const V& newValue) override;

        // Remove um par chave-valor na estrutura e verifica
        // o fator de balanceamento
        void remove(const K& key) override;

        // Destrói toda a estrutura
        void clear() override;

        // Destrutor da classe
        ~dictAVL() {
            clear();
        }

        // Construtor que recebe um comparador customizado
        dictAVL(const Comparator& comparator = Comparator()) : cmp(comparator) {}
        
        // A classe iterador percorre toda a estrutura in-order de forma iterativa
        // usando uma pilha como estrutura auxiliar e dessa maneira
        // não visita toda a árvore de uma vez só evitando stack overflow
        // considerando o caminho atual até o nó sendo visitado
        class Iterator {
            public:
                // Criação do iterador recebendo o menor elemento da árvore que é a raiz
                // ao receber a raiz empilha todo o caminho mais à esquerda
                // que resulta no primeiro elemento e o seu menor elemento sucessor
                // se root == nullptr, é criado como uma pilha vazia
                Iterator(NodeAVL<K,V>* root);
                
                // Sobrecarga do operador '*' que retorna a referência do par chave-valor
                // do nó atual
                std::pair<K,V>& operator*();

                // Sobrecarga do operador '++' que avança em ordem crescente do nó atual
                // que é desempilhado, empilhando o filho direito junto com todo
                // o seu caminho mais à esquerda desse filho
                Iterator& operator++();

                // Controle para saber se os iteradores estão apontando para o mesmo nó
                // ou estão no fim com a pilha vazia
                bool operator==(const Iterator& other) const;

                // Controle para saber se os iteradores estão em nós diferentes
                bool operator!=(const Iterator& other) const;

            private:
                // Pilha responsavel por guardar o caminho da raiz até o nó atual
                // já que o topo sempre será o proximo elemento a ser visitado
                std::stack<NodeAVL<K,V>*> pilha;

                // Empilha o nó e todos os seus descendentes à esquerda na instanciação
                // do construtor e depois de cada chamada do operator++ para
                // preparar o próximo elemento
                void pushLeft(NodeAVL<K,V>* node);
        };

        // Iterator resposável por apontar para o menor elemento do estrutura
        Iterator begin();

        // Responsável por sinalizar o fim da estrutura localizado após
        // o ultimo elemento determinando a ordem de parada para ação de percorrer
        // a estrutura
        Iterator end();

    private:
        NodeAVL<K, V>* root = nullptr;
        size_t size = 0;
        size_t rotacoes = 0;
        Comparator cmp;

        // Retorna a altura do nó informado, ou
        // -1 caso seja um nó inválido
        int height(NodeAVL<K, V>* node);

        // Responsável pelo fator de balanceamento do nó
        // qualquer valor fora do intervavo [-1, 0, 1]
        // deve passar alterações
        int balance(NodeAVL<K, V>* node);
        
        // Chamada para a rotação do nó informado para a esquerda
        // com o intuiro de corrigir desbalanceamento
        NodeAVL<K, V>* rotateLeft(NodeAVL<K, V>* node);

        // Chamada para a rotação do nó informado para a direita
        // com o intuiro de corrigir desbalanceamento
        NodeAVL<K, V>* rotateRight(NodeAVL<K, V>* node);
};
#include "dictAVL.tpp"
#endif