#ifndef __monticulo_hxx__
#define __monticulo_hxx__

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
template<class T>
monticulo<T>::monticulo() {}

template<class T>
monticulo<T>::monticulo(T val) {
  data.push_back(val);
  std::make_heap(data.begin(), data.end());
}

template<class T>
void monticulo<T>::insert(T val) {
  data.push_back(val);
  std::push_heap(data.begin(), data.end());
}

template<class T>
void monticulo<T>::erase(T val) {
  if (data.empty()) return;
  typename std::vector<T>::iterator it = std::find(data.begin(), data.end(), val);
  if (it != data.end()) {
    std::swap(*it, data.back());
    data.pop_back();
    std::make_heap(data.begin(), data.end());
  }
}

template<class T>
std::list<T> monticulo<T>::inOrder() {
  std::vector<T> copia = data;          // copia para no dañar el heap original
  std::sort(copia.begin(), copia.end()); // ordena de menor a mayor
  std::list<T> resultado(copia.begin(), copia.end()); // pasa al list
  return resultado;

}

#endif