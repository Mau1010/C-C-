#include <iostream>
#include <stdlib.h>
using namespace std;

int main()
{
    setlocale(LC_CTYPE,"Spanish");
    int numCuenta;
    char nombre[30];
    float saldo;

    FILE *caPtr; //apuntador de archivo

    if((caPtr=fopen("clientes.dat","w+"))==NULL){
        printf("El archivo no se puede abrir \n");
    }
    else{
        printf("Teclea la cuenta, nombre y saldo. \n");
        printf("Teclea EOF para finalizar la entrada de datos. \n");
        printf("?");
        scanf("%d %s %f", &numCuenta, nombre, &saldo);

        while(!feof(stdin)){
        fprintf(caPtr,"%d %s %.2f \n", numCuenta, nombre, saldo);

        printf(" ?");
        scanf("%d %s %f", &numCuenta, nombre, &saldo);
    }

    fclose(caPtr);

    }

    /*Escribe el numero de cuenta, el nombre y el saldo en el archivo
     */
    return 0;
}
