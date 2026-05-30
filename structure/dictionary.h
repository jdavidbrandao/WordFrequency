/**
 * @file dictionary.h
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Definição da superclasse do projeto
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


// Superclasse dictionary fornece abstração para
// as classes filhas que serão obrigadas a implementar
// os métodos necessários na manipulação de um dicionário
// no padrão chave-valor
template <typename K, typename V>
class dictionary {
    public:
        // Cria uma instância vazia do dicionário
        // no formato de acordo com a classe que solicitou
        virtual dictionary<K, V>* create() = 0;
        
        // Devolve o V value que está associado à K key informada
        virtual V& get(K key) = 0;

        // Retorna a quantidade de elementos alocados no dicionário
        virtual size_t length() = 0;
        
        // Atualiza com V newValue o valor contido na chave K key
        // que foi inserida como argumento
        virtual bool update(K key, V newValue) = 0;

        // Verifica a existência da chave K key
        virtual bool contains(K key) = 0;

        // Insere um par chave-valor no dicionário
        virtual void insert(K key, V newValue) = 0;

        // Remove o par chave-valor a partir da K key informada
        virtual void remove(K key) = 0;

        // Faz a destruição do dicionário, 
        // removendo todos os elementos existentes
        virtual void clear() = 0;

        class Iterator {
            private:
                DictHTC *dict;
                size_t bucket;


                typename std::list<std::pair<Key, Value>>::iterator current;

                void advance_to_valid_bucket();

            public:
                Iterator(DictHTC *d, size_t b);
        
                std::pair<Key, Value>& operator*();
                Iterator& operator++();
                bool operator==(const Iterator& other) const;
                bool operator!=(const Iterator& other) const;

        };

        Iterator begin();
        Iterator end();

        virtual ~dictionary() = default;
    private:
};
#endif