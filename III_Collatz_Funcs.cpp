/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 7
//
/*
    Programa que analiza las secuencias de Collatz. Dada una base n, 
	secuencia de Collatz se define como:
        - Si n es par -> n = n / 2
        - Si n es impar -> n = 3n + 1
    y se repite hasta llegar a 1.

    El programa:
        1. Pide dos valores enteros positivos (sin importar el orden).
        2. Calcula la longitud de la secuencia de Collatz para cada número
           entre esos dos valores.
        3. Determina cuál tiene la secuencia más larga.
        4. Muestra todas las secuencias y el resultado final.

    Entradas:
        - Dos números enteros positivos.

    Salidas:
		- Secuencias de Collatz entre ambos números.
        - Longitud máxima y base que la produce.
*/
/***************************************************************************/

#include <iostream>
#include <string>

using namespace std;

/***************************************************************************/
// Función: Minimo
//
// Devuelve el menor de dos números enteros.
//
// Parámetros:
//   a, b -> valores enteros a comparar
//
// Devuelve:
//   El valor mínimo entre a y b
/***************************************************************************/
int Minimo(int a, int b) {
    return (a < b) ? a : b;
}

/***************************************************************************/
// Función para calcular el maximo
//
// Devuelve el mayor de dos números enteros.
//
// Parámetros:
//   a, b, -> valores enteros a comparar
//
// Devuelve:
//   El valor máximo entre a y b
/***************************************************************************/
int Maximo(int a, int b) {
    return (a > b) ? a : b;
}

/***************************************************************************/
// Función que calcula la secuencia de Collatz y su longitud.
//
// Parámetros:
//   base, número entero positivo inicial
//   mensaje, string donde se almacenará la secuencia
//
// Devuelve:
//   Número de términos de la secuencia hasta llegar a 1.
//
// PRE: base > 0
/***************************************************************************/
int LongitudCollatz(int base, string &mensaje) {
    
    mensaje = ""; // reinicio
    
	int n = base;
    int longitud = 1;

    // Empezamos el mensaje con el primer valor
    mensaje = "Collatz(" + to_string(base) + ") = { " + to_string(n);

    // Generamos la secuencia
    while (n != 1) {
        n = (n % 2 == 0) ? n / 2 : 3 * n + 1;
        mensaje += ", " + to_string(n);
        longitud++;
    }

    mensaje += " } (Longitud = " + to_string(longitud) + ")";

    return longitud;
}

/***************************************************************************/
/***************************************************************************/

int main() {
    
	int uno, otro;

    // ---------------------------------------------------------------
    // Lectura y validación de los valores de entrada
    // ---------------------------------------------------------------
    
	do {
        cout << "Introduzca un valor entero positivo: ";
        cin >> uno;
    } while (uno <= 0);
    
    do {
        cout << "Introduzca otro valor entero positivo: ";
        cin >> otro;
    } while (otro <= 0);
    
    // Determinar el rango entre los dos valores
    int min = Minimo(uno, otro);
    int max = Maximo(uno, otro);
    
    int longitud_max = 0;
    int base_max = min;

    // String acumulador de todas las secuencias
    string salida;

    // ---------------------------------------------------------------
    // Cálculos
    // ---------------------------------------------------------------
    
    for (int i = min; i <= max; i++) {
        string mensaje;
        int longitud = LongitudCollatz(i, mensaje);

        // Acumulamos la secuencia 
        salida += mensaje + "\n";

        // Actualizamos la longitud máxima si es necesario
        if (longitud > longitud_max) {
            longitud_max = longitud;
            base_max = i;
        }
    }
	
	// ---------------------------------------------------------------
    // Mostrar todos los resultados 
    // ---------------------------------------------------------------
    
	cout << endl;
	cout << "Secuencias de Collatz desde " << min << " hasta " 
         << max << ":" << endl;
	cout << endl;
    cout << salida << endl;  // se muestran todas las secuencias
    
	cout << "Longitud maxima = " << longitud_max 
         << ". Base = " << base_max;

    return 0;
}
