/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 4
//
/*
    Programa que calcula el precio final de un automóvil para un comprador.

    El precio final es la suma de:
      - Costo base del vehículo.
      - Porcentaje de ganancia del vendedor (20%).
      - I.V.A. aplicable (16%).

    Entradas:
      - Costo base del vehículo.

    Salidas:
      - Precio final del automóvil.
*/
/***************************************************************************/

#include <iostream>  // Inclusión de los recursos de E/S

using namespace std;

int main() {

    // ---------------------------------------------------------------------
    // Declaración de variables y constantes
    // ---------------------------------------------------------------------
    
	double costo_base;   // Costo original del vehículo
    double ganancia;     // Importe correspondiente a la ganancia del vendedor
    double iva;          // Importe correspondiente al IVA
    double precio_final; // Resultado final

    const double PORCENTAJE_GANANCIA = 0.20; // 20%
    const double PORCENTAJE_IVA = 0.16;      // 16%

    // ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------
    
	cout << "Ingrese el costo base del vehiculo: ";
    cin >> costo_base;

    // ---------------------------------------------------------------------
    // Cálculos
    // ---------------------------------------------------------------------
    
	ganancia = costo_base * PORCENTAJE_GANANCIA;
    iva = costo_base * PORCENTAJE_IVA;
    precio_final = costo_base + ganancia + iva;

    // ---------------------------------------------------------------------
    // Salida de resultados
    // ---------------------------------------------------------------------
    
    cout << endl;
	cout << "El precio final del automovil es: " << precio_final;

    return 0;
}
