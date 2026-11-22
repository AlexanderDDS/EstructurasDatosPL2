#ifndef NAPOLI_H_INCLUDED
#define NAPOLI_H_INCLUDED

#include <string>

class Lista;

struct Centro
{
    int id_centro;
    std::string localidad;
    Lista* lista_ventas;

    Centro();
};

struct Venta
{
    int id_centro;
    std::string id_venta;
    std::string cod_pizza;
    std::string categoria;
    int unidades;
    std::string fecha_venta;

    Venta();
    Venta(int centro);
};

#include "Lista.h"

#endif
