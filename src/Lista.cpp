#include <iostream>
#include "Lista.h"

using namespace std;

Lista::Lista()
{
    cabeza = actual = final = NULL;
}

Lista::~Lista()
{
    pnodo aux;
    while(cabeza)
    {
        aux = cabeza;
        cabeza = cabeza->siguiente;
        delete aux;
    }
    actual = NULL;
    final = NULL;
}

void Lista::insertarNodo(Venta v)
{
    pnodo aux;

    if (listaVacia())
    {
        cabeza = new NodoLista(v, NULL);
        final = cabeza;
    }
    else
    {
        aux = new NodoLista(v, NULL);
        final->siguiente = aux;
        final = aux;
    }
}

void Lista::borrarNodo(string id_venta)
{
    if (listaVacia()) return;

    pnodo anterior = NULL;
    actual = cabeza;

    while (actual->valor.id_venta != id_venta && (actual->siguiente) != NULL)
    {
        anterior = actual;
        actual = actual->siguiente;
    }

    if (actual->valor.id_venta == id_venta)
    {
        if (actual == cabeza)
        {
            cabeza = actual->siguiente;
            if (cabeza == NULL) final = NULL;
        }
        else
        {
            anterior->siguiente = actual->siguiente;
            if (actual == final)
            {
                final = anterior;
            }
        }
        actual->siguiente = NULL;
        delete actual;
        actual = NULL;
    }
}


bool Lista::listaVacia()
{
    return cabeza == NULL;
}

void Lista::esCabeza()
{
    actual = cabeza;
}

void Lista::esFinal()
{
    esCabeza();
    if(!listaVacia())
        while(actual->siguiente)
            esSiguiente();
}

void Lista::esSiguiente()
{
    if(actual) actual = actual->siguiente;
}

bool Lista::esActual()
{
    return actual != NULL;
}

Venta Lista::valorActual()
{
    return actual->valor;
}

void Lista::recorrerLista()
{
    pnodo aux;
    aux = cabeza;

    while(aux)
    {
        cout << "[" << aux->valor.id_venta
             << " | " << aux->valor.cod_pizza
             << " | " << aux->valor.categoria
             << " | " << aux->valor.unidades
             << " | " << aux->valor.fecha_venta << "]" << endl;
        aux = aux->siguiente;
    }
    cout << endl;
}

int Lista::contarElementos()
{
    int total = 0;
    pnodo aux = cabeza;
    while (aux)
    {
        total++;
        aux = aux->siguiente;
    }
    return total;
}

Venta* Lista::buscar(string id_venta)
{
    Venta* encontrada = NULL;
    pnodo aux = cabeza;
    while (aux != NULL && encontrada == NULL)
    {
        if (aux->valor.id_venta == id_venta)
        {
            encontrada = &aux->valor;
        }
        aux = aux->siguiente;
    }
    return encontrada;
}
