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
/* create clientData with default information */
    struct datosCliente cliente = { 0, "", "", 0.0 };
/* fopen opens the file; exits if file cannot be opened */
    if ((cfPtr = fopen("credito.dat","rb+")) == NULL){
        printf("Archivo no puede ser abierto.\n");
    }
    else {
/* require user to specify account number */
        printf( "Escribe número de cuenta: "
                " ( 1 a 100, 0 para finalizar entrada )\n? " );
        scanf( "%d", &cliente.numCuenta );
/* user enters information, which is copied into file */
        while ( cliente.numCuenta != 0 ) {
/* user enters last name, first name and balance */
            printf( "Teclea apellido, nombre, saldo\n? " );
/* set record lastName, firstName and balance value */
            fscanf( stdin, "%s%s%lf", cliente.apPaterno,
            cliente.nombre, &cliente.saldo );
            /*scanf( "%s%s%lf", cliente.apPaterno,
            cliente.nombre, &cliente.saldo );*/
/* enable user to input another account number */
            fseek( cfPtr, ( cliente.numCuenta - 1 ) *
                sizeof( struct datosCliente ), SEEK_SET );
/* write user-specified information in file */
            fwrite( &cliente, sizeof( struct datosCliente ), 1, cfPtr );
            printf( "Teclea el número de cuenta\n? " );
            scanf( "%d", &cliente.numCuenta );
        } /* end while */
        //fclose( cfPtr ); /* fclose closes the file */
    } /* end else */
    printf("Hello world!\n");
    return 0;
}
