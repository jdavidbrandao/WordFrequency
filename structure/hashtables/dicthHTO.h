/**
 * @file dictHTO.cpp
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Declaração do cabeçalhos dos métodos da tabela hash por endereçamento aberto
 * @date 2026.1
 *
 * @copyright Copyright (c) 2026
 */
#ifndef DICTHTO_H
#define DICTHTO_H


#include "dictionary.h"

template <typename T>
class dictHTO: public dictionary{
    public:
        T create();
        T get(T key);
        T iter();

        size_t length();
        
        bool update(T key, T newValue);
        bool contains(T key);

        void insert(T key, T newValue);
        void remove(T key);
        void clear();

    private:
        

};


#endif