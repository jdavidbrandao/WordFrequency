#ifndef DICTAVL_TPP
#define DICTAVL_TPP


#include "dictAVL.h"


//public
template <typename K, typename V>
dictionary<K, V>* dictAVL<K, V>::create() {
    return new dictAVL<K, V>();
}
template <typename K, typename V>
V dictAVL<K, V>::get(K key) {
    NodeAVL<K, V>* current = root;
    while (current != nullptr) {
        if (key < current->key)
            current = current->left;
        else if (key > current->key)
            current = current->right;
        else
            return current->value;
    }
    throw std::runtime_error("Chave não encontrada");
}
template <typename K, typename V>
std::vector<std::pair<K, V>> dictAVL<K, V>::iter() {
    std::vector<std::pair<K, V>> result;
    std::vector<NodeAVL<K, V>*> stack;
    NodeAVL<K, V>* current = root;

    while (current != nullptr || !stack.empty()) {
        while (current != nullptr) {
            stack.push_back(current);
            current = current->left;
        }
        current = stack.back();
        stack.pop_back();
        result.push_back({current->key, current->value});
        current = current->right;
    }
    return result;
}

template <typename K, typename V>
size_t dictAVL<K, V>::length() {
    return size;
}

template <typename K, typename V>
bool dictAVL<K, V>::update(K key, V newValue) {
    NodeAVL<K, V>* current = root;
    while (current != nullptr) {
        if (key < current->key)
            current = current->left;
        else if (key > current->key)
            current = current->right;
        else {
            current->value = newValue;
            return true;
        }
    }
    return false;
}
template <typename K, typename V>
bool dictAVL<K, V>::contains(K key) {
    NodeAVL<K, V>* current = root;
    while (current != nullptr) {
        if (key < current->key)
            current = current->left;
        else if (key > current->key)
            current = current->right;
        else
            return true;
    }
    return false;
}

template <typename K, typename V>
void dictAVL<K, V>::insert(K key, V newValue) {
    NodeAVL<K, V>* newNode = new NodeAVL<K, V>(key, newValue);

    if (root == nullptr) {
        root = newNode;
        size++;
        return;
    }

    std::vector<NodeAVL<K, V>*> path;
    NodeAVL<K, V>* current = root;

    while (current != nullptr) {
        path.push_back(current);
        if (key < current->key)
            current = current->left;
        else if (key > current->key)
            current = current->right;
        else
            return;
    }

    NodeAVL<K, V>* parent = path.back();
    if (key < parent->key)
        parent->left = newNode;
    else
        parent->right = newNode;
    size++;

    // sobe pelo caminho rebalanceando
    for (int i = path.size() - 1; i >= 0; i--) {
        NodeAVL<K, V>* node = path[i];
        node->height = 1 + std::max(height(node->left), height(node->right));
        int bal = balance(node);

        NodeAVL<K, V>* newRoot = nullptr;

        if (bal > 1 && key < node->left->key)       // esquerda-esquerda
            newRoot = rotateRight(node);
        else if (bal < -1 && key > node->right->key) // direita-direita
            newRoot = rotateLeft(node);
        else if (bal > 1 && key > node->left->key) { // esquerda-direita
            node->left = rotateLeft(node->left);
            newRoot = rotateRight(node);
        }
        else if (bal < -1 && key < node->right->key) { // direita-esquerda
            node->right = rotateRight(node->right);
            newRoot = rotateLeft(node);
        }

        if (newRoot != nullptr) {
            if (i == 0)
                root = newRoot;
            else if (path[i-1]->left == node)
                path[i-1]->left = newRoot;
            else
                path[i-1]->right = newRoot;
        }
    }
}
template <typename K, typename V>
void dictAVL<K, V>::remove(K key) {
    std::vector<NodeAVL<K, V>*> caminho;
    NodeAVL<K, V>* atual = root;

    while (atual != nullptr && atual->key != key) {
        caminho.push_back(atual);
        if (key < atual->key)
            atual = atual->left;
        else
            atual = atual->right;
    }

    if (atual == nullptr) return;

    if (atual->left != nullptr && atual->right != nullptr) {
        caminho.push_back(atual);
        NodeAVL<K, V>* sucessor = atual->right;
        while (sucessor->left != nullptr) {
            caminho.push_back(sucessor);
            sucessor = sucessor->left;
        }
        atual->key   = sucessor->key;
        atual->value = sucessor->value;
        atual = sucessor;
    }

    NodeAVL<K, V>* filho = (atual->left != nullptr) ? atual->left : atual->right;

    if (caminho.empty()) {
        root = filho;
    } else {
        NodeAVL<K, V>* pai = caminho.back();
        if (pai->left == atual)
            pai->left = filho;
        else
            pai->right = filho;
    }

    delete atual;
    size--;

    for (int i = caminho.size() - 1; i >= 0; i--) {
        NodeAVL<K, V>* no = caminho[i];
        no->height = 1 + std::max(height(no->left), height(no->right));
        int bal = balance(no);

        NodeAVL<K, V>* novaRaiz = nullptr;

        if (bal > 1 && balance(no->left) >= 0)
            novaRaiz = rotateRight(no);
        else if (bal > 1 && balance(no->left) < 0) {
            no->left = rotateLeft(no->left);
            novaRaiz = rotateRight(no);
        }
        else if (bal < -1 && balance(no->right) <= 0)
            novaRaiz = rotateLeft(no);
        else if (bal < -1 && balance(no->right) > 0) {
            no->right = rotateRight(no->right);
            novaRaiz = rotateLeft(no);
        }

        if (novaRaiz != nullptr) {
            if (i == 0)
                root = novaRaiz;
            else if (caminho[i-1]->left == no)
                caminho[i-1]->left = novaRaiz;
            else
                caminho[i-1]->right = novaRaiz;
        }
    }
}
template <typename K, typename V>
void dictAVL<K, V>::clear() {
    std::vector<NodeAVL<K, V>*> stack;
    if (root != nullptr) stack.push_back(root);

    while (!stack.empty()) {
        NodeAVL<K, V>* node = stack.back();
        stack.pop_back();
        if (node->left)  stack.push_back(node->left);
        if (node->right) stack.push_back(node->right);
        delete node;
    }
    root = nullptr;
    size = 0;
}

//private
template <typename K, typename V>
int dictAVL<K, V>::height(NodeAVL<K, V>* node) {
    if (node == nullptr) return -1;
    return node->height;
}
template <typename K, typename V>
int dictAVL<K, V>::balance(NodeAVL<K, V>* node) {
    if (node == nullptr) return 0;
    return height(node->left) - height(node->right);
}

template <typename K, typename V>
NodeAVL<K, V>* dictAVL<K, V>::rotateRight(NodeAVL<K, V>* node) {
    NodeAVL<K, V>* newRoot = node->left;
    node->left = newRoot->right;
    newRoot->right = node;

    node->height = 1 + std::max(height(node->left), height(node->right));
    newRoot->height = 1 + std::max(height(newRoot->left), height(newRoot->right));

    return newRoot;
}
template <typename K, typename V>
NodeAVL<K, V>* dictAVL<K, V>::rotateLeft(NodeAVL<K, V>* node) {
    NodeAVL<K, V>* newRoot = node->right;
    node->right = newRoot->left;
    newRoot->left = node;

    node->height = 1 + std::max(height(node->left), height(node->right));
    newRoot->height = 1 + std::max(height(newRoot->left), height(newRoot->right));

    return newRoot;
}
#endif