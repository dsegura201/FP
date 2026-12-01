/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 3 
//
/*
	Programa que calcula el cambio a devolver en monedas.
	Pide el total a pagar y la cantidad entregada por el cliente.
	El programa debe informar el cambio total (en céntimos) y desglosarlo
	en el número de monedas de 2 €, 1 €, 50 cts, 20 cts, 10 cts,5 cts, 
	2 cts y 1 ct que se deben devolver.

   Entradas: total a pagar y cantidad pagada.
   Salidas:  desglose del cambio en monedas.
*/
/***************************************************************************/

#include <iostream>   // Inclusión de los recursos de E/S
#include <cmath>      // Inclusión de los recursos matemáticos

using namespace std;

int main () {

    // ---------------------------------------------------------------------
    // Datos de entrada
    // ---------------------------------------------------------------------
    double total_pagar, cantidad_pagada;   // En euros  
    int cambio_dos_euros, cambio_un_euro, cambio_cincuenta_centimos,
        cambio_veinte_centimos, cambio_diez_centimos, cambio_cinco_centimos,
        cambio_dos_centimos, cambio_un_centimo;

    int total_devolver;  // En céntimos
    int restante;

    // ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------
    cout << "Introduzca el total a pagar (euros): ";
    cin >> total_pagar;

    cout << "Introduzca la cantidad pagada (euros): ";
    cin >> cantidad_pagada;

    // Convertimos a céntimos con redondeo.
    // Al multiplicar por 100, un número como 91.56 no se representa 
	// exactamente en binario (se guarda como 91.5599999...). De esta forma,
	// se pierde 1 céntimo.
    int pagar_centimos   = static_cast<int>(round(total_pagar * 100));
    int pagado_centimos  = static_cast<int>(round(cantidad_pagada * 100));

    // ---------------------------------------------------------------------
    // Cálculos
    // ---------------------------------------------------------------------
    total_devolver = pagado_centimos - pagar_centimos;
    restante = total_devolver;

    // Monedas de 2 euros
    cambio_dos_euros = restante / 200;
    restante -= cambio_dos_euros * 200;

    // Monedas de 1 euro
    cambio_un_euro = restante / 100;
    restante -= cambio_un_euro * 100;

    // Monedas de 50 céntimos
    cambio_cincuenta_centimos = restante / 50;
    restante -= cambio_cincuenta_centimos * 50;

    // Monedas de 20 céntimos
    cambio_veinte_centimos = restante / 20;
    restante -= cambio_veinte_centimos * 20;

    // Monedas de 10 céntimos
    cambio_diez_centimos = restante / 10;
    restante -= cambio_diez_centimos * 10;

    // Monedas de 5 céntimos
    cambio_cinco_centimos = restante / 5;
    restante -= cambio_cinco_centimos * 5;

    // Monedas de 2 céntimos
    cambio_dos_centimos = restante / 2;
    restante -= cambio_dos_centimos * 2;

    // Monedas de 1 céntimo
    cambio_un_centimo = restante;

    // ---------------------------------------------------------------------
    // Resultados
    // ---------------------------------------------------------------------
    
	cout << "Total a devolver: " << total_devolver << " céntimos" << endl;

    cout << "Monedas de 2 euros: "     << cambio_dos_euros << endl;
    cout << "Monedas de 1 euro: "      << cambio_un_euro << endl;
    cout << "Monedas de 50 céntimos: " << cambio_cincuenta_centimos << endl;
    cout << "Monedas de 20 céntimos: " << cambio_veinte_centimos << endl;
    cout << "Monedas de 10 céntimos: " << cambio_diez_centimos << endl;
    cout << "Monedas de 5 céntimos: "  << cambio_cinco_centimos << endl;
    cout << "Monedas de 2 céntimos: "  << cambio_dos_centimos << endl;
    cout << "Monedas de 1 céntimo: "   << cambio_un_centimo << endl;

    return 0;
}
