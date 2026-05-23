#include "../dictionary.h"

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
        

};

template <typename K, typename V>
DictHTC<K, V>::DictHTC() {

}

template <typename K, typename V>
DictHTC<K, V>::~DictHTC() {

}

template <typename K, typename V>
Node<K, V>* DictHTC<K, V>::create() {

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
