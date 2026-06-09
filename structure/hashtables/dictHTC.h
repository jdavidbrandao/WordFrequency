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

struct SearchResultHTC {
    bool found;
    size_t m_table_pos;
    size_t list_pos;
};

template <typename Key, typename Value, typename Hasher = FNV1A>
class DictHTC : public dictionary<Key, Value> {
    private:
        std::vector<std::list<std::pair<Key, Value>>> m_table;
        size_t m_table_size;
        size_t m_table_length;
        float m_max_load_factor;
        Hasher hasher;

        // metricas
        int rehashes_counter;
        int collision_counter;
        
        size_t hash_code(const Key& k);
        
        bool rehash(size_t new_size);
        bool rehash_down(size_t newSize);

        int find_next_prime(int num);

        SearchResultHTC search_for(const Key& key);

    public:
        DictHTC(float max_load_factor = 0.7);

        DictHTC<Key, Value, Hasher>* create() override;

        Value& get(const Key& key) override;
        Value& operator[](const Key& key);

        // iterator
        class Iterator {
            private:
                DictHTC<Key, Value, Hasher> *dict;
                size_t bucket;


                typename std::list<std::pair<Key, Value>>::iterator current;

                void advance_to_valid_bucket();

            public:
                Iterator(DictHTC<Key, Value, Hasher> *d, size_t b);
        
                std::pair<Key, Value>& operator*();
                Iterator& operator++();
                bool operator==(const Iterator& other) const;
                bool operator!=(const Iterator& other) const;

        };

        Iterator begin();
        Iterator end();

        size_t length() override;
        size_t table_size();
        
        bool update(const Key& key, const Value& newValue) override;
        bool contains(const Key& key) override;

        void insert(const Key& key, const Value& newValue) override;

        void remove(const Key& key) override;
        void clear() override;

        int get_rehashes_counter();
        int get_collision_counter();

        ~DictHTC() = default;
};

#include "dictHTC.tpp"

#endif