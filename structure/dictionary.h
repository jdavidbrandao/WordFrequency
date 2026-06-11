#ifndef DICTIONARY_H
#define DICTIONARY_H
#include <vector>
#include <utility>


template <typename K, typename V>
class dictionary {
    public:
        virtual dictionary<K, V>* create() = 0;
        virtual V get(K key) = 0;
        virtual std::vector<std::pair<K, V>> iter() = 0;

        virtual size_t length() = 0;
        
        virtual bool update(K key, V newValue) = 0;
        virtual bool contains(K key) = 0;

        virtual void insert(K key, V newValue) = 0;
        virtual void remove(K key) = 0;
        virtual void clear() = 0;

    private:

};
#endif