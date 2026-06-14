/**
 * @file dictRB.tpp
 * @author João David Brandão de Araújo, João Eduardo Rabelo de Medeiros
 * @brief Implementação das funções públicas e privadas do dicionário em RB
 * @date 2026.1
 *
 * @copyright Copyright (c) 2026
 */

#ifndef DICTRB_TPP
#define DICTRB_TPP

#include "dictRB.h"



// Implementação das funções públicas



// Aloca e instancia uma dictRB vazia 
template <typename K, typename V, typename Comparator>
dictionary<K, V>* dictRB<K, V, Comparator>::create() {
    return new dictRB<K, V, Comparator>(cmp);
}

// Percorre a árvore fazendo comparações
// vai para a esquerda se key for menor, senão, direita
// retorna o value caso encontrar ou lança exceção caso não
template <typename K, typename V, typename Comparator>
V& dictRB<K, V, Comparator>::get(const K& key) {
    NodeRB<K, V>* current = root;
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
size_t dictRB<K, V, Comparator>::getRotacoes() { 
    return rotacoes; 
}

// Retorna o número de elementos existentes
template <typename K, typename V, typename Comparator>
size_t dictRB<K, V, Comparator>::length() {
    return size;
}

// Busca a chave pela árvore e se existir faz a troca de
// de valores
template <typename K, typename V, typename Comparator>
bool dictRB<K, V, Comparator>::update(const K& key, const V& newValue) {
    NodeRB<K, V>* current = root;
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

// Percorre a estrtura em busca da chave
template <typename K, typename V, typename Comparator>
bool dictRB<K, V, Comparator>::contains(const K& key) {
    NodeRB<K, V>* current = root;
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

// Insere um novo nó RED na posição correta, se a árvore
// estiver vazia insere um BLACK como raiz e ao final
// chama as funções de correção
template <typename K, typename V, typename Comparator>
void dictRB<K, V, Comparator>::insert(const K& key, const V& newValue) {
    NodeRB<K, V>* newNode = new NodeRB<K, V>(key, newValue);

    if (root == nullptr) {
        root = newNode;
        root->color = BLACK;
        size++;
        return;
    }

    NodeRB<K, V>* current = root;
    NodeRB<K, V>* parent = nullptr;

    while (current != nullptr) {
        parent = current;
        int c = cmp(key, current->data.first);
        if (c < 0)
            current = current->left;
        else if (c > 0)
            current = current->right;
        else {
            delete newNode;
            return;
        }
    }

    newNode->parent = parent;
    if (cmp(key, parent->data.first) < 0)
        parent->left = newNode;
    else
        parent->right = newNode;

    size++;
    fixInsert(newNode);
}

// Localiza o nó e remove se adequando para todos
// os casos especias da Red Black
template <typename K, typename V, typename Comparator>
void dictRB<K, V, Comparator>::remove(const K& key) {
    NodeRB<K, V>* node = root;

    while (node != nullptr && cmp(key, node->data.first) != 0) {
        if (cmp(key, node->data.first) < 0)
            node = node->left;
        else
            node = node->right;
    }

    if (node == nullptr) return;

    Color originalColor;
    NodeRB<K, V>* replacement;
    NodeRB<K, V>* replacementParent;

    if (node->left == nullptr || node->right == nullptr) {
        originalColor = node->color;
        replacement = (node->left != nullptr) ? node->left : node->right;
        replacementParent = node->parent;

        if (node->parent == nullptr)
            root = replacement;
        else if (node == node->parent->left)
            node->parent->left = replacement;
        else
            node->parent->right = replacement;

        if (replacement != nullptr)
            replacement->parent = node->parent;

        delete node;
        size--;
    } else {
        NodeRB<K, V>* successor = node->right;
        while (successor->left != nullptr)
            successor = successor->left;

        originalColor = successor->color;
        replacement = successor->right;
        replacementParent = (successor->parent != node) ? successor->parent : successor;

        if (successor->parent != node) {
            successor->parent->left = successor->right;
            if (successor->right != nullptr)
                successor->right->parent = successor->parent;
            successor->right = node->right;
            node->right->parent = successor;
        }

        if (node->parent == nullptr)
            root = successor;
        else if (node == node->parent->left)
            node->parent->left = successor;
        else
            node->parent->right = successor;

        successor->parent = node->parent;
        successor->left = node->left;
        node->left->parent = successor;
        successor->color = node->color;

        delete node;
        size--;
    }

    if (originalColor == BLACK)
        fixRemove(replacement, replacementParent);
}

// Remove todos os nós iterativamente usando pilha
template <typename K, typename V, typename Comparator>
void dictRB<K, V, Comparator>::clear() {
    std::vector<NodeRB<K, V>*> stack;
    if (root != nullptr) stack.push_back(root);

    while (!stack.empty()) {
        NodeRB<K, V>* node = stack.back();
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
void dictRB<K, V, Comparator>::Iterator::pushLeft(NodeRB<K, V>* node) {
    while (node != nullptr) {
        pilha.push(node);
        node = node->left;
    }
}

// Inicializaçao do iterator com a chamada do método auxiliar pushleft()
template <typename K, typename V, typename Comparator>
dictRB<K, V, Comparator>::Iterator::Iterator(NodeRB<K, V>* root) {
    pushLeft(root);
}

// Retorna a referência do par chave-valor
template <typename K, typename V, typename Comparator>
std::pair<K, V>& dictRB<K, V, Comparator>::Iterator::operator*() {
    return pilha.top()->data;
}

// Avança o nó desempilhando-o e empilhando seu filho à direita e toda a sua
// sub-árvore à esquerda
template <typename K, typename V, typename Comparator>
typename dictRB<K, V, Comparator>::Iterator& dictRB<K, V, Comparator>::Iterator::operator++() {
    NodeRB<K, V>* node = pilha.top();
    pilha.pop();
    pushLeft(node->right);
    return *this;
}

// Verifica se dois iterators estão no mesmo nó ou nó fim
template <typename K, typename V, typename Comparator>
bool dictRB<K, V, Comparator>::Iterator::operator==(const Iterator& other) const {
    if (pilha.empty() && other.pilha.empty()) return true;
    if (pilha.empty() || other.pilha.empty()) return false;
    return pilha.top() == other.pilha.top();
}

// Verifica se os iteradors estão em nós distintos
template <typename K, typename V, typename Comparator>
bool dictRB<K, V, Comparator>::Iterator::operator!=(const Iterator& other) const {
    return !(*this == other);
}

// Coloca o iterator no menor elemento para iniciar o percurso pela árvore
template <typename K, typename V, typename Comparator>
typename dictRB<K, V, Comparator>::Iterator dictRB<K, V, Comparator>::begin() {
    return Iterator(root);
}

// Determina o fim da estrutura que acaba quando o iterator se igual ao end()
template <typename K, typename V, typename Comparator>
typename dictRB<K, V, Comparator>::Iterator dictRB<K, V, Comparator>::end() {
    return Iterator(nullptr);
}



// Implementação das funções privadas



// Balanceia a árvore novamente aplicando as propriedades
// e rotações adequadas após inserir
template <typename K, typename V, typename Comparator>
void dictRB<K, V, Comparator>::fixInsert(NodeRB<K, V>* node) {
    while (node->parent != nullptr && node->parent->color == RED) {
        NodeRB<K, V>* parent = node->parent;
        NodeRB<K, V>* grandparent = parent->parent;

        if (grandparent == nullptr) break;

        if (parent == grandparent->left) {
            NodeRB<K, V>* uncle = grandparent->right;

            if (uncle != nullptr && uncle->color == RED) {
                parent->color = BLACK;
                uncle->color = BLACK;
                grandparent->color = RED;
                node = grandparent;
            } else {
                if (node == parent->right) {
                    node = parent;
                    rotateLeft(node);
                    parent = node->parent;
                    grandparent = parent->parent;
                }
                parent->color = BLACK;
                grandparent->color = RED;
                rotateRight(grandparent);
            }
        } else {
            NodeRB<K, V>* uncle = grandparent->left;

            if (uncle != nullptr && uncle->color == RED) {
                parent->color = BLACK;
                uncle->color = BLACK;
                grandparent->color = RED;
                node = grandparent;
            } else {
                if (node == parent->left) {
                    node = parent;
                    rotateRight(node);
                    parent = node->parent;
                    grandparent = parent->parent;
                }
                parent->color = BLACK;
                grandparent->color = RED;
                rotateLeft(grandparent);
            }
        }
    }
    root->color = BLACK;
}

// Balanceia a árvore novamente aplicando as propriedades
// e rotações adequadas após remover
template <typename K, typename V, typename Comparator>
void dictRB<K, V, Comparator>::fixRemove(NodeRB<K, V>* node, NodeRB<K, V>* parent) {
    while (node != root && (node == nullptr || node->color == BLACK)) {
        if (node == parent->left) {
            NodeRB<K, V>* sibling = parent->right;

            if (sibling != nullptr && sibling->color == RED) {
                sibling->color = BLACK;
                parent->color = RED;
                rotateLeft(parent);
                sibling = parent->right;
            }

            if ((sibling == nullptr) ||
                ((sibling->left  == nullptr || sibling->left->color  == BLACK) &&
                 (sibling->right == nullptr || sibling->right->color == BLACK))) {
                if (sibling) sibling->color = RED;
                node = parent;
                parent = node->parent;
            } else {
                if (sibling->right == nullptr || sibling->right->color == BLACK) {
                    if (sibling->left) sibling->left->color = BLACK;
                    sibling->color = RED;
                    rotateRight(sibling);
                    sibling = parent->right;
                }
                sibling->color = parent->color;
                parent->color = BLACK;
                if (sibling->right) sibling->right->color = BLACK;
                rotateLeft(parent);
                node = root;
            }
        } else {
            NodeRB<K, V>* sibling = parent->left;

            if (sibling != nullptr && sibling->color == RED) {
                sibling->color = BLACK;
                parent->color = RED;
                rotateRight(parent);
                sibling = parent->left;
            }

            if ((sibling == nullptr) ||
                ((sibling->right == nullptr || sibling->right->color == BLACK) &&
                 (sibling->left  == nullptr || sibling->left->color  == BLACK))) {
                if (sibling) sibling->color = RED;
                node = parent;
                parent = node->parent;
            } else {
                if (sibling->left == nullptr || sibling->left->color == BLACK) {
                    if (sibling->right) sibling->right->color = BLACK;
                    sibling->color = RED;
                    rotateLeft(sibling);
                    sibling = parent->left;
                }
                sibling->color = parent->color;
                parent->color = BLACK;
                if (sibling->left) sibling->left->color = BLACK;
                rotateRight(parent);
                node = root;
            }
        }
    }
    if (node) node->color = BLACK;
}

// Implementa a rotação simples à esquerda e atualiza
// os ponteiros necessários
template <typename K, typename V, typename Comparator>
NodeRB<K, V>* dictRB<K, V, Comparator>::rotateLeft(NodeRB<K, V>* node) {
    rotacoes++;
    NodeRB<K, V>* newRoot = node->right;
    node->right = newRoot->left;

    if (newRoot->left != nullptr)
        newRoot->left->parent = node;

    newRoot->parent = node->parent;

    if (node->parent == nullptr)
        root = newRoot;
    else if (node == node->parent->left)
        node->parent->left = newRoot;
    else
        node->parent->right = newRoot;

    newRoot->left = node;
    node->parent = newRoot;

    return newRoot;
}

// Implementa a rotação simples à direita e atualiza
// os ponteiros necessários
template <typename K, typename V, typename Comparator>
NodeRB<K, V>* dictRB<K, V, Comparator>::rotateRight(NodeRB<K, V>* node) {
    rotacoes++;
    NodeRB<K, V>* newRoot = node->left;
    node->left = newRoot->right;

    if (newRoot->right != nullptr)
        newRoot->right->parent = node;

    newRoot->parent = node->parent;

    if (node->parent == nullptr)
        root = newRoot;
    else if (node == node->parent->right)
        node->parent->right = newRoot;
    else
        node->parent->left = newRoot;

    newRoot->right = node;
    node->parent = newRoot;

    return newRoot;
}
#endif