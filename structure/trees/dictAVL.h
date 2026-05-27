/**
 * @file dictAVL.h
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Definição dos cabeçalhos dos métodos a implementar
 * @date 2026.1
 *
 * @copyright Copyright (c) 2026
 */

#ifndef DICTAVL_H
#define DICTAVL_H
#include <vector>
#include <utility>


#include "dictionary.h"


// Criação do nó base da arvóre AVL
// formatado para ser elemento de um dicionário chave-valor
template <typename K, typename V>
struct NodeAVL {
    K key;
    V value;
    int height;
    NodeAVL* left;
    NodeAVL* right;

    NodeAVL(K k, V v) : key(k), value(v), height(0), left(nullptr), right(nullptr) {}
};

// Dicionário chave-valor construído com base em uma árvore AVL
// o balanceamento é feito após cada inserção ou remoção
// com todas os métodos básicos da AVL iterativos e com complexidade O(log n)
template <typename K, typename V>
class dictAVL: public dictionary<K, V> {
    public:
        // Cria uma versão vazia de dictAVL
        dictionary<K, V>* create() override;
        
        // Devolve o valor ligado à chave informada
        V get(K key) override;

        // Retorna todos os pares chave-valor em ordem crescente
        // operação realizada in-ordem
        std::vector<std::pair<K,V>> iter() override;

        // Devolve o número de elementos presentes na árvore
        size_t length() override;
        
        // Atualiza o valor ligado a K key com V new value
        bool update(K key, V newValue) override;

        // Verifica a existência de K key na árvore
        bool contains(K key) override;

        // Insere um par chave-valor na estrutura e verifica
        // o fator de balanceamento
        void insert(K key, V newValue) override;

        // Remove um par chave-valor na estrutura e verifica
        // o fator de balanceamento
        void remove(K key) override;

        // Destrói toda a estrutura
        void clear() override;

        // Destrutor da classe
        ~dictAVL() {
            clear();
        }

    private:
        NodeAVL<K, V>* root = nullptr;
        size_t size = 0;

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