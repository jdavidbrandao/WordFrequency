#ifndef DICTAVL_H
#define DICTAVL_H
#include <vector>
#include <utility>


#include "dictionary.h"


template <typename K, typename V>
struct NodeAVL {
    K key;
    V value;
    int height;
    NodeAVL* left;
    NodeAVL* right;

    NodeAVL(K k, V v) : key(k), value(v), height(0), left(nullptr), right(nullptr) {}
};

template <typename K, typename V>
class dictAVL: public dictionary<K, V> {
    public:
        dictionary<K, V>* create() override;
        V get(K key) override;
        std::vector<std::pair<K,V>> iter() override;

        size_t length() override;
        
        bool update(K key, V newValue) override;
        bool contains(K key) override;

        void insert(K key, V newValue) override;
        void remove(K key) override;
        void clear() override;

    private:
        NodeAVL<K, V>* root = nullptr;
        size_t size = 0;

        int height(NodeAVL<K, V>* node);
        int balance(NodeAVL<K, V>* node);
        
        NodeAVL<K, V>* rotateLeft(NodeAVL<K, V>* node);
        NodeAVL<K, V>* rotateRight(NodeAVL<K, V>* node);
};
#include "dictAVL.tpp"
#endif