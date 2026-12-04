#include <iostream>
#include <stdlib.h>
using namespace std;

int main(void)
{
    setlocale(LC_CTYPE,"Spanish");
    int numCuenta;
    char nombre[30];
    float saldo;

    FILE *cfPtr; //apuntador de archivo

    if((cfPtr=fopen("clientes.dat","r"))==NULL){
        printf("El archivo no se puede abrir \n");
    }
    else{
        printf("%-13s%-14s%s\n","Num cuenta","Nombre","Saldo");
        fscanf(cfPtr, "%d%s%f", &numCuenta, nombre, &saldo);

    while(!feof(cfPtr)){
        printf("%-13d%-13s%7.2f\n", numCuenta, nombre, saldo);
        fscanf(cfPtr, "%d%s%f", &numCuenta, nombre, &saldo);
    }

    fclose(cfPtr);
    }

    /*Escribe el numero de cuenta, el nombre y el saldo en el archivo
     */


    return 0;
}
