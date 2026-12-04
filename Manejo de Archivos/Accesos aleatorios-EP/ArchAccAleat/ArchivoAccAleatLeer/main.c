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
    FILE *cfPtr; /* credit.dat file pointer */
    int i = 0;
/* create clientData with default information */
    struct datosCliente cliente = { 0, "", "", 0.0 };
/* fopen opens the file; exits if file cannot be opened */
    if ((cfPtr = fopen("credito.dat","rb")) == NULL){
        printf("Archivo no puede ser abierto.\n");
    }
    else {
        printf( "%-7s%-17s%-11s%10s\n", "Cuenta", "Apellido Paterno",
                "Nombre", "Saldo" );
        printf( "%-7s%-17s%-11s%10s\n", "------", "----------------",
                "------", "-----" );
        /* read all records from file (until eof) */
        while ( !feof(cfPtr) ) {
            fread(&cliente,sizeof( struct datosCliente ),1,cfPtr);
        /* muestra el registro */
            //if ( cliente.numCuenta != 0){
               printf("%-7d%-17s%-11s%10.2f\n",cliente.numCuenta,
                      cliente.apPaterno,cliente.nombre,cliente.saldo );
                i++;
           //} /* fin del if */
            //i++;
            //printf("i vale: %d\n",i);
        }/* fin del while */
        fclose( cfPtr ); /* fclose closes the file */
        printf("i vale: %d\n",i);
    } /* end else */
    printf("Hello world!\n");
    return 0;
}
