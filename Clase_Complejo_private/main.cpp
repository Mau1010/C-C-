#include <iostream>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

using namespace std;

//Definicion de la clase complejo
class Complejo {
    //definicion de datos
    double real=0;
    double imag=0;
    //double real;
    //double imag;

public:
    void daValores(double,double);
    double magnitud(){ //Definicion de la funcion
    return sqrt(pow(real,2)+pow(imag,2));
    }
};

void Complejo::daValores(double x, double y){
    real=x;
    imag=y;
}

int main()
{
    double r,x,y;
    //Declaracion de la variable Z1
    // Objeto de clase complejo
    Complejo Z1;
        //Introducir valores al objeto Z1
    //Z1.daValores(1.0,-1.5);
    cout<<"Escribe x: ";
    cin>>x;
    cout<<"Escribe y: ";
    cin>>y;
    Z1.daValores(x,y);

    //Llamada al método
    r=Z1.magnitud();

    cout<<"\n La magnitud es: " << r << endl;
    return 0;
}
