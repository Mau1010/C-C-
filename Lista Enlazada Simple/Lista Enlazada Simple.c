#include <stdio.h>
#include <stdlib.h>

typedef struct snodo{ //snodo es el nombre de la estructura
    int valor; // Dato almacenado en el nodo
    struct snodo *sig; //El puntero siguiente para recorrer la lista enlazada
}tnodo; //tnodo es el tipo de dato para declarar la estructura

typedef tnodo *tpuntero; //Puntero al tipo de dato tnodo para no utilizar punteros de punteros

// Declaración de funciones
void insertarEnLista (tpuntero *cabeza, int e);
void imprimirLista (tpuntero cabeza);
void borrarLista (tpuntero *cabeza);

// Función principal
int main(){
    int e;                     // Variable para almacenar el valor ingresado
    tpuntero cabeza;           // Puntero al primer nodo de la lista (CABEZA)

    // INICIALIZACIÓN: La lista empieza vacía
    cabeza = NULL; //Se inicializa la cabeza como NULL ya que no hay ningun nodo cargado en la lista

    printf("Ingrese elementos, -1 para terminar: ");
    scanf("%d",&e);

    // BUCLE PARA INSERTAR ELEMENTOS
    while(e!=-1){ // Mientras no se ingrese -1
        insertarEnLista (&cabeza, e);  // Insertar el valor en la lista
        printf ("Ingresado correctamente");
        printf ("\n");
        printf("Ingrese elementos, -1 para terminar: ");
        scanf("%d",&e);
    }


    printf ("\nSe imprime la lista cargada: ");
    imprimirLista (cabeza);

    printf ("\nSe borra la lista cargada\n");
    borrarLista (&cabeza);



return 0;
}

// Función para insertar un nuevo elemento al INICIO de la lista
void insertarEnLista (tpuntero *cabeza, int e){
    tpuntero nuevo;                    // Crear nuevo nodo
    nuevo = malloc(sizeof(tnodo));     // Reservar memoria para el nodo
    // ASIGNAR VALORES AL NUEVO NODO:
    nuevo->valor = e;                  // Guardar el valor en el nodo
    nuevo->sig = *cabeza;              // El nuevo nodo apunta al que era primero
    // ACTUALIZAR LA CABEZA:
    *cabeza = nuevo;                   // El nuevo nodo ahora es el primero
}

// Función para imprimir todos los elementos de la lista
void imprimirLista(tpuntero cabeza){
    while(cabeza != NULL){ //Mientras cabeza no sea NULL
        printf("%4d",cabeza->valor); //Imprimimos el valor del nodo
        cabeza = cabeza->sig; //Pasamos al siguiente nodo
    }
}

// Función para eliminar toda la lista y liberar memoria
void borrarLista(tpuntero *cabeza){
    tpuntero actual; //Puntero auxiliar para eliminar correctamente la lista

    while(*cabeza != NULL){ //Mientras cabeza no sea NULL
        actual = *cabeza; //Actual toma el valor de cabeza
        *cabeza = (*cabeza)->sig; //Cabeza avanza 1 posicion en la lista
        free(actual); //Se libera la memoria de la posicion de Actual (el primer nodo), y cabeza queda apuntando al que ahora es el primero
    }
     // Al final, cabeza queda apuntando a NULL (lista vacía)
}
