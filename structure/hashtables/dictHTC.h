/**
 * @file dictHTC.h
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Declaração do cabeçalhos dos métodos da tabela hash por encadeamento exterior
 * @date 2026.1
 *
 * @copyright Copyright (c) 2026
 */

#ifndef DICTHTC_H
#define DICTHTC_H

#include <iostream>
#include <functional>
#include <cmath>
#include <list>
#include <vector>

#include "../dictionary.h"
#include "fnv1a.h"

struct SearchResultHTC {
    bool found;
    size_t m_table_pos;
    size_t list_pos;
};

template <typename Key, typename Value, typename Hasher = FNV1A>
class DictHTC : public dictionary<Key, Value> {
    private:
        std::vector<std::list<std::pair<Key, Value>>> m_table;
        size_t m_table_size;
        size_t m_table_length;
        float m_max_load_factor;
        Hasher hasher;

        // metricas
        int rehashes_counter; // Contador de rehash
        int collision_counter; // Contador de colisões
        
        // Obtém posição em que a chave deve estar ou ser inserida
        size_t hash_code(const Key& k);
        
        // Métodos de rehash, para aumentar e diminuir o tamanho da tabela
        bool rehash(size_t new_size);
        bool rehash_down(size_t newSize);

        // Encontra próximo numero primo
        int find_next_prime(int num);

        // Busca por posição para inserção
        SearchResultHTC search_for(const Key& key);

    public:
        // Construtor do dicionário
        DictHTC(float max_load_factor = 0.7);

        // Cria uma instância vazia do dicionário
        // no formato de acordo com a classe que solicitou
        DictHTC<Key, Value, Hasher>* create() override;

        // Devolve o V value que está associado à K key informada
        Value& get(const Key& key) override;
        Value& operator[](const Key& key);

        // iterator
        class Iterator {
            private:
                DictHTC<Key, Value, Hasher> *dict;
                size_t bucket;


                typename std::list<std::pair<Key, Value>>::iterator current;

                void advance_to_valid_bucket();

            public:
                Iterator(DictHTC<Key, Value, Hasher> *d, size_t b);
        
                std::pair<Key, Value>& operator*();
                Iterator& operator++();
                bool operator==(const Iterator& other) const;
                bool operator!=(const Iterator& other) const;

        };

        // Retorna iterador que aponta para o início da tabela
        Iterator begin();
        // Retorna iterador que aponta para o fim da tabela
        Iterator end();

        // Retorna a quantidade de elementos alocados no dicionário
        size_t length() override;
        size_t size();
        
        // Atualiza com V newValue o valor contido na chave K key
        // que foi inserida como argumento
        bool update(const Key& key, const Value& newValue) override;

        // Verifica a existência da chave K key
        bool contains(const Key& key) override;

        // Insere um par chave-valor no dicionário
        void insert(const Key& key, const Value& newValue) override;

        // Remove o par chave-valor a partir da K key informada
        void remove(const Key& key) override;

        // Faz a destruição do dicionário, 
        // removendo todos os elementos existentes
        void clear() override;

        // Métodos pra obter as métricas
        int get_rehashes_counter();
        int get_collision_counter();

        ~DictHTC() = default;
};

#include "dictHTC.tpp"

#endif