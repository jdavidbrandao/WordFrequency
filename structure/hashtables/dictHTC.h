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

template <typename Key, typename Value, typename Hasher = FNV1A>
class DictHTC : public dictionary<Key, Value> {
    private:
        std::vector<std::list<std::pair<Key, Value>>> m_table;
        size_t m_mtable_size;
        size_t m_total_elements;
        float m_max_load_factor;
        Hasher hasher;

        
        
        size_t hash_key(const Key& k);
        void rehash(size_t new_size);
        int find_next_prime(int num);

    public:
        DictHTC(float max_load_factor = 0.7);

        DictHTC<Key, Value, Hasher>* create() override;

        Value& get(const Key& key) override;
        Value& operator[](Key key);

        // iterator
        class Iterator {
            private:
                DictHTC *dict;
                size_t bucket;


                typename std::list<std::pair<Key, Value>>::iterator current;

                void advance_to_valid_bucket();

            public:
                Iterator(DictHTC *d, size_t b);
        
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
        void insert_word(const Key& key);

        void remove(const Key& key) override;
        void clear() override;

        ~DictHTC() = default;
};

#include "dictHTC.tpp"

#endif