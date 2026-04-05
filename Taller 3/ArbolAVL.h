#ifndef __ARBOLAVL_H__
#define __ARBOLAVL_H__

#include "NodoBinario.h"
#include <list>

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
    void inOrden();
    void nivelOrden();
    std::list<T> obtenerInOrden();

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
    void inOrden(NodoBinario<T>* nodo);
    void obtenerInOrden(NodoBinario<T>* nodo, std::list<T>& lista);
};

#include "ArbolAVL.hxx"
#endif