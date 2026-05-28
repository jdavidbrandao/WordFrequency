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
    m_mtable_size = find_next_prime(12);
    m_total_elements = 0;
    m_max_load_factor = max_load_factor;
}

template <typename Key, typename Value>
DictHTC<Key, Value>::~DictHTC() {

}

template <typename Key, typename Value>
dictionary<Key, Value>* DictHTC<Key, Value>::create() {
    return new DictHTC();
}

template <typename Key, typename Value>
size_t DictHTC<Key, Value>::compress(Key& k) {
    return m_Hasher(k) % m_mtable_size;
}

template <typename Key, typename Value>
Value DictHTC<Key, Value>::get(Key key) {

}

template <typename Key, typename Value>
size_t DictHTC<Key, Value>::length() {
    return m_mtable_size;
}

template <typename Key, typename Value>
bool DictHTC<Key, Value>::update(Key key, Value newValue) {

}

template <typename Key, typename Value>
bool DictHTC<Key, Value>::contains(Key key) {

}

template <typename Key, typename Value>
void DictHTC<Key, Value>::insert(Key key, Value newValue) {

}

template <typename Key, typename Value>
void DictHTC<Key, Value>::remove(Key key) {

}

template <typename Key, typename Value>
void DictHTC<Key, Value>::clear() {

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


#endif