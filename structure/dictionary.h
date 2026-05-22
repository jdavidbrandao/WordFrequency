#ifndef DICTIONARY_H
#define DICTIONARY_H

template <typename T>
class dictionary{
    public:
        T create();
        T get(T key);
        T iter();

        size_t length();
        
        bool update(T key, T newValue);
        bool contains(T key);

        void insert(T key, T newValue);
        void remove(T key);
        void clear();

    private:

};





























#endif