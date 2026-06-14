#ifndef COMPARATOR_H
#define COMPARATOR_H

// Comparador padrão usando operator
template <typename K>
struct DefaultComparator {
    int operator()(const K& a, const K& b) const {
        if (a < b) return -1;
        if (a > b) return 1;
        return 0;
    }
};

#endif