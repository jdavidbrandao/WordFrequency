/**
 * @file dictHTC.h
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Declaração do cabeçalhos dos métodos da tabela hash por encadeamento exterior
 * @date 2026.1
 *
 * @copyright Copyright (c) 2026
 */

#include "../dictionary.h"
#include <iostream>

template  <typename K, typename V>
struct Node {
    K key;
    V value;
    Node<K, V> *next;
};


template <typename K, typename V>
class DictHTC: public dictionary{
    public:
        DictHTC();
        Node<K, V>* create();
        V get(K key);
        // T iter();

        size_t length();
        
        bool update(K key, V newValue);
        bool contains(K key);

        void insert(K key, V newValue);
        void remove(K key);
        void clear();

        ~DictHTC();
    private:
        Node<K, V>* table;
        size_t M;

        uint64_t hash_code(K key);
        size_t compress(uint64_t hashed_key);
};