#ifndef LISTA_H
#define LISTA_H
#include <string>
#include "NodoLista.h"
#include "napoli.h"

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
    Venta* buscar(std::string id_venta);
};

#endif
