#include "ArbolAVL.h"
#include <queue>
#include <iostream>
#include <algorithm>

template < class T >
ArbolAVL<T>::ArbolAVL() { this->raiz = NULL; }

template < class T >
ArbolAVL<T>::~ArbolAVL() { if (raiz) delete raiz; }

template < class T >
bool ArbolAVL<T>::esVacio() { return (raiz == NULL); }

template < class T >
T& ArbolAVL<T>::datoRaiz() { return raiz->obtenerDato(); }


template < class T >
int ArbolAVL<T>::obtenerAltura(NodoBinario<T>* nodo) {
  return (nodo == NULL) ? -1 : nodo->obtenerAltura();
}

template < class T >
int ArbolAVL<T>::obtenerBalance(NodoBinario<T>* nodo) {
  if (nodo == NULL) return 0;
  return obtenerAltura(nodo->obtenerHijoIzq()) - obtenerAltura(nodo->obtenerHijoDer());
}


template < class T >
NodoBinario<T>* ArbolAVL<T>::rotacionDerecha(NodoBinario<T>* n2) {
  NodoBinario<T>* n1 = n2->obtenerHijoIzq();
  NodoBinario<T>* T2 = n1->obtenerHijoDer();

  n1->fijarHijoDer(n2);
  n2->fijarHijoIzq(T2);

  n2->fijarAltura(std::max(obtenerAltura(n2->obtenerHijoIzq()), obtenerAltura(n2->obtenerHijoDer())) + 1);
  n1->fijarAltura(std::max(obtenerAltura(n1->obtenerHijoIzq()), obtenerAltura(n1->obtenerHijoDer())) + 1);

  return n1;
}

template < class T >
NodoBinario<T>* ArbolAVL<T>::rotacionIzquierda(NodoBinario<T>* n1) {
  NodoBinario<T>* n2 = n1->obtenerHijoDer();
  NodoBinario<T>* T2 = n2->obtenerHijoIzq();

  n2->fijarHijoIzq(n1);
  n1->fijarHijoDer(T2);

  n1->fijarAltura(std::max(obtenerAltura(n1->obtenerHijoIzq()), obtenerAltura(n1->obtenerHijoDer())) + 1);
  n2->fijarAltura(std::max(obtenerAltura(n2->obtenerHijoIzq()), obtenerAltura(n2->obtenerHijoDer())) + 1);

  return n2;
}

template < class T >
NodoBinario<T>* ArbolAVL<T>::balancear(NodoBinario<T>* nodo) {
  if (nodo == NULL) return nodo;

  nodo->fijarAltura(std::max(obtenerAltura(nodo->obtenerHijoIzq()), obtenerAltura(nodo->obtenerHijoDer())) + 1);
  int balance = obtenerBalance(nodo);

  if (balance > 1) {
    if (obtenerBalance(nodo->obtenerHijoIzq()) >= 0) {
      return rotacionDerecha(nodo); 
    } else {
      nodo->fijarHijoIzq(rotacionIzquierda(nodo->obtenerHijoIzq()));
      return rotacionDerecha(nodo);
    }
  }

  if (balance < -1) {
    if (obtenerBalance(nodo->obtenerHijoDer()) <= 0) {
      return rotacionIzquierda(nodo); 
    } else {
      nodo->fijarHijoDer(rotacionDerecha(nodo->obtenerHijoDer()));
      return rotacionIzquierda(nodo);
    }
  }
  return nodo;
}


template < class T >
void ArbolAVL<T>::insert(T val) {
  bool insertado = false;
  this->raiz = insertar(this->raiz, val, insertado);
}

template < class T >
NodoBinario<T>* ArbolAVL<T>::insertar(NodoBinario<T>* nodo, T val, bool& insertado) {
  if (nodo == NULL) {
    insertado = true;
    return new NodoBinario<T>(val);
  }
  if (val < nodo->obtenerDato()) nodo->fijarHijoIzq(insertar(nodo->obtenerHijoIzq(), val, insertado));
  else if (val > nodo->obtenerDato()) nodo->fijarHijoDer(insertar(nodo->obtenerHijoDer(), val, insertado));
  else return nodo; 

  return balancear(nodo); 
}

template < class T >
void ArbolAVL<T>::erase(T val) {
  bool eliminado = false;
  this->raiz = eliminar(this->raiz, val, eliminado);
}

template < class T >
NodoBinario<T>* ArbolAVL<T>::eliminar(NodoBinario<T>* nodo, T val, bool& eliminado) {
  if (nodo == NULL) return nodo;

  if (val < nodo->obtenerDato()) nodo->fijarHijoIzq(eliminar(nodo->obtenerHijoIzq(), val, eliminado));
  else if (val > nodo->obtenerDato()) nodo->fijarHijoDer(eliminar(nodo->obtenerHijoDer(), val, eliminado));
  else {
    eliminado = true;
    if (nodo->obtenerHijoIzq() == NULL || nodo->obtenerHijoDer() == NULL) {
      NodoBinario<T>* temp = nodo->obtenerHijoIzq() ? nodo->obtenerHijoIzq() : nodo->obtenerHijoDer();
      if (temp == NULL) {
        temp = nodo;
        nodo = NULL;
      } else *nodo = *temp;
      delete temp;
    } else {
      NodoBinario<T>* temp = nodo->obtenerHijoDer();
      while (temp->obtenerHijoIzq() != NULL) temp = temp->obtenerHijoIzq();
      nodo->fijarDato(temp->obtenerDato());
      nodo->fijarHijoDer(eliminar(nodo->obtenerHijoDer(), temp->obtenerDato(), eliminado));
    }
  }
  if (nodo == NULL) return nodo;
  return balancear(nodo);
}


template < class T >
bool ArbolAVL<T>::buscar(T val) {
  NodoBinario<T>* actual = raiz;
  while (actual != NULL) {
    if (val == actual->obtenerDato()) return true;
    actual = (val < actual->obtenerDato()) ? actual->obtenerHijoIzq() : actual->obtenerHijoDer();
  }
  return false;
}

template < class T >
void ArbolAVL<T>::inOrden() { inOrden(raiz); std::cout << std::endl; }
template < class T >
void ArbolAVL<T>::inOrden(NodoBinario<T>* nodo) {
  if (nodo != NULL) {
    inOrden(nodo->obtenerHijoIzq());
    std::cout << nodo->obtenerDato() << " ";
    inOrden(nodo->obtenerHijoDer());
  }
}

template < class T >
std::list<T> ArbolAVL<T>::obtenerInOrden() {
  std::list<T> lista;
  obtenerInOrden(raiz, lista);
  return lista;
}

template < class T >
void ArbolAVL<T>::obtenerInOrden(NodoBinario<T>* nodo, std::list<T>& lista) {
  if (nodo != NULL) {
    obtenerInOrden(nodo->obtenerHijoIzq(), lista);
    lista.push_back(nodo->obtenerDato());
    obtenerInOrden(nodo->obtenerHijoDer(), lista);
  }
}