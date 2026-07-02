/*
Ejercicio 5
Un club desea controlar el ingreso de sus socios a las instalaciones.
La institución cuenta con dos vectores de socios:
● Un vector de socios vitalicios, cuyos números de socio van del 1 al 100.
● Un vector de socios comunes, cuyos números de socio van del 101 al 999.
Ambos vectores se encuentran ordenados ascendentemente por número de socio. Los
números de socio son correlativos y no presentan interrupciones dentro de cada grupo.

De cada socio se conoce:
● Número de socio
● Apellido y nombre
● Estado de cuota
El estado de cuota podrá ser 'A' para cuota al día o 'D' para cuota adeudada.
Se solicita desarrollar una función que determine si un socio puede ingresar al club a partir
de su número de socio.

Para resolverlo se deberá tener en cuenta que:
● Los socios vitalicios pueden ingresar siempre.
● Los socios comunes solo pueden ingresar si tienen la cuota al día.
● Si el número de socio no corresponde a ningún socio registrado, se deberá informar
que el socio no existe.
No se permite realizar una búsqueda secuencial.
*/



#include <iostream>
using namespace std;

struct Socio
{
    int numero;
    string apellido;
    char estado;
};



int main () {
    
    return 0;
}