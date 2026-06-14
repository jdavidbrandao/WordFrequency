/**
 * @file dictAVL.tpp
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Implementação das funções públicas e privadas do dicionário em AVL
 * @date 2026.1
 *
 * @copyright Copyright (c) 2026
 */

#ifndef DICTAVL_TPP
#define DICTAVL_TPP

#include "dictAVL.h"



// Implementação das funções públicas



// Aloca e instancia dictAVL vazia
template <typename K, typename V, typename Comparator>
dictionary<K, V>* dictAVL<K, V, Comparator>::create() {
    return new dictAVL<K, V, Comparator>(cmp);
}

// Percorre a árvore fazendo comparações
// vai para a esquerda se key for menor, senão, direita
// retorna o value caso encontrar ou lança exceção caso não
template <typename K, typename V, typename Comparator>
V& dictAVL<K, V, Comparator>::get(const K& key) {
    NodeAVL<K, V>* current = root;
    while (current != nullptr) {
        int c = cmp(key, current->data.first);
        if (c < 0)
            current = current->left;
        else if (c > 0)
            current = current->right;
        else
            return current->data.second;
    }
    throw std::runtime_error("Key not found");
}

// Retorna número de rotações necessárias para formar a árvore
template <typename K, typename V, typename Comparator>
size_t dictAVL<K, V, Comparator>::getRotacoes() { 
    return rotacoes; 
}

// Retorna o número de elementos existentes
template <typename K, typename V, typename Comparator>
size_t dictAVL<K, V, Comparator>::length() {
    return size;
}

// Busca a chave pela árvore e se existir faz a troca de
// de valores
template <typename K, typename V, typename Comparator>
bool dictAVL<K, V, Comparator>::update(const K& key, const V& newValue) {
    NodeAVL<K, V>* current = root;
    while (current != nullptr) {
        int c = cmp(key, current->data.first);
        if (c < 0)
            current = current->left;
        else if (c > 0)
            current = current->right;
        else {
            current->data.second = newValue;
            return true;
        }
    }
    return false;
}

// Percorre a estrutura em busca da chave
template <typename K, typename V, typename Comparator>
bool dictAVL<K, V, Comparator>::contains(const K& key) {
    NodeAVL<K, V>* current = root;
    while (current != nullptr) {
        int c = cmp(key, current->data.first);
        if (c < 0)
            current = current->left;
        else if (c > 0)
            current = current->right;
        else
            return true;
    }
    return false;
}

