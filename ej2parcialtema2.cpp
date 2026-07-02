/*
EJERCICIO 2 TEMA 2

Una cadena de supermercados almacena la información de los productos disponibles en sus góndolas
mediante dos vectores diferentes. 
De cada producto se registra: 
código de barra, descripción, precio y stock. 
El vector de la Sucursal Norte se encuentra ordenado por código de barra, 
El vector de la Sucursal Sur se encuentra desordenado.
Se solicita: 
a. Declarar la estructura necesaria para representar la información de los productos.
b. Desarrollar una función que genere un tercer vector con la información de ambas sucursales, 
manteniendo el orden ascendente por código de barra. No se permite ordenar el vector resultante una vez generado. 
En caso de que un mismo producto se encuentre registrado en ambas sucursales, 
deberá aparecer una única vez en el vector resultante.
*/

#include <iostream>
#include <string>
using namespace std;

struct Producto
{
    int codigoBarra;
    string descripcion;
    float precio;
    int stock;
};


//para aplicar el apareo primero tengo que tener ordenar por codigoBarra
// el arreglo de m

void burbujeo(Producto productosSur[], int tam) {
    int i = 0;
    bool ordenado = false;
    Producto aux;

    while (i < tam && !ordenado) {
        ordenado = true;
        for (int j = 0; j < tam - i - 1; j++) {
            if (productosSur[j].codigoBarra > productosSur[j + 1].codigoBarra) {
                aux = productosSur[j];
                productosSur[j] = productosSur[j + 1];
                productosSur[j + 1] = aux;
                ordenado = false; 
            }
        }
        i++; 
    }
}

void apareo(Producto productosNorte[], int cantNorte, Producto productosSur[], int cantSur, Producto resultado[], int &cantResultado) {
    int i = 0; // Puntero para productosNorte
    int j = 0; // Puntero para productosSur
    cantResultado = 0;

    while (i < cantNorte && j < cantSur) {
        // CONDICIÓN 1: El producto de la Sucursal Norte tiene menor código de barra
        if (productosNorte[i].codigoBarra < productosSur[j].codigoBarra) {
            resultado[cantResultado] = productosNorte[i];
            i++;
            cantResultado++;
        } 
        // CONDICIÓN 2: El producto de la Sucursal Sur tiene menor código de barra
        else if (productosSur[j].codigoBarra < productosNorte[i].codigoBarra) {
            resultado[cantResultado] = productosSur[j];
            j++;
            cantResultado++;
        } 
        // CONDICIÓN 3: Empate (Mismo producto en ambas sucursales -> va una sola vez)
        else {
            resultado[cantResultado] = productosNorte[i]; // Copiamos el de la Norte (o Sur, da igual)
            i++; // Avanzamos ambos punteros para ignorar el duplicado
            j++; 
            cantResultado++;
        }
    }

    // Vaciar remanente de la Sucursal Norte
    while (i < cantNorte) {
        resultado[cantResultado] = productosNorte[i];
        i++;
        cantResultado++;
    }

    // Vaciar remanente de la Sucursal Sur
    while (j < cantSur) {
        resultado[cantResultado] = productosSur[j];
        j++;
        cantResultado++;
    }
}

void mostrarProductos(Producto productos[], int tam) {
    for (int i = 0; i < tam; i++) {
        cout << "Codigo: " << productos[i].codigoBarra 
             << " | Descripcion: " << productos[i].descripcion 
             << " | Precio: $" << productos[i].precio 
             << " | Stock: " << productos[i].stock << endl;
    }
}

int main() {
    // Definimos las constantes de tamaño máximo para los vectores
    const int MAX_SUCURSAL = 100;
    const int MAX_TOTAL = MAX_SUCURSAL * 2;

    Producto productosNorte[MAX_SUCURSAL] = {
        {1001, "Leche Entera 1L", 1200.50, 45},
        {1003, "Yerba Mate 1Kg",   3500.00, 20},
        {1005, "Pan Lactal Chico", 2100.00, 15}
    };
    int cantNorte = 3;

    Producto productosSur[MAX_SUCURSAL] = {
        {1006, "Coca",  1100.00, 60},
        {1003, "Yerba",   3500.00, 10}, 
        {1002, "Galletitas",  850.00,  80}  
    };
    int cantSur = 3;

    Producto productosResultado[MAX_TOTAL];
    int cantResultado = 0;


    // ordeno el vector de productor sur para despuesa aplicar apareo
    burbujeo(productosSur, cantSur);

    // aplico apareo para unificar ambos lotes sin elementos duplicados
    apareo(productosNorte, cantNorte, productosSur, cantSur, productosResultado, cantResultado);

    cout << "========================================================" << endl;
    cout << "      SUPERMERCADOS UNIFICADOS - STOCK CONSOLIDADO       " << endl;
    cout << "========================================================" << endl;
    
    mostrarProductos(productosResultado, cantResultado);
    
    cout << "--------------------------------------------------------" << endl;
    cout << "Cantidad total de productos unicos en gondola: " << cantResultado << endl;

    return 0;
}