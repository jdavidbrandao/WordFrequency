#ifndef DICTRB_H
#define DICTRB_H
#include <vector>
#include <utility>


#include "dictionary.h"


enum Color { RED, BLACK };
template <typename K, typename V>
struct NodeRB {
    K key;
    V value;
    Color color;
    NodeRB* left;
    NodeRB* right;
    NodeRB* parent;

    NodeRB(K k, V v) : key(k), value(v), color(RED), left(nullptr), right(nullptr), parent(nullptr) {}
};

template <typename K, typename V>
class dictRB: public dictionary<K, V> {
    public:
        dictionary<K, V>* create() override;
        V get(K key) override;
        std::vector<std::pair<K, V>> iter() override;

        size_t length() override;
        
        bool update(K key, V newValue) override;
        bool contains(K key) override;

        void insert(K key, V newValue) override;
        void remove(K key) override;
        void clear() override;

    private:
        NodeRB<K, V>* root = nullptr;
        size_t size = 0;

        void fixInsert(NodeRB<K, V>* node);
        void fixRemove(NodeRB<K, V>* node, NodeRB<K, V>* parent);

        NodeRB<K, V>* rotateLeft(NodeRB<K, V>* node);
        NodeRB<K, V>* rotateRight(NodeRB<K, V>* node);
};
#include "dictRB.tpp"
#endif