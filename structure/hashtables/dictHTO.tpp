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

/** 
 * @brief Construtor que inicializa a instância do dicionário
**/
template <typename Key, typename Value, typename Hasher>
DictHTO<Key, Value, Hasher>::DictHTO(float max_load_factor) {
    if (max_load_factor <= 0) {
        throw std::out_of_range("Max load factor cannot be less or equal to zero.");
    }

    this->m_max_load_factor = max_load_factor;
    this->m_table_size = find_next_prime(12);
    this->m_table.resize(m_table_size);
    this->m_table_length = 0;

    this->rehash_counter = 0;
    this->colisions_counter = 0;
}

/** 
 * @brief Cria uma instância vazia do dicionário
 *        no formato de acordo com a classe que solicitou
 * 
 * @return novo dicionário
**/
template <typename Key, typename Value, typename Hasher>
DictHTO<Key, Value, Hasher>* DictHTO<Key, Value, Hasher>::create() {
    return new DictHTO();
}

/** 
 * @brief Realiza o rehash da tabela, aumenta o tamanho dela
 * 
 * @param newSize : tamanho novo
 * 
 * @return verdadeiro ou falso para o sucesso do rehash
**/
template <typename Key, typename Value, typename Hasher>
bool DictHTO<Key, Value, Hasher>::rehash(size_t newSize) {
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

    this->rehash_counter++;
    
    return true;

}

/** 
 * @brief Realiza o rehash da tabela, diminui o tamanho dela
 * 
 * @param newSize : tamanho novo
 * 
 * @return verdadeiro ou falso para o sucesso do rehash
**/
template <typename Key, typename Value, typename Hasher>
bool DictHTO<Key, Value, Hasher>::rehash_down(size_t newSize) {
    if (newSize == 0) return false;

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

    this->rehash_counter++;
    
    return true;

}

/** 
 * @brief Calcula o load factor da tabela
 * 
 * @param table_length : número de elementos da tabela
 * 
 * @return o load factor da tabela
**/
template <typename Key, typename Value, typename Hasher>
float DictHTO<Key, Value, Hasher>::max_load_factor(size_t table_length) {
    return (float) table_length / m_table_size;
}

/** 
 * @brief Retorna uma posição na tabela
 * 
 * @param key : chave que queremos inserir
 * 
 * @return retorna a posição correspondente na tabela
**/
template <typename Key, typename Value, typename Hasher>
size_t DictHTO<Key, Value, Hasher>::hash1(const Key& key) {
    return hasher(key) % m_table_size;
}

/** 
 * @brief Retorna uma posição na tabela
 * 
 * @param key : chave que queremos inserir
 * 
 * @return retorna a posição correspondente na tabela
**/
template <typename Key, typename Value, typename Hasher>
size_t DictHTO<Key, Value, Hasher>::hash2(const Key& key) {
    return 1 + (hasher(key) % (m_table_size - 1));
}

/** 
 * @brief Retorna a posição na tabela para inserir a chave
 * 
 * @param key : chave que queremos inserir
 * @param i : número da tentativa
 * 
 * @return retorna a posição correspondente em que a chave deve ser inserida
**/
template <typename Key, typename Value, typename Hasher>
size_t DictHTO<Key, Value, Hasher>::hash_code(const Key& key, size_t i) {
    return (hash1(key) + i * hash2(key)) % m_table_size;
}

/** 
 * @brief Busca local para inserção na tabela
 * 
 * @param key : chave que vamos inserir
 * 
 * @return retorna o resultado da busca (Se a chave foi encontrada e a posição)
**/
template <typename Key, typename Value, typename Hasher>
SearchResult DictHTO<Key, Value, Hasher>::search_for(const Key& key) {
    int first_deleted = -1;

    for (size_t i = 0; i < m_table_size; i++) {
        size_t pos = hash_code(key, i);

        if (m_table[pos].status == Status::ACTIVE) {
            colisions_counter++;
            if (m_table[pos].key == key) {
                return {true, pos};
            }
        }
        else if (m_table[pos].status == Status::DELETED) {
            if (first_deleted == -1)
                first_deleted = pos;
        }
        else { 
            // EMPTY
            if (first_deleted != -1)
                return {false, (size_t)first_deleted};

            return {false, pos};
        }
    }

    if (first_deleted != -1)
        return {false, (size_t)first_deleted};

    throw std::overflow_error("hash table is full!");
}

