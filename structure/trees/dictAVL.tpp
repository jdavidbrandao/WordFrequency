/**
 * @file dictAVL.tpp
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Implementação das funções públicas e privadas do dicionário em RB
 * @date 2026.1
 *
 * @copyright Copyright (c) 2026
 */

#ifndef DICTAVL_TPP
#define DICTAVL_TPP


#include "dictAVL.h"


// Implementação das funções públicas

// Aloca e instancia dictAVL vazia
template <typename K, typename V>
dictionary<K, V>* dictAVL<K, V>::create() {
    return new dictAVL<K, V>();
}

// Percorre a árvore fazendo comparações
// vai para a esquerda se key for menor, senão, direita
// retorna o value caso encontrar ou lança exceção caso não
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
    throw std::runtime_error("Key not found");
}

// Percorre a árvore em in-order, de formar iterativa e com pilha
// retornando os pares chave-valor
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

// Retorna o número de elementos existentes
template <typename K, typename V>
size_t dictAVL<K, V>::length() {
    return size;
}

// Busca a chave pela árvore e se existir faz a troca de
// de valores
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

// Percorre a estrtura em busca da chave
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

// Insere um par chave-valor na posição correta, e
// volta subindo a estrutura fazendo os cálculos e
// ajustes necessários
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
        else{
            delete newNode;
            return;
        }
    }

    NodeAVL<K, V>* parent = path.back();
    if (key < parent->key)
        parent->left = newNode;
    else
        parent->right = newNode;
    size++;

    // sobe pelo path rebalanceando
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

// Remove o nó solicitado substituindo pelo menor sucessor
// à direita caso tenha dois filhos e volta fazendo
// os ajustes necessários
template <typename K, typename V>
void dictAVL<K, V>::remove(K key) {
    std::vector<NodeAVL<K, V>*> path;
    NodeAVL<K, V>* current = root;

    while (current != nullptr && current->key != key) {
        path.push_back(current);
        if (key < current->key)
            current = current->left;
        else
            current = current->right;
    }

    if (current == nullptr) return;

    if (current->left != nullptr && current->right != nullptr) {
        path.push_back(current);
        NodeAVL<K, V>* successor = current->right;
        while (successor->left != nullptr) {
            path.push_back(successor);
            successor = successor->left;
        }
        current->key   = successor->key;
        current->value = successor->value;
        current = successor;
    }

    NodeAVL<K, V>* filho = (current->left != nullptr) ? current->left : current->right;

    if (path.empty()) {
        root = filho;
    } else {
        NodeAVL<K, V>* pai = path.back();
        if (pai->left == current)
            pai->left = filho;
        else
            pai->right = filho;
    }

    delete current;
    size--;

    for (int i = path.size() - 1; i >= 0; i--) {
        NodeAVL<K, V>* node = path[i];
        node->height = 1 + std::max(height(node->left), height(node->right));
        int bal = balance(node);

        NodeAVL<K, V>* newRoot = nullptr;

        if (bal > 1 && balance(node->left) >= 0)
            newRoot = rotateRight(node);
        else if (bal > 1 && balance(node->left) < 0) {
            node->left = rotateLeft(node->left);
            newRoot = rotateRight(node);
        }
        else if (bal < -1 && balance(node->right) <= 0)
            newRoot = rotateLeft(node);
        else if (bal < -1 && balance(node->right) > 0) {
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

// Remove todos os nós usando uma pilha em
// um percurso post-order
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

// Implementação das funções privadas

// Retorna a altura do nó informado
// sendo -1 caso seja inválido
template <typename K, typename V>
int dictAVL<K, V>::height(NodeAVL<K, V>* node) {
    if (node == nullptr) return -1;
    return node->height;
}

// Calcula o fator de balanceamento(FB) do nó
template <typename K, typename V>
int dictAVL<K, V>::balance(NodeAVL<K, V>* node) {
    if (node == nullptr) return 0;
    return height(node->left) - height(node->right);
}

// Realiza a rotação simples à direita
template <typename K, typename V>
NodeAVL<K, V>* dictAVL<K, V>::rotateRight(NodeAVL<K, V>* node) {
    NodeAVL<K, V>* newRoot = node->left;
    node->left = newRoot->right;
    newRoot->right = node;

    node->height = 1 + std::max(height(node->left), height(node->right));
    newRoot->height = 1 + std::max(height(newRoot->left), height(newRoot->right));

    return newRoot;
}

// Realiza a rotação simples à esquerda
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