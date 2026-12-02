#include "napoli.h"
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

static bool idVentaUsado[100000] = {false};

Centro::Centro()
{
    string localidades[20] = {"Mostoles", "Alcala", "Leganes", "Fuenlabrada", "Getafe", "Alcorcon", "Torrejon", "Parla",
                              "Alcobendas", "Coslada", "Pozuelo", "Rivas", "Valdemoro", "Majadahonda", "Aranjuez", "Arganda",
                              "Boadilla", "Pinto", "Colmenar", "Tres Cantos"
                             };
    id_centro = 100 + (rand() % 900);
    localidad = localidades[rand() % 20];
    lista_ventas = new Lista();
}

Venta::Venta()
{
    id_centro = 0;
    id_venta = "";
    cod_pizza = "";
    categoria = "";
    unidades = 0;
    fecha_venta = "";
}

Venta::Venta(int centro)
{
    id_centro = centro;

    int numVenta;
    do
    {
        numVenta = rand() % 100000;
    }
    while (idVentaUsado[numVenta]);
    idVentaUsado[numVenta] = true;

    string digitos = to_string(numVenta);
    while (digitos.length() < 5)
    {
        digitos = "0" + digitos;
    }
    id_venta = "V" + digitos;

    string codigos[8] = {"NP01", "NP02", "NP03", "NP04", "NP05", "NP06", "NP07", "NP08"};
    string categorias[8] =
    {
        "Tradicional", "Tradicional",
        "Carne",       "Carne",
        "Verduras",    "Verduras",
        "Quesos",      "Quesos"
    };

    int idxPizza = rand() % 8;
    cod_pizza = codigos[idxPizza];
    categoria = categorias[idxPizza];

    unidades = 1 + (rand() % 20);

    int diasMes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int mes = 1 + (rand() % 12);
    int dia = 1 + (rand() % diasMes[mes - 1]);

    string diaStr = (dia < 10) ? ("0" + to_string(dia)) : to_string(dia);
    string mesStr = (mes < 10) ? ("0" + to_string(mes)) : to_string(mes);
    fecha_venta = diaStr + "-" + mesStr + "-2026";
}
