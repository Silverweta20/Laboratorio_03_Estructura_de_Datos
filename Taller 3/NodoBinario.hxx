#ifndef NODOBINARIO_HXX
#define NODOBINARIO_HXX

#include "NodoBinario.h"

template < class T >
NodoBinario<T>::NodoBinario() {
  this->hijoIzq = NULL;
  this->hijoDer = NULL;
  this->altura = 0;
}

template < class T >
NodoBinario<T>::NodoBinario(T& val) {
  this->dato = val;
  this->hijoIzq = NULL;
  this->hijoDer = NULL;
  this->altura = 0;
}

template < class T >
NodoBinario<T>::~NodoBinario() {
  if (this->hijoIzq != NULL) { 
    delete this->hijoIzq; 
    this->hijoIzq = NULL; 
  }
  if (this->hijoDer != NULL) { 
    delete this->hijoDer; 
    this->hijoDer = NULL; 
  }
}

template < class T >
T& NodoBinario<T>::obtenerDato() { return this->dato; }

template < class T >
void NodoBinario<T>::fijarDato(T& val) { this->dato = val; }

template < class T >
NodoBinario<T>* NodoBinario<T>::obtenerHijoIzq() { return this->hijoIzq; }

template < class T >
NodoBinario<T>* NodoBinario<T>::obtenerHijoDer() { return this->hijoDer; }

template < class T >
void NodoBinario<T>::fijarHijoIzq(NodoBinario<T>* izq) { this->hijoIzq = izq; }

template < class T >
void NodoBinario<T>::fijarHijoDer(NodoBinario<T>* der) { this->hijoDer = der; }

template < class T >
int NodoBinario<T>::obtenerAltura() { return this->altura; }

template < class T >
void NodoBinario<T>::fijarAltura(int alt) { this->altura = alt; }

template < class T >
bool NodoBinario<T>::esHoja() {
  return (this->hijoIzq == NULL && this->hijoDer == NULL);
}

template <class T>
void NodoBinario<T>::inOrden(list<T>& lista) {
    if(this->hijoIzq != NULL)
        this->hijoIzq->inOrden(lista);
    lista.push_back(this->dato);
    if(this->hijoDer != NULL)
        this->hijoDer->inOrden(lista);
}

#endif