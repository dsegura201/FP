/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 3 
//
/*
    Programa que trunca un número real a otro determinado de cifras decimales.
    El programa leerá un número real r y un número entero n, y producirá como
    resultado un nuevo número real igual a r truncado a n cifras decimales.

    Ejemplos:
        r = 1.2349, n = 2  -> resultado = 1.23
        r = 1.237,  n = 2  -> resultado = 1.23
        r = 1.237,  n = 1  -> resultado = 1.2
        r = 1.237,  n = 0  -> resultado = 1

    Entradas: número real r, número entero n.
    Salidas:  número real r truncado a n cifras decimales.
*/
/***************************************************************************/

#include <iostream>   // Inclusión de los recursos de E/S
#include <cmath>      // Inclusión de los recursos matemáticos

using namespace std;

int main() {
    
    // ---------------------------------------------------------------------
    // Datos de entrada
    // ---------------------------------------------------------------------
    
	double r; 			// número real
    int n;				// número de cifras
    
	double resultado;	// número real truncado

	// ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------
    
	cout << "Ingrese un numero real: ";
    cin >> r;
    cout << "Ingrese el numero de decimales a truncar: ";
    cin >> n;

	// ---------------------------------------------------------------------
    // Cálculos
    // ---------------------------------------------------------------------
    
	// Usamos una variable auxiliar para desplazar la coma decimal 
	// n posiciones, truncar el número al convertirlo en entero y luego 
	// volver a desplazarla hacia la izquierda dividiendo entre 10^n. 
	int aux;
    aux = r * pow(10, n);
    resultado = aux / pow(10, n);

	// ---------------------------------------------------------------------
    // Resultados
    // ---------------------------------------------------------------------
    cout << endl;
	cout << "El numero truncado es: " << resultado << endl;

    return 0;
}
