#include <iostream>
#include <locale.h>
using namespace std;
typedef struct Nodo{
    int valor;
    struct Nodo *izq;
    struct Nodo *der;
    struct Nodo *padre;
} nodoArbol;
nodoArbol *arbol = NULL;

nodoArbol *crearNodo(int num,nodoArbol *padre){ //Función para crear un nodo
    nodoArbol *nuNodo = new nodoArbol();
    nuNodo->valor = num;
    nuNodo->izq = NULL;
    nuNodo->der = NULL;
    nuNodo->padre = padre/*NULL*/;
    return nuNodo;
}
void insNodo(nodoArbol *&arbol,int num,nodoArbol *padre){ //Función para agregar nodos al árbol
    cout<< arbol << "  " << &arbol << "  " << *&arbol << "  " << num << endl;
    if (arbol == NULL){ //Revisamos si el árbol está vacío
        cout<< "arbol == NULL" << endl;
        nodoArbol *newNodo = crearNodo(num,padre);
        arbol = newNodo;
    } else{ //Si el árbol no está vacío (tiene uno o más nodos)
        int valRaiz = arbol->valor; //Asignamos el valor de la raíz
        if (num < valRaiz){ //valor menor que raiz, entonces nodo se inserta a la izquierda
             insNodo(arbol->izq,num,arbol);
        } else { //valor mayor que raiz, entonces nodo se inserta a la derecha
            insNodo(arbol->der,num,arbol);
        }
    }
}
void mostrarArbol(nodoArbol *arbol,int cont){ //Función para mostrar el árbol
     int i;
     if (arbol == NULL){ //Revisamos si el árbol está vacío
        return; //regresamos a main(). No hay nada que mostrar.
    } else{ //Si el árbol no está vacío (tiene uno o más nodos)
        mostrarArbol(arbol->der,cont+1);
        for(i = 0;i < cont;i++){
            cout<< "  ";
        }
        cout<< arbol->valor << endl; /*cout<< "  padre: " << arbol->padre << endl;*/
        mostrarArbol(arbol->izq,cont+1);
    }
}
void recPreOrden(nodoArbol *arbol){
     if (arbol == NULL){ //Revisamos si el árbol está vacío
        return; //regresamos a main(). No hay nada que recorrer.
    } else{ //Si el árbol no está vacío entonces recorrido Pre Orden
        cout<< arbol->valor << "  ";
        recPreOrden(arbol->izq);
        recPreOrden(arbol->der);
    }
}
void recInOrden(nodoArbol *arbol){
     if (arbol == NULL){ //Revisamos si el árbol está vacío
        return; //regresamos a main(). No hay nada que mostrar.
    } else{ //Si el árbol no está vacío entonces recorrido In Orden
        recInOrden(arbol->izq);
        cout<< arbol->valor << "  ";
        recInOrden(arbol->der);
    }
}
void recPostOrden(nodoArbol *arbol){
     if (arbol == NULL){ //Revisamos si el árbol está vacío
        return; //regresamos a main(). No hay nada que mostrar.
    } else{ //Si el árbol no está vacío entonces recorrido Post Orden
        recPostOrden(arbol->izq);
        recPostOrden(arbol->der);
        cout<< arbol->valor << "  ";
    }
}
nodoArbol *masIzq(nodoArbol *arbol){ //función para encontrar el nodo más izq posible
    if (arbol == NULL){ //Revisamos si el árbol está vacío
        return NULL; //regresamos NULL
    }
    if (arbol->izq){ //si árbol tiene hijo izq
        cout<< "arbol->izq " << arbol->izq << endl;
        return masIzq(arbol->izq); //buscamos al hijo más izq posible
    }
    else{ //si arbol no tiene hijo izq
        return arbol; //regresamos el mismo nodo
    }
}
void reemplazar(nodoArbol *arbol,nodoArbol *nuevoNodo){ //función para reemplazar dos nodos
    cout<< "reemplezar() \n";
    cout<< "arbol->padre " << arbol->padre << endl;
    cout<< "arbol->padre->valor " << arbol->padre->valor << endl;
    cout<< "arbol->valor " << arbol->valor << endl;
    cout<< "arbol->padre->der->valor "; cout<< arbol->padre->der->valor << endl;
    cout<< "arbol->padre->izq "; cout<< arbol->padre->izq << endl;
    cout<< "arbol->padre->izq->valor "; //cout<< arbol->padre->izq->valor << endl;

    if(arbol->padre){ //si el nodo tiene padre?
        if(arbol->padre->izq->valor)
        //arbol->padre hay que asignarle su nuevo hijo
        if (arbol->valor == arbol->padre->izq->valor){
            arbol->padre->izq = nuevoNodo;
        }
        else{ if(arbol->valor == arbol->padre->der->valor){
            arbol->padre->der = nuevoNodo;
        }
    }
    }
    if(nuevoNodo){
        //Le asignamos su nuevo padre
        nuevoNodo->padre = arbol->padre;
    }
}
void destruyeNodo(nodoArbol *nodoDestruido){
    nodoDestruido->izq = NULL;
    nodoDestruido->der = NULL;
    delete nodoDestruido;
}
void eliminaNodo(nodoArbol *nodoEliminado){ //función que elimina el nodo encontrado
    if(nodoEliminado->izq && nodoEliminado->der){ //¿El nodo tiene hijo izq e hijo der?
        nodoArbol *menor = masIzq(nodoEliminado->der);
        nodoEliminado->valor = menor->valor;
        cout<< "nodoEliminado->valor " << nodoEliminado->valor << endl;
        eliminaNodo(menor);
    }
    else if(nodoEliminado->izq){ //Si tiene hijo izquierdo
            reemplazar(nodoEliminado,nodoEliminado->izq);
            destruyeNodo(nodoEliminado);
    }
    else if(nodoEliminado->der){ //Si tiene hijo derecho
            reemplazar(nodoEliminado,nodoEliminado->der);
            destruyeNodo(nodoEliminado);
    }
    else { //Nodo sin hijos o nodo hoja
            reemplazar(nodoEliminado,NULL);
            destruyeNodo(nodoEliminado);
    }

}
void elimina(nodoArbol *arbol,int num){ //Eliminamos un nodo del árbol
    cout<< "arbol->valor: " << arbol->valor << endl;
    if (arbol == NULL){ //Revisamos si el árbol está vacío
        return; //regresamos no hay nada que mostrar.
    } else if( num < arbol->valor){ //Si valor es menor: buscar izquierda
        elimina(arbol->izq,num);
    } else if( num > arbol->valor){ //Si valor es mayor: buscar derecha
        elimina(arbol->der,num);
    } else { //aqui es donde ya se encontró el valor
        eliminaNodo(arbol); //llamamos a la función que elimina el nodo
    }
}

