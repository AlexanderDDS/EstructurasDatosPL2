#include <iostream>
#include <ctime>
#include <cstdlib>
#include <string>
#include "napoli.h"
#include "NodoABB.h"
#include "ABB.h"

#define N_CENTROS 10
#define N_VENTAS 30

using namespace std;

ABB arbolCentros;

int leerEnteroSeguro(string mensaje)
{
    int numero;
    cout << mensaje;
    while (!(cin >> numero))
    {
        cout << ">> Debe introducir un numero: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    return numero;
}

string alinear(string texto, int ancho)
{
    if (texto.length() >= ancho)
    {
        return texto;
    }
    return string(ancho - texto.length(), ' ') + texto;
}

bool localidadYaUsada(string loc, string usadas[], int cantidad)
{
    for (int i = 0; i < cantidad; ++i)
    {
        if (usadas[i] == loc)
        {
            return true;
        }
    }
    return false;
}

void imprimirCentroResumen(Centro& c)
{
    int numVentas = 0;
    if (c.lista_ventas != NULL)
    {
        numVentas = c.lista_ventas->contarElementos();
    }

    cout << "ID: " << c.id_centro << "  "
         << "Localidad: " << alinear(c.localidad, 20) << "  "
         << "Num ventas: " << numVentas
         << endl;
}

void creacion_inicial()
{
    srand(static_cast<unsigned int>(time(NULL)));
    int idsCentros[N_CENTROS];
    string localidadesUsadas[N_CENTROS];
    bool idUsado[1000] = {false};

    cout << "Creando el ABB con " << N_CENTROS << " centros:" << endl;

    for (int i = 0; i < N_CENTROS; ++i)
    {
        Centro c;
        while (idUsado[c.id_centro] || localidadYaUsada(c.localidad, localidadesUsadas, i))
        {
            c = Centro();
        }

        idUsado[c.id_centro] = true;
        idsCentros[i] = c.id_centro;
        localidadesUsadas[i] = c.localidad;

        arbolCentros.insertar(c);
    }

    cout << "Arbol inicial:" << endl;
    arbolCentros.inOrden(imprimirCentroResumen, NULL, true);

    Venta ventasNuevas[N_VENTAS];
    cout << "\nVentas nuevas:" << endl;
    cout << "|" << alinear("ID Centro |", 12)
         << alinear("ID Venta |", 11)
         << alinear("Pizza |", 10)
         << alinear("Categoria |", 14)
         << alinear("Unidades |", 12)
         << alinear("Fecha |", 14)
         << endl;
    cout << string(73, '-') << endl;
    for (int i = 0; i < N_VENTAS; ++i)
    {
        int centroElegido = idsCentros[rand() % N_CENTROS];
        ventasNuevas[i] = Venta(centroElegido);

        cout << "|" << alinear(to_string(ventasNuevas[i].id_centro)+" |", 12)
             << alinear(ventasNuevas[i].id_venta+" |", 11)
             << alinear(ventasNuevas[i].cod_pizza+" |", 10)
             << alinear(ventasNuevas[i].categoria+" |", 14)
             << alinear(to_string(ventasNuevas[i].unidades)+" |", 12)
             << alinear(ventasNuevas[i].fecha_venta+" |", 14)
             << endl;
    }

    cout << "Pulse Enter para distribuir las ventas" << endl;
    cin.get();

    for (int i = 0; i < N_VENTAS; ++i)
    {
        Centro* destino = arbolCentros.buscar(ventasNuevas[i].id_centro);
        if (destino != NULL && destino->lista_ventas != NULL)
        {
            destino->lista_ventas->insertarNodo(ventasNuevas[i]);
        }
    }

    cout << "\nResumen tras distribuir ventas:" << endl;
    arbolCentros.inOrden(imprimirCentroResumen, NULL, true);
}

void insertar_centro()
{
    int idNuevo;
    do
    {
        idNuevo = leerEnteroSeguro(">> Introduzca el ID del centro (3 cifras, 100-999): ");
        if (idNuevo < 100 || idNuevo > 999)
        {
            cout << ">> Error: el ID del centro debe tener 3 cifras (entre 100 y 999)." << endl;
        }
        if (arbolCentros.buscar(idNuevo) != NULL)
        {
            cout << ">> Error: ya existe un centro con el ID " << idNuevo << endl;
        }
    }
    while (idNuevo < 100 || idNuevo > 999 || arbolCentros.buscar(idNuevo) != NULL);

    string localidadNueva;
    cout << ">> Introduzca la localidad del centro: ";
    cin.ignore(1000, '\n');
    getline(cin, localidadNueva);

    Centro nuevoCentro;
    nuevoCentro.id_centro = idNuevo;
    nuevoCentro.localidad = localidadNueva;
    nuevoCentro.lista_ventas = new Lista();

    arbolCentros.insertar(nuevoCentro);
    cout << ">> Centro " << idNuevo << " (" << localidadNueva << ") insertado correctamente con su lista de ventas vacia." << endl;
}

void mostrar_ventas()
{
    int idBuscado = leerEnteroSeguro(">> Introduzca el ID del centro: ");
    Centro* centroEncontrado = arbolCentros.buscar(idBuscado);

    if (centroEncontrado == NULL)
    {
        cout << ">> No existe ningun centro con el ID " << idBuscado << "." << endl;
    }
    else
    {
        cout << "\nCENTRO " << centroEncontrado->id_centro << " - " << centroEncontrado->localidad << endl;

        if (centroEncontrado->lista_ventas == NULL || centroEncontrado->lista_ventas->listaVacia())
        {
            cout << ">> La lista de ventas de este centro esta vacia." << endl;
        }
        else
        {
            centroEncontrado->lista_ventas->recorrerLista();
        }

    }
}

void borrar_centro(){
    int idBuscado = leerEnteroSeguro(">> Introduzca el ID del centro: ");
    Centro* centroEncontrado = arbolCentros.buscar(idBuscado);
    if (centroEncontrado == NULL)
    {
        cout << ">> No existe ningun centro con el ID " << idBuscado << "." << endl;
    }else{
        arbolCentros.borrar(idBuscado);
        cout << ">> Se ha borrado el centro con el ID " << idBuscado << "." << endl;
    }

}

void buscar_venta()
{
    string idBuscado;
    cout << ">> Introduzca el ID de la venta (ej. V21508): ";
    cin >> idBuscado;

    Venta *ventaEncontrada;
    Centro *centroEncontrado = arbolCentros.buscarPorVenta(idBuscado, ventaEncontrada, NULL, true);

    if (centroEncontrado == NULL)
    {
        cout << ">> No existe ninguna venta con el ID " << idBuscado << "." << endl;
    }
    else
    {
        cout << "\nVENTA ENCONTRADA" << endl;
        cout << "----------------------------------------------" << endl;
        cout << "Centro    : " << centroEncontrado->id_centro << " - " << centroEncontrado->localidad << endl;
        cout << "ID Venta  : " << ventaEncontrada->id_venta << endl;
        cout << "Pizza     : " << ventaEncontrada->cod_pizza << endl;
        cout << "Categoria : " << ventaEncontrada->categoria << endl;
        cout << "Unidades  : " << ventaEncontrada->unidades << endl;
        cout << "Fecha     : " << ventaEncontrada->fecha_venta << endl;
    }
}

void extraer_venta()
{

}

void mostrar_menu()
{
    cout << "BIENVENIDO A PIZZA NAPOLI" << endl;
    int op;
    do
    {
        cout << "1. Insertar un centro" << endl;
        cout << "2. Borrar un centro" << endl;
        cout << "3. Mostrar las ventas de un centro" << endl;
        cout << "4. Buscar una venta" << endl;
        cout << "5. Extraer una venta" << endl;
        cout << "6. Trasladar una venta a otro centro" << endl;
        cout << "7. Mostrar estadísticas de los centros" << endl;
        cout << "8. Generar y distribuir nuevas ventas" << endl;
        cout << "0. Salir del programa" << endl;
        cout << "----------------------------------------------" << endl;
        op = leerEnteroSeguro(">> Seleccione una opcion: ");
        cout << endl;

        switch(op)
        {
        case 1:
        {
            insertar_centro();
            break;
        }
        case 2:
        {
            borrar_centro();
            break;
        }
        case 3:
        {
            mostrar_ventas();
            break;
        }
        case 4:
        {
            buscar_venta();
            break;
        }
        case 5:
        {
            extraer_venta();
            break;
        }
        case 6:
        {

            break;
        }
        case 7:
        {

            break;
        }
        case 8:
        {

            break;
        }
        case 0:
            cout << ">> Saliendo..." << endl;
            break;
        default:
            cout << ">> Opcion no valida. Intente de nuevo." << endl;

        }
    }
    while(op!=0);
}

int main()
{
    creacion_inicial();
    mostrar_menu();
    return 0;
}
