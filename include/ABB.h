#ifndef ABB_H
#define ABB_H
#include "NodoABB.h"
#include <iostream>

class ABB
{
    private:
        // Punteros de la lista, para cabeza y nodo actual:
        NodoABB *raiz;
        NodoABB *actual;
        int contador;
        int alturaMax;

    public:
        // Constructor y destructor básicos:
        ABB() : raiz(NULL), actual(NULL), contador(0), alturaMax(0) {}
        ~ABB();
         // Insertar en árbol ordenado:
        void insertar(const Centro dat);
        // Borrar un elemento del árbol:
        void borrar(const int idCentro);
        // Función de búsqueda:
        Centro* buscar(const int idCentro);
        // Comprobar si el árbol está vacío:
        bool vacio(NodoABB *r);
        // Comprobar si es un nodo hoja:
        bool esHoja(NodoABB *r);
        // Contar número de nodos:
        const int numeroNodos();
        const int alturaArbol();
        // Calcular altura de un int:
        int altura(const int idCentro);
        // Moverse al nodo raiz:
        void irRaiz();
        // Aplicar una función a cada elemento del árbol:
        void inOrden(void (*func)(Centro&), NodoABB *nodo=NULL, bool r=true);
        void preOrden(void (*func)(Centro&), NodoABB *nodo=NULL, bool r=true);
        void postOrden(void (*func)(Centro&), NodoABB *nodo=NULL, bool r=true);
        Centro* buscarVenta(std::string idVenta, Venta &ventaEncontrada);

    private:
        // Funciones auxiliares
        void podar(NodoABB* &);
        void auxContador(NodoABB*);
        void auxAltura(NodoABB*, int);
        Centro* auxBuscarVenta(NodoABB *nodo, std::string idVenta, Venta &ventaEncontrada);
};

#endif
