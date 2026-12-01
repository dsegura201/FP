/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 4
//
/*
   Programa que practica el uso de expresiones lógicas en C++.

   Se realizan comprobaciones sobre distintas variables introducidas por 
   el usuario:

   1. Si una letra es mayúscula.
   2. Si una edad está en el rango [18, 67).
   3. Si un año es bisiesto (divisible por 4 pero no por 100, 
      o bien divisible por 400).
   4. Si una distancia real es menor que un límite dado.
   5. Comparación entre dos números enteros para determinar si el primero 
      es menor, igual o mayor que el segundo. 
      (Sólo una de las tres comprobaciones será verdadera).

   Entradas:
      - Una letra (carácter).
      - Una edad (entero).
      - Un año (entero).
      - Una distancia (real).
      - Dos números enteros.

   Salidas:
      - Resultados de las comprobaciones lógicas (true/false).
*/
/***************************************************************************/

#include <iostream>   // Inclusión de recursos de entrada/salida

using namespace std;

int main() {
	
    // ---------------------------------------------------------------------
    // Constantes
    // ---------------------------------------------------------------------
    
	const int MIN_MAYUS = 'A';      // código ASCII de la primera mayúscula
    const int MAX_MAYUS = 'Z';      // código ASCII de la última mayúscula
    const int EDAD_MINIMA = 18;     // edad mínima aceptada
    const int EDAD_MAXIMA = 67;     // edad máxima (no incluida)
    const int LIMITE = 100;         // límite para comparación de distancia
    
    // ---------------------------------------------------------------------
    // Variables
    // ---------------------------------------------------------------------
    
	char letra;             		// letra introducida por el usuario
    int edad, anio;         		// edad y año introducidos
    double distancia;      			// distancia introducida por el usuario
    int numero1, numero2;   		// números para comparar
    
    // Resultados de comparaciones
    bool esMenor, esIgual, esMayor; 
    bool es_mayuscula, edad_en_rango, es_bisiesto, distancia_menor;
    
    // ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------
    
	cout << "Introduce una letra para ver si es mayuscula: ";
    cin >> letra;
    
    cout << "Introduce una edad para ver si es mayor o igual que "
         << EDAD_MINIMA << " y menor que " << EDAD_MAXIMA << ": ";
    cin >> edad;

    cout << "Introducir un anio para ver si es bisiesto: ";
    cin >> anio;
    
    cout << "Introducir una distancia para ver si es menor que " 
		 << LIMITE << ": ";
    cin >> distancia;
    
    cout << "Introduzca cualquier numero: ";
    cin >> numero1;
    
    cout << "Introduzca otro numero: ";
    cin >> numero2;
    
    // ---------------------------------------------------------------------
    // Cálculos (expresiones lógicas)
    // ---------------------------------------------------------------------
    es_mayuscula = letra >= MIN_MAYUS && letra <= MAX_MAYUS;
    edad_en_rango = edad >= EDAD_MINIMA && edad < EDAD_MAXIMA;
    es_bisiesto = ((anio % 4 == 0) 
		             && (anio % 100 != 0)) || (anio % 400 == 0);
    distancia_menor = distancia < LIMITE;
    
    // Comparación de los dos números enteros
    esMenor = numero1 < numero2;
    esIgual = numero1 == numero2;
    esMayor = numero1 > numero2;
    
    // ---------------------------------------------------------------------
    // Resultados
    // ---------------------------------------------------------------------
    cout << boolalpha; // para mostrar true/false en vez de 1/0
    
    cout << "\nResultados:" << endl;
    cout << "¿La letra es mayuscula?: " << es_mayuscula << endl;
    cout << "¿La edad esta en el rango [" << EDAD_MINIMA << ", " 
         << EDAD_MAXIMA << ")? " << edad_en_rango << endl;
    cout << "¿El anio es bisiesto?: " << es_bisiesto << endl;
    cout << "¿La distancia es menor que " << LIMITE << "?: " 
         << distancia_menor << endl;
    cout << "Comparacion de numeros:" << endl;
	cout << "\t-> es menor?: " << esMenor << endl; 
    cout << "\t-> es igual?: " << esIgual << endl;
    cout << "\t-> es mayor?: " << esMayor;
    
    return 0;
}
