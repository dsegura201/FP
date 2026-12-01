/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025–2026
//
// RELACIÓN DE PROBLEMAS 5
//
/*
    Programa que calcula la secuencia de Collatz para un número entero 
    positivo introducido por el usuario.

    La secuencia de Collatz se define de la siguiente manera:
        - Si el número es par, se divide entre 2.
        - Si el número es impar, se multiplica por 3 y se suma 1.
        - El proceso se repite hasta llegar al número 1.

    El programa:
        1. Solicita al usuario una base positiva (> 0).
        2. Calcula y muestra la secuencia completa de Collatz.
        3. Indica la longitud (cantidad de términos) de la secuencia.

    Entradas:
        - Un número entero positivo (base de la secuencia).
    Salidas:
        - La secuencia completa de Collatz.
        - La longitud de la secuencia generada.
*/
/***************************************************************************/

#include <iostream>
#include <string>

using namespace std;

int main() {
    
	int entrada;

    // ---------------------------------------------------------------------
    // Entrada de datos: solicitar un número entero positivo
    // ---------------------------------------------------------------------
    
    do {
        cout << "Introduzca base (> 0): ";
        cin >> entrada;
    } while (entrada <= 0);

    int base = entrada;
    string cadena = to_string(base); // empezamos la cadena con el primer número
    int longitud = 1;                // cuenta el número de términos

    // Calcular secuencia de Collatz
    while (base != 1) {
        if (base % 2 == 0) {
            base /= 2;
        } 
		else {
            base *= 3;
            base++;
        }
        cadena += ", " + to_string(base); // añadimos el siguiente número
        longitud++;
    }

    // ---------------------------------------------------------------------
    // Mostrar resultados
    // ---------------------------------------------------------------------
    
	cout << endl;
    cout << "Calculando secuencia de Collatz con base " << entrada << endl;
    cout << "Collatz(" << entrada << ") = { " << cadena << " }." << endl;
    cout << "Longitud = " << longitud;
    
    return 0;
}
