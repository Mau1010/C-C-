#ifndef VELAVION_H_INCLUDED
#define VELAVION_H_INCLUDED

class RegVelAvion {
private:
    int numSerie;
        char matAvion[8];
        char modeloAv[26];
        float posInicial;
        float posFinal;
        float tiempoVuelo;
     struct datosAvion{
        int numSerie;
        char matAvion[8];
        char modeloAv[26];
        float posInicial;
        float posFinal;
        float tiempoVuelo;
    };
public:
    RegVelAvion();
    void obtenerDatos();
    float Velocidad();
    bool Valida(float, float, float);
    void archAccAleatCreaReg();
    void archAccAleatEscribir();
    void archAccAleatLeer();
    void imprimeDatos();
    void letrero();
    void archSecuencial();
};

#endif // VELAVION_H_INCLUDED
