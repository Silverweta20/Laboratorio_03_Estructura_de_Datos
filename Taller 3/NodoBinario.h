#ifndef __NODOBINARIO_H__
#define __NODOBINARIO_H__

#include <iostream>

using namespace std;

template < class T >
class NodoBinario {
  protected:
    T dato;
    NodoBinario<T> *hijoIzq;
    NodoBinario<T> *hijoDer;
    int altura;

  public:
    NodoBinario();
    NodoBinario(T& val);
    ~NodoBinario();
    T& obtenerDato();
    void fijarDato(T& val);
    NodoBinario<T>* obtenerHijoIzq();
    NodoBinario<T>* obtenerHijoDer();
    void fijarHijoIzq(NodoBinario<T>* izq);
    void fijarHijoDer(NodoBinario<T>* der);
    int obtenerAltura();
    void fijarAltura(int alt);
    bool esHoja();
    void inOrden(list<T>& lista);
};

#include "NodoBinario.hxx"
#endif