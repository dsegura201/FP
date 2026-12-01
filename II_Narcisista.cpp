/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025–2026
//
// RELACIÓN DE PROBLEMAS 5
//
/*
    Programa que determina si un número entero positivo es un número 
    narcisista.

    Un número narcisista es aquel que es igual a la suma de sus cifras 
    elevadas a la potencia del número total de cifras que lo componen.

    Ejemplo:
        153 = 1^3 + 5^3 + 3^3 = 153
        
    Entradas:
        - Un número entero positivo.
    
	Salidas:
		- Mensaje indicando si el número es o no narcisista.
        - En caso afirmativo, muestra la descomposición del cálculo.
*/
/***************************************************************************/

#include <iostream>
#include <cmath>

using namespace std;

int main() {
	
    int numero;

    // Pedir número entero positivo
    do {
        cout << "Introducir un numero entero (>0): ";
        cin >> numero;
    } while (numero <= 0);

    // Calcular longitud del número
    int longitud = 0;
    int numero_aux = numero;
    while (numero_aux > 0) {
        numero_aux /= 10;
        longitud++;
    }

    // Calcular suma de potencias
    numero_aux = numero;
    int resultado = 0;

    for (int i = 0; i < longitud; i++) {
        int cifra = numero_aux % 10;
        resultado += pow(cifra, longitud);
        numero_aux /= 10;
    }

    bool es_narcisista = (resultado == numero);

	cout << endl;
	
	// ---------------------------------------------------------------------
    // Mostrar resultados
    // ---------------------------------------------------------------------
	
    if (es_narcisista) {
        cout << "El numero " << numero << " es narcisista." << endl;

        int divisor = pow(10, longitud - 1);
        numero_aux = numero;

        while (divisor > 0) {
            int cifra = numero_aux / divisor;
            cout << cifra << "^" << longitud;
            numero_aux %= divisor;
            divisor /= 10;
            if (divisor > 0) cout << " + ";
        }

        cout << " = " << resultado;
    } 
	else {
        cout << "El numero " << numero << " NO es narcisista.";
    }

    return 0;
}
