/*
Ej 1 
Un club quiere registrar la info de sus socios
De cada socio se conoce
- numero de socio 
- apellido y nombre
- dni
- categoria

EL club dispone de un vector de socios ya cargado, ordenado asc por num de socio

Se solicita 
a- declarar la estructura necesaria para representar la info de los socios
b- cargar nuevos socios en el vector existente. La carga termina al ingresar
un numero de socio igual a 0
c- cada nuevo socio debera incorporarse manteniendo el orden asc por num de
socio
d- no se permite registrar un socio cuyo numero ya exista en el vector
e- justificar los metodos usados. Desarrollar
*/

#include <iostream>
#include <string>
using namespace std;

struct Socio {
    int numeroSocio;
    string apellidoNombre;
    int dni;
    char categoria;
};

int busquedaBinaria(Socio socios[], int cantidadSocios, int numeroBuscado) {
    int inicio = 0;
    int fin = cantidadSocios - 1;

    while (fin >= inicio) {
        int mitad = inicio + (fin - inicio) / 2;

        if (socios[mitad].numeroSocio == numeroBuscado)
            return mitad;
        if (socios[mitad].numeroSocio > numeroBuscado) {
            fin = mitad - 1;
        } else {
            inicio = mitad + 1; 
        } 
    } 
    return -1;
}

void insertarOrdenado(Socio socios[], int &cantidadSocios, Socio nuevoSocio) {
    Socio key = nuevoSocio;          
    int j = cantidadSocios - 1;     

    while (j >= 0 && socios[j].numeroSocio > key.numeroSocio)
    {
        socios[j + 1] = socios[j];   
        j = j - 1;                  
    }
    socios[j + 1] = key;             
    cantidadSocios++; 
}

void cargarNuevosSocios(Socio socios[], int maxCapacidad, int &cantidadSocios) {
    Socio nuevo;
    
    cout << "=== CARGA DE NUEVOS SOCIOS (Corta con ingresar num socio = 0) ===" << endl;
    cout << "Ingrese Numero de Socio: ";
    cin >> nuevo.numeroSocio;

    while (nuevo.numeroSocio != 0) {
        if (cantidadSocios >= maxCapacidad) {
            cout << "El club está lleno, no se pueden cargar más socios." << endl;
            return;
        }

        int posicion = busquedaBinaria(socios, cantidadSocios, nuevo.numeroSocio);

        if (posicion != -1) {
            cout << "Error: El numero de socio " << nuevo.numeroSocio << " ya existe.\n" << endl;
        } 
        else {
            cout << "Ingrese Apellido y Nombre: ";
            cin.ignore();
            getline(cin, nuevo.apellidoNombre);
            
            cout << "Ingresa DNI: ";
            cin >> nuevo.dni;
            cout << "Ingrese Categoria (A/B/C): ";
            cin >> nuevo.categoria;

            insertarOrdenado(socios, cantidadSocios, nuevo);
            cout << "Socio agregado con exito.\n" << endl;
        }
        
        cout << "Ingresa Numero de Socio (0 para terminar): ";
        cin >> nuevo.numeroSocio;
    }
}

void mostrarSocios(Socio socios[], int cant) {
    cout << "Cantidad de socios actuales: " << cant << endl;
    for(int i = 0; i < cant; i++) {
        cout << "[" << socios[i].numeroSocio << "] " << socios[i].apellidoNombre 
             << " | DNI: " << socios[i].dni << " | Cat: " << socios[i].categoria << endl;
    }
}

int main() {
    const int MAX_CAPACIDAD = 50; 
    Socio listaSocios[MAX_CAPACIDAD];
    
    int cantidadSocios = 3;

    listaSocios[0] = {104, "Gomez Carlos", 303, 'A'};
    listaSocios[1] = {208, "Lopez Maria",  404, 'B'};
    listaSocios[2] = {315, "Perez Juan",   506, 'A'};

    cout << "=== ESTADO INICIAL DEL CLUB ===" << endl;
    mostrarSocios(listaSocios, cantidadSocios);
    cout << "--------------------------------------------------\n" << endl;

    cargarNuevosSocios(listaSocios, MAX_CAPACIDAD, cantidadSocios);

    cout << "\n=== ESTADO FINAL DEL CLUB (Luego de la carga) ===" << endl;
    mostrarSocios(listaSocios, cantidadSocios);

    return 0;
}