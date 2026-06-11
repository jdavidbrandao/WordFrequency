#ifndef FNV1A_H
#define FNV1A_H

#include <cstdint>
#include <cstring>
#include <string>

class FNV1A {
private:
    static constexpr uint64_t OFFSET_BASIS = 14695981039346656037ULL;
    static constexpr uint64_t PRIME = 1099511628211ULL;

    static uint64_t hash_bytes(const unsigned char* data, size_t size) {
        uint64_t hash = OFFSET_BASIS;

        for (size_t i = 0; i < size; i++) {
            hash ^= data[i];
            hash *= PRIME;
        }

        return hash;
    }

public:
    // string
    uint64_t operator()(const std::string& s) const {
        return hash_bytes(
            (const unsigned char*)s.data(),
            s.size()
        );
    }

    // const char*
    uint64_t operator()(const char* s) const {
        return hash_bytes(
            (const unsigned char*)s,
            std::strlen(s)
        );
    }

    template <typename T>
    uint64_t operator()(const T& value) const {

        return hash_bytes(
            (const unsigned char*)&value,
            sizeof(T)
        );
    }
};

#endif