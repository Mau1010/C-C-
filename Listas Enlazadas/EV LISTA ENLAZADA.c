#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

// CADA LISTA TIENE SU ESTRUCTURA, PARECIDO A LOS ARRAYS
struct lista1{
    int dato1;
    struct lista1 *sig;
};
struct lista1 *primero = NULL, *ultimo = NULL;

struct lista2{
     int dato2;
    struct lista2 *sig;
};
struct lista2 *primero2 = NULL, *ultimo2 = NULL;

struct lista3{
    int dato3;
    struct lista3 *sig;
};
struct lista3 *primero3, *ultimo3;

// FUNCIÓN PARA INSERTAR NODO EN LA LISTA 1
void insertarNodo1(){
    struct lista1 *nuevo, *actual, *anterior;
    nuevo=(struct lista1 *)malloc(sizeof(struct lista1));
    if(nuevo==NULL){
        printf("\n Memoria no disponible ");
        return;
    }
     printf("\n Número: ");
    scanf("%d",&nuevo->dato1);

    // Inserta al final, por eso el nuevo siempre apuntará a NULL
        nuevo->sig = NULL;
    // Primer elemento
        if(primero==NULL){
            primero=nuevo;
            ultimo=nuevo;
        }
        else{ //Más de un elemento
            actual=primero;
            anterior=NULL;
            // Recorre la lista para verificar si hay un valor mayor que ha sido insertado antes, es decir si existe un mayor cambiarlo de posición
            // Si no hay alguno mayor seguir recorriendo la lista
             while(actual != NULL && actual->dato1 < nuevo->dato1){
                anterior = actual;
                actual = actual->sig; //Recorrido
            }
            // Si no se cumple la condición del while e ingresas un elemento menor pasaria a la primera posición
            if(anterior == NULL){
                nuevo->sig = primero;
                primero = nuevo;
            }
            else{
                //Si recorrio la lista e hizo uno anterior
                anterior->sig = nuevo;
                nuevo->sig = actual;

                if(actual == NULL){
                    ultimo = nuevo;
                }
            }
        }
}

// FUNCIÓN PARA INSERTAR NODO EN LA LISTA 2
void insertarNodo2(){
    struct lista2 *nuevo, *actual, *anterior;
    nuevo=(struct lista2 *)malloc(sizeof(struct lista2));
     if(nuevo==NULL){
        printf("\n Memoria no disponible ");
        return;
    }
     printf("\n Número: ");
    scanf("%d",&nuevo->dato2);

        nuevo->sig = NULL;

        if(primero2==NULL){
            primero2=nuevo;
            ultimo2=nuevo;
        }
        else{
            actual=primero2;
            anterior=NULL;

            while(actual != NULL && actual->dato2 < nuevo->dato2){
                anterior = actual;
                actual = actual->sig;
            }

            if(anterior == NULL){
                nuevo->sig = primero2;
                primero2 = nuevo;
            }
            else{
                anterior->sig = nuevo;
                nuevo->sig = actual;

                if(actual == NULL){
                    ultimo2 = nuevo;
                }
            }
        }

}

// FUNCIÓN PARA INSERTAR NODO EN LA LISTA 3
void insertarLista3(int dato){ // Dato ya sea de la lista 1 o 2
    struct lista3 *nuevo;
    nuevo=(struct lista3 *)malloc(sizeof(struct lista3));
    if(nuevo==NULL){
        printf("\n Memoria no disponible ");
        return;
    }
    // Guardara a dato de cada lista
    nuevo->dato3 = dato;
    nuevo->sig = NULL;

    if(primero3==NULL){
        primero3=nuevo;
        ultimo3=nuevo;
    }
    else{
        ultimo3->sig = nuevo; //Insertar al final
        ultimo3 = nuevo;
    }
}

// Función para verificar si un dato ya existe en lista3
int existeEnLista3(int dato){
    struct lista3 *aux;
    aux=primero3;
    while(aux!=NULL){
        if(aux->dato3 == dato){
            return 1; // Sí existe
        }
        aux=aux->sig;
    }
    return 0; // No existe
}


void compararListas(){
    struct lista1 *aux1 = primero;
    struct lista2 *aux2 = primero2;

    // Comparar mientras ambas listas tengan elementos
    while(aux1 != NULL && aux2 != NULL){
        if(aux1->dato1 < aux2->dato2){
            // Verificar si no existe en lista3 antes de insertar
            if(!existeEnLista3(aux1->dato1)){
                insertarLista3(aux1->dato1);
                printf(" %d ", aux1->dato1);
            }
            aux1 = aux1->sig; // Pasar al siguiente de lista1
        }
        else{
            // Verificar si no existe en lista3 antes de insertar
            if(!existeEnLista3(aux2->dato2)){
                insertarLista3(aux2->dato2);
                printf(" %d ", aux2->dato2);
            }
            aux2 = aux2->sig; // Pasar al siguiente de lista2
        }
    }

    // Si aún quedan elementos en lista1
    while(aux1 != NULL){
        if(!existeEnLista3(aux1->dato1)){
            insertarLista3(aux1->dato1);
            printf(" %d ", aux1->dato1);
        }
        aux1 = aux1->sig;
    }

    // Si aún quedan elementos en lista2
    while(aux2 != NULL){
        if(!existeEnLista3(aux2->dato2)){
            insertarLista3(aux2->dato2);
            printf(" %d ", aux2->dato2);
        }
        aux2 = aux2->sig;
    }
}

void imprimirL1(){
    struct lista1 *aux;
    aux=primero;
    printf("\nLista 1 ordenada: ");
    while(aux!=NULL){
        printf("%d ", aux->dato1);
        aux=aux->sig;
    }
}

void imprimirL2(){
    struct lista2 *aux;
    aux=primero2;
    printf("\nLista 2 ordenada: ");
    while(aux!=NULL){
        printf("%d ", aux->dato2);
        aux=aux->sig;
    }
}


int main()
{
    setlocale(LC_ALL,"Spanish");
    int t = 0;
    printf("\t Lista 1 \n");
    while(t != -1){
        insertarNodo1();
        printf("-1 para finalizar, 0 para continuar: ");
        scanf("%d", &t);
    }

    printf("\n");
    t = 0;
    printf("\t Lista 2 \n");
    while(t != -1){
        insertarNodo2();
        printf("-1 para finalizar, 0 para continuar: ");
        scanf("%d", &t);
    }

    printf("\n");
    imprimirL1();
    imprimirL2();
    printf("\n Lista 3 ordenada: ");
    compararListas();
    return 0;
}
