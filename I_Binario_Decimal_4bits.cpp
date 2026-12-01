/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 3 
//
/*
    Programa que convierte un número binario de 4 cifras en su valor decimal.
    El programa leerá un número binario de exactamente cuatro dígitos (0 o 1),
    e imprimirá el valor decimal correspondiente.

    Nota: No se comprueba que la entrada sea válida (solo 0 y 1 en 4 cifras).

    Entradas: número binario de 4 cifras (ejemplo: 1011).
    Salidas:  valor decimal correspondiente (ejemplo: 11).
*/
/***************************************************************************/


#include <iostream>   // Inclusión de los recursos de E/S
#include <cmath>      // Inclusión de los recursos matemáticos

using namespace std;

int main() {

	// ---------------------------------------------------------------------
    // Datos de entrada
    // ---------------------------------------------------------------------
    string binario;
    
    const int LONGITUD = 4; // longitud para este problema
    int decimal;			// Resultado

	// ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------
    cout << "Ingrese un numero binario de " << LONGITUD << " bits: ";

    // leer cadena ENTERA usando string
    cin >> binario;
    
    // ---------------------------------------------------------------------
    // Cálculos
    // ---------------------------------------------------------------------

    // Usamos el valor de LONGITUD para no usar números mágicos
    // Al no usar bucles, cualquier cambio de LONGITUD simplemente habría que
    // extender este bloque
	int b0 = binario.at(0) - '0';  // dígito más significativo
	int b1 = binario.at(1) - '0';
	int b2 = binario.at(2) - '0';
	int b3 = binario.at(3) - '0';  // dígito menos significativo
	
	// Cálculo del valor decimal
	decimal = b0 * pow(2, 3) + b1 * pow(2, 2) + 
			  b2 * pow(2, 1) + b3 * pow(2, 0);

	// ---------------------------------------------------------------------
    // Resultados
    // ---------------------------------------------------------------------
    cout << "El numero decimal es: " << decimal << endl;

    return 0;
}
