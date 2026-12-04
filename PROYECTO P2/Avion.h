/**
Estudiantes:
- Bocanegra Santillan Regina María - 11795
- Domínguez Sarmiento Angel Gabriel - 11996
- García Romero Fernando - 12121
- Hernández Ruiz Mauricio - 12219
 */

#ifndef AVION_H_INCLUDED
#define AVION_H_INCLUDED
#include <iostream>
#include <string>

class AvionC {
    //Atributos
private:
    struct Nodo {
       std::string fabricante;
        std::string modelo;
        int serie;
        float tiempo;
        float distancia;
        float velocidad;
        float consumo;
        Nodo* siguiente;
    };

    Nodo* primero;
    Nodo* ultimo;
    int iElementos;
    //Métodos
public:
    AvionC();
    void agregarAvion();
    void eliminarAvion();
    void mostrarAviones() const;
    void Burbuja();
};


#endif // AVION_H_INCLUDED