/** 
 * @brief Retorna uma referência do valor associado a chave
 * 
 * @param key : chave que vamos buscar ou inserir
 * 
 * @return retorna referência do valor encontrado ou recém inserido
**/
template <typename Key, typename Value, typename Hasher>
Value& DictHTO<Key, Value, Hasher>::get(const Key& key) {
    float load_factor = (float) (m_table_length + 1) / m_table_size;

    SearchResult result = search_for(key);

    if (!result.found) {
        if (load_factor > m_max_load_factor) {
            rehash(m_table_size * 2);
            result = search_for(key);
        }

        m_table[result.pos].key = key;
        m_table[result.pos].value = Value();
        m_table[result.pos].status = Status::ACTIVE;
        m_table_length++;
    }

    return m_table[result.pos].value;
    
}

/** 
 * @brief Sobrecarga do operador [ ], retorna uma referência do valor associado a chave
 * 
 * @param key : chave que vamos buscar ou inserir
 * 
 * @return retorna referência do valor encontrado ou recém inserido
**/
template <typename Key, typename Value, typename Hasher>
Value& DictHTO<Key, Value, Hasher>::operator[](const Key& key) {
    return get(key);
}

/** 
 * @brief Retorna a quantidade de elementos alocados no dicionário
 * 
 * @return retorna o número de elementos que o dicionário contém
**/
template <typename Key, typename Value, typename Hasher>
size_t DictHTO<Key, Value, Hasher>::length() {
    return this->m_table_length;
}

/** 
 * @brief retorna o tamanho atual da tabela
 * 
 * @return tamanho da tabela
**/
template <typename Key, typename Value, typename Hasher>
size_t DictHTO<Key, Value, Hasher>::size() {
    return m_table_size;
}

/** 
 * @brief Atualiza com V newValue o valor contido na chave K key
 *        que foi inserida como argumento
 * 
 * @param key : chave a ser atualizada
 * @param newValue : valor novo da chave
 * 
 * @return verdadeiro ou falso
**/
template <typename Key, typename Value, typename Hasher>
bool DictHTO<Key, Value, Hasher>::update(const Key& key, const Value& newValue) {
    SearchResult search = search_for(key);
    if (!search.found) return false;

    m_table[search.pos].value = newValue;
    return true;
}

/** 
 * @brief Verifica a existência da chave K key no dicionário
 * 
 * @param key : chave a ser verificada
 * 
 * @return verdadeiro ou falso
**/
template <typename Key, typename Value, typename Hasher>
bool DictHTO<Key, Value, Hasher>::contains(const Key& key) {
    SearchResult search = search_for(key);
    if (!search.found) return false;
    return true;
}

/** 
 * @brief Insere um par chave-valor no dicionário
 * 
 * @param key : chave a ser inserida
 * @param newValue : novo valor a ser inserido
**/
template <typename Key, typename Value, typename Hasher>
void DictHTO<Key, Value, Hasher>::insert(const Key& key, const Value& newValue) {
    float load_factor = max_load_factor(m_table_length + 1);

    if (load_factor > m_max_load_factor) {
        bool r = rehash(m_table_size * 2);
        if (!r) throw std::out_of_range("HTO -> Hash Table is full.");
    }

    SearchResult search = search_for(key);
    if (search.found) {
        return;
    }

    m_table[search.pos].key = key;
    m_table[search.pos].value = newValue;
    m_table[search.pos].status = Status::ACTIVE;

    m_table_length++;
}

/** 
 * @brief Remove elemento do dicionário
 * 
 * @param key : Chave a ser removida
 * 
**/
template <typename Key, typename Value, typename Hasher>
void DictHTO<Key, Value, Hasher>::remove(const Key& key) {
    if (((float) m_table_length / m_table_size) < 0.2) {
        rehash_down(m_table_size / 2);
    }

    SearchResult search = search_for(key);
    if (search.found) {
        m_table[search.pos].status = Status::DELETED;

        m_table_length--;
    }
}

