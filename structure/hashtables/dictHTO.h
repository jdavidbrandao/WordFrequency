/**
 * @file dictionary.h
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Definição da Tabela Hash com tratamento de colisão por Endereçamento Aberto
 * @date 2026.1
 *
 * @copyright Copyright (c) 2026
 */

#ifndef DICTHTO_H
#define DICTHTO_H
#include <vector>
#include <utility>
#include <algorithm>
#include <stdexcept>
#include <iostream>
#include <cmath>

#include "../dictionary.h"
#include "fnv1a.h"

// enum que representa o Status do Bucket
enum Status {
    EMPTY,
    ACTIVE,
    DELETED
};

// Bucket onde os valores serão armazenados
template <typename Key, typename Value>
struct Bucket {
    Status status;
    Key key;
    Value value;

    // Se não tivermos um valor para inserir, apenas colocamos o Status
    Bucket() : status(Status::EMPTY), key(), value(){};
    Bucket(Key newkey, Value newvalue, Status newstatus) : status(newstatus), key(newkey), value(newvalue) {};

    bool operator<(const Bucket<Key, Value> &other) const;
};

// Struct para armazenar o resultado das buscas no método search_for
struct SearchResult {
    bool found;
    size_t pos;
};

template <typename Key, typename Value, typename Hasher = FNV1A>
class DictHTO : public dictionary <Key, Value> {
    private:
        std::vector<Bucket<Key, Value>> m_table;
        
        float m_max_load_factor;
        size_t m_table_size;
        size_t m_table_length;

        Hasher hasher;

        // Variáveis para coleta de métricas

        int rehash_counter; // Contador de rehash
        int colisions_counter; // Contador de colisões

        // Encontra próximo numero primo
        int find_next_prime(int num);

        // Funções de hashing (Hashing Duplo)
        size_t hash1(const Key& key);
        size_t hash2(const Key& key);
        size_t hash_code(const Key& key, size_t i);
        
        // Busca por posição para inserção
        SearchResult search_for(const Key& key);

        // Calcula o load factor
        float max_load_factor(size_t table_length);

        // Métodos de rehash, para aumentar e diminuir o tamanho da tabela
        bool rehash(size_t newSize);
        bool rehash_down(size_t newSize);

    public:
        // Construtor do dicionário
        DictHTO(float max_load_factor = 0.4);

        // Cria uma instância vazia do dicionário
        // no formato de acordo com a classe que solicitou
        DictHTO<Key, Value, Hasher>* create() override;
        
        // Devolve o V value que está associado à K key informada
        Value& get(const Key& key) override;
        Value& operator[](const Key& key);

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

        // Iterador para percorrer os elementos da tabela
        class Iterator {
            private:
                Bucket<Key, Value> *ptr;
                Bucket<Key, Value> *ptr_end;

            public:
                Iterator(Bucket<Key, Value> *bucket, Bucket<Key, Value> *end_bucket) : ptr(bucket), ptr_end(end_bucket) {};

                Bucket<Key, Value>& operator*();
                Iterator& operator++();
                bool operator!=(const Iterator& other) const;
                bool operator==(const Iterator& other) const;
        };

        // Retorna iterador que aponta para o início da tabela
        Iterator begin();
        // Retorna iterador que aponta para o fim da tabela
        Iterator end();

        // Métodos pra obter as métricas
        int get_rehashing_counter();
        int get_collision_counter();
};


#include "dictHTO.tpp"

#endif