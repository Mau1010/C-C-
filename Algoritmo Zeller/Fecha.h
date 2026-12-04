#ifndef FECHA_H_INCLUDED
#define FECHA_H_INCLUDED
using namespace std;

class AlgZeller {
    int dd, mm, ssaa;
public:
    AlgZeller(int=3, int=4, int=2021);
    void getFecha(int *, int *, int *);
    void estFecha(int, int, int);
    int Zeller();
    void mostrarFecha();
    string DiaSem(int);

};


#endif // FECHA_H_INCLUDED
