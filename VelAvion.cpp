#include <iostream>
#include "VelAvion.h"
#include <cstring>
using namespace std;

//Inicializador de construtor sin parámetros o argumentos
RegVelAvion::RegVelAvion(){}

//Función para obtener los datos del avión
void RegVelAvion::obtenerDatos(){

//     Solicitar al usuario el numero de serie
//     volver a pedir datos si este no está entre 0 y 100
    do{
    cout << "\n Ingrese el número de serie del avión (1-100): ";
    cin >> numSerie;
    if(numSerie<0 || numSerie>100){
        cout<<"\n Número de serie inválido, Ingresa los datos nuevamente ";
    }
    }while(numSerie<0 || numSerie>100);

//    Solicitar al usuario la matrícula del avión
    cout << "Ingrese la matrícula del avión (7 caracteres): ";
    char tempMat[8];
    cin >> tempMat;
    strcpy(matAvion, tempMat);

//    Solicitar al usuario el modelo del avion
    cout << "Ingrese el modelo del avión (máx 25 caracteres): ";
    char modAv[26];
    cin >> modAv;
    strcpy(modeloAv, modAv);

//    Solicitar las posiciones y el tiempo
//    Mientras funcion valida no se cumpla, repetir el ingreso de datos
    do{
    cout << "Ingrese la posición inicial (m): ";
        cin >> posInicial;
    cout << "Ingrese la posición final (m): ";
        cin >> posFinal;
    cout << "Ingrese el tiempo de vuelo (debe ser positivo) (s): ";
        cin >> tiempoVuelo;
    }while(!Valida(posInicial, posFinal, tiempoVuelo));

    //Imprime la velocidad que lleva el avión con la matrícula capturada
    imprimeDatos();
}

//Función para validar datos en las posiciones y el tiempo
bool RegVelAvion::Valida(float posIni, float posFin, float tiempo){

    //Definir una variable esValido como verdadero
    bool esValido=true;

//    Validar que las posiciones no sean iguales o sean menores a cero
    if (posFin<=posIni || posFin<0 || posIni<0) {
        cout << "Error: Posiciones invalidas" << endl;
        esValido=false;
    }

//    Validar que el tiempo no sea menor a cero
    if (tiempo<=0) {
        cout << "Error: El tiempo de vuelo debe ser positivo" << endl;
        esValido=false;
    }

//  Si todo esto no se cumple por lo tanto los datos son válidos
    return esValido;
}

//  Función para calcular la velocidad del avión
float RegVelAvion::Velocidad(){
    return (posFinal-posInicial)/tiempoVuelo;
}

// Función para imprimir la velocidad del avión
void RegVelAvion::imprimeDatos(){
    cout << "\n El avión con matricula: " << matAvion << " lleva una velocidad de: ";
    cout<< Velocidad() << " m/s"<< endl;
}

//  Función para crear el archivo de acceso aleatorio
void RegVelAvion::archAccAleatCreaReg(){
    setlocale(LC_CTYPE,"Spanish");

    //Inicializar la estructura
    datosAvion avion;
    avion.numSerie=numSerie;
    strcpy(avion.matAvion,matAvion);
    strcpy(avion.modeloAv, modeloAv);
    avion.posInicial=posInicial;
    avion.posFinal=posFinal;
    avion.tiempoVuelo=tiempoVuelo;
    int i;

    //Apuntador de archivo
    FILE *cfPtr;
    //Validar que el archivo puede abrirse
    if ((cfPtr = fopen("aviones.dat", "wb")) == NULL) {
        printf("Archivo no puede ser abierto.\n");
    }
    //Crear una estructrura con 100 datos
    else {
        printf("Creando registros ... favor de esperar ...\n");
        printf("Tamaño struct datos Avion: %d\n",sizeof(struct datosAvion));
            for (i = 1;i < 100;i++){
            fwrite(&avion,sizeof(struct datosAvion),1,cfPtr);
            }
        printf("Registros exitosamente creados \n");
    }
    // Cerrar el archivo
            fclose(cfPtr);
}

//  Función para escribir los datos en el archivo
void RegVelAvion::archAccAleatEscribir(){

     setlocale(LC_CTYPE,"Spanish");

    //Inicializar la estructura
    datosAvion avion;
    avion.numSerie=numSerie;
    strcpy(avion.matAvion,matAvion);
    strcpy(avion.modeloAv, modeloAv);
    avion.posInicial=posInicial;
    avion.posFinal=posFinal;
    avion.tiempoVuelo=tiempoVuelo;

    //Apuntador de archivo
    FILE *cfPtr;
    //Validar que el archivo ha sido abierto
    if ((cfPtr = fopen("aviones.dat","rb+")) == NULL){
        printf("Archivo no puede ser abierto.\n");
    }
    else {
            // Brincar a una posición en el archivo dependiendo del número de serie
            fseek( cfPtr, ( avion.numSerie - 1 ) * sizeof( struct datosAvion ), SEEK_SET );
            // Escribir en la posición del número de serie
            fwrite( &avion, sizeof( struct datosAvion ), 1, cfPtr );
        }
        // Cerrar el archivo
            fclose(cfPtr);
}

