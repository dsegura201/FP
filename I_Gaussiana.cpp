/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 3 
//
/*
    Programa que evalúa la función gaussiana en un punto dado.
    La función gaussiana es una función real de variable real definida como:

        // f(x) =
		//                    1
		//  gaussiana(x) = ------- * exp(-0.5 * ((x - u)^2 / (s^2)))
		//              s * sqrt(2 * PI)
		
    donde u es la media (esperanza) y s la desviación típica.

    El programa pedirá al usuario los coeficientes reales u (media) y s 
    (desviación típica), así como un valor de la variable real x. 
    A continuación, calculará e imprimirá el valor de la función gaussiana en x.

	Entradas: u (media), s (desviación típica) y x (valor real de la abscisa).
    Salidas:  valor de la función gaussiana en el punto x.
*/
/***************************************************************************/

#include <iostream>   // Inclusión de los recursos de E/S
#include <cmath>      // Inclusión de los recursos matemáticos 

using namespace std;

/***************************************************************************/
/***************************************************************************/

int main()
{
	
	// ---------------------------------------------------------------------
    // Datos de entrada
    // ---------------------------------------------------------------------
	
	double media;		// Entrada: media 
	double desviacion;	// Entrada: desviación típica
	double x;			// Entrada: abscisa
	
	const double PI = 6 * asin(0.5);  // Definición de PI
	
	double f;        	// Salida: valor de la función gaussiana en x
	
    // ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------
    cout << "Introduzca la media: ";
    cin >> media;
    
	cout << "Introduzca la desviacion tipica: ";
    cin >> desviacion;
    
	cout << "Introduzca el valor de x: ";
    cin >> x;

    // ---------------------------------------------------------------------
    // Cálculos
    // ---------------------------------------------------------------------
    f = (1.0 / (desviacion * sqrt(2 * PI))) * 
	exp(-0.5 * pow((x - media) / desviacion, 2));

    // ---------------------------------------------------------------------
    // Resultados
    // ---------------------------------------------------------------------
    cout << endl;
    cout << "El valor de la funcion gaussiana en x es: " << f << endl;
		
	return 0;
}
/***************************************************************************/
/***************************************************************************/
