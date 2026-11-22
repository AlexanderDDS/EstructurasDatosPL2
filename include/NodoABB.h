#ifndef NODOABB_H
#define NODOABB_H

#include "napoli.h"

class NodoABB
{
    private:
        // Miembros:
        Centro centro;
        NodoABB *izquierdo;
        NodoABB *derecho;
        friend class ABB;

    public:
        // Constructor:
        NodoABB(Centro cent, NodoABB *izq = NULL, NodoABB *der = NULL);

};

#endif
