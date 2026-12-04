#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
struct datosCliente{
    int numCuenta;
    char apPaterno[15];
    char nombre[10];
    double saldo;
};
int main(){
    setlocale(LC_CTYPE,"Spanish");
    int i;
    struct datosCliente clienBlanco = {0,"","",0.0};
    FILE *cfPtr;
    if ((cfPtr = fopen("credito.dat","wb")) == NULL){
        printf("Archivo no puede ser abierto.\n");
    }
    else{
        printf("Creando registros ... favor de esperar ...\n");
        printf("Tamaño struct datosCliente: %d\n",sizeof(struct datosCliente));
        for (i = 1;i < 100;i++){
            fwrite(&clienBlanco,sizeof(struct datosCliente),1,cfPtr);
        }
        fclose(cfPtr);
        printf("Registros exitosamente creados ... Adios ...\n");
    }
    printf("Hello world!\n");
    return 0;
}