void buscaNodo(nodoArbol *arbol, int nodoBuscar, int *bandera){
if (arbol == NULL){ //Revisamos si el árbol está vacío
        return; //regresamos a main(). No hay nada que recorrer.
    } else{ //Si el árbol no está vacío entonces recorrido Pre Orden
        if(arbol->valor==nodoBuscar){
           *bandera=1;}

           buscaNodo(arbol->izq, nodoBuscar, *&bandera);
           buscaNodo(arbol->der, nodoBuscar, *&bandera);

    }
}

int mostrarMenu() {
      int selec;

      selec = 0;
      cout<< "  Operaciones que se pueden hacer en Árboles.\n";
      cout<< "  Menu:\n=============================================\n";
      cout<< " 1.- Insertar nodo al árbol.\n";
      cout<< " 2.- Mostrar el árbol.\n";
      cout<< " 3.- Buscar un nodo en el árbol.\n";
      cout<< " 4.- Recorrer el árbol. Pre Orden.\n";
      cout<< " 5.- Recorrer el árbol. In Orden.\n";
      cout<< " 6.- Recorrer el árbol. Post Orden.\n";
      cout<< " 7.- Eliminar un nodo del árbol.\n";
      cout<< " 8.- Salir.\n";
      cout<< "   Tu opción: ";
      cin>> selec;
      return selec;
 }
int main()
{
    setlocale(LC_CTYPE,"Spanish");
    int selecciona, valor ,cont = 0,num;
    int nodoBuscar;
     do{
        selecciona = mostrarMenu();
        if (selecciona == 1){
            cout<< "Escribe el valor del nodo: ";
            cin>> valor; cout<< endl;
            insNodo(arbol,valor,NULL);
            cout<< "arbol= " << arbol << endl;
            cout<< arbol->valor << " " << arbol->izq << " " << arbol->der << endl;
            cout<< "arbol->padre " << " " << arbol->padre << endl;
        }
        if (selecciona == 2){
            if (arbol != NULL)  cout<< "El árbol completo es:\n";
            mostrarArbol(arbol,cont);
        }
        if (selecciona == 3){
             cout<<"¿Que nodo quieres buscar? ";
             cin>>nodoBuscar;
             int bandera=0;
            buscaNodo(arbol,nodoBuscar, &bandera);
            if(bandera==1){
                cout<<"Nodo buscar si está en el árbol"<<endl;
            }
            else{
                cout<<"Nodo buscar no está en el árbol"<<endl;
            }
        }
        if (selecciona == 4){
            recPreOrden(arbol);
            cout<< endl;
        }
        if (selecciona == 5){
            recInOrden(arbol);
            cout<< endl;
        }
        if (selecciona == 6){
            recPostOrden(arbol);
            cout<< endl;
        }
        if (selecciona == 7){
            cout<< "Escribe el número del nodo a eliminar: ";
            cin>> num;
            elimina(arbol,num);
            cout<< endl;
        }
    } while(selecciona != 8);
    cout << "Hello world!" << endl;
    return 0;
}
