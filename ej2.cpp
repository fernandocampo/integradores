/*
Ej2 integrador

Una empresa quiere analizar las ventas realizadas por sus vendedores durante el mes

De cada venta se conoce
* codigo de vendedor
* importe vendido
* dia de la venta

Se pide 
a declarar la estructura necesaria para representar la info de las ventas
b desarrollar un modulo que emita un listado con total vendido por cada vendedor
El listado debera tener el siguiente formato

Codigo de vendedor xxx
Cantidad de ventas xx
Total vendido 

AL finalizar el listado informar 

Cantidad total de ventas registradas
Importe total vendido por la empresa
Codigo del vendedor que obtuvo el mayor importe total vendido
*/

#include <iostream>
using namespace std;

struct Venta
{
    int codVendedor;
    float importeVenta;
    int diaVenta;
};

void emitirListadoVentas(Venta ventas[], int cantidadVentas) {
    int i = 0;
    int cantidadTotalVentasEmpresa = 0;
    float importeTotalEmpresa = 0;

    int codigoMejorVendedor = -1;
    float mayorImporteVendido = -1;

    cout << "\n=== LISTADO: TOTAL VENDIDO POR VENDEDOR ===" << endl;

    while (i < cantidadVentas) {
        int vendedorActual = ventas[i].codVendedor;
        float totalVendedor = 0.0;
        
        int cantidadVentasVendedor = 0;

        while (i < cantidadVentas && ventas[i].codVendedor == vendedorActual) {
            totalVendedor += ventas[i].importeVenta;
            cantidadVentasVendedor++;
            i++;
        }

        cout << "-----------------------------------" << endl;
        cout << "Codigo de vendedor " << vendedorActual << endl;
        cout << "Cant de ventas " << cantidadVentasVendedor << endl;
        cout << "Total vendido " <<totalVendedor << endl;

        cantidadTotalVentasEmpresa += cantidadVentasVendedor;
        importeTotalEmpresa += totalVendedor;

        if (totalVendedor > mayorImporteVendido)
        {
            mayorImporteVendido = totalVendedor;
            codigoMejorVendedor = vendedorActual;
        }

    }

    cout << "-----------------------------------" << endl;
    cout << "Totales de la empresa" << endl;
    cout << "Cantidad total de ventas registradas: " << cantidadTotalVentasEmpresa << endl;
    cout << "Importe total vendido por la empresa: " << importeTotalEmpresa << endl;
    cout << "Codigo vendedor con el mayor total vendido: " << codigoMejorVendedor<< endl;
}

int main () {

    const int MAX_VENTAS = 1000;
    Venta listaVentas[MAX_VENTAS];
    int cantidadVentas = 5;

    listaVentas[0] = {1, 1400.5, 3};
    listaVentas[1] = {1, 200.5, 3};
    listaVentas[2] = {4, 800, 3};
    listaVentas[3] = {7, 3100, 3};
    listaVentas[4] = {7, 1400.5, 3};

    emitirListadoVentas(listaVentas, cantidadVentas);
    return 0;
}