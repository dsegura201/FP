/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025–2026
//
// RELACIÓN DE PROBLEMAS 7
/*	
	Programa que implementa las funciones Trunca y Redondea para un número
	real, especificando el número de cifras decimales a considerar.
	
	Entradas: un número real y un entero positivo para decimales.
	Salidas: El número truncado y redondeado.
*/
/***************************************************************************/
/***************************************************************************/

#include <iostream>
#include <cmath>   
#include <iomanip>  

using namespace std;

/***************************************************************************/
// Función que calcula una potencia entera de una base real.
//
// Parámetros:
//   - base: número real que será la base de la potencia.
//   - exponente: número entero (positivo, negativo o cero) 
//                que indica el exponente.
// Devuelve:
//   - Resultado de elevar "base" a "exponente".
/***************************************************************************/
double Potencia(double base, int exponente) {
	
	double potencia = 1;
	bool exponente_negativo = (exponente < 0);
	exponente = abs(exponente);
	
	// Multiplicamos "base" por sí misma "exponente" veces
	for (int i = 0; i < exponente; i++) 
		potencia *= base;
	
	// Si el exponente era negativo, invertimos el resultado
	if (exponente_negativo) 
		potencia = 1.0 / potencia;
	
	return potencia;
}

/***************************************************************************/
// Función que trunca un número real a un número determinado de 
// cifras decimales.
//
// Parámetros:
//   - numero: número real a truncar.
//   - cifras: cantidad de cifras decimales que se conservarán.
//
// Devuelve:
//   - El número truncado a "cifras" decimales.
//
// Precondición:
//   cifras >= 0
/***************************************************************************/
double Trunca (double numero, int cifras) {
	
	double resultado;
	double factor = Potencia(10, cifras);
	
	int aux = numero * factor;		// Se descartan los decimales restantes
	resultado = aux / factor;	
	
	return resultado;
}

/***************************************************************************/
// Función que redondea un número real al número más próximo con una cantidad
// determinada de cifras decimales.
//
// Parámetros:
//   - numero: número real a redondear.
//   - cifras: cantidad de cifras decimales deseadas.
//
// Devuelve:
//   - El número redondeado a "cifras" decimales.
//
// Precondición:
//   cifras >= 0
/***************************************************************************/
double Redondea (double numero, int cifras) {
	
	double resultado;
	double factor = Potencia(10, cifras);
	
	int aux = round(numero * factor);	// Redondeamos al entero más próximo
	resultado = aux / factor;			// Volvemos a la escala original
	
	return resultado;
}

/***************************************************************************/
/***************************************************************************/

int main() {

    double numero;
    int decimales;

	// ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------

    cout << "Introduce un número real: ";
    cin >> numero;
	
	do {
	    cout << "Introduce el número de cifras decimales: ";
    	cin >> decimales;	
	} while (decimales < 0);
	
	// ---------------------------------------------------------------------
    // Cálculos
    // ---------------------------------------------------------------------

    double truncado = Trunca(numero, decimales);
    double redondeado = Redondea(numero, decimales);

	// ---------------------------------------------------------------------
    // Salida de resultados
    // ---------------------------------------------------------------------

	cout << endl;
    cout << "RESULTADOS: " << endl;
    cout << endl;
    
	cout << "Número original:          " << setw(10) << numero << endl;
    
	cout << "Truncado a " << decimales << " decimales:   " 
         << setw(10) << truncado << endl;
    
    // Uso el fixed para que se ven los decimales (.000)
	cout << "Redondeado a " << decimales << " decimales: " 
         << setw(10) << fixed << setprecision(decimales) << redondeado;
    
    return 0;
}