//  Función para leer los datos del archivo
void RegVelAvion::archAccAleatLeer(){
 setlocale(LC_CTYPE,"Spanish");

    //Inicializar la estructura
    datosAvion avion;
    int noSerie;

    // Apuntador de archivo
     FILE *cfPtr;
    // Validar si el archivo fue abierto
    if ((cfPtr = fopen("aviones.dat","rb")) == NULL){
        printf("Archivo no puede ser abierto.\n");
    }
    else {
        // Ingresar el número de serie a buscar
        cout<<"Ingresa el número de serie a buscar: "<<endl;
        cin>>noSerie;
        // Validar que el número de serie sea válido
        if(noSerie<1 || noSerie>100){
            cout<<"\n Número de serie Inválido, Por favor ingrese nuevamente el número de serie";
        }
        else{
        // Imprimir columnas (Interfaz de registro)
        printf( "%-15s %-12s %-10s %-18s %-18s %-14s %18s \n", "Número de serie", "Matrícula","Modelo", "Pos. Inicial (m)","Pos. Final (m)","Tiempo (seg)","Velocidad (m/seg)");
        printf( "%-15s %-12s %-10s %-18s %-18s %-14s %18s \n", "--------------", "-----------","---------", "-----------------","-----------------","-------------","-----------------" );

        // Brincar hacia la posición (num serie) a buscar
        fseek(cfPtr, (noSerie - 1) * sizeof(datosAvion), SEEK_SET);

        // Leer en la posición
        fread(&avion,sizeof( struct datosAvion ),1,cfPtr);
        // Imprimir datos
        printf(" %-15d %-12s %-10s %-18.2f %-18.2f %-14.2f %18.2f \n", avion.numSerie,avion.matAvion, avion.modeloAv, avion.posInicial, avion.posFinal, avion.tiempoVuelo, (avion.posFinal-avion.posInicial)/avion.tiempoVuelo);

        //Registro vacío
        if(avion.numSerie==0){
            cout<<"\n\tArchivo no encontrado o vacío"<<endl;
        }

        }
    }
        // Cerrar archivo
        fclose( cfPtr );

}

//  Función para imprimir todos los registros de forma secuencial
void RegVelAvion::archSecuencial(){
    // Apuntador de archivo
    FILE *cfPtr;
    // Verificar que el archivo fue abierto
    if ( (cfPtr = fopen( "aviones.dat", "r" ) ) == NULL ){
        printf( "El archivo no puede ser abierto\n" );
    }
    else{
        // Imprimir columnas (Interfaz de registro)
        printf( "%-15s %-12s %-10s %-18s %-18s %-14 s%18s \n", "Número de serie", "Matrícula","Modelo", "Pos. Inicial (m)","Pos. Final (m)","Tiempo (seg)","Velocidad (m/seg)");
        printf( "%-15s %-12s %-10s %-18s %-18s %-14s %18s \n", "--------------", "-----------","---------", "-----------------","-----------------","-------------","-----------------" );
        // Llamar a todos los datos del avión
        datosAvion avion;
    while(fread(&avion, sizeof(datosAvion), 1, cfPtr) == 1) {
        if(avion.numSerie != 0) {  // Ignorar registros vacíos
             printf("%-15d %-12s %-10s %-18.2f %-18.2f %-14.2f %18.2f \n",avion.numSerie, avion.matAvion, avion.modeloAv, avion.posInicial, avion.posFinal, avion.tiempoVuelo, (avion.posFinal-avion.posInicial)/avion.tiempoVuelo);
        }
        }
    }
    fclose(cfPtr);
}


//  Función para que el usuario decida como leer los registros
void RegVelAvion::letrero(){

    int opcion;
    cout<<"\n\t Quieres ver : ";
    cout<<"\n1) Todos los registros de aviones guardados"<<endl;
    cout<<"2) Un avión en particular"<<endl;
    cout<<"\n Tu selección: ---->  ";
    cin>>opcion;

    // Switch según la opción que ingrese el usuario
    switch(opcion){

    case 1:
    archSecuencial();
    break;

    case 2:
    archAccAleatLeer();
    break;

    default:
    cout<<"\n Menú Invalido"<<endl;
    }

}

