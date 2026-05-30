/**
 * @file dictHTC.tpp
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Declaração do cabeçalhos dos métodos da tabela hash por encadeamento exterior
 * @date 2026.1
 *
 * @copyright Copyright (c) 2026
 */

#ifndef DICTHTC_TPP
#define DICTHTC_TPP

#include "dictHTC.h"

template <typename Key, typename Value>
DictHTC<Key, Value>::DictHTC(float max_load_factor) {
    if (max_load_factor <= 0) {
        throw std::runtime_error("max load factor cannot be equals or above 0.");
    }
    m_max_load_factor = max_load_factor;
    m_mtable_size = find_next_prime(12);
    m_table.resize(m_mtable_size);
    m_total_elements = 0;
}

template <typename Key, typename Value>
dictionary<Key, Value>* DictHTC<Key, Value>::create() {
    return new DictHTC();
}

template <typename Key, typename Value>
void DictHTC<Key, Value>::rehash(size_t new_size) {
    if (new_size < m_mtable_size) throw std::out_of_range("Invalid new size.");
    
    new_size = find_next_prime(new_size);

    size_t old_size = m_mtable_size;
    m_mtable_size = new_size;
    std::vector<std::list<std::pair<Key, Value>>> new_table(new_size);
    
    for (auto &l : m_table) {
        for (auto &k : l) {
            size_t new_position = hash_key(k.first);
            new_table[new_position].push_back({k.first, k.second});
        }
    }

    m_table = new_table;
}

template <typename Key, typename Value>
size_t DictHTC<Key, Value>::hash_key(const Key& k) {
    return Hasher(k) % m_mtable_size;
}

template <typename Key, typename Value>
Value DictHTC<Key, Value>::get(Key key) {
    size_t pos = hash_key(key);

    for (auto &k : m_table[pos]) {
        if (k.first == key) {
            return k.second;
        }
    }

    throw std::out_of_range("Key not found.");
}

template <typename Key, typename Value>
size_t DictHTC<Key, Value>::length() {
    return m_total_elements;
}

template <typename Key, typename Value>
bool DictHTC<Key, Value>::update(Key key, Value newValue) {
    size_t pos = hash_key(key);
    for (auto &k : m_table[pos]) {
        if (k.first == key) {
            k.second = newValue;
            return true;
        }
    }
    return false;
}

template <typename Key, typename Value>
bool DictHTC<Key, Value>::contains(Key key) {
    for (size_t i = 0; i < m_mtable_size; i++) {
        for (auto &k : m_table[i]) {
            if (k.first == key) return true;
        }
    }
    return false;
}

template <typename Key, typename Value>
void DictHTC<Key, Value>::insert(Key key, Value newValue) {
    if (!update(key, newValue)) {
        if (((float) m_total_elements / m_mtable_size) > m_max_load_factor) {
            rehash(m_mtable_size * 2);
        }

        size_t pos = hash_key(key);
        m_table[pos].push_back({key, newValue});
        m_total_elements++;

    }
}

template <typename Key, typename Value>
void DictHTC<Key, Value>::remove(Key key) {
    size_t pos = hash_key(key);

    for (auto it = m_table[pos].begin(); it != m_table[pos].end(); ++it) {
        if (it->first == key) {
            m_table[pos].erase(it);
            m_total_elements--;
            return;
        }
    }
}

template <typename Key, typename Value>
void DictHTC<Key, Value>::clear() {
    for (auto &k : m_table) {
        k.clear();
    }
    m_total_elements = 0;
}

template <typename Key, typename Value>
std::vector<std::pair<Key, Value>> DictHTC<Key, Value>::iter() {

}

template <typename Key, typename Value>
int DictHTC<Key, Value>::find_next_prime(int num) {
    int aux = num + 1;

    while (true) {
        bool is_prime = true;

        for (int i = 2; i <= std::sqrt(aux); i++) {
            if (aux % i == 0) {
                is_prime = false;
                break;
            }
        }

        if (is_prime) return aux;

        aux++;
    }
}

template <typename Key, typename Value>
size_t DictHTC<Key, Value>::table_size() {
    return m_mtable_size;
}

#endif