#include <stdio.h>
#include <stdlib.h>
//Creación de un archivo secuencial */

int main( ){
int numCuenta; /* numero de cuenta */
char nombre[ 30 ]; /* nombre del cuentahabiente */
float saldo; /* saldo de la cuenta */

FILE *caPtr; /* caPtr = clientes.dat es un apuntador al archivo */

/* fopen abre el archivo. Se sale del programa si no es capaz de crear el archivo */
if ( (caPtr = fopen( "clientes.dat", "r" )) == NULL )
    {
        printf( "El archivo no se puede abrir\n" );
    }
else
    {
        printf( "Teclea la cuenta, nombre y saldo.\n" );
        printf( "Teclea EOF para finalizar la entrada de datos.\n" );
        printf( "? " );
        scanf( "%d %s %f", &numCuenta, nombre, &saldo );

        /* escribe el número de cuenta, el nombre y el saldo en el archivo con fprintf */
        while (!feof( stdin )){
                fprintf(caPtr,"%d %s %.2f\n",numCuenta,nombre,saldo);
                /*i = fprintf(caPtr,"%d %s %.2f\n",numCuenta,nombre,saldo);
                printf("%d %d %s %.2f\n",i,numCuenta,nombre,saldo );*/
            printf( "? " );
                scanf( "%d %s %f", &numCuenta, nombre, &saldo );
           } /* fin del while */

        fclose( caPtr ); /* fclose cierra el archivo */
        } /* fin del if-else */

 return 0;
} /* fin main */
