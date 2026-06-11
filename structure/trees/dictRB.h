/**
 * @file dictRB.h
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Definição dos cabeçalhos dos métodos
 * @date 2026.1
 *
 * @copyright Copyright (c) 2026
 */

#ifndef DICTRB_H
#define DICTRB_H
#include <vector>
#include <utility>


#include "dictionary.h"

// Com o intuito de facilitar a manipulação das cores
// dos nós da árvore no momento da implementação das funções
enum Color { RED, BLACK };

// Criação do nó base da árvore Red-Black
// com adaptação para receber o par chave-valor
// para a construção do dicionário
template <typename K, typename V>
struct NodeRB {
    K key;
    V value;
    Color color;
    NodeRB* left;
    NodeRB* right;
    NodeRB* parent;

    NodeRB(K k, V v) : key(k), value(v), color(RED), left(nullptr), right(nullptr), parent(nullptr) {}
};

// Construção do dicionário chave-valor com base na árvore Red-black
// com todos os métodos basicos da Red-black iterativos e tempo O(log n)
template <typename K, typename V>
class dictRB: public dictionary<K, V> {
    public:
        // Cria um dicionário vazio de dictRB
        dictionary<K, V>* create() override;

        // Devolve o valor da chave K key informada
        // com custo O(log n)
        V get(K key) override;

        // Retorna os pares chave-valor em ordem crescente
        // algoritmo em percuso in-ordem
        std::vector<std::pair<K, V>> iter() override;

        // Devolve o número de elementos armazenados no momento
        size_t length() override;
        
        // Atualiza o valor ligado a K Key com V newValue
        bool update(K key, V newValue) override;

        // Verifica a existência de uma chave K key informada
        // na estrutura
        bool contains(K key) override;

        // Insere um par chave-valor e chama por fixInsert()
        // para garantir o balanceio da estrutura
        void insert(K key, V newValue) override;

        // Remove o par associado a K key e executa o fixRemove
        // para garantir o balanceio da estrutura
        void remove(K key) override;

        // Destrói toda a estrutura que foi construida
        void clear() override;

        // Destrutor da classe
        ~dictRB() {
            clear();
        }

    private:
        NodeRB<K, V>* root = nullptr;
        size_t size = 0;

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