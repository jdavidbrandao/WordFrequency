/**
 * @file dictRB.h
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Definição dos cabeçalhos dos métodos do dicionário com base a árvore Red-Black
 * @date 2026.1
 *
 * @copyright Copyright (c) 2026
 */

#ifndef DICTRB_H
#define DICTRB_H
#include <vector>
#include <utility>
#include <stack>
#include <stdexcept>
#include <functional>

#include "../dictionary.h"
#include "comparator.h"

// Com o intuito de facilitar a manipulação das cores
// dos nós da árvore no momento da implementação das funções
enum Color { RED, BLACK };

// Criação do nó base da árvore Red-Black
// com adaptação para receber o par chave-valor
// para a construção do dicionário
template <typename K, typename V>
struct NodeRB {
    std::pair<K, V> data;
    Color color;
    NodeRB* left;
    NodeRB* right;
    NodeRB* parent;

    NodeRB(K k, V v) : data{k, v}, color(RED), left(nullptr), right(nullptr), parent(nullptr) {}
};

// Construção do dicionário chave-valor com base na árvore Red-black
// com todos os métodos basicos da Red-black iterativos e tempo O(log n)
template <typename K, typename V, typename Comparator = DefaultComparator<K>>
class dictRB: public dictionary<K, V> {
    public:
        // Cria um dicionário vazio de dictRB
        dictionary<K, V>* create() override;

        // Devolve o valor da chave K key informada
        // com custo O(log n)
        V& get(const K& key) override;

        // Retorna número de rotações necessárias para formar a árvore
        size_t getRotacoes();

        // Devolve o número de elementos armazenados no momento
        size_t length() override;
        
        // Atualiza o valor ligado a K Key com V newValue
        bool update(const K& key, const V& newValue) override;

        // Verifica a existência de uma chave K key informada
        // na estrutura
        bool contains(const K& key) override;

        // Insere um par chave-valor e chama por fixInsert()
        // para garantir o balanceio da estrutura
        void insert(const K& key, const V& newValue) override;

        // Remove o par associado a K key e executa o fixRemove
        // para garantir o balanceio da estrutura
        void remove(const K& key) override;

        // Destrói toda a estrutura que foi construida
        void clear() override;

        // Destrutor da classe
        ~dictRB() {
            clear();
        }

        // Construtor que recebe um comparador customizado
        dictRB(const Comparator& comparator = Comparator()) : cmp(comparator) {}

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
                Iterator(NodeRB<K, V>* root);
                
                // Sobrecarga do operador '*' que retorna a referência do par chave-valor
                // do nó atual
                std::pair<K, V>& operator*();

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
                std::stack<NodeRB<K,V>*> pilha;

                // Empilha o nó e todos os seus descendentes à esquerda na instanciação
                // do construtor e depois de cada chamada do operator++ para
                // preparar o próximo elemento
                void pushLeft(NodeRB<K,V>* node);
        };

        // Iterator resposável por apontar para o menor elemento do estrutura
        Iterator begin();

        // Responsável por sinalizar o fim da estrutura localizado após
        // o ultimo elemento determinando a ordem de parada para ação de percorrer
        // a estrutura
        Iterator end();

    private:
        NodeRB<K, V>* root = nullptr;
        size_t size = 0;
        size_t rotacoes = 0;
        Comparator cmp;

        // Correção do desbalanceio após um inserção na árvore
        void fixInsert(NodeRB<K, V>* node);

        // Correção do desbalanceio após uma remoção na árvore
        void fixRemove(NodeRB<K, V>* node, NodeRB<K, V>* parent);

        // Efetua uma rotação simples à esquerda no nó informado
        NodeRB<K, V>* rotateLeft(NodeRB<K, V>* node);
        
        // Efetua uma rotação simples à direita no nó informado
        NodeRB<K, V>* rotateRight(NodeRB<K, V>* node);
};
#include "dictRB.tpp"
#endif