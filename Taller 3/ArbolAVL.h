#ifndef __ARBOLAVL_H__
#define __ARBOLAVL_H__

#include "NodoBinario.h"
#include <list>

using namespace std;

template < class T >
class ArbolAVL {
  protected:
    NodoBinario<T> *raiz;

  public:
    ArbolAVL();
    ~ArbolAVL();
    bool esVacio();
    T& datoRaiz();
    int altura();
    int tamano();
    void insert(T val);
    void erase(T val);
    bool buscar(T val);
    void nivelOrden();
    void inordenEnLista(list<T>& lista);

  protected:
    int obtenerAltura(NodoBinario<T>* nodo);
    int obtenerBalance(NodoBinario<T>* nodo);
    NodoBinario<T>* balancear(NodoBinario<T>* nodo);
    NodoBinario<T>* rotacionDerecha(NodoBinario<T>* n2);
    NodoBinario<T>* rotacionIzquierda(NodoBinario<T>* n1);
    
    // Auxiliares recursivas
    NodoBinario<T>* insertar(NodoBinario<T>* nodo, T val, bool& insertado);
    NodoBinario<T>* eliminar(NodoBinario<T>* nodo, T val, bool& eliminado);
    int tamano(NodoBinario<T>* nodo);
};

#include "ArbolAVL.hxx"
#endif