#ifndef FNV1A_H
#define FNV1A_H

#include <iostream>
#include <cstring>

class FNV1A {
    private:
        static const uint64_t OFFSET_BASIS = 14695981039346656037ULL;
        static const uint64_t PRIME = 1099511628211ULL;

        static uint64_t hash_bytes(const unsigned char *data, size_t size) {
            uint64_t hash = OFFSET_BASIS;

            for (size_t i = 0; i < size; i++) {
                hash ^= data[i];
                hash *= PRIME;
            }
            return hash;
        }

    public:
        static uint64_t hash(const std::string& str) {
            return hash_bytes(
                (const unsigned char *) str.data(),
                str.size()
            );
        }

        static uint64_t hash(const char *str) {
            return hash_bytes(
                (const unsigned char *) str,
                std::strlen(str)
            );
        }

        static uint64_t hash(int data) {
            return hash_bytes(
                (const unsigned char *) &data,
                sizeof(data)
            );
        }

        static uint64_t hash(float data) {
            return hash_bytes(
                (unsigned const char *) &data,
                sizeof(data)
            );
        }

        static uint64_t hash(bool data) {
            return hash_bytes(
                (unsigned const char *) &data,
                sizeof(data)
            );
        }

};

#endif