// Insere um par chave-valor na posição correta, e
// volta subindo a estrutura fazendo os cálculos e
// ajustes necessários
template <typename K, typename V, typename Comparator>
void dictAVL<K, V, Comparator>::insert(const K& key, const V& newValue) {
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
        int c = cmp(key, current->data.first);
        if (c < 0)
            current = current->left;
        else if (c > 0)
            current = current->right;
        else{
            delete newNode;
            return;
        }
    }

    NodeAVL<K, V>* parent = path.back();
    if (cmp(key, parent->data.first) < 0)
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

        if (bal > 1 && cmp(key, node->left->data.first) < 0)       // esquerda-esquerda
            newRoot = rotateRight(node);
        else if (bal < -1 && cmp(key, node->right->data.first) > 0) // direita-direita
            newRoot = rotateLeft(node);
        else if (bal > 1 && cmp(key, node->left->data.first) > 0) { // esquerda-direita
            node->left = rotateLeft(node->left);
            newRoot = rotateRight(node);
        }
        else if (bal < -1 && cmp(key, node->right->data.first) < 0) { // direita-esquerda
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

// Remove o nó solicitado
// se não possuir filhos é removido diretamente
// se tiver apenas um filho é reposicionado por ele
// se tiver dois é substituido pelo seu menor sucessor do filho direito
template <typename K, typename V, typename Comparator>
void dictAVL<K, V, Comparator>::remove(const K& key) {
    std::vector<NodeAVL<K, V>*> path;
    NodeAVL<K, V>* current = root;

    while (current != nullptr && cmp(key, current->data.first) != 0) {
        path.push_back(current);
        if (cmp(key, current->data.first) < 0)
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
        current->data = successor->data;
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
template <typename K, typename V, typename Comparator>
void dictAVL<K, V, Comparator>::clear() {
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
    rotacoes = 0;
}

// Empilha o nó atual e todos os seus descendentes à esquerda
// garantindo que o topo da pilha seja sempre o próximo elemento para vistar
template <typename K, typename V, typename Comparator>
void dictAVL<K, V, Comparator>::Iterator::pushLeft(NodeAVL<K, V>* node) {
    while (node != nullptr) {
        pilha.push(node);
        node = node->left;
    }
}

// Inicializaçao do iterator com a chamada do método auxiliar pushleft()
template <typename K, typename V, typename Comparator>
dictAVL<K, V, Comparator>::Iterator::Iterator(NodeAVL<K, V>* root) {
    pushLeft(root);
}

// Retorna a referência do par chave-valor
template <typename K, typename V, typename Comparator>
std::pair<K, V>& dictAVL<K, V, Comparator>::Iterator::operator*() {
    return pilha.top()->data;
}

// Avança o nó desempilhando-o e empilhando seu filho à direita e toda a sua
// sub-árvore à esquerda
template <typename K, typename V, typename Comparator>
typename dictAVL<K, V, Comparator>::Iterator& dictAVL<K, V, Comparator>::Iterator::operator++() {
    NodeAVL<K, V>* node = pilha.top();
    pilha.pop();
    pushLeft(node->right);
    return *this;
}

// Verifica se dois iterators estão no mesmo nó ou nó fim
template <typename K, typename V, typename Comparator>
bool dictAVL<K, V, Comparator>::Iterator::operator==(const Iterator& other) const {
    if (pilha.empty() && other.pilha.empty()) return true;
    if (pilha.empty() || other.pilha.empty()) return false;
    return pilha.top() == other.pilha.top();
}

// Verifica se os iteradors estão em nós distintos
template <typename K, typename V, typename Comparator>
bool dictAVL<K, V, Comparator>::Iterator::operator!=(const Iterator& other) const {
    return !(*this == other);
}

// Coloca o iterator no menor elemento para iniciar o percurso pela árvore
template <typename K, typename V, typename Comparator>
typename dictAVL<K, V, Comparator>::Iterator dictAVL<K, V, Comparator>::begin() {
    return Iterator(root);
}

// Determina o fim da estrutura que acaba quando o iterator se igual ao end()
template <typename K, typename V, typename Comparator>
typename dictAVL<K, V, Comparator>::Iterator dictAVL<K, V, Comparator>::end() {
    return Iterator(nullptr);
}



// Implementação das funções privadas



// Retorna a altura do nó informado
// sendo -1 caso seja inválido
template <typename K, typename V, typename Comparator>
int dictAVL<K, V, Comparator>::height(NodeAVL<K, V>* node) {
    if (node == nullptr) return -1;
    return node->height;
}

// Calcula o fator de balanceamento(FB) do nó
template <typename K, typename V, typename Comparator>
int dictAVL<K, V, Comparator>::balance(NodeAVL<K, V>* node) {
    if (node == nullptr) return 0;
    return height(node->left) - height(node->right);
}

// Realiza a rotação simples à direita
template <typename K, typename V, typename Comparator>
NodeAVL<K, V>* dictAVL<K, V, Comparator>::rotateRight(NodeAVL<K, V>* node) {
    rotacoes++;
    NodeAVL<K, V>* newRoot = node->left;
    node->left = newRoot->right;
    newRoot->right = node;

    node->height = 1 + std::max(height(node->left), height(node->right));
    newRoot->height = 1 + std::max(height(newRoot->left), height(newRoot->right));

    return newRoot;
}

// Realiza a rotação simples à esquerda
template <typename K, typename V, typename Comparator>
NodeAVL<K, V>* dictAVL<K, V, Comparator>::rotateLeft(NodeAVL<K, V>* node) {
    rotacoes++;
    NodeAVL<K, V>* newRoot = node->right;
    node->right = newRoot->left;
    newRoot->left = node;

    node->height = 1 + std::max(height(node->left), height(node->right));
    newRoot->height = 1 + std::max(height(newRoot->left), height(newRoot->right));

    return newRoot;
}
#endif