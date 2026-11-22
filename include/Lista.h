#ifndef LISTA_H
#define LISTA_H
#include <string>
#include "NodoLista.h"

class NodoLista;
typedef NodoLista *pnodo;

class Lista
{
private:
    pnodo cabeza, actual, final;

public:
    Lista();
    ~Lista();

    void insertarNodo(Venta v);
    void borrarNodo(std::string id_venta);
    bool listaVacia();
    void esCabeza();
    void esFinal();
    void esSiguiente();
    bool esActual();
    Venta valorActual();
    void recorrerLista();
    int contarElementos();
    bool buscarVenta(std::string id_venta,Venta &encontrada);
};

#endif
