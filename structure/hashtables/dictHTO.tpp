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
DictHTO<Key, Value>::DictHTO(float max_load_factor = 0.4) {
    if (max_load_factor <= 0) {
        throw std::out_of_range("Max load factor cannot be less or equal to zero.");
    }

    this->m_max_load_factor = max_load_factor;
    this->m_table_size = find_next_prime(12);
    this->m_table.resize(m_table_size);
    this->m_table_length = 0;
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

    size_t oldSize = m_table_size;
    
    std::vector<Bucket<Key, Value>> newTable;
    m_table_size = find_next_prime(newSize);

    for (size_t i = 0; i < oldSize; i++) {
        size_t new_position = hash_code(m_table[i].key);
        newTable[new_position] = new Bucket(Status::ACTIVE, m_table[i].key, m_table[i].value);
    }

    m_table.clear();
    m_table = newTable;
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
    do {
        size_t pos = hash_code(key, i);
        if (m_table[pos].status == Status::ACTIVE && m_table[pos].key == key)
            return pos;
        i++;
    } while(m_table[i].status != Status::EMPTY && i < m_table_size);

    return -1;
}

// Devolve o V value que está associado à K key informada
template <typename Key, typename Value>
Value& DictHTO<Key, Value>::get(Key key) {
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

// Atualiza com V newValue o valor contido na chave K key
// que foi inserida como argumento
template <typename Key, typename Value>
bool DictHTO<Key, Value>::update(Key key, Value newValue) {
    int pos = search_for(key);
    if (pos != -1) {
        m_table[pos].value = newValue;
        return true;
    }
    return false;
}

// Verifica a existência da chave K key
template <typename Key, typename Value>
bool DictHTO<Key, Value>::contains(Key key) {
    int pos = search_for(key);
    if (pos == -1) return false;
    return true;
}

// Insere um par chave-valor no dicionário
template <typename Key, typename Value>
void DictHTO<Key, Value>::insert(Key key, Value newValue) {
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
void DictHTO<Key, Value>::remove(Key key) {
    int pos = search_for(key);
    if (pos != -1) {
        m_table[pos] = Status::DELETED;

        m_table_length--;
    }
}

// Faz a destruição do dicionário, 
// removendo todos os elementos existentes
template <typename Key, typename Value>
void DictHTO<Key, Value>::clear() {
    for (Bucket& b : m_table) {
        delete(b);
    }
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

#endif
