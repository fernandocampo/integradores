/*
Ejercicio 3
Una obra social desea administrar la información de sus afiliados.

La institución cuenta con dos grupos de afiliados:
Afiliados activos.
Afiliados adherentes.

De cada afiliado se conoce:

DNI
Apellido y nombre
Edad

Se solicita:
a. Declarar la estructura necesaria para representar la información de los afiliados.
b. Cargar en un vector los datos correspondientes a los afiliados activos. La carga finaliza al ingresar un DNI igual a 0.
c. Cargar en un segundo vector los datos correspondientes a los afiliados adherentes. La carga finaliza al ingresar un DNI igual a 0.
d. Desarrollar una función que genere un tercer vector con la información de todos los afiliados registrados, 
manteniendo un orden ascendente por número de DNI. No se permite ordenar el vector resultante una vez generado. 
En caso de que una misma persona se encuentre registrada tanto como afiliado activo como adherente, deberá aparecer una única vez en el vector resultante.
e. Informar la cantidad total de afiliados almacenados en el vector resultante.
f Explicar brevmente la estrategia usada para generar el tercer vctor , indicando como se evito la repeticion de afiliados, 
y como se garantizo que el vector se mantenga
*/

/* aca hizo unr ordenamiento previo , para despues apareo*/

#include <iostream>
#include <string>
using namespace std;

struct Afiliados {
    int DNI;
    string ApellidoYNombre;
    int edad;
};


int busquedaBinaria(Afiliados vec[], int tam, int dniBuscado) {
    int inicio = 0, 
    fin = tam - 1;

    while (inicio <= fin) {
        int mitad = inicio + (fin - inicio) / 2;
        if (vec[mitad].DNI == dniBuscado) return mitad;
        if (vec[mitad].DNI > dniBuscado) fin = mitad - 1;
        else inicio = mitad + 1;
    }
    return -1;
}

void insertarOrdenado(Afiliados vec[], int &tam, Afiliados nuevo) {
    Afiliados key = nuevo;
    int j = tam - 1;
    while (j >= 0 && vec[j].DNI > key.DNI) {
        vec[j + 1] = vec[j];
        j--;
    }
    vec[j + 1] = key;
    tam++;
}

void cargarGrupo(Afiliados vec[], int maxCapacidad, int &tam, string nombreGrupo) {
    Afiliados nuevo;
    cout << "\n=== CARGA DE " << nombreGrupo << " (Finaliza con DNI = 0) ===" << endl;
    cout << "Ingrese DNI: ";
    cin >> nuevo.DNI;

    while (nuevo.DNI != 0) {
        if (tam >= maxCapacidad) {
            cout << "No hay mas espacio en el vector." << endl;
            return;
        }

        if (busquedaBinaria(vec, tam, nuevo.DNI) != -1) {
            cout << "Error: Este DNI ya fue ingresado en este grupo." << endl;
        } else {
            cout << "Ingrese Apellido y Nombre: ";
            cin.ignore();
            
            getline(cin, nuevo.ApellidoYNombre);
           
            cout << "Ingrese Edad: ";
            cin >> nuevo.edad;

            insertarOrdenado(vec, tam, nuevo);
            cout << "Afiliado registrado con exito." << endl;
        }

        cout << "\nIngrese DNI (0 para terminar): ";
        cin >> nuevo.DNI;
    }
}

void aparearVectores(Afiliados activos[], int cantActivos, Afiliados adherentes[], int cantAdherentes, Afiliados resultado[], int &cantResultado) {
    int i = 0;
    int j = 0;
    cantResultado = 0;

    while (i < cantActivos && j < cantAdherentes) {
        if (activos[i].DNI < adherentes[j].DNI) {
            resultado[cantResultado] = activos[i];
            i++;
            cantResultado++;
        } 
        else if (adherentes[j].DNI < activos[i].DNI) {
            resultado[cantResultado] = adherentes[j];
            j++;
            cantResultado++;
        } 
        else {
            resultado[cantResultado] = activos[i]; 
            i++;
            j++;
            cantResultado++;
        }
    }

    while (i < cantActivos) {
        resultado[cantResultado] = activos[i];
        i++;
        cantResultado++;
    }

    while (j < cantAdherentes) {
        resultado[cantResultado] = adherentes[j];
        j++;
        cantResultado++;
    }
}

void mostrarVector(Afiliados vec[], int tam) {
    for (int i = 0; i < tam; i++) {
        cout << "DNI: " << vec[i].DNI << " | " << vec[i].ApellidoYNombre << " | Edad: " << vec[i].edad << endl;
    }
}

int main () {
    const int MAX = 500;
    
    Afiliados activos[MAX];
    int cantActivos = 0;

    Afiliados adherentes[MAX];
    int cantAdherentes = 0;

    Afiliados todosLosAfiliados[MAX * 2]; 
    int cantResultado = 0;

    cargarGrupo(activos, MAX, cantActivos, "AFILIADOS ACTIVOS");

    cargarGrupo(adherentes, MAX, cantAdherentes, "AFILIADOS ADHERENTES");

    aparearVectores(activos, cantActivos, adherentes, cantAdherentes, todosLosAfiliados, cantResultado);

    cout << "\n=============================================" << endl;
    cout << "=== LISTADO FINAL DE AFILIADOS REGISTRADOS ===" << endl;
    cout << "=============================================" << endl;
    mostrarVector(todosLosAfiliados, cantResultado);

    cout << "\n---------------------------------------------" << endl;
    cout << "e. Cantidad total de afiliados almacenados: " << cantResultado << endl;
    cout << "---------------------------------------------" << endl;

    return 0;
}