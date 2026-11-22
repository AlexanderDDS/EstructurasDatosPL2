#include "NodoABB.h"

NodoABB::NodoABB(Centro cent, NodoABB *izq, NodoABB *der)
{
    centro = cent;
    izquierdo = izq;
    derecho = der;
}
