//
// Created by LENOVO on 10/04/2026.
//

#ifndef MONTICULO_H
#define MONTICULO_H

#include <vector>
#include <algorithm>
#include <list>
template <class T>
class monticulo {
    private:
    std::vector<T> data;

    public:
    monticulo();
    monticulo(T val);
    void insert(T val);
    void erase(T val);
    std::list<T> inOrder();

};

#include "monticulo.hxx"
#endif //MONTICULO_H
