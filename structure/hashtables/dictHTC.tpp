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

template <typename K, typename V>
DictHTC<K, V>::DictHTC() {
    table = new Node<K, V>[32];
    M = 32;
}

template <typename K, typename V>
DictHTC<K, V>::~DictHTC() {

}

template <typename K, typename V>
Node<K, V>* DictHTC<K, V>::create() {
    table = new Node<K, V>[32];
    M = 32;
}

template <typename K, typename V>
uint64_t DictHTC<K, V>::hash_code(K key) {

}

template <typename K, typename V>
size_t DictHTC<K, V>::compress(uint64_t hashed_key) {

}

template <typename K, typename V>
V DictHTC<K, V>::get(K key) {

}
// T iter();
template <typename K, typename V>
size_t DictHTC<K, V>::length() {

}

template <typename K, typename V>
bool DictHTC<K, V>::update(K key, V newValue) {

}

template <typename K, typename V>
bool DictHTC<K, V>::contains(K key) {

}

template <typename K, typename V>
void DictHTC<K, V>::insert(K key, V newValue) {

}

template <typename K, typename V>
void DictHTC<K, V>::remove(K key) {

}

template <typename K, typename V>
void DictHTC<K, V>::clear() {

}


#endif