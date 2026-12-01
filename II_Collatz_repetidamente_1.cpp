/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025–2026
//
// RELACIÓN DE PROBLEMAS 5
//
/*
    Programa que calcula la secuencia de Collatz para distintos números 
    enteros positivos introducidos por el usuario, hasta que se introduce 
    el valor 0 (terminador).

    La secuencia de Collatz se define así:
        - Si el número es par se divide entre 2.
        - Si el número es impar se multiplica por 3 y se le suma 1.
        - Se repite el proceso hasta llegar al número 1.

    El programa:
        1. Solicita una base positiva (mayor que 0).  
           Si el usuario introduce 0, el programa finaliza.
        2. Calcula y muestra la secuencia completa de Collatz.
        3. Muestra la longitud total (número de términos) de la secuencia.
        4. Repite el proceso hasta que el usuario introduce 0.

    Entradas:
        - Números enteros positivos (0 para finalizar).
    Salidas:
        - La secuencia de Collatz de cada número introducido.
        - La longitud total de cada secuencia.
*/
/***************************************************************************/

#include <iostream>
#include <string>

using namespace std;

int main() {
	
	const int TERMINADOR = 0;	// Valor que indica el final de la ejecución
    int entrada;
    
    bool sigue_leyendo;

	// Lectura anticipada
	do {
		cout << "Introduzca base (" << TERMINADOR << " para finalizar): ";
    	cin >> entrada;	
    	sigue_leyendo = entrada != TERMINADOR;
	} while (entrada < 1 && sigue_leyendo); 
	
	// meter la condicion en el filtro mejor no puedo hacer entrada < 0
	// meter la condicion en el filtro mejor no puedo hacer entrada < 0
	// meter la condicion en el filtro mejor no puedo hacer entrada < 0
	// meter la condicion en el filtro mejor no puedo hacer entrada < 0
	// meter la condicion en el filtro mejor no puedo hacer entrada < 0
	// meter la condicion en el filtro mejor no puedo hacer entrada < 0
	
	while (sigue_leyendo) {
		
		int base = entrada;
	    string cadena = to_string(base); 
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
		
		// -----------------------------------------------------------------
	    // Mostrar resultados de la secuencia actual
	    // -----------------------------------------------------------------
	    
		cout << endl;
	    cout << "Calculando secuencia de Collatz con base " << entrada << endl;
	    cout << "Collatz(" << entrada << ") = { " << cadena << " }." << endl;
	    cout << "Longitud = " << longitud;
		
		cout << endl;
		cout << endl;
		
		// Lectura anticipada
		do {
			cout << "Introduzca base (" << TERMINADOR << " para finalizar): ";
	    	cin >> entrada;	
	    	sigue_leyendo = entrada != TERMINADOR;
		} while (entrada < 1 && sigue_leyendo);
	}
    
    return 0;
}
