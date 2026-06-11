#ifndef FNV1A_H
#define FNV1A_H

#include <cstdint>
#include <cstring>
#include <string>

// Implementação da função de hash FNV-1a de 64 bits.
// Suporta strings, const char* e tipos primitivos via sobrecarga de operador.
class FNV1A {
private:
    static constexpr uint64_t OFFSET_BASIS = 14695981039346656037ULL;
    static constexpr uint64_t PRIME = 1099511628211ULL;

    // Aplica o algoritmo FNV-1a sobre um bloco de bytes brutos.
    static uint64_t hash_bytes(const unsigned char* data, size_t size) {
        uint64_t hash = OFFSET_BASIS;

        for (size_t i = 0; i < size; i++) {
            hash ^= data[i];
            hash *= PRIME;
        }

        return hash;
    }

public:
    // Sobrecarga para std::string.
    uint64_t operator()(const std::string& s) const {
        return hash_bytes(
            (const unsigned char*)s.data(),
            s.size()
        );
    }

    // Sobrecarga para const char*.
    uint64_t operator()(const char* s) const {
        return hash_bytes(
            (const unsigned char*)s,
            std::strlen(s)
        );
    }

    // Sobrecarga genérica para tipos primitivos (int, float, etc.).
    template <typename T>
    uint64_t operator()(const T& value) const {

        return hash_bytes(
            (const unsigned char*)&value,
            sizeof(T)
        );
    }
};

#endif