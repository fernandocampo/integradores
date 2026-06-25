/*
Ejercicio 4
Desarrollar una función recursiva que reciba un número entero positivo n y devuelva la
cantidad de dígitos que posee.
Ejemplo:
cantidadDigitos(7354) // devuelve 4

No se permite utilizar estructuras repetitivas.
*/

#include <iostream>
using namespace std;

int cantidadDigitos(int n) {
    if (n / 10 == 0)
    {
        return 1;
    }
    return 1 + cantidadDigitos (n/10); 
    
}

int main () {
    int n = 7354;
    
    cout << "El numero ingresado " << n << endl;
    cout << "Cantidad de digitos " << cantidadDigitos(n) << endl;
    
    return 0;
}