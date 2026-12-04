//Estudiante: Mauricio Hernández Ruiz
//Matrícula: 12219
//Estudiante: José Carlos Gutierrez Flores
//Matrícula: 12347
//Estudiante: Fernando García Romero
//Matrícula: 12121
//Estudiante: Moisés Cortés Ovalles
//Matrícula: 12356

#include <iostream>
#include <string.h>
#include <string>
using namespace std;

struct Componente {
    string NomParte, FabricanteParte;
    float costo;
    int clave;
};

int main()
{
    setlocale(LC_ALL,"Spanish");
    int n=10;
    Componente comp[n];



    for(int i=0; i<n; i++){
        cout << "\n--- Componente "<< i+1 <<" ---" << endl;
        cout<<"Nombre: ";
        if (i>0) cin.ignore();
        getline(cin, comp[i].NomParte);
        cout<<"Fabricante: ";
        getline(cin, comp[i].FabricanteParte);
        cout<<"Clave: ";
        cin>>comp[i].clave;
        cout<<"Costo: ";
        cin>>comp[i].costo;
        cout<<endl;
    }

    for(int i=0; i<n; i++){
        for(int j=i+1; j<n; j++){
            if(comp[i].NomParte>comp[j].NomParte){
                Componente temp=comp[j];
                comp[j]=comp[i];
                comp[i]= temp;
            }
        }
    }

     cout << "\n--- Datos registrados ---" << endl;
     for(int i=0; i<n; i++){
         cout << "\nComponente " << i + 1 << ":" << endl;
        cout << "Nombre: " << comp[i].NomParte << endl;
        cout << "Fabricante: " << comp[i].FabricanteParte << endl;
        cout << "Clave: " << comp[i].clave << endl;
        cout << "Costo: $ " << comp[i].costo << endl;
     }

    return 0;
}