/** 
 * @brief Faz a destruição do dicionário, 
 *        removendo todos os elementos existentes
**/
template <typename Key, typename Value, typename Hasher>
void DictHTO<Key, Value, Hasher>::clear() {
    m_table.clear();

    m_table_size = find_next_prime(12);
    m_table.resize(m_table_size);
    
    m_table_length = 0;
}

template <typename Key, typename Value>
bool Bucket<Key, Value>::operator<(const Bucket<Key, Value> &other) const {
    return key < other.key;
}

/** 
 * @brief método que busca o próximo número primo
 * 
 * @param num : valor por onde o método vai iniciar a busca pelo próximo primo 
 * @return proximo numero primo encontrado
**/
template <typename Key, typename Value, typename Hasher>
int DictHTO<Key, Value, Hasher>::find_next_prime(int num) {
    int aux = num + 1;
    
    while (true) {
        int aux_sqrt = std::sqrt(aux);

        bool is_prime = true;

        for (int i = 2; i <= aux_sqrt; i++) {
            if (aux % i == 0) {
                is_prime = false;
                break;
            }
        }

        if (is_prime) return aux;

        aux++;
    }
}

/** 
 * @brief método para obter o início da tabela
 * 
 * @return iterador que aponta para o primeiro elemento da tabela
**/
template <typename Key, typename Value, typename Hasher>
typename DictHTO<Key, Value, Hasher>::Iterator DictHTO<Key, Value, Hasher>::begin() {
    Bucket<Key, Value> *ptr = m_table.data();
    Bucket<Key, Value> *ptr_end = m_table.data() + m_table.size();

    while (ptr != ptr_end && ptr->status != Status::ACTIVE) {
        ++ptr;
    }

    return Iterator(ptr, ptr_end);
}

/** 
 * @brief método para o fim da tabela
 * 
 * @return iterador que aponta para o último elemento da tabela
**/
template <typename Key, typename Value, typename Hasher>
typename DictHTO<Key, Value, Hasher>::Iterator DictHTO<Key, Value, Hasher>::end() {
    return Iterator(m_table.data() + m_table.size(), m_table.data() + m_table.size());
}

/** 
 * @brief Sobrecarga do operador * para obter um ponteiro para o bucket atual
 * 
 * @return ponteiro para o bucket atual
**/
template <typename Key, typename Value, typename Hasher>
Bucket<Key, Value>& DictHTO<Key, Value, Hasher>::Iterator::operator*() {
    return *ptr;
}

/** 
 * @brief Sobrecarga do operador ++ para avançar para o próximo elemento
 * 
 * @return ponteiro para o iterador atual
 * 
**/
template <typename Key, typename Value, typename Hasher>
typename DictHTO<Key, Value, Hasher>::Iterator& DictHTO<Key, Value, Hasher>::Iterator::operator++() {
    ++ptr;
    while (ptr != ptr_end && ptr->status != Status::ACTIVE) {
        ++ptr;
    }
    return *this;
}

/** 
 * @brief Sobrecarga do operador !=, compara se dois iteradores são diferentes
 * 
 * @param other outro iterador
 * @return resultado da comparação
 * 
**/
template <typename Key, typename Value, typename Hasher>
bool DictHTO<Key, Value, Hasher>::Iterator::operator!=(const Iterator& other) const {
    return ptr != other.ptr;
}

/** 
 * @brief Sobrecarga do operador ==, compara se dois iteradores são iguais
 * 
 * @param other outro iterador
 * @return resultado da comparação
 * 
**/
template <typename Key, typename Value, typename Hasher>
bool DictHTO<Key, Value, Hasher>::Iterator::operator==(const Iterator& other) const {
    return ptr == other.ptr;
}

/** 
 * @brief Função que retorna o contador de rehashes
 * 
 * @return contador de rehashes
 * 
**/
template <typename Key, typename Value, typename Hasher>
int DictHTO<Key, Value, Hasher>::get_rehashing_counter() {
    return this->rehash_counter;
}

/** 
 * @brief Função que retorna o contador de colisões
 * 
 * @return contador de colisões
 * 
**/
template <typename Key, typename Value, typename Hasher>
int DictHTO<Key, Value, Hasher>::get_collision_counter() {
    return this->colisions_counter;
}


#endif
