/**
Estudiantes:
- Bocanegra Santillan Regina María - 11795
- Domínguez Sarmiento Angel Gabriel - 11996
- García Romero Fernando - 12121
- Hernández Ruiz Mauricio - 12219
 */

#include "avion.h"
#include <iostream>

using namespace std;

//Inicializar el contstructor
AvionC::AvionC() : primero(NULL), ultimo(NULL), iElementos(0) {}

//Función para agregar aviones por medio de listas enlazadas

void AvionC::agregarAvion() {
    Nodo* nuevo = new Nodo();

    //Si el elemento nuevo es NULL
    if(!nuevo) {
        cout << "\nError: Memoria no disponible" << endl;
        return;
    }

    //Datos de la aeronave
    cout << "\nNuevo elemento" << endl;

    cout << "Fabricante: ";
    cin >> nuevo->fabricante;

    cout << "Modelo: ";
    cin >> nuevo->modelo;

    cout << "Número de Serie: ";
    cin >> nuevo->serie;

    do{
    cout << endl;
    cout << "Distancia (Millas Nauticas): ";
    cin >> nuevo->distancia;

    cout << "Velocidad promedio (Nudos): ";
    cin >> nuevo->velocidad;

    cout << "Consumo (gal/h): ";
    cin >> nuevo->consumo;

    if(nuevo->distancia<=0 || nuevo->velocidad<=0 || nuevo->consumo<=0){
        cout << "\n Valores inválidos, intenta nuevamente \n";
    }

    }while(nuevo->distancia<=0 || nuevo->velocidad<=0 || nuevo->consumo<=0);

    //Cada nuevo elemento apuntara a Null, es decir, se agrega al último
    nuevo->siguiente = NULL;

    //Si el primer elemento esta vacío y el último también, el nuevo elemento será el primero y el último
    if (primero == NULL) {
        primero = nuevo;
        ultimo = nuevo;
    //Si ya existe un elemento al inicio, el nuevo se hace último
    } else {
        ultimo->siguiente = nuevo;
        ultimo = nuevo;
    }
}

//Función para mostrar los aviones por medio de listas enlazadas
void AvionC::mostrarAviones() const {

    //Utilizar un nodo auxiliar para recorrer la lista
    Nodo* auxiliar = primero;
    int i=0;

    //Mientras no llegué al fin de la lista
    while(auxiliar != NULL) {
        //Calcular el tiempo en vuelo
        float tiempoVuelo = (auxiliar->velocidad != 0) ? auxiliar->distancia / auxiliar->velocidad : 0;
        //Calcular el consumo total
        float consumo =(tiempoVuelo * auxiliar->consumo)+5;
        cout << endl;
        cout << "\n--- Datos del Avión " << i+1 << " ---" << endl;
        cout << "Fabricante: " << auxiliar->fabricante << endl;
        cout << "Modelo: " << auxiliar->modelo << endl;
        cout << "Serie: " << auxiliar->serie << endl;
        cout << "Distancia: " << auxiliar->distancia << " Millas náuticas" << endl;
        cout << "Velocidad: " << auxiliar->velocidad << " nudos" << endl;
        cout << "Consumo por hora: " << auxiliar->consumo << " gal/h" << endl;
        printf("Tiempo de vuelo: %.2f horas \n", tiempoVuelo);
        printf("Consumo total: %.2f galones \n", consumo);
        //Pasar al siguiente elemento
        auxiliar = auxiliar->siguiente;
        i++;
    }

    cout << "\n";
    cout << "Hay " << i << " aviones registrados" << endl;

}

//Función para ordenar los datos por el método burbuja
void AvionC::Burbuja() {
    // Verifica si la lista está vacía o tiene un solo elemento
    // Si es así, no hay nada que ordenar y salimos de la función
    if (primero == NULL || primero->siguiente == NULL) {
        return;
    }
    // Declaramos una bandera para controlar si hubo intercambios
    bool flag;

    do {
        // Inicializamos la bandera como falsa al inicio de cada pasada
        flag = false;
        Nodo* auxiliar = primero;
    // Puntero para mantener referencia al nodo anterior (inicialmente NULL)
        Nodo* anterior = NULL;

        // Mientras no lleguemos al final de la lista
        while (auxiliar->siguiente != NULL) {
            // Comparamos la distancia del nodo auxiliar con el siguiente
            if (auxiliar->distancia > auxiliar->siguiente->distancia) {
                // Intercambiar nodos

                // Guardamos referencia al nodo siguiente
                Nodo* temp = auxiliar->siguiente;
                // El auxiliar ahora apunta al siguiente del siguiente.
                auxiliar->siguiente = temp->siguiente;
                // El siguiente ahora apunta al auxiliar, es decir se intercambia al inicio.
                temp->siguiente = auxiliar;

                if (anterior == NULL) {
                    // Si no hay anterior, el primero cambia.
                    primero = temp;
                } else {
                    // El anterior ahora apunta al nodo movido.
                    anterior->siguiente = temp;
                }

                if (auxiliar->siguiente == NULL) {
                    // Si el auxiliar ahora es el último, actualiza `ultimo`.
                    ultimo = auxiliar;
                }

                // Avanza el puntero anterior.
                anterior = temp;
                flag = true; // Marca que hubo un intercambio.
            } else {
                 // Avanza el anterior.
                anterior = auxiliar;
                // Avanza el auxiliar
                auxiliar = auxiliar->siguiente;
            }
        }
    } while (flag); // Repite hasta que no haya más intercambios.
}

// Función para eliminar un elemento
void AvionC::eliminarAvion(){
    // Si la lista esta vacía
    if(primero == NULL){
        printf("\nLa lista está vacía\n");
        return;
    }
    // Eliminar un elemento por número de serie
    int NoSerie, i;
    Nodo *auxiliar;
    Nodo *anterior = NULL;
    bool flag = false;

    cout << "\nEscribe el No. Serie que quieres borrar: ";
    cin >> NoSerie;

    i = 0;
    auxiliar = primero;

    // Recorrer la lista
    while(auxiliar != NULL){
        i++;
        //Si se encuentra el NoSerie a borrar
        if(auxiliar->serie == NoSerie){
            // Caso 1: Borrar el primer elemento
            if(i == 1){
                //Hacer primero al que apunta primero
                primero = primero->siguiente;
                // Si existe un solo elemento hace al último y primero NULL
                if(primero == NULL){
                    ultimo = NULL;
                }
                // Borrar la memoria de auxiliar
                free(auxiliar);
                iElementos--;
                // Se encuentra aquí
                flag = true;
                break;
            }

            // Caso 2: Borrar elemento intermedio o último
            anterior->siguiente = auxiliar->siguiente;
            if(auxiliar == ultimo){
                ultimo = anterior;
            }
            free(auxiliar);
            iElementos--;
            flag = true;
            break;
        }
        // Si no se ecuentra al inicio, el anterior ahora es el auxiliar con el que se recorrió primero
        // El auxiliar toma memoria de su campo siguiente
        anterior = auxiliar;
        auxiliar = auxiliar->siguiente;
    }

    // Si se encuentra el elemento a eliminar, se borra de la lista
    if(flag){
        cout << endl;
        cout << NoSerie << " Ya no está en la lista" << endl;
    } else {
        cout << NoSerie << "No existe en la lista" << endl;
    }
}
