/*
EJERCICIO 2
--------------------------------------------------------------------------------
Una empresa posee una casa matriz y una sucursal. Se almacena la información de 
sus trabajadores en dos vectores distintos. De cada trabajador se registra: 
número de legajo, DNI, apellido y nombre. 
El vector de la casa matriz se encuentra ordenado por número de legajo, en cambio el de la sucursal se 
encuentra desordenado.

Se solicita:
a. Declarar la estructura necesaria para representar la información de los 
   trabajadores.
b. Desarrollar una función que genere un tercer vector con la información de 
   ambas sucursales, manteniendo un orden ascendente por número de legajo. No 
   se permite ordenar el vector resultante una vez generado. En caso de que un 
   mismo trabajador se encuentre registrado en ambas sucursales, deberá 
   aparecer una única vez en el vector resultante.
*/

#include <iostream>
#include <string>
using namespace std;

struct Empleado
{
    int legajo;
    int DNI;
    string nombre;
    string apellido;
};


//para aplicar el apareo primero tengo que tener ordenado por legajo
// el arreglo de m

void burbujeo(Empleado empleados[], int tam) {
    int i = 0;
    bool ordenado = false;
    Empleado aux;

    while (i < tam && !ordenado) {
        ordenado = true;
        for (int j = 0; j < tam - i - 1; j++) {
            if (empleados[j].legajo > empleados[j + 1].legajo) {
                aux = empleados[j];
                empleados[j] = empleados[j + 1];
                empleados[j + 1] = aux;
                ordenado = false; 
            }
        }
        i++; 
    }
}

void apareo(Empleado empleadosMatriz[], int cantMatriz, Empleado empleadosSucursal[], int cantSucursal, Empleado empleadosResultado[], int &cantResultado) {
    int i = 0;
    int j = 0; 
    cantResultado = 0;

    while (i < cantMatriz && j < cantSucursal) {
        if (empleadosMatriz[i].legajo < empleadosSucursal[j].legajo) {
            empleadosResultado[cantResultado] = empleadosMatriz[i];
            i++;
            cantResultado++;
        } 
        else if (empleadosSucursal[j].legajo < empleadosMatriz[i].legajo) {
            empleadosResultado[cantResultado] = empleadosSucursal[j];
            j++;
            cantResultado++;
        } 
        else {
            // Si tienen el mismo legajo, se copia uno solo y se avanzan ambos punteros
            empleadosResultado[cantResultado] = empleadosMatriz[i]; // copio solo uno
            i++; // avanzo en matriz
            j++; // avanzo en sucursal 
            cantResultado++;
        }
    }

    // Vaciar remanente de la matriz
    while (i < cantMatriz) {
        empleadosResultado[cantResultado] = empleadosMatriz[i];
        i++;
        cantResultado++;
    }

    // Vaciar remanente de la sucursal
    while (j < cantSucursal) {
        empleadosResultado[cantResultado] = empleadosSucursal[j];
        j++;
        cantResultado++;
    }
}

void mostrarEmpleados(Empleado vec[], int tam) {
    for (int i = 0; i < tam; i++) {
        cout << "Legajo: " << vec[i].legajo << " | DNI: " << vec[i].DNI << " | " << vec[i].nombre << endl;
    }
}

int main() {
    const int MAX = 100;

    Empleado empleadosMatriz[MAX] = {
        {100, 33444555, "Gomez Ana"},
        {250, 35444111, "Lopez Pedro"},
        {400, 38222333, "Perez Juan"}
    };
    int cantMatriz = 3;

    Empleado empleadosSucursal[MAX] = {
        {500, 40111222, "Rodriguez Luis"}, 
        {250, 35444111, "Lopez Pedro"},    
        {150, 42999888, "Alvarez Marta"}   
    };
    int cantSucursal = 3;

    Empleado empleadosResultado[MAX * 2];
    int cantResultado = 0;

    // ordeno para luego hacer al aparep
    burbujeo(empleadosSucursal, cantSucursal);

    // se hace el apareo de ambos vectores de structs, generando un tercero sin repeticion
    apareo(empleadosMatriz, cantMatriz, empleadosSucursal, cantSucursal, empleadosResultado, cantResultado);

    cout << "=== EMITIENDO LISTADO COMPLETO DE EMPLEADOS ===" << endl;
    mostrarEmpleados(empleadosResultado, cantResultado);

    return 0;
}