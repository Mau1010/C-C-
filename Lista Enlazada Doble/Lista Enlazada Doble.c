#include <stdio.h>
#include <stdlib.h>

// Constantes para definir el sentido de recorrido
#define ASCENDENTE 1
#define DESCENDENTE 0

// Definición de la estructura del nodo para lista doblemente enlazada
typedef struct _nodo {
   int valor;                 // Dato almacenado en el nodo
   struct _nodo *siguiente;   // Puntero al nodo siguiente
   struct _nodo *anterior;    // Puntero al nodo anterior
} tipoNodo;

// Definición de tipos para simplificar el código
typedef tipoNodo *pNodo;      // Puntero a un nodo
typedef tipoNodo *Lista;      // Puntero que representa la lista completa

// Declaración de funciones
void Insertar(Lista *l, int v);
void Borrar(Lista *l, int v);
void BorrarLista(Lista *l);
void MostrarLista(Lista l, int orden);

// Función principal - Prueba de las funciones de la lista
int main() {
   Lista lista = NULL;        // Inicializar lista vacía
   pNodo p;

   // INSERTAR ELEMENTOS en orden
   Insertar(&lista, 20);
   Insertar(&lista, 10);
   Insertar(&lista, 40);
   Insertar(&lista, 30);

   // MOSTRAR LISTA en ambos sentidos
   MostrarLista(lista, ASCENDENTE);   // De menor a mayor
   MostrarLista(lista, DESCENDENTE);  // De mayor a menor

   // ELIMINAR ELEMENTOS (algunos existen, otros no)
   Borrar(&lista, 10);   // Existe - se elimina
   Borrar(&lista, 15);   // No existe - no hace nada
   Borrar(&lista, 45);   // No existe - no hace nada
   Borrar(&lista, 30);   // Existe - se elimina

   // MOSTRAR LISTA después de las eliminaciones
   MostrarLista(lista, ASCENDENTE);
   MostrarLista(lista, DESCENDENTE);

   // LIBERAR TODA LA MEMORIA de la lista
   BorrarLista(&lista);

   return 0;
}

// Función para INSERTAR un elemento manteniendo la lista ORDENADA
void Insertar(Lista *lista, int v) {
   pNodo nuevo, actual;

   // CREAR NUEVO NODO
   nuevo = (pNodo)malloc(sizeof(tipoNodo));
   nuevo->valor = v;

   // POSICIONARSE AL INICIO de la lista
   actual = *lista;
   if(actual)
      while(actual->anterior)
         actual = actual->anterior;  // Ir al primer nodo

   // CASO 1: Lista vacía o insertar al INICIO
   if(!actual || actual->valor > v) {
      // El nuevo nodo va al principio
      nuevo->siguiente = actual;  // Nuevo apunta al que era primero
      nuevo->anterior = NULL;     // Nuevo es el primero, no tiene anterior

      if(actual)
         actual->anterior = nuevo;  // El que era primero ahora apunta al nuevo como anterior

      if(!*lista)
         *lista = nuevo;  // Si lista estaba vacía, nuevo es el único nodo
   }
   // CASO 2: Insertar en medio o al final
   else {
      // BUSCAR POSICIÓN CORRECTA (lista ordenada)
      while(actual->siguiente && actual->siguiente->valor <= v)
         actual = actual->siguiente;  // Avanzar hasta encontrar posición

      // INSERTAR después del nodo actual
      nuevo->siguiente = actual->siguiente;  // Nuevo apunta al siguiente de actual
      actual->siguiente = nuevo;             // Actual apunta al nuevo
      nuevo->anterior = actual;              // Nuevo apunta a actual como anterior

      // Actualizar el anterior del siguiente nodo (si existe)
      if(nuevo->siguiente)
         nuevo->siguiente->anterior = nuevo;
   }
}

// Función para ELIMINAR un elemento específico de la lista
void Borrar(Lista *lista, int v) {
   pNodo nodo;

   // BUSCAR EL NODO con el valor v
   nodo = *lista;

   // Buscar hacia adelante si el valor es mayor
   while(nodo && nodo->valor < v)
      nodo = nodo->siguiente;

   // Buscar hacia atrás si el valor es menor
   while(nodo && nodo->valor > v)
      nodo = nodo->anterior;

   // VERIFICAR SI SE ENCONTRÓ el valor
   if(!nodo || nodo->valor != v)
      return;  // Valor no encontrado - salir

   // REORGANIZAR PUNTEROS para eliminar el nodo

   // Caso especial: el nodo a eliminar es la referencia de la lista
   if(nodo == *lista) {
      if(nodo->anterior)
         *lista = nodo->anterior;  // Si tiene anterior, usarlo como nueva referencia
      else
         *lista = nodo->siguiente; // Si no, usar el siguiente
   }

   // Actualizar punteros de los nodos adyacentes
   if(nodo->anterior)  // Si no es el primer nodo
      nodo->anterior->siguiente = nodo->siguiente;

   if(nodo->siguiente) // Si no es el último nodo
      nodo->siguiente->anterior = nodo->anterior;

   // LIBERAR MEMORIA del nodo eliminado
   free(nodo);
}

// Función para ELIMINAR TODA la lista
void BorrarLista(Lista *lista) {
   pNodo nodo, actual;

   // POSICIONARSE AL INICIO de la lista
   actual = *lista;
   while(actual->anterior)
      actual = actual->anterior;

   // RECORRER Y ELIMINAR todos los nodos
   while(actual) {
      nodo = actual;             // Guardar referencia al nodo actual
      actual = actual->siguiente; // Avanzar al siguiente nodo
      free(nodo);                // Liberar memoria del nodo actual
   }

   *lista = NULL;  // La lista queda vacía
}

// Función para MOSTRAR los elementos de la lista
void MostrarLista(Lista lista, int orden) {
   pNodo nodo = lista;

   // VERIFICAR SI LA LISTA ESTÁ VACÍA
   if(!lista) {
      printf("Lista vacía");
      return;
   }

   // SELECCIONAR PUNTO DE INICIO según el orden solicitado
   if(orden == ASCENDENTE) {
      // IR AL PRIMER NODO (menor valor)
      while(nodo->anterior)
         nodo = nodo->anterior;

      printf("Orden ascendente: ");
      // RECORRER HACIA ADELANTE (de menor a mayor)
      while(nodo) {
         printf("%d -> ", nodo->valor);
         nodo = nodo->siguiente;
      }
   }
   else {
      // IR AL ÚLTIMO NODO (mayor valor)
      while(nodo->siguiente)
         nodo = nodo->siguiente;

      printf("Orden descendente: ");
      // RECORRER HACIA ATRÁS (de mayor a menor)
      while(nodo) {
         printf("%d -> ", nodo->valor);
         nodo = nodo->anterior;
      }
   }

   printf("\n");
}
