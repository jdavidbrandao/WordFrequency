/**
 * @file dictHTC.h
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Declaração do cabeçalhos dos métodos da tabela hash por encadeamento exterior
 * @date 2026.1
 *
 * @copyright Copyright (c) 2026
 */

#ifndef DICTHTC_H
#define DICTHTC_H

#include <iostream>
#include <functional>
#include <cmath>
#include <list>
#include <vector>

#include "../dictionary.h"
#include "fnv1a.h"

template <typename Key, typename Value>
class DictHTC : public dictionary<Key, Value> {
    private:
        std::vector<std::list<std::pair<Key, Value>>> m_table;
        size_t m_mtable_size;
        size_t m_total_elements;
        float m_max_load_factor;
        FNV1A Hasher;

        
        
        size_t hash_key(const Key& k);
        void rehash(size_t new_size);
        int find_next_prime(int num);

    public:
        DictHTC(float max_load_factor = 0.7);

        dictionary<Key, Value>* create();

        Value get(Key key);

        std::vector<std::pair<Key, Value>> iter();

        size_t length();
        size_t table_size();
        
        bool update(Key key, Value newValue);
        bool contains(Key key);

        void insert(Key key, Value newValue);
        void remove(Key key);
        void clear();

        ~DictHTC() = default;
};

#include "dictHTC.tpp"

#endif