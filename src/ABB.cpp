#include "ABB.h"

using namespace std;

//Destructor
ABB::~ABB()
{
    podar(raiz);
}

//Árbol vacío
bool ABB::vacio(NodoABB *r)
{
    return r==NULL;
}

//Nodo es de tipo hoja
bool ABB::esHoja(NodoABB *r)
{
    return !r->derecho && !r->izquierdo;
}

//Coloca el nodo actual en raíz
void ABB::irRaiz()
{
    actual = raiz;
}

// Poda: borrar todos los nodos a partir de uno incluido
void ABB::podar(NodoABB* &nodo)
{
    // Algoritmo recursivo, recorrido en postorden
    if(nodo)
    {
        podar(nodo->izquierdo); // Podar izquierdo
        podar(nodo->derecho);   // Podar derecho
        delete nodo;            // Eliminar nodo
        nodo = NULL;
    }
}

// Insertar un int en el árbol ABB
void ABB::insertar(const Centro dat)
{
    NodoABB *padre = NULL;

    actual = raiz;
    // Buscar el int en el árbol, manteniendo un puntero al nodo padre
    while(!vacio(actual) && dat.id_centro != actual->centro.id_centro)
    {
        padre = actual;
        if(dat.id_centro > actual->centro.id_centro) actual = actual->derecho;
        else if(dat.id_centro < actual->centro.id_centro) actual = actual->izquierdo;
    }

    // Si se ha encontrado el elemento, regresar sin insertar
    if(!vacio(actual)) return;
    // Si padre es NULL, entonces el árbol estaba vacío, el nuevo nodo será
    // el nodo raiz
    if(vacio(padre)) raiz = new NodoABB(dat);
    // Si el int es menor que el que contiene el nodo padre, lo insertamos
    // en la rama izquierda
    else if(dat.id_centro < padre->centro.id_centro) padre->izquierdo = new NodoABB(dat);
    // Si el int es mayor que el que contiene el nodo padre, lo insertamos
    // en la rama derecha
    else if(dat.id_centro > padre->centro.id_centro) padre->derecho = new NodoABB(dat);
}

// Eliminar un elemento de un árbol ABB
void ABB::borrar(const int idCentro)
{
    NodoABB *padre = NULL;
    NodoABB *nodo;
    Centro aux;

    actual = raiz;
    // Mientras sea posible que el valor esté en el árbol
    while(!vacio(actual))
    {
        if(idCentro == actual->centro.id_centro)   // Si el valor está en el nodo actual
        {
            if(esHoja(actual))   // Y si además es un nodo hoja: lo borramos
            {
                if(padre)  // Si tiene padre (no es el nodo raiz)
                {
                    // Anulamos el puntero que le hace referencia
                    if(padre->derecho == actual) padre->derecho = NULL;
                    else if(padre->izquierdo == actual) padre->izquierdo = NULL;
                }
                else raiz=NULL;

                delete actual; // Borrar el nodo
                actual = NULL;
                return;
            }
            else   // Si el valor está en el nodo actual, pero no es hoja
            {
                // Buscar nodo
                padre = actual;
                // Buscar nodo más izquierdo de rama derecha
                if(actual->derecho)
                {
                    nodo = actual->derecho;
                    while(nodo->izquierdo)
                    {
                        padre = nodo;
                        nodo = nodo->izquierdo;
                    }
                }
                // O buscar nodo más derecho de rama izquierda
                else
                {
                    nodo = actual->izquierdo;
                    while(nodo->derecho)
                    {
                        padre = nodo;
                        nodo = nodo->derecho;
                    }
                }
                // Intercambiar valores de no a borrar u nodo encontrado
                // y continuar, cerrando el bucle. El nodo encontrado no tiene
                // por qué ser un nodo hoja, cerrando el bucle nos aseguramos
                // de que sólo se eliminan nodos hoja.
                aux = actual->centro;
                actual->centro = nodo->centro;
                nodo->centro = aux;
                actual = nodo;
            }
        }
        else   // Todavía no hemos encontrado el valor, seguir buscándolo
        {
            padre = actual;
            if(idCentro > actual->centro.id_centro) actual = actual->derecho;
            else if(idCentro < actual->centro.id_centro) actual = actual->izquierdo;
        }
    }
}

// Recorrido de árbol en inorden, aplicamos la función func, que tiene
// el prototipo:
// void func(Centro&);
void ABB::inOrden(void (*func)(Centro&), NodoABB *nodo, bool r)
{
    if (raiz==NULL)
    {
        cout<<"Arbol vacio"<<endl;
        return;
    }
    if(r) nodo = raiz;
    if(nodo->izquierdo) inOrden(func, nodo->izquierdo, false);
    func(nodo->centro);
    if(nodo->derecho) inOrden(func, nodo->derecho, false);
}

