/**
 * @file dictionary.h
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Definição da Tabela Hash com tratamento de colisão por Endereçamento Aberto
 * @date 2026.1
 *
 * @copyright Copyright (c) 2026
 */

#ifndef DICTIONARY_H
#define DICTIONARY_H
#include <vector>
#include <utility>
#include <algorithm>
#include <stdexcept>
#include <iostream>
#include <cmath>

#include "../dictionary.h"
#include "fnv1a.h"

enum Status {
    EMPTY,
    ACTIVE,
    DELETED
};

template <typename Key, typename Value>
struct Bucket {
    Status status;
    Key key;
    Value value;

    Bucket(newstatus = Status::EMPTY, newkey, newvalue) : status(newstatus), key(newkey), value(newvalue) {};
};


template <typename Key, typename Value>
class DictHTO : public dictionary <Key, Value> {
    private:
        std::vector<Bucket<Key, Value>> m_table;
        
        float m_max_load_factor;
        size_t m_table_size;
        size_t m_table_length;

        FNV1A Hasher;


        int find_next_prime(int num);
        size_t hash_code(Key key, size_t i);
        int search_for(Key key);
        float max_load_factor(size_t table_length);
        bool rehash(size_t newSize);

    public:
        DictHTO(float max_load_factor);

        // Cria uma instância vazia do dicionário
        // no formato de acordo com a classe que solicitou
        DictHTO<Key, Value>* create();
        
        // Devolve o V value que está associado à K key informada
        Value& get(Key key);
        Value& operator[](Key key);

        // Retorna a quantidade de elementos alocados no dicionário
        size_t length();
        
        // Atualiza com V newValue o valor contido na chave K key
        // que foi inserida como argumento
        bool update(Key key, Value newValue);

        // Verifica a existência da chave K key
        bool contains(Key key);

        // Insere um par chave-valor no dicionário
        void insert(Key key, Value newValue);

        // Remove o par chave-valor a partir da K key informada
        void remove(Key key);

        // Faz a destruição do dicionário, 
        // removendo todos os elementos existentes
        void clear();

};
#endif