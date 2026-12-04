#include <iostream>
#include "VelAvion.h"
using namespace std;

int main()
{
    setlocale(LC_ALL, "Spanish");
    char opcion, r;
    //Inicializar el constructor y declarar un objeto
    RegVelAvion avion1;
    //Crear el registro para el objeto
    avion1.archAccAleatCreaReg();

    do{
    // Pedir los datos al usuario
    avion1.obtenerDatos();
    // Escribir en archivo los datos ingresados
    avion1.archAccAleatEscribir();
    cout<<"\n ¿Quieres capturar otro avión? s/n: ";
    cin>>opcion;
    } while(opcion == 's' || opcion=='S');
    // Si el usuario deja de realizar capturas, mostrar el menú para leer registros
    do{
    // Elegir registros
    avion1.letrero();
    cout<<"\n ¿Quieres Seguir leyendo registros de aviones? s/n: ";
    cin>>r;
    }while(r=='S' || r=='s');


    return 0;
}
