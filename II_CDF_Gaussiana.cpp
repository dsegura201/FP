/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 5
//
/*
    Programa que calcula de forma aproximada el valor de la función de 
    distribución acumulada (CDF) de una distribución normal en un punto x.

    La CDF se obtiene integrando la función de densidad de la distribución
    normal (función gaussiana) desde un valor inicial hasta el punto x.
    
    Para una distribución normal con media u y desviación típica s, 
    la densidad viene dada por:
    
	                1
	    f(x) = ----------- * exp(-0.5 * ((x - u)^2 / (s^2)))
	         s * sqrt(2 * PI)
    
    En este programa se aproxima la integral mediante una suma de pequeños
    rectángulos con un incremento (SALTO) muy pequeño.
    
    Entradas:
        - media (u)
        - desviación típica (s)
        - valor x
    Salidas:
        - Valor aproximado de la CDF(u, s, x)  
*/
/***************************************************************************/

#include <iostream>   
#include <cmath>      // Inclusión de los recursos matemáticos 
#include <iomanip>     

using namespace std;

int main() {
	
	cout.setf(ios::fixed);       // Mostrar los números en notación fija
    cout.setf(ios::showpoint);   // Mostrar siempre el punto decimal
	
	// ---------------------------------------------------------------------
    // Datos de entrada
    // ---------------------------------------------------------------------
	
	double media;		// Entrada: media (u)
	double desviacion;	// Entrada: desviación típica (s)
	double x;			// Entrada: valor de la abscisa (x)
	
	const double PI = 6 * asin(0.5);  // Definición de PI  
	const double SALTO = 0.0001;      // Incremento  
	
	double resultado_gaussiana;       
	
    // ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------
    
	cout << "Introduzca la media: ";
    cin >> media; // La media puede ser negativa
    
    // La desviación típica debe ser positiva
    do {
        cout << "Introduzca la desviación típica: ";
        cin >> desviacion;
    } while (desviacion <= 0);  
    
	cout << "Introduzca el valor de x: ";
    cin >> x;
    
    // Valor inicial de la integración  
    double x_inicial = media - 3 * desviacion;
    
    double suma = 0.0;
    
    // ---------------------------------------------------------------------
    // Cálculos
    // ---------------------------------------------------------------------
    
    for (double i = x_inicial; i <= x; i += SALTO) {
        
		double termino1 = 1 / (desviacion * sqrt(2 * PI));      
        double termino2 = -0.5 * pow((i - media) / desviacion, 2);  
        
		resultado_gaussiana = termino1 * exp(termino2);        
        suma += resultado_gaussiana * SALTO;           // Área acumulada
    }

    // ---------------------------------------------------------------------
    // Resultados
    // ---------------------------------------------------------------------
    
	cout << endl;
    cout << "El valor aproximado de la CDF(" << x << setprecision(7)
		 << ") es: " << suma;
		
	return 0;
}
