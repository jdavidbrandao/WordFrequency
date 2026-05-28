/**
 * @file dictHTC.h
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Declaração do cabeçalhos dos métodos da tabela hash por encadeamento exterior
 * @date 2026.1
 *
 * @copyright Copyright (c) 2026
 */

#include <iostream>
#include <functional>
#include <cmath>

#include "../dictionary.h"
#include "fnv1a.h"

template <typename Key, typename Value>
class DictHTC: public dictionary{
    private:
        std::list<std::pair<Key, Value>> table;
        size_t m_mtable_size;
        size_t m_total_elements;
        float m_max_load_factor;
        FNV1A Hasher;

        
        
        size_t compress(Key& k);
        uint64_t Hasher(Key& k);
        int find_next_prime(int num);

    public:
        DictHTC(float max_load_factor = 0.7);

        dictionary<Key, Value>* create() override;

        Value get(Key key) override;

        std::vector<std::pair<Key, Value>> iter() override;

        size_t length() override;
        
        bool update(Key key, Value newValue) override;
        bool contains(Key key) override;

        void insert(Key key, Value newValue) override;
        void remove(Key key) override;
        void clear();

        ~DictHTC();
};