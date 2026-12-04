#include <iostream>
#include "Fecha.h"
#include <locale.h>
#include <string>
using namespace std;

int main()
{
    setlocale(LC_ALL,"Spanish");
    AlgZeller fecha;

    string dia;
    int day,month,year;

    fecha.getFecha(&day,&month,&year);
    fecha.estFecha(day,month,year);
    fecha.mostrarFecha();
    dia=fecha.DiaSem(fecha.Zeller());
    cout<<"y fué: "<<dia<<endl;
    return 0;
}
