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
Value& DictHTC<Key, Value>::get(const Key& key) {
    size_t pos = hash_key(key);

    for (auto &k : m_table[pos]) {
        if (k.first == key) {
            return k.second;
        }
    }

    throw std::out_of_range("Key not found.");
}

template <typename Key, typename Value>
Value& DictHTC<Key, Value>::operator[](Key key) {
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
bool DictHTC<Key, Value>::update(const Key& key, const Value& newValue) {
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
bool DictHTC<Key, Value>::contains(const Key& key) {
    for (size_t i = 0; i < m_mtable_size; i++) {
        for (auto &k : m_table[i]) {
            if (k.first == key) return true;
        }
    }
    return false;
}

template <typename Key, typename Value>
void DictHTC<Key, Value>::insert(const Key& key, const Value& newValue) {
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
void DictHTC<Key, Value>::insert_word(const Key& key) {
    if (contains(key)) {
        get(key) += 1;
        return;
    }
    insert(key, 1);
}

template <typename Key, typename Value>
void DictHTC<Key, Value>::remove(const Key& key) {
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


// Implementação das funções do Iterador

template <typename Key, typename Value>
void DictHTC<Key, Value>::Iterator::advance_to_valid_bucket() {
    while (bucket < dict->m_table.size() && dict->m_table[bucket].empty()) {
        ++bucket;
    }

    if (bucket < dict->m_table.size()) {
        current = dict->m_table[bucket].begin();
    }
}

template <typename Key, typename Value>
DictHTC<Key, Value>::Iterator::Iterator(DictHTC *d, size_t b) {
    dict = d;
    bucket = b;
    if (bucket < dict->m_table.size()) {
        advance_to_valid_bucket();
    }
}


template <typename Key, typename Value>
std::pair<Key, Value>& DictHTC<Key, Value>::Iterator::operator*() {
    return *current;
}

template <typename Key, typename Value>
typename DictHTC<Key, Value>::Iterator& DictHTC<Key, Value>::Iterator::operator++() {
    ++current;
    if (current == dict->m_table[bucket].end()) {
        ++bucket;
        advance_to_valid_bucket();
    }

    return *this;
}

template <typename Key, typename Value>
bool DictHTC<Key, Value>::Iterator::operator==(const Iterator& other) const {
    if (bucket == dict->m_table.size() && other.bucket == dict->m_table.size()) return true;

    return bucket == other.bucket && current == other.current;
}

template <typename Key, typename Value>
bool DictHTC<Key, Value>::Iterator::operator!=(const Iterator& other) const {
    return !(*this == other);
}

template <typename Key, typename Value>
typename DictHTC<Key, Value>::Iterator DictHTC<Key, Value>::begin() {
    return Iterator(this, 0);
}

template <typename Key, typename Value>
typename DictHTC<Key, Value>::Iterator DictHTC<Key, Value>::end() {
    return Iterator(this, m_table.size());
}

#endif