// Recorrido de árbol en preorden, aplicamos la función func, que tiene
// el prototipo:
// void func(Centro&);
void ABB::preOrden(void (*func)(Centro&), NodoABB *nodo, bool r)
{
    if (raiz==NULL)
    {
        cout<<"Arbol vacio"<<endl;
        return;
    }
    if(r) nodo = raiz;
    func(nodo->centro);
    if(nodo->izquierdo) preOrden(func, nodo->izquierdo, false);
    if(nodo->derecho) preOrden(func, nodo->derecho, false);
}

// Recorrido de árbol en postorden, aplicamos la función func, que tiene
// el prototipo:
// void func(Centro&);
void ABB::postOrden(void (*func)(Centro&), NodoABB *nodo, bool r)
{
    if (raiz==NULL)
    {
        cout<<"Arbol vacio"<<endl;
        return;
    }
    if(r) nodo = raiz;
    if(nodo->izquierdo) postOrden(func, nodo->izquierdo, false);
    if(nodo->derecho) postOrden(func, nodo->derecho, false);
    func(nodo->centro);
}

// Buscar un centro por id_centro y devolver un puntero al Centro dentro del árbol
Centro* ABB::buscar(const int idCentro)
{
    actual = raiz;

    // Todavía puede aparecer, ya que quedan nodos por mirar
    while (!vacio(actual))
    {
        if (idCentro == actual->centro.id_centro) return &(actual->centro); // centro encontrado
        else if (idCentro > actual->centro.id_centro) actual = actual->derecho; // Seguir
        else if (idCentro < actual->centro.id_centro) actual = actual->izquierdo;
    }
    return NULL; // No está en árbol
}

// Calcular la altura del nodo que contiene el id_centro indicado
int ABB::altura(const int idCentro)
{
    int alt = 0;
    actual = raiz;

    // Todavía puede aparecer, ya que quedan nodos por mirar
    while(!vacio(actual))
    {
        if(idCentro == actual->centro.id_centro) return alt; // centro encontrado
        else
        {
            alt++; // Incrementamos la altura, seguimos buscando
            if (idCentro > actual->centro.id_centro) actual = actual->derecho;
            else if (idCentro < actual->centro.id_centro) actual = actual->izquierdo;
        }
    }
    return -1; // No está en árbol
}

// Contar el número de nodos
const int ABB::numeroNodos()
{
    contador = 0;

    auxContador(raiz); // FUnción auxiliar
    return contador;
}

// Función auxiliar para contar nodos. Función recursiva de recorrido en
//   preorden, el proceso es aumentar el contador
void ABB::auxContador(NodoABB *nodo)
{
    if (nodo)
    {
        contador++;  // Otro nodo
        // Continuar recorrido
        if(nodo->izquierdo) auxContador(nodo->izquierdo);
        if(nodo->derecho)   auxContador(nodo->derecho);
    }
}

// Calcular la altura del árbol, que es la altura del nodo de mayor altura.
const int ABB::alturaArbol()
{
    alturaMax = 0;

    auxAltura(raiz, 0);
    return alturaMax;
}

// Función auxiliar para calcular altura. Función recursiva de recorrido en
// postorden, el proceso es actualizar la altura sólo en nodos hojas de mayor
// altura de la máxima actual
void ABB::auxAltura(NodoABB *nodo, int a)
{
    if (nodo)
    {
        // Recorrido postorden
        if(nodo->izquierdo) auxAltura(nodo->izquierdo, a+1);
        if(nodo->derecho)   auxAltura(nodo->derecho, a+1);
        // Proceso, si es un nodo hoja, y su altura es mayor que la actual del
        // árbol, actualizamos la altura actual del árbol
        if(esHoja(nodo) && a > alturaMax) alturaMax = a;
    }
}

// Función de prueba para recorridos del árbol
void mostrar(Centro &c)
{
    cout << c.id_centro << " (" << c.localidad << "), ";
}

//Función recursiva que busca una venta en el árbol. Si encuentra la venta en uno de los nodos (centros), la asigna a un puntero que recibió como
//parámetro, y devuelve el centro.
Centro* ABB::buscarPorVenta(string idVenta, Venta* &ventaEncontrada, NodoABB *nodo, bool r)
{
    if (raiz == NULL)
    {
        cout<<"Arbol vacio"<<endl;
        return NULL;
    }
    if(r) nodo = raiz;
    if (nodo == NULL) return NULL;
    // Buscar en la lista de ventas del centro actual
    if (nodo->centro.lista_ventas != NULL)
    {
        ventaEncontrada = nodo->centro.lista_ventas->buscar(idVenta);
        if (ventaEncontrada != NULL)
        {
            return &(nodo->centro);
        }
    }

    // Si no está, buscar en el subárbol izquierdo
    if(nodo->izquierdo)
    {
        Centro* encontradoIzq = buscarPorVenta(idVenta, ventaEncontrada, nodo->izquierdo, false);
        if (encontradoIzq != NULL)
        {
            return encontradoIzq;
        }
    }
    // Si tampoco está, buscar en el subárbol derecho
    if (nodo->derecho)
    {
        Centro* encontradoDer = buscarPorVenta(idVenta, ventaEncontrada, nodo->derecho, false);
        if (encontradoDer != NULL)
        {
            return encontradoDer;
        }
    }

    return NULL;
}
