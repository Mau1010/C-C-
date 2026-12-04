#include <iostream>
#include "Fecha.h"
#include <iomanip>
#include <string>
using namespace std;

AlgZeller::AlgZeller(int day, int month, int year){
    dd=day;
    mm=month;
    ssaa=year;
}
    void AlgZeller::estFecha(int day, int month, int year){
    dd=day;
    mm=month;
    ssaa=year;
    }

    void AlgZeller::mostrarFecha(){
    cout<<"La fecha es: \n";
    cout<<setfill('0')<<
    setw(2)<<dd<<"/"<<
    setw(2)<<mm<<"/"<<
    setw(4)<<ssaa<<endl;
}

    void AlgZeller::getFecha(int *day, int *month, int *year){
        setlocale(LC_ALL,"Spanish");
        cout<<"\t Ingresa la fecha "<<endl;
        do{
        cout<<"\t Día: "<<endl;
        cin>>*day;
        }while(*day<1 || *day>31);
        do{
        cout<<"\t Mes: "<<endl;
        cin>>*month;
        }while(*month<1 || *month>12);
        do{
        cout<<"\t Año: "<<endl;
        cin>>*year;
        }while(*year<1 || *year>3000);
    }

    int AlgZeller::Zeller(){
        int ss, aa, T, diaSemana;
    if (mm<3){
        mm=mm+12;
        ssaa=ssaa-1;
    }
    else {
        mm=mm-2;
    }

    ss=ssaa/100;
    aa=ssaa%100;

    T=((13*mm-1)/5)+(aa/4)+(ss/4)+dd+aa-2*ss;

    diaSemana=T%7;

    return diaSemana;
    }

    string AlgZeller::DiaSem(int numDia){
        string dia;
        if(numDia==0){
            dia="Domingo";
        }
        if(numDia==1){
            dia="Lunes";
        }
        if(numDia==2){
            dia="Martes";
        }
        if(numDia==3){
            dia="Mieroles";
        }
        if(numDia==4){
            dia="Jueves";
        }
        if(numDia==5){
            dia="Viernes";
        }
        if(numDia==6){
            dia="Sabado";
        }
        return dia;
    }
