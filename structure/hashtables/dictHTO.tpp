/**
 * @file dictHTO.cpp
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Declaração do cabeçalhos dos métodos da tabela hash por endereçamento aberto
 * @date 2026.1
 *
 * @copyright Copyright (c) 2026
 */
#ifndef DICTHTO_TPP
#define DICTHTO_TPP

#include "dictHTO.h"

template <typename Key, typename Value>
DictHTO<Key, Value>::DictHTO(float max_load_factor) {
    if (max_load_factor <= 0) {
        throw std::out_of_range("Max load factor cannot be less or equal to zero.");
    }

    this->m_max_load_factor = max_load_factor;
    this->m_table_size = find_next_prime(12);
    this->m_table.resize(m_table_size);
    this->m_table_length = 0;
    this->rehash_counter = 0;
    this->max_table_size = m_table_size;
}

// Cria uma instância vazia do dicionário
// no formato de acordo com a classe que solicitou
template <typename Key, typename Value>
DictHTO<Key, Value>* DictHTO<Key, Value>::create() {
    return new DictHTO();
}

template <typename Key, typename Value>
bool DictHTO<Key, Value>::rehash(size_t newSize) {
    if (newSize <= m_table_size) return false;

    std::vector<Bucket<Key, Value>> old_table = m_table;
    size_t oldSize = m_table_size;
    
    std::vector<Bucket<Key, Value>> newTable;
    m_table_size = find_next_prime(newSize);
    newTable.resize(m_table_size);

    m_table = newTable;
    m_table_length = 0;

    for (size_t i = 0; i < oldSize; i++) {
        if (old_table[i].status == Status::ACTIVE)
            insert(old_table[i].key, old_table[i].value);
    }

    this->max_table_size = m_table_size;
    this->rehash_counter++;
    
    return true;

}

template <typename Key, typename Value>
float DictHTO<Key, Value>::max_load_factor(size_t table_length) {
    return table_length / m_table_size;
}

template <typename Key, typename Value>
size_t DictHTO<Key, Value>::hash_code(Key key, size_t i) {
    return (Hasher(key) + i) % m_table_size;
}

template <typename Key, typename Value>
int DictHTO<Key, Value>::search_for(Key key) {
    size_t i = 0;
    while (i < m_table_size) {
        size_t pos = hash_code(key, i);

        if (m_table[pos].status == Status::EMPTY) {
            return -1;
        }

        if (m_table[pos].status == Status::ACTIVE && m_table[pos].key == key)
            return pos;

        i++;
    }

    return -1;
}

// Devolve o V value que está associado à K key informada
template <typename Key, typename Value>
Value& DictHTO<Key, Value>::get(const Key& key) {
    int pos = search_for(key);
    if (pos != -1) {
        return m_table[pos].value;
    }
    throw std::out_of_range("Key not found.");
}

template <typename Key, typename Value>
Value& DictHTO<Key, Value>::operator[](Key key) {
    return get(key);
}

// Retorna a quantidade de elementos alocados no dicionário
template <typename Key, typename Value>
size_t DictHTO<Key, Value>::length() {
    return this->m_table_length;
}

template <typename Key, typename Value>
size_t DictHTO<Key, Value>::size() {
    return m_table_size;
}

// Atualiza com V newValue o valor contido na chave K key
// que foi inserida como argumento
template <typename Key, typename Value>
bool DictHTO<Key, Value>::update(const Key& key, const Value& newValue) {
    int pos = search_for(key);
    if (pos != -1) {
        m_table[pos].value = newValue;
        return true;
    }
    return false;
}

// Verifica a existência da chave K key
template <typename Key, typename Value>
bool DictHTO<Key, Value>::contains(const Key& key) {
    int pos = search_for(key);
    if (pos == -1) return false;
    return true;
}

// Insere um par chave-valor no dicionário
template <typename Key, typename Value>
void DictHTO<Key, Value>::insert(const Key& key, const Value& newValue) {
    float load_factor = max_load_factor(m_table_length + 1);
    if (load_factor > m_max_load_factor) {
        bool r = rehash(m_table_size * 2);
        if (!r) throw std::out_of_range("HTO -> Hash Table is full.");
    }

    int exists = search_for(key); // Estamos usando essa variável apenas para verificar se a chave existe na tabela
    if (exists != -1) {
        return;
    } else {
        size_t i = 0;
        do {
            size_t pos = hash_code(key, i);
            if (m_table[pos].status != Status::ACTIVE) {
                m_table[pos].key = key;
                m_table[pos].value = newValue;
                m_table[pos].status = Status::ACTIVE;

                m_table_length++;
                return;
            }
            i++;
        } while (i < m_table_size);
    }
}

// Remove o par chave-valor a partir da K key informada
template <typename Key, typename Value>
void DictHTO<Key, Value>::remove(const Key& key) {
    int pos = search_for(key);
    if (pos != -1) {
        m_table[pos].status = Status::DELETED;

        m_table_length--;
    }
}

// Faz a destruição do dicionário, 
// removendo todos os elementos existentes
template <typename Key, typename Value>
void DictHTO<Key, Value>::clear() {
    return;
}

template <typename Key, typename Value>
int DictHTO<Key, Value>::find_next_prime(int num) {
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
typename DictHTO<Key, Value>::Iterator DictHTO<Key, Value>::begin() {
    Bucket<Key, Value> *ptr = m_table.data();
    Bucket<Key, Value> *ptr_end = m_table.data() + m_table.size();

    while (ptr != ptr_end && ptr->status != Status::ACTIVE) {
        ++ptr;
    }

    return Iterator(ptr, ptr_end);
}

template <typename Key, typename Value>
typename DictHTO<Key, Value>::Iterator DictHTO<Key, Value>::end() {
    return Iterator(m_table.data() + m_table.size(), m_table.data() + m_table.size());
}

template <typename Key, typename Value>
Bucket<Key, Value>& DictHTO<Key, Value>::Iterator::operator*() {
    return *ptr;
}

template <typename Key, typename Value>
typename DictHTO<Key, Value>::Iterator& DictHTO<Key, Value>::Iterator::operator++() {
    ++ptr;
    while (ptr != ptr_end && ptr->status != Status::ACTIVE) {
        ++ptr;
    }
    return *this;
}

template <typename Key, typename Value>
bool DictHTO<Key, Value>::Iterator::operator!=(const Iterator& other) const {
    return ptr != other.ptr;
}

template <typename Key, typename Value>
bool DictHTO<Key, Value>::Iterator::operator==(const Iterator& other) const {
    return ptr == other.ptr;
}

template <typename Key, typename Value>
int DictHTO<Key, Value>::get_rehashing_counter() {
    return this->rehash_counter;
}

template <typename Key, typename Value>
int DictHTO<Key, Value>::get_max_table_size() {
    return this->max_table_size;
}


#endif
