/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 7
//
/*
	Programa que implementa el método de la multiplicación rusa.

    Descripción:
		- El método consiste en multiplicar dos números naturales mediante 
        duplicaciones y divisiones sucesivas, sin usar el operador '*'.
		- En cada paso:
			- Se divide el primer número entre 2 (descartando el resto).
			- Se duplica el segundo número.
			- Si el primer número es impar, se suma el segundo al resultado.
		- El proceso termina cuando el primer número alcanza el valor 1.

	Entradas:
		- Dos números enteros.

    Salidas:
        - El resultado del producto.
*/
/***************************************************************************/

#include <iostream>
#include <cstdlib>

using namespace std;

/***************************************************************************/
// Función que calcula el producto de dos enteros usando el método 
// de la multiplicación rusa.
//
// Parámetros:
//   multiplicando, primer número
//   multiplicador, segundo número
//
// Devuelve:
//   El producto de ambos enteros.
/***************************************************************************/
int multiplicacionRusa(int multiplicando, int multiplicador) {
    
	const int FACTOR_MULTIPLICANDO = 2;
    const int PARADA = 1;

    int resultado = 0;

    // Determinar signos
    bool m1_neg = (multiplicando < 0);
    bool m2_neg = (multiplicador < 0);
    bool hay_negativo = (m1_neg || m2_neg);
    bool ambos_negativos = (m1_neg && m2_neg);

    // Trabajar con valores absolutos
    multiplicando = abs(multiplicando);
    multiplicador = abs(multiplicador);
	
	// Algoritmo
    while (multiplicando >= PARADA) {
        if (multiplicando % 2 != 0)
            resultado += multiplicador;
        multiplicando /= FACTOR_MULTIPLICANDO;
        multiplicador += multiplicador; // duplicar sin usar "*"
    }

    // Ajustar signo final
    if (hay_negativo && !ambos_negativos)
        resultado = -resultado;

    return resultado;
}

int main() {
    
	int multiplicando, multiplicador;

    cout << "Introduzca un numero: ";
    cin >> multiplicando;

    cout << "Introduzca otro numero: ";
    cin >> multiplicador;

    int resultado = multiplicacionRusa(multiplicando, multiplicador);

    cout << endl;
    cout << "Resultado de multiplicar: "
         << multiplicando << " * " << multiplicador
         << " = " << resultado;

    return 0;
}
