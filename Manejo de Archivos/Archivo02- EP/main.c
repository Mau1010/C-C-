/* Lectura e impresión de un archivo secuencial */
#include <stdio.h>

int main( void )
{
    int numCuenta; /* numero de cuenta */
    char nombre[ 30 ]; /* nombre el cuentahabiente */
    float saldo; /* saldo de la cuenta */

    FILE *cfPtr; /* cfPtr = clientes.dat apuntador al archivo */

 /* fopen abre el archivo; El programa termina si el archivo no se puede abrir */
    if ( (cfPtr = fopen( "clientes.dat", "r" ) ) == NULL )
    {
        printf( "El archivo no puede ser abierto\n" );
    }
    else { /* leer numCuenta, nombre y saldo del archivo */
            printf( "%-13s%-14s%s\n", "Num Cuenta", "Nombre", "Saldo" );
            fscanf( cfPtr, "%d%s%f", &numCuenta, nombre, &saldo );
            /* mientras while no sea fin de archivo */
            while ( !feof( cfPtr ) )
            {
                printf( "%-13d%-13s%7.2f\n",numCuenta, nombre, saldo );
                fscanf( cfPtr, "%d%s%f", &numCuenta, nombre, &saldo );
            } /* fin de while */

            fclose( cfPtr ); /* fclose cierra el archivo */
        } /* fin if-else */

 return 0;
 } /* fin de main */
