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

/** 
 * @brief Construtor que inicializa a instância do dicionário
**/
template <typename Key, typename Value, typename Hasher>
DictHTC<Key, Value, Hasher>::DictHTC(float max_load_factor) {
    if (max_load_factor <= 0) {
        throw std::runtime_error("max load factor cannot be equals or above 0.");
    }
    m_max_load_factor = max_load_factor;
    m_table_size = find_next_prime(12);
    m_table.resize(m_table_size);
    m_table_length = 0;

    rehashes_counter = 0;
    collision_counter = 0;
}

/** 
 * @brief Cria uma instância vazia do dicionário
 *        no formato de acordo com a classe que solicitou
 * 
 * @return novo dicionário
**/
template <typename Key, typename Value, typename Hasher>
DictHTC<Key, Value, Hasher>* DictHTC<Key, Value, Hasher>::create() {
    return new DictHTC();
}

/** 
 * @brief Realiza o rehash da tabela, aumenta o tamanho dela
 * 
 * @param newSize : tamanho novo
 * 
 * @return verdadeiro ou falso para o sucesso do rehash
**/
template <typename Key, typename Value, typename Hasher>
bool DictHTC<Key, Value, Hasher>::rehash(size_t new_size) {
    if (new_size < m_table_size) return false;
    
    new_size = find_next_prime(new_size);

    size_t old_size = m_table_size;
    m_table_size = new_size;
    std::vector<std::list<std::pair<Key, Value>>> new_table(new_size);
    
    for (auto &l : m_table) {
        for (auto &k : l) {
            size_t new_position = hash_code(k.first);
            new_table[new_position].push_back({k.first, k.second});
        }
    }

    m_table = new_table;
    rehashes_counter++;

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
bool DictHTC<Key, Value, Hasher>::rehash_down(size_t newSize) {
    if (newSize == 0) return false;
    
    std::vector<std::list<std::pair<Key, Value>>> new_table;
    m_table_size = find_next_prime(newSize);
    new_table.resize(m_table_size);

    m_table_length = 0;

    for (auto &l : m_table) {
        for (auto &k : l) {
            size_t new_position = hash_code(k.first);
            new_table[new_position].push_back({k.first, k.second});
        }
    }

    m_table = new_table;
    rehashes_counter++;

    return true;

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
size_t DictHTC<Key, Value, Hasher>::hash_code(const Key& k) {
    return hasher(k) % m_table_size;
}

/** 
 * @brief Busca local para inserção na tabela
 * 
 * @param key : chave que vamos inserir
 * 
 * @return retorna o resultado da busca (Se a chave foi encontrada e a posição)
**/
template <typename Key, typename Value, typename Hasher>
SearchResultHTC DictHTC<Key, Value, Hasher>::search_for(const Key& key) {
    size_t table_pos = hash_code(key);
    size_t list_pos = 0;

    for (auto &k : m_table[table_pos]) {
        if (k.first == key)
            return {true, table_pos, list_pos};
        list_pos++;
    }

    return {false, table_pos, list_pos};
}

/** 
 * @brief Retorna uma referência do valor associado a chave
 * 
 * @param key : chave que vamos buscar ou inserir
 * 
 * @return retorna referência do valor encontrado ou recém inserido
**/
template <typename Key, typename Value, typename Hasher>
Value& DictHTC<Key, Value, Hasher>::get(const Key& key) {
    float load_factor = (float) (m_table_length + 1) / m_table_size;

    SearchResultHTC result = search_for(key);

    if (!result.found) {
        if (load_factor > m_max_load_factor) {
            rehash(m_table_size * 2);
            result = search_for(key);
        } 

        if (!m_table[result.m_table_pos].empty()) {
            collision_counter++;
        }

        m_table[result.m_table_pos].push_back({key, 0});
        m_table_length++;
    }

    auto &bucket = m_table[result.m_table_pos];

    auto it = std::next(bucket.begin(), result.list_pos);

    return it->second;
    
}

/** 
 * @brief Sobrecarga do operador [ ], retorna uma referência do valor associado a chave
 * 
 * @param key : chave que vamos buscar ou inserir
 * 
 * @return retorna referência do valor encontrado ou recém inserido
**/
template <typename Key, typename Value, typename Hasher>
Value& DictHTC<Key, Value, Hasher>::operator[](const Key& key) {
    return get(key);
}

/** 
 * @brief Retorna a quantidade de elementos alocados no dicionário
 * 
 * @return retorna o número de elementos que o dicionário contém
**/
template <typename Key, typename Value, typename Hasher>
size_t DictHTC<Key, Value, Hasher>::length() {
    return m_table_length;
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
bool DictHTC<Key, Value, Hasher>::update(const Key& key, const Value& newValue) {
    SearchResultHTC result = search_for(key);

    if (result.found) {
        for (auto &k : m_table[result.m_table_pos]) {
            if (k.first == key) {
                k.second = newValue;
                return true;
            }
        }
    }

    return false;
}

/** 
 * @brief Verifica a existência da chave K key no dicionário
 * 
 * @param key : chave a ser verificada
 * 
 * @return verdadeiro ou falso
**/
template <typename Key, typename Value, typename Hasher>
bool DictHTC<Key, Value, Hasher>::contains(const Key& key) {
    SearchResultHTC result = search_for(key);

    return result.found;
}

/** 
 * @brief Insere um par chave-valor no dicionário
 * 
 * @param key : chave a ser inserida
 * @param newValue : novo valor a ser inserido
**/
template <typename Key, typename Value, typename Hasher>
void DictHTC<Key, Value, Hasher>::insert(const Key& key, const Value& newValue) {
    (*this)[key] = newValue; // Desrreferencia o objeto atual e então insere valor usando o operador colchetes
}

/** 
 * @brief Remove elemento do dicionário
 * 
 * @param key : Chave a ser removida
 * 
**/
template <typename Key, typename Value, typename Hasher>
void DictHTC<Key, Value, Hasher>::remove(const Key& key) {
    if (((float) m_table_length / m_table_size) < 0.2) {
        rehash_down(m_table_size / 2);
    }
    
    SearchResultHTC result = search_for(key);
    size_t pos = hash_code(key);

    if (result.found) {
        for (auto it = m_table[result.m_table_pos].begin(); it != m_table[result.m_table_pos].end(); ++it) {
            if (it->first == key) {
                m_table[result.m_table_pos].erase(it);
                m_table_length--;
                return;
            }
        }

    }
}

/** 
 * @brief Faz a destruição do dicionário, 
 *        removendo todos os elementos existentes
**/
template <typename Key, typename Value, typename Hasher>
void DictHTC<Key, Value, Hasher>::clear() {
    for (auto &k : m_table) {
        k.clear();
    }

    m_table_size = find_next_prime(12);
    m_table.resize(m_table_size);
    m_table_length = 0;
}

/** 
 * @brief método que busca o próximo número primo
 * 
 * @param num : valor por onde o método vai iniciar a busca pelo próximo primo 
 * @return proximo numero primo encontrado
**/
template <typename Key, typename Value, typename Hasher>
int DictHTC<Key, Value, Hasher>::find_next_prime(int num) {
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
 * @brief retorna o tamanho atual da tabela
 * 
 * @return tamanho da tabela
**/
template <typename Key, typename Value, typename Hasher>
size_t DictHTC<Key, Value, Hasher>::size() {
    return m_table_size;
}

/** 
 * @brief Função que retorna o contador de rehashes
 * 
 * @return contador de rehashes
 * 
**/
template <typename Key, typename Value, typename Hasher>
int DictHTC<Key, Value, Hasher>::get_rehashes_counter() {
    return this->rehashes_counter;
}

/** 
 * @brief Função que retorna o contador de colisões
 * 
 * @return contador de colisões
 * 
**/
template <typename Key, typename Value, typename Hasher>
int DictHTC<Key, Value, Hasher>::get_collision_counter() {
    return this->collision_counter;
}


// Implementação das funções do Iterador

/** 
 * @brief Avança para o próximo bucket válido na tabela
**/
template <typename Key, typename Value, typename Hasher>
void DictHTC<Key, Value, Hasher>::Iterator::advance_to_valid_bucket() {
    while (bucket < dict->m_table.size() && dict->m_table[bucket].empty()) {
        ++bucket;
    }

    if (bucket < dict->m_table.size()) {
        current = dict->m_table[bucket].begin();
    }
}

// Construtor do Iterador
template <typename Key, typename Value, typename Hasher>
DictHTC<Key, Value, Hasher>::Iterator::Iterator(DictHTC<Key, Value, Hasher> *d, size_t b) {
    dict = d;
    bucket = b;
    if (bucket < dict->m_table.size()) {
        advance_to_valid_bucket();
    }
}

/** 
 * @brief Sobrecarga do operador * para obter um ponteiro para o bucket atual
 * 
 * @return ponteiro para o bucket atual
**/
template <typename Key, typename Value, typename Hasher>
std::pair<Key, Value>& DictHTC<Key, Value, Hasher>::Iterator::operator*() {
    return *current;
}

/** 
 * @brief Sobrecarga do operador ++ para avançar para o próximo elemento
 * 
 * @return ponteiro para o iterador atual
 * 
**/
template <typename Key, typename Value, typename Hasher>
typename DictHTC<Key, Value, Hasher>::Iterator& DictHTC<Key, Value, Hasher>::Iterator::operator++() {
    ++current;
    if (current == dict->m_table[bucket].end()) {
        ++bucket;
        advance_to_valid_bucket();
    }

    return *this;
}

/** 
 * @brief Sobrecarga do operador ==, compara se dois iteradores são iguais
 * 
 * @param other outro iterador
 * @return resultado da comparação
 * 
**/
template <typename Key, typename Value, typename Hasher>
bool DictHTC<Key, Value, Hasher>::Iterator::operator==(const Iterator& other) const {
    if (bucket == dict->m_table.size() && other.bucket == dict->m_table.size()) return true;

    return bucket == other.bucket && current == other.current;
}

/** 
 * @brief Sobrecarga do operador !=, compara se dois iteradores são diferentes
 * 
 * @param other outro iterador
 * @return resultado da comparação
 * 
**/
template <typename Key, typename Value, typename Hasher>
bool DictHTC<Key, Value, Hasher>::Iterator::operator!=(const Iterator& other) const {
    return !(*this == other);
}

template <typename Key, typename Value, typename Hasher>
typename DictHTC<Key, Value, Hasher>::Iterator DictHTC<Key, Value, Hasher>::begin() {
    return Iterator(this, 0);
}

template <typename Key, typename Value, typename Hasher>
typename DictHTC<Key, Value, Hasher>::Iterator DictHTC<Key, Value, Hasher>::end() {
    return Iterator(this, m_table.size());
}

#endif