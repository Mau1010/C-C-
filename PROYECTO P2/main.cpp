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
int main() {
    setlocale(LC_ALL,"Spanish");
    AvionC flota;
    int opcion;

    do {

      cout << "\n --------------------------------------";
        cout << "\n  SIMULADOR DE CONSUMO DE COMBUSTIBLE  ";
        cout << "\n --------------------------------------\n";
        cout << "1. Registrar nuevo avión\n";
        cout << "2. Mostrar registros\n";
        cout << "3. Ordenar registros por distancia a recorrer\n";
        cout << "4. Eliminar registro \n";
        cout << "5. Salir \nOpcion: ";
        cin >> opcion;

        switch(opcion) {
            case 1:
                flota.agregarAvion();
                break;
            case 2:
                flota.mostrarAviones();
                break;
            case 3:
                flota.Burbuja();
                cout << "Aviones ordenados por número de serie." << endl;
                flota.mostrarAviones();
                break;
            case 4:
                flota.eliminarAvion();
                break;
            case 5:
                cout << "Saliendo del programa..." << endl;
                break;
            default:
                cout << "Opción no válida." << endl;
        }
    } while(opcion != 5);

    return 0;
}
