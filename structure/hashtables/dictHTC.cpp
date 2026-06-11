#include "../dictionary.h"
#include <iostream>

template  <typename K, typename V>
struct Node {
    K key;
    V value;
    Node<K, V> *next;
};


template <typename K, typename V>
class DictHTC: public dictionary{
    public:
        DictHTC();
        Node<K, V>* create();
        V get(K key);
        // T iter();

        size_t length();
        
        bool update(K key, V newValue);
        bool contains(K key);

        void insert(K key, V newValue);
        void remove(K key);
        void clear();

        ~DictHTC();
    private:
        Node<K, V>* table;
        size_t M;

        uint64_t hash_code(K key);
        size_t compress(uint64_t hashed_key);
};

